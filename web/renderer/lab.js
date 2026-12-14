// A section through a live 3D test grid. Layout is x-fastest, like the city volume.
function gridTest() {
  const canvas = document.getElementById("slice");
  const ctx = canvas.getContext("2d");
  const slider = document.getElementById("gi-passes");
  const wall = document.getElementById("wall");
  const width = 29,
    height = 13,
    depth = 13;
  const layer = width * height;
  const total = layer * depth;
  const colors = [
    [23, 3, 0.14],
    [0.5, 7, 24],
  ];
  const ink = [0.74, 0.22, 0.11];
  function compute() {
    const steps = Number(slider.value);
    document.getElementById("pass-number").textContent = steps;
    const barrier = wall.checked;
    const occluded = (x, y) => barrier && x === 14 && y > 3;
    let field = new Float32Array(total * 3);
    let next = new Float32Array(total * 3);
    // Begin with two small, fixed emitter volumes.
    for (let z = 5; z < 8; z++)
      for (let y = 5; y < 8; y++)
        for (const [p, xc] of [11, 17].entries()) {
          const i = xc + y * width + z * layer;
          field.set(colors[p], i * 3);
        }
    for (let n = 0; n < steps; n++) {
      for (let z = 1; z < depth - 1; z++)
        for (let y = 1; y < height - 1; y++)
          for (let x = 1; x < width - 1; x++) {
            const j = x + y * width + z * layer;
            for (let c = 0; c < 3; c++) {
              const k = j * 3 + c;
              const sum =
                field[k - 3] +
                field[k + 3] +
                field[k - width * 3] +
                field[k + width * 3] +
                field[k - layer * 3] +
                field[k + layer * 3];
              const t = occluded(x, y) ? ink[c] * 0.72 + 0.07 : 1;
              next[k] = field[k] * 0.495 + (sum / 6) * t * 0.505;
            }
          }
      [field, next] = [next, field];
    }
    ctx.fillStyle = "#151418";
    ctx.fillRect(0, 0, canvas.width, canvas.height);
    const cell = 28;
    for (let y = 0; y < height; y++)
      for (let x = 0; x < width; x++) {
        const k = 3 * (x + y * width + 6 * layer);
        const rgb = [0, 1, 2].map((c) => {
          const intensity = 1 - Math.exp(-field[k + c] * 0.89);
          return Math.round([31, 30, 39][c] + 214 * intensity ** 0.48);
        });
        const px = 15 + cell * x,
          py = 14 + cell * y;
        ctx.fillStyle = "rgb(" + rgb.join(",") + ")";
        ctx.fillRect(px, py, cell - 2, cell - 2);
        if (occluded(x, y)) {
          ctx.strokeStyle = "#f0d8b999";
          ctx.lineWidth = 2;
          ctx.strokeRect(px + 2, py + 2, cell - 6, cell - 6);
        }
      }
  }
  slider.oninput = wall.onchange = compute;
  compute();
}

async function inspect() {
  const $ = (id) => document.getElementById(id);
  const status = $("scope-status");
  const data = await fetch("/renderer/camera.json");
  if (!data.ok) throw new Error("Camera track unavailable");
  const { segments, frames } = await data.json();
  const cursor = $("cursor"),
    scan = $("scan"),
    film = $("scope");
  const n = frames.length,
    end = n - 1;
  const readings = Array.from(document.querySelectorAll("#camera-readings dd"));
  const mark = (n) => String(n).padStart(2, "0");
  const tc = (f) => [Math.floor(f / 1440), Math.floor(f / 24) % 60, f % 24].map(mark).join(":");
  const curve = frames
    .map(
      ([lens], i) =>
        (i ? "L" : "M") + ((1000 * i) / end).toFixed(2) + " " + (96 - (lens - 17) * 1.43).toFixed(2),
    )
    .join(" ");
  $("lens-line").setAttribute("d", curve);
  const lines = document.createDocumentFragment();
  segments.forEach((s) => {
    const line = document.createElementNS("http://www.w3.org/2000/svg", "line");
    const x = ((s.start - 1) / end) * 1000;
    for (const [k, v] of Object.entries({ x1: x, x2: x, y1: 0, y2: 100 })) line.setAttribute(k, v);
    lines.append(line);
  });
  $("bounds").append(lines);

  let target,
    requested,
    scheduled = false;
  function sync() {
    scheduled = false;
    if (film.seeking || requested === target) return;
    if (!film.readyState) {
      if (film.preload === "none") {
        film.preload = "auto";
        film.load();
      }
      return;
    }
    requested = target;
    film.currentTime = (requested - 0.5) / 24;
  }
  function draw(num, move = true) {
    const id = Math.max(1, Math.min(n, Math.round(num)));
    scan.value = id;
    const row = segments.find((v) => v.start + v.count > id);
    const [lens, focus, iris, gain, mist, glow, fade, x, y, z] = frames[id - 1];
    const pos = ((id - 1) / end) * 1000;
    cursor.setAttribute("x1", pos);
    cursor.setAttribute("x2", pos);
    $("chosen").textContent = id;
    $("scope-shot").textContent = mark(row.take) + " / " + row.name;
    $("frame-tc").textContent = tc(id - 1);
    $("location").textContent = "XYZ   " + [x, y, z].map((i) => i.toFixed(2)).join("   ") + " m";
    $("minus").disabled = id === 1;
    $("plus").disabled = id === n;
    const fields = [
      lens.toFixed(2) + " mm",
      focus.toFixed(2) + " m",
      (iris * 1000).toFixed(2) + " mm",
      gain.toFixed(3),
      mist.toFixed(3),
      glow.toFixed(3),
      row.angle.toFixed(2) + "°",
      row.samples,
    ];
    readings.forEach((dd, i) => (dd.textContent = fields[i]));
    scan.setAttribute("aria-valuetext", "Frame " + id + ", " + row.name + ", " + fields[0]);
    $("inspect-film").href = "/?frame=" + id;
    $("inspect-film").dataset.frame = id;
    document
      .querySelectorAll("tr[data-end]")
      .forEach((tr) => tr.classList.toggle("highlight", +tr.dataset.end === row.start + row.count - 1));
    target = id;
    if (move && !scheduled) {
      scheduled = true;
      requestAnimationFrame(sync);
    }
  }
  film.addEventListener("loadeddata", sync);
  film.addEventListener("seeked", sync);
  film.addEventListener("error", () => {
    status.textContent = "The video couldn’t load. The camera values still work.";
  });
  scan.addEventListener("input", () => draw(+scan.value));
  $("minus").onclick = () => draw(+scan.value - 1);
  $("plus").onclick = () => draw(+scan.value + 1);
  document.querySelectorAll("[data-goto]").forEach(
    (el) =>
      (el.onclick = (e) => {
        e.preventDefault();
        draw(+el.dataset.goto);
        $("inspector").scrollIntoView({ block: "center" });
        scan.focus({ preventScroll: true });
      }),
  );
  draw(+scan.value, false);
}
gridTest();
inspect().catch(
  () =>
    (document.getElementById("scope-status").textContent =
      "Couldn’t load the camera data. Reload to try again."),
);
