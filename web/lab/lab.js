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
  const data = await fetch("/lab/camera.json");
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
    const horizontal = (2 * Math.atan(18 / lens) * 180) / Math.PI;
    const duration = (1000 * row.angle) / (360 * 24);
    $("exposure-note").textContent =
      horizontal.toFixed(1) +
      "° horizontal field of view · " +
      duration.toFixed(2) +
      " ms exposure · " +
      (row.samples * row.count).toLocaleString("en-US") +
      " samples across this segment";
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
// Parameters in veranda() in luz/src/cablecar.hpp, in modeling order.
// Each entry contains the radius, core distance, peak multiplier and a label color.
function lampFalloff() {
  const fixtures = [
    [3.68, 1.07, 4.17, "#79eeff"],
    [4.21, 1.77, 1.28, "#aa9aff"],
    [5.12, 2.077, 1.32, "#ff6c8a"],
    [4.38, 1.79, 2.81, "#599eff"],
    [5.31, 1.86, 2.21, "#bba0ff"],
    [4.86, 1.95, 2.218, "#8db9ff"],
  ];
  const element = (id) => document.getElementById(id);
  const choice = element("fixture");
  const chart = element("light-curve");
  const probe = element("distance");
  const u = (d) => 2 + (836 * d) / 6;
  let factor;
  function sample() {
    const d = Number(probe.value) * 0.01;
    const energy = factor(d);
    const cx = u(d),
      cy = 240 - 228 * energy;
    element("lamp-probe").setAttribute("cx", cx);
    element("lamp-probe").setAttribute("cy", cy);
    element("lamp-vertical").setAttribute("d", "M" + cx + " 12V240");
    const meters = d.toFixed(2) + " m";
    const remaining = (energy * 100).toFixed(2) + "%";
    element("distance-label").textContent = meters;
    element("lamp-value").textContent = remaining;
    probe.setAttribute("aria-valuetext", meters + ", " + remaining + " of peak");
  }
  function select() {
    const [radius, core, peak, color] = fixtures[choice.selectedIndex];
    element("radius-label").textContent = radius + " m";
    element("core-label").textContent = core + " m";
    element("peak-label").textContent = peak + "×";
    chart.style.color = color;
    factor = (d) => {
      const t = Math.max(0, 1 - (d * d) / (radius * radius));
      return (t * t) / (1 + (d * d) / (core * core));
    };
    const line = Array.from({ length: 301 }, (_, i) => {
      const d = i / 50;
      return (i === 0 ? "M" : "L") + u(d).toFixed(2) + " " + (240 - 228 * factor(d)).toFixed(2);
    }).join("");
    element("lamp-curve").setAttribute("d", line);
    element("lamp-area").setAttribute("d", line + "L2 240Z");
    sample();
  }
  function pointer(e) {
    // Transform from client coordinates to the actual viewBox, including zoom.
    const m = chart.getScreenCTM();
    if (!m) return;
    const { x } = new DOMPoint(e.clientX, e.clientY).matrixTransform(m.inverse());
    probe.value = String(Math.round(((x - 2) * 600) / 836));
    sample();
  }
  chart.addEventListener("pointerdown", (e) => {
    if (e.button !== 0) return;
    chart.setPointerCapture(e.pointerId);
    pointer(e);
  });
  chart.addEventListener("pointermove", (e) => {
    if (chart.hasPointerCapture(e.pointerId)) pointer(e);
  });
  probe.addEventListener("input", sample);
  choice.addEventListener("change", select);
  select();
}

function startLab() {
  gridTest();
  lampFalloff();
  inspect().catch(
    () =>
      (document.getElementById("scope-status").textContent =
        "Couldn’t load the camera data. Reload to try again."),
  );
}

// The page has two reading modes. A link to a section opens its parent mode,
// so a bookmark from either the film or the PDF also works on a fresh visit.
const engineering = document.getElementById("engineering");
if (engineering) {
  let started = false;
  const toggle = document.getElementById("read-technical");
  function route() {
    const id = location.hash.slice(1);
    const anchor = document.getElementById(id);
    const technical = id === "technical" || engineering.contains(anchor);
    document.body.classList.toggle("reading-tech", technical);
    toggle.setAttribute("aria-checked", String(technical));
    document.querySelector(".to-top").href = technical ? "#technical" : "#top";
    const fold = anchor?.closest("details.air-tests");
    if (fold) fold.open = true;
    if (technical && !started) {
      started = true;
      startLab();
    }
    if (anchor)
      requestAnimationFrame(() => {
        if (location.hash.slice(1) !== id) return;
        if (id === "visual" || id === "technical" || id === "top") window.scrollTo(0, 0);
        else if (anchor.getClientRects().length) anchor.scrollIntoView({ block: "start", behavior: "instant" });
      });
  }
  window.addEventListener("hashchange", route);
  toggle.addEventListener("click", () => {
    location.hash = document.body.classList.contains("reading-tech") ? "visual" : "technical";
  });
  route();
} else {
  startLab();
}
