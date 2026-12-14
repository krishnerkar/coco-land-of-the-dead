// Display a mask computed from the full-resolution, lossless difference map.
// The visible reference may be downsampled. It never enters the count.
(() => {
  const get = (id) => document.getElementById(id);
  const panel = get("change-pane");
  if (!panel) return;

  const names = {
    52: "The bridge",
    78: "Marigolds",
    161: "The skyline",
    221: "Rooftops",
    439: "The viaduct",
    532: "Cable car",
    712: "Tram",
    1036: "Candle",
    1242: "Petal",
    1844: "Fireworks",
  };
  const tests = {
    deck: ["Marigold fill", "Orange light from the bridge is off."],
    direct: ["Direct lamps", "Lamps no longer light opaque surfaces."],
    points: ["Light points", "Bulbs and airborne motes are hidden."],
    bloom: ["Bloom", "Bloom is off. The atmosphere stays lit."],
    clear: ["Haze", "The air lets all the light pass."],
    scatter: ["Lit mist", "The mist keeps its density and loses the light from the streets."],
    field: ["Indirect light", "The grid holds no color."],
    mixing: ["Color transfer", "Each cell keeps its initial color."],
    tracing: ["Local rays", "Shadow, bounce and reflection rays are off."],
    long: ["Shutter", "The shutter opens for 180°."],
    wax: ["Candle wax", "The test uses the base materials for the table and candle."],
    cool: ["Cool rim", "The light along the cheek and hair is off."],
    flashes: ["Surface and air", "The sparks remain. Their light on the city is off."],
  };

  async function load() {
    const response = await fetch("/lab/changes/index.json");
    if (!response.ok) throw new Error("Missing measurements");
    const { pairs, width, height } = await response.json();
    const selector = get("pick-frame"),
      effect = get("pick-effect"),
      slider = get("cutoff");
    const message = get("computing"),
      canvas = get("difference");
    const ctx = canvas.getContext("2d", { willReadFrequently: true });
    const toggles = document.querySelectorAll(".bench [data-mode]");
    const idFor = (p) => p.case + "-" + p.frame;
    const params = new URL(location.href).searchParams;
    const start =
      pairs.find((p) => idFor(p) === params.get("pair")) || pairs.find((p) => idFor(p) === "direct-532");
    const initial = Number(params.get("min"));
    if (Number.isInteger(initial) && initial >= 1 && initial <= 255) slider.value = String(initial);

    function options(el, items, value) {
      el.replaceChildren(...items.map(([key, label]) => new Option(label, String(key))));
      el.value = String(value);
      el.disabled = false;
    }
    options(
      selector,
      Object.keys(names).map((f) => [f, f + " · " + names[f]]),
      start.frame,
    );
    let current,
      mask,
      preview,
      requested = 0,
      mode = "delta",
      queued = false;
    const output = ctx.createImageData(width, height);
    const pixels = new Uint32Array(output.data.buffer);
    // The palette runs from amber to cream. Alpha is zero below the cutoff.
    const colors = new Uint8ClampedArray(256 * 4);
    const palette = new Uint32Array(colors.buffer);
    for (let i = 1; i < 256; i++) {
      const t = Math.sqrt(i / 255);
      colors.set([202 + 140 * t, 72 + 205 * t, 12 + 210 * t * t, 233 + 22 * t], i * 4);
    }
    const plate = (key, n) => {
      const img = new Image();
      const w = Math.min(devicePixelRatio, 3) * panel.clientWidth > 1280 ? 2560 : 1280;
      img.src = "/studies/" + (key === "reference" ? "base" : key) + "-" + n + "-" + w + ".webp";
      img.alt = names[n] + (key === current.test ? " with the test setting." : " with the reference setting.");
      return img;
    };
    function showMap() {
      queued = false;
      if (!mask || mode !== "delta") return;
      const t = +slider.value;
      for (let i = 0; i < mask.length; i++) pixels[i] = mask[i] < t ? 0 : palette[mask[i]];
      ctx.putImageData(output, 0, 0);
    }
    function counters() {
      const t = +slider.value;
      let count = 0;
      for (let i = t; i < 256; i++) count += current.counts[i];
      get("minimum").textContent = t + " / 255";
      const proportion = (count * 100) / (width * height);
      const pct = (count > 0 && proportion < 0.005 ? "<0.01" : proportion.toFixed(2)) + "%";
      get("pixel-share").textContent = pct;
      get("pixel-total").textContent = count.toLocaleString("en-US") + " pixels";
      slider.setAttribute("aria-valuetext", t + " out of 255, " + pct + " of the frame");
      canvas.setAttribute(
        "aria-label",
        tests[current.case][0] +
          " on frame " +
          current.frame +
          ". " +
          pct +
          " of the image differs by at least " +
          t +
          " levels.",
      );
      const share = get("share-pair");
      share.href = "?pair=" + idFor(current) + "&min=" + t + "#measure";
    }
    function display() {
      toggles.forEach((b) => b.setAttribute("aria-pressed", String(b.dataset.mode === mode)));
      if (!preview) return;
      const target = mode === "test" ? preview.test : preview.control;
      const old = get("comparison-back");
      if (old !== target) {
        old.replaceWith(target);
        old.removeAttribute("id");
        target.id = "comparison-back";
      }
      panel.dataset.view = mode;
      get("map-key").hidden = mode !== "delta";
      get("variant-note").textContent =
        mode === "control"
          ? current.frame === 1242 && current.case === "tracing"
            ? "The reference keeps the base skin shader and restores local rays."
            : "Reference render for frame " + current.frame + "."
          : "Test · " + tests[current.case][1];
      if (mode === "delta" && !queued) {
        queued = true;
        requestAnimationFrame(showMap);
      }
    }
    async function choose() {
      const serial = ++requested;
      current = pairs.find((p) => p.frame === +selector.value && p.case === effect.value);
      const key = idFor(current);
      const go = get("pair-movie");
      go.href = "/?frame=" + current.frame;
      go.dataset.frame = current.frame;
      go.firstChild.nodeValue = "View frame " + current.frame + " ";
      counters();
      mask = null;
      preview = null;
      panel.setAttribute("aria-busy", "true");
      message.textContent = "Loading the comparison…";
      message.hidden = false;
      const map = new Image();
      map.src = "/lab/changes/" + key + ".webp";
      const test = plate(current.test, current.frame),
        control = plate(current.control, current.frame);
      try {
        await Promise.all([map.decode(), test.decode(), control.decode()]);
        if (serial !== requested) return;
        if (map.naturalWidth !== width || map.naturalHeight !== height) throw new Error("Unexpected map size");
        ctx.drawImage(map, 0, 0);
        const raw = ctx.getImageData(0, 0, width, height).data;
        mask = new Uint8Array(width * height);
        for (let i = 0; i < mask.length; i++) mask[i] = raw[i * 4];
        ctx.clearRect(0, 0, width, height);
        preview = { test, control };
        panel.dataset.pair = key;
        display();
        message.hidden = true;
        panel.setAttribute("aria-busy", "false");
      } catch (error) {
        if (serial === requested) {
          panel.setAttribute("aria-busy", "false");
          message.textContent = "Couldn’t load this pair. Choose another test or reload.";
        }
      }
    }
    function frame(n) {
      const rows = pairs.filter((p) => p.frame === +selector.value);
      options(
        effect,
        rows.map((p) => [p.case, tests[p.case][0]]),
        rows.some((p) => p.case === n) ? n : rows[0].case,
      );
      choose();
    }
    slider.oninput = () => {
      mode = "delta";
      counters();
      display();
    };
    selector.onchange = () => frame(effect.value);
    effect.onchange = choose;
    toggles.forEach(
      (b) =>
        (b.onclick = () => {
          mode = b.dataset.mode;
          display();
        }),
    );
    frame(start.case);
  }

  const begin = () =>
    load().catch(() => {
      get("computing").textContent = "Measurements unavailable. Reload to try again.";
    });
  if (!window.IntersectionObserver) {
    begin();
    return;
  }
  const observer = new IntersectionObserver(
    (entries) => {
      if (entries.some((e) => e.isIntersecting)) {
        observer.disconnect();
        begin();
      }
    },
    { rootMargin: "480px" },
  );
  observer.observe(panel);
})();
