// Each view has 32 complete Luz renders. The five bits are points,
// direct, bounce, haze and bloom. Six renders suffice for any mix.
function setupLights(wireRange, enlarge) {
  const board = document.getElementById("relight");
  const get = (selector) => board.querySelector(selector);
  const many = (selector) => [...board.querySelectorAll(selector)];
  const buttons = many("[data-layer]");
  const sliders = many("[data-mix]");
  const thumbs = many("[data-shot]");
  const compare = get("#compare-lights");
  const reset = get("#clear-lights");
  const play = get("#play-lights");
  const copy = get("#copy-lights");
  const feedback = get("#link-feedback");
  const note = get("#light-note");
  const busy = get("#load-light");
  const panel = get(".compare");
  const cut = get(".cutout");
  const wipe = get(".wipe");
  const expand = get(".expand-view");
  const paint = wireRange(panel);
  const reduced = matchMedia("(prefers-reduced-motion: reduce)");
  const params = new URL(location.href).searchParams;
  const frame = Number(params.get("view"));
  const mask = params.get("lights");
  const custom = params.get("mix")?.split(".");
  const singles = { 31: "base", 30: "points", 29: "direct", 27: "field", 23: "clear", 15: "bloom" };
  const stem = (n, m) => (singles[m] || "lights-" + m) + "-" + n;
  const file = (name, width) => "/studies/" + name + "-" + width + ".webp";
  const focus = { 161: [0.53, 0.59], 221: [0.45, 0.65], 439: [0.47, 0.6], 532: [0.73, 0.44] };
  const hints = {
    161: "Turn down the light points and watch the outlines of the roofs disappear.",
    221: "Watch the shaded sides of the houses as the bounce light changes.",
    439: "Drag a slider to change the light, or tap its name to switch it off.",
    532: "Try lowering direct light. Watch the blue door behind Miguel.",
  };
  const observations = [
    "Strings of tiny bulbs trace the rooflines and the edges of the bridges.",
    "Nearby lamps pick out doors, balconies and faces.",
    "Light from the streets carries color into the shadows above.",
    "Haze softens the distant towers first. The nearest roofs keep their contrast.",
    "Bloom spreads the brightest points into soft halos.",
  ];
  const levels = (m) => sliders.map((slider) => (m & Number(slider.dataset.mix) ? 100 : 0));
  const validMix = custom?.length === sliders.length && custom.every((v) => /^(?:0|[1-9]\d?|100)$/.test(v));
  let values = validMix ? custom.map(Number) : levels(/^(?:\d|[12]\d|3[01])$/.test(mask) ? Number(mask) : 31);
  let shot = thumbs.some((b) => Number(b.dataset.shot) === frame) ? frame : 439;
  let split = params.get("compare") === "1";
  let saved = values.map((v) => v || 100);
  let serial = 0,
    committed,
    timer,
    copyTimer,
    transition,
    clock;
  let playing = false;
  const original = () => values.every((v) => v === 100);

  // Walk from dark to light, adding the strongest channels first. The
  // successive differences are nonnegative and always sum to 100.
  function plates(amounts) {
    const order = amounts.map((v, i) => [v, 1 << i]).sort((a, b) => b[0] - a[0]);
    let previous = 100,
      bits = 0;
    const result = [];
    for (const [value, bit] of order) {
      if (value < previous) result.push([bits, previous - value]);
      bits |= bit;
      previous = value;
    }
    if (previous) result.push([bits, previous]);
    return result;
  }
  function link(s) {
    const url = new URL("/lighting/", location.href);
    url.searchParams.set("view", s.shot);
    if (s.mask === "mix") url.searchParams.set("mix", s.values.join("."));
    else url.searchParams.set("lights", s.mask);
    if (s.split) url.searchParams.set("compare", "1");
    url.hash = "relight";
    return url;
  }
  // Keep the slider responsive without writing browser history on every
  // input event. Copy link always uses the current mix immediately.
  let linkTimer;
  function scheduleLink() {
    clearTimeout(linkTimer);
    if (playing || location.hash !== "#relight" || location.protocol === "file:") return;
    linkTimer = setTimeout(() => {
      if (playing || location.hash !== "#relight" || !committed) return;
      const href = link(committed).href;
      if (location.href !== href) history.replaceState(history.state, "", href);
    }, 350);
  }
  function controls() {
    thumbs.forEach((b) => b.setAttribute("aria-pressed", String(Number(b.dataset.shot) === shot)));
    sliders.forEach((slider, i) => {
      const v = values[i];
      if (slider.valueAsNumber !== v) slider.value = v;
      const p = v + "%";
      if (slider.getAttribute("aria-valuetext") === p) return;
      buttons[i].setAttribute("aria-checked", String(v > 0));
      slider.setAttribute("aria-valuetext", p);
      slider.parentElement.style.setProperty("--amount", p);
      slider.nextElementSibling.textContent = p;
    });
    reset.classList.toggle("restore", !original());
    reset.querySelector("span").textContent = original() ? "All off" : "Reset";
    compare.setAttribute("aria-pressed", String(split));
  }
  function caption(s, i) {
    if (s.split)
      return s.mask === 31 || s.mask === 0
        ? "Drag the divider to compare all five effects off and on."
        : "Your mix is on the left. Drag the divider to compare it with the film.";
    if (s.mask === 0) return "All five effects are off. The sky and glowing materials remain.";
    if (i !== undefined) return observations[i];
    return s.mask === 31 ? hints[s.shot] : "";
  }
  function image(name, side, alt) {
    const img = new Image();
    img.className = "layer " + side;
    img.alt = alt;
    img.width = 1280;
    img.height = 536;
    img.dataset.plate = name;
    img.sizes = "(min-width: 1270px) 900px, (min-width: 891px) 70vw, 100vw";
    img.srcset = file(name, 1280) + " 1280w, " + file(name, 2560) + " 2560w";
    img.src = file(name, 1280);
    return img;
  }
  // Keep only nearby renders decoded. Most slider movement changes
  // opacity alone, without replacing any images or starting requests.
  const cache = new Map();
  function load(name) {
    const existing = cache.get(name);
    if (existing) {
      cache.delete(name);
      cache.set(name, existing);
      return existing;
    }
    const img = image(name, "mix-part", "");
    const ready = img
      .decode()
      .then(() => img)
      .catch((err) => {
        if (cache.get(name) === ready) cache.delete(name);
        throw err;
      });
    if (cache.size >= 10) cache.delete(cache.keys().next().value);
    cache.set(name, ready);
    return ready;
  }
  function warm(n, amounts) {
    if (navigator.connection?.saveData || navigator.connection?.effectiveType?.includes("2g")) return;
    for (const [m] of plates(amounts)) load(stem(n, m)).catch(() => {});
  }
  function cancelFade() {
    if (!transition) return;
    transition.getAnimations().forEach((a) => a.cancel());
    transition.remove();
    transition = null;
  }
  function fade() {
    cancelFade();
    const old = cut.cloneNode(true);
    old.className = "light-fade";
    old.setAttribute("aria-hidden", "true");
    old.querySelectorAll("img").forEach((img) => (img.className = "layer"));
    get(".frames").append(old);
    transition = old;
    const anim = old.animate([{ opacity: 1 }, { opacity: 0 }], {
      duration: playing ? 460 : 200,
      easing: "cubic-bezier(.23,1,.32,1)",
    });
    anim.onfinish = () => {
      if (transition === old) cancelFade();
    };
  }
  function clearFeedback() {
    clearTimeout(copyTimer);
    copy.classList.remove("copied");
    copy.querySelector("span").textContent = "Copy link";
    feedback.replaceChildren();
  }
  async function draw(changed, animate = false) {
    const id = ++serial;
    const mix = plates(values);
    const s = { shot, values: values.slice(), split, mask: mix.length === 1 ? mix[0][0] : "mix" };
    const layers = s.mask === 31 && split ? [[0, 100]] : mix;
    const names = layers.map(([m]) => stem(shot, m));
    const scene = thumbs.find((b) => +b.dataset.shot === shot).getAttribute("aria-label");
    const key = names.join(",");
    const right = stem(shot, 31);
    const different = key !== committed?.key;
    controls();
    if (copy.classList.contains("copied") || feedback.hasChildNodes()) clearFeedback();
    clearTimeout(timer);
    if (busy.textContent !== "Loading…") {
      busy.hidden = true;
      busy.textContent = "Loading…";
    }
    try {
      if (different) {
        panel.setAttribute("aria-busy", "true");
        copy.disabled = expand.disabled = true;
        timer = setTimeout(() => {
          busy.hidden = false;
        }, 300);
        const film =
          shot === committed?.shot ? get(".after") : image(right, "after", scene + " with all five effects.");
        const [images] = await Promise.all([Promise.all(names.map(load)), film.decode()]);
        if (id !== serial) return false;
        if (animate && !reduced.matches && committed && !split && !committed.split) fade();
        else cancelFade();
        images.forEach((img, i) => {
          img.className = "layer " + (i ? "mix-part" : "before");
          img.alt = "";
        });
        cut.replaceChildren(...images);
        if (film !== get(".after")) get(".after").replaceWith(film);
      } else if (!animate) cancelFade();
      // Source-over composition. Divide each weight by the accumulated
      // weight, leaving the bottom plate opaque.
      let total = 0;
      layers.forEach(([, weight], i) => {
        total += weight;
        const img = cut.children[i];
        img.style.opacity = weight / total;
      });
      const dark = s.mask === 0 || (split && s.mask === 31);
      get(".before").alt =
        scene +
        (dark
          ? " with all five effects off."
          : s.mask === 31
            ? " with all five effects."
            : " with adjusted lighting.");
      get(".flag.a").textContent = dark ? "All off" : "Your mix";
      panel.classList.toggle("single", !split);
      wipe.disabled = !split;
      if (split && !committed?.split) wipe.value = 50;
      if (split) paint();
      get(".after").setAttribute("aria-hidden", String(!split));
      const text = caption(s, changed);
      if (note.textContent !== text) note.textContent = text;
      committed = { ...s, key, scene, left: s.mask === 31 ? stem(shot, 0) : names[0], right };
      board.dataset.view = shot;
      board.dataset.lights = s.mask;
      board.dataset.mix = values.join(".");
      if (id > 1 || params.has("view")) scheduleLink();
      busy.hidden = true;
      return true;
    } catch {
      if (id !== serial) return false;
      const prev = committed || { shot: 439, values: levels(31), split: false };
      shot = prev.shot;
      values = prev.values.slice();
      split = prev.split;
      controls();
      busy.hidden = false;
      busy.textContent = "Couldn’t load this view. Try again.";
      return false;
    } finally {
      if (id === serial) {
        clearTimeout(timer);
        panel.removeAttribute("aria-busy");
        copy.disabled = expand.disabled = !committed;
      }
    }
  }

  function stop() {
    if (!playing) return;
    playing = false;
    clearTimeout(clock);
    play.setAttribute("aria-pressed", "false");
    play.setAttribute("aria-label", "Play lighting sequence");
    play.querySelector("span").textContent = "Play sequence";
    play.title = "Add one light at a time";
    scheduleLink();
  }
  play.onclick = (event) => {
    if (playing) {
      stop();
      return;
    }
    const animate = event.detail > 0;
    playing = true;
    play.setAttribute("aria-pressed", "true");
    play.setAttribute("aria-label", "Stop lighting sequence");
    play.querySelector("span").textContent = "Stop sequence";
    play.title = "Keep these settings";
    saved = levels(31);
    async function step(i) {
      values = levels((1 << i) - 1);
      const issue = serial + 1;
      const ok = await draw(i ? i - 1 : undefined, animate);
      if (!playing || serial !== issue) return;
      if (!ok || i === sliders.length) {
        stop();
        return;
      }
      warm(shot, levels((1 << (i + 1)) - 1));
      clock = setTimeout(() => step(i + 1), 1250);
    }
    step(0);
  };
  document.addEventListener("visibilitychange", () => {
    if (document.hidden) stop();
  });
  document.getElementById("read-technical")?.addEventListener("click", stop);
  buttons.forEach((button, i) => {
    const toggled = () => values.map((v, j) => (j === i ? (v ? 0 : saved[i]) : v));
    button.onclick = (event) => {
      stop();
      values = toggled();
      draw(i, event.detail > 0);
    };
    button.onpointerenter = button.onfocus = () => warm(shot, toggled());
    const slider = sliders[i];
    slider.onpointerdown = () => {
      stop();
      warm(shot, toggled());
    };
    slider.oninput = () => {
      stop();
      values[i] = slider.valueAsNumber;
      if (values[i]) saved[i] = values[i];
      draw(i);
    };
  });
  reset.onpointerenter = () => warm(shot, levels(original() ? 0 : 31));
  reset.onclick = (event) => {
    stop();
    values = levels(original() ? 0 : 31);
    saved = levels(31);
    draw(undefined, event.detail > 0);
  };
  compare.onclick = () => {
    stop();
    split = !split;
    draw();
  };
  thumbs.forEach((b, i) => {
    const n = Number(b.dataset.shot);
    b.onpointerenter = () => warm(n, values);
    b.onclick = (event) => {
      stop();
      shot = n;
      draw(undefined, event.detail > 0);
    };
    b.onkeydown = (event) => {
      const delta = event.key === "ArrowLeft" ? -1 : event.key === "ArrowRight" ? 1 : 0;
      if (!delta) return;
      event.preventDefault();
      const next = thumbs[(i + delta + thumbs.length) % thumbs.length];
      next.focus();
      next.click();
    };
  });
  expand.onclick = () => {
    stop();
    if (!committed) return;
    cancelFade();
    const s = committed;
    const pair = panel.cloneNode(true);
    pair.classList.remove("single");
    pair.querySelector(".wipe").disabled = false;
    pair.querySelector(".after").removeAttribute("aria-hidden");
    pair.querySelector(".flag.a").textContent = s.mask === 31 ? "All off" : get(".flag.a").textContent;
    if (s.mask === 31) pair.querySelector(".before").alt = s.scene + " with all five effects off.";
    if (!s.split) pair.querySelector(".wipe").value = 50;
    for (const img of pair.querySelectorAll(".mix-part")) {
      img.removeAttribute("srcset");
      img.removeAttribute("sizes");
      img.src = file(img.dataset.plate, 2560);
    }
    const [x, y] = focus[s.shot];
    enlarge(
      pair,
      { name: s.scene, left: s.left, right: s.right, x, y, zoom: 2.3, watch: hints[s.shot] },
      expand,
      "studies",
    );
  };
  copy.onclick = async () => {
    stop();
    if (!committed) return;
    const here = link(committed).href;
    clearFeedback();
    try {
      await navigator.clipboard.writeText(here);
      copy.querySelector("span").textContent = "Copied";
      copy.classList.add("copied");
      feedback.textContent = "Link copied";
      copyTimer = setTimeout(clearFeedback, 2000);
    } catch {
      const box = document.createElement("input");
      box.readOnly = true;
      box.value = here;
      box.setAttribute("aria-label", "Link to these lights");
      feedback.replaceChildren(box);
      box.select();
    }
  };
  draw();
}
