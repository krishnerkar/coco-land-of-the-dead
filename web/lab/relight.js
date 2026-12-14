// The five switches address complete Luz renders, including interactions
// between effects. Keep the one-pass images shared with the article.
function setupLights(wireRange, enlarge) {
  const board = document.getElementById("relight");
  const get = (sel) => board.querySelector(sel);
  const switches = [...board.querySelectorAll("[data-layer]")];
  const view = get("#lighting-view");
  const shots = [...view.options].map((o) => +o.value);
  const compare = get("#compare-lights");
  const all = get("#clear-lights");
  const copy = get("#copy-lights");
  const status = get("#link-feedback");
  const busy = get("#load-light");
  const panel = get(".compare");
  const wipe = get(".wipe");
  const expand = get(".expand-view");
  const paint = wireRange(panel);
  const params = new URL(location.href).searchParams;
  const frame = +params.get("view");
  const mask = params.get("lights");
  const single = { 31: "base", 30: "points", 29: "direct", 27: "field", 23: "clear", 15: "bloom" };
  const stem = (frame, mask) => (single[mask] || "lights-" + mask) + "-" + frame;
  const file = (name, width) => "/studies/" + name + "-" + width + ".webp";
  const focus = { 161: [0.53, 0.59], 221: [0.45, 0.65], 439: [0.47, 0.6], 532: [0.73, 0.44] };
  const guide = {
    161: "Switch off the light points. Look for the rooflines that disappear.",
    221: "Switch off bounce light and watch the shaded sides of the houses.",
    439: "Turn off the haze and look at the arch behind the cable car.",
    532: "Switch off direct light. Watch the blue door behind Miguel.",
  };
  const notes = {
    8: [
      "Without haze, the distant towers look nearly as sharp as the rooftops in front.",
      "Haze softens the distant towers first. The nearest roofs keep their contrast.",
    ],
    1: [
      "The strings of bulbs disappear. The light on the walls comes from separate lamps.",
      "Tiny bright points trace the rooflines across the valley.",
    ],
    2: [
      "The lamps stop shining directly on walls and faces.",
      "Nearby lamps pick out the doors, balconies and faces.",
    ],
    4: [
      "The shadows lose the color carried up from the streets.",
      "A grid carries color from the streets into shaded doorways and balconies.",
    ],
    16: ["The bright spots keep their sharp edges.", "Bloom spreads the brightest pixels into soft halos."],
  };
  let chosen = shots.includes(frame) ? frame : 439;
  let lights = mask !== null && /^(?:[0-9]|[12][0-9]|3[01])$/.test(mask) ? +mask : 31;
  let split = params.get("compare") === "1";
  let committed,
    serial = 0,
    hint,
    timer,
    copyTimer;
  let selection;
  const link = (s) => {
    const url = new URL("/lighting/", location.href);
    url.searchParams.set("view", s.frame);
    url.searchParams.set("lights", s.mask);
    if (s.split) url.searchParams.set("compare", "1");
    url.hash = "relight";
    return url;
  };
  function caption(s, changed) {
    if (s.mask === 0) return "All five effects are off. The sky and the glowing materials remain.";
    if (s.split && s.mask === 31) return "Drag to compare all five effects off and on.";
    if (s.mask === 31) return guide[s.frame];
    const missing = switches.filter((b) => !(s.mask & +b.dataset.layer));
    const bit = changed || (missing.length === 1 ? +missing[0].dataset.layer : 0);
    if (bit && notes[bit]) return notes[bit][s.mask & bit ? 1 : 0];
    return "Off — " + missing.map((b) => b.textContent.toLowerCase().trim()).join(", ") + ".";
  }
  function updateButtons() {
    view.value = String(chosen);
    get("#view-name").textContent = view.selectedOptions[0].text;
    switches.forEach((b) => b.setAttribute("aria-checked", String(!!(lights & +b.dataset.layer))));
    all.textContent = lights === 31 ? "All off" : "All on";
    compare.setAttribute("aria-pressed", String(split));
  }
  function image(name, side, description) {
    const img = new Image();
    img.className = "layer " + side;
    img.alt = description;
    img.width = 1280;
    img.height = 536;
    img.sizes = "(min-width: 1270px) 900px, (min-width: 940px) 70vw, 100vw";
    img.srcset = file(name, 1280) + " 1280w, " + file(name, 2560) + " 2560w";
    img.src = file(name, 1280);
    return img;
  }
  // Fetch the most likely next plate on intent, never all 128 plates at once.
  let lastHint;
  function warm(n, enabled) {
    if (navigator.connection?.saveData || navigator.connection?.effectiveType?.includes("2g")) return;
    const name = stem(n, enabled);
    if (lastHint === name) return;
    lastHint = name;
    hint = image(name, "before", "");
    hint.fetchPriority = "low";
  }
  async function draw(changed) {
    const id = ++serial;
    const s = { frame: chosen, mask: lights, split };
    updateButtons();
    const leftMask = s.mask === 31 && s.split ? 0 : s.mask;
    const left = stem(s.frame, leftMask),
      right = stem(s.frame, 31);
    const scene = view.selectedOptions[0].text;
    const label = (m) => (m === 31 ? "Film" : m === 0 ? "All off" : "Your lighting");
    const describe = (m) => {
      const effects = switches
        .filter((b) => m & +b.dataset.layer)
        .map((b) => b.textContent.trim().toLowerCase());
      return (
        scene + (effects.length ? " with " + effects.join(", ") + "." : " with all five effects turned off.")
      );
    };
    const test = image(left, "before", describe(leftMask));
    const film = image(right, "after", describe(31));
    panel.setAttribute("aria-busy", "true");
    clearTimeout(timer);
    busy.hidden = true;
    busy.textContent = "Loading…";
    timer = setTimeout(() => (busy.hidden = false), 350);
    clearTimeout(copyTimer);
    copy.querySelector("span").textContent = "Copy link";
    status.replaceChildren();
    copy.disabled = expand.disabled = true;
    get("#save-light").removeAttribute("href");
    try {
      await Promise.all([test.decode(), film.decode()]);
      if (id !== serial) return;
      get(".before").replaceWith(test);
      get(".after").replaceWith(film);
      get(".flag.a").textContent = label(leftMask);
      panel.classList.toggle("single", !s.split);
      wipe.disabled = !s.split;
      if (s.split && (!committed?.split || +wipe.value < 5 || +wipe.value > 95)) wipe.value = 50;
      if (s.split) paint();
      film.setAttribute("aria-hidden", String(!s.split));
      const note = caption(s, changed);
      get("#light-note").textContent = note;
      const [x, y] = focus[s.frame];
      selection = {
        left: stem(s.frame, s.mask === 31 ? 0 : s.mask),
        right,
        name: scene,
        x,
        y,
        zoom: 2.3,
        watch: note,
      };
      const timecode = [0, Math.floor((s.frame - 1) / 24), (s.frame - 1) % 24]
        .map((x) => String(x).padStart(2, "0"))
        .join(":");
      const play = get(".where");
      play.dataset.frame = s.frame;
      play.href = "/media/film.mp4#t=" + ((s.frame - 1) / 24).toFixed(4);
      play.querySelector("span").textContent = timecode;
      play.setAttribute("aria-label", "Play the film from " + timecode);
      committed = s;
      board.dataset.view = s.frame;
      board.dataset.lights = s.mask;
      busy.hidden = true;
      if (location.hash === "#relight" && (id > 1 || params.has("view")))
        history.replaceState(null, "", link(s));
    } catch {
      if (id !== serial) return;
      committed ??= { frame: 439, mask: 31, split: false };
      ({ frame: chosen, mask: lights, split } = committed);
      updateButtons();
      busy.hidden = false;
      busy.textContent = "Couldn’t load this view. Try again.";
    } finally {
      if (id === serial) {
        clearTimeout(timer);
        panel.removeAttribute("aria-busy");
        copy.disabled = false;
        expand.disabled = !selection;
        const save = get("#save-light");
        save.href = file(stem(committed.frame, committed.mask), 2560);
        save.download = "Luz-" + committed.frame + "-" + committed.mask + ".webp";
      }
    }
  }
  switches.forEach((b) => {
    const bit = +b.dataset.layer;
    b.onclick = () => {
      lights ^= bit;
      draw(bit);
    };
    b.onpointerenter = () => warm(chosen, lights ^ bit);
    b.onfocus = b.onpointerenter;
  });
  all.onpointerenter = () => warm(chosen, lights === 31 ? 0 : 31);
  all.onclick = () => {
    lights = lights === 31 ? 0 : 31;
    draw();
  };
  compare.onclick = () => {
    split = !split;
    draw();
  };
  view.onchange = () => {
    chosen = +view.value;
    draw();
  };
  for (const [i, selector] of ["#earlier", "#later"].entries()) {
    const next = () => shots[(shots.indexOf(chosen) + shots.length + (i ? 1 : -1)) % shots.length];
    const button = get(selector);
    button.onpointerenter = () => warm(next(), lights);
    button.onclick = () => {
      chosen = next();
      draw();
    };
  }
  expand.onclick = () => {
    if (!selection) return;
    const pair = panel.cloneNode(true);
    pair.classList.remove("single");
    pair.querySelector(".wipe").disabled = false;
    pair.querySelector(".after").removeAttribute("aria-hidden");
    pair.querySelector(".flag.a").textContent = committed.mask === 31 ? "All off" : get(".flag.a").textContent;
    if (committed.mask === 31)
      pair.querySelector(".before").alt = selection.name + " with all five effects off.";
    if (!committed.split) pair.querySelector(".wipe").value = 50;
    enlarge(pair, selection, expand, "studies");
  };
  copy.onclick = async () => {
    const here = link(committed).href;
    status.replaceChildren();
    try {
      await navigator.clipboard.writeText(here);
      copy.querySelector("span").textContent = "Copied";
      status.textContent = "Link copied";
      clearTimeout(copyTimer);
      copyTimer = setTimeout(() => {
        copy.querySelector("span").textContent = "Copy link";
        status.replaceChildren();
      }, 2000);
    } catch {
      const box = document.createElement("input");
      box.readOnly = true;
      box.value = here;
      box.setAttribute("aria-label", "Link to these lights");
      status.replaceChildren(box);
      box.select();
    }
  };
  draw();
}
