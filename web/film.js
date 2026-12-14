// Both movies are 24 fps. Frame numbers in Blender and on the site start at one.
(() => {
  "use strict";
  const one = (selector, root = document) => root.querySelector(selector);
  const all = (selector, root = document) => Array.from(root.querySelectorAll(selector));
  const pad = (n) => String(n).padStart(2, "0");
  const clamp = (n, a, b) => Math.min(Math.max(a, n), b);
  const trim = (s) => s.replace("reference-", "base-");
  const timecode = (n) => [Math.floor(n / 1440), Math.floor(n / 24) % 60, n % 24].map(pad).join(":");
  const movies = {
    film: { title: "El hilo de oro", file: "/media/film.mp4", total: 2160 },
    study: { title: "First light", file: "/media/first-light.mp4", total: 564 },
  };
  const cuts = [
    [1, "The marigold bridge"],
    [565, "The photograph"],
    [613, "The tram"],
    [733, "The party"],
    [805, "Six strings"],
    [841, "The pool"],
    [913, "The empty seat"],
    [1077, "The window"],
    [1141, "The reunion"],
    [1178, "The offering"],
    [1255, "The cenote"],
    [1303, "The guardian"],
    [1359, "The flight"],
    [1432, "The coliseum"],
    [1525, "The soloist"],
    [1585, "The return"],
    [1645, "A single voice"],
    [1777, "Until we meet again"],
  ];
  let current = "film",
    videoRequest,
    seek,
    copied,
    returning = null;
  const screen = one("#screening"),
    video = one("#player"),
    detail = one("#detail");
  const counter = one("#counter"),
    take = one("#take"),
    status = one("#player-msg");
  const copyText = one("#share-frame span");
  const frameAt = (t) => clamp(Math.floor(t * 24 + 0.00001) + 1, 1, movies[current].total);
  function clock(t) {
    const n = frameAt(t);
    counter.textContent = timecode(n - 1);
    const name = current === "study" ? "Lighting study" : cuts.findLast(([start]) => start <= n)[1];
    if (take.textContent !== name) take.textContent = name;
  }
  function present(d, trigger) {
    returning = trigger || document.activeElement;
    d.showModal();
    one("[data-close]", d).focus({ preventScroll: true });
  }
  function onNextFrame() {
    if (!video.requestVideoFrameCallback || video.paused || !screen.open) return;
    videoRequest = video.requestVideoFrameCallback((now, info) => {
      clock(info.mediaTime);
      onNextFrame();
    });
  }
  function exact(n) {
    video.pause();
    const target = clamp(n, 1, movies[current].total);
    // Seek inside the frame so timescale rounding can't select the previous one.
    video.currentTime = (target - 0.5) / 24;
    clock(video.currentTime);
  }
  function openMovie(id, frame, trigger, paused = false) {
    if (!movies[id]) return;
    current = id;
    const clip = movies[id];
    const start = clamp(Number(frame) || 1, 1, clip.total);
    status.textContent = "";
    copyText.textContent = "Copy frame link";
    one("#screen-title").textContent = clip.title;
    all("audio, video").forEach((m) => {
      if (m !== video) m.pause();
    });
    if (!screen.open) present(screen, trigger);
    video.src = clip.file;
    video.setAttribute("aria-label", clip.title);
    const captions = document.createElement("track");
    captions.kind = "captions";
    captions.label = "English";
    captions.srclang = "en";
    captions.src = id === "study" ? "/media/study.vtt" : "/media/film.vtt";
    video.replaceChildren(captions);
    video.preload = "auto";
    if (seek) video.removeEventListener("loadedmetadata", seek);
    seek = () => {
      if (!screen.open) return;
      if (start > 1 || paused) video.currentTime = (start - 0.5) / 24;
    };
    video.addEventListener("loadedmetadata", seek, { once: true });
    clock((start - 1) / 24);
    video.load();
    if (!paused)
      video.play().catch((e) => {
        if (screen.open && e.name !== "AbortError" && !video.error)
          status.textContent = "Press play to start the film.";
      });
  }
  function closePlayer() {
    video.pause();
    if (seek) video.removeEventListener("loadedmetadata", seek);
    video.removeAttribute("src");
    video.replaceChildren();
    video.load();
    clearTimeout(copied);
    if (location.search) {
      const path = new URL(location.href);
      if (path.searchParams.has("frame") || path.searchParams.has("study")) {
        path.searchParams.delete("frame");
        path.searchParams.delete("study");
        history.replaceState(null, "", path);
      }
    }
  }
  function setupPlayer() {
    screen.addEventListener("close", closePlayer);
    video.addEventListener("play", () => {
      status.textContent = "";
      if (videoRequest) video.cancelVideoFrameCallback?.(videoRequest);
      onNextFrame();
    });
    video.addEventListener("pause", () => {
      if (videoRequest) video.cancelVideoFrameCallback?.(videoRequest);
      clock(video.currentTime);
    });
    video.addEventListener("seeked", () => clock(video.currentTime));
    video.addEventListener("timeupdate", () => {
      if (video.paused || !video.requestVideoFrameCallback) clock(video.currentTime);
    });
    video.addEventListener("error", () => {
      if (!video.hasAttribute("src") || !screen.open) return;
      const fallback = document.createElement("a");
      fallback.className = "underline";
      fallback.href = "https://github.com/krishnerkar/coco-land-of-the-dead/releases/tag/v1.0.0";
      fallback.textContent = "Download the film on GitHub";
      status.replaceChildren("Playback failed. ", fallback);
    });
    one("#prev-frame").onclick = () => exact(frameAt(video.currentTime) - 1);
    one("#next-frame").onclick = () => exact(frameAt(video.currentTime) + 1);
    one("#share-frame").onclick = async () => {
      const path = new URL("/", location.href);
      path.searchParams.set(current === "study" ? "study" : "frame", frameAt(video.currentTime));
      try {
        await navigator.clipboard.writeText(path.href);
        copyText.textContent = "Copied";
        status.textContent = "Frame link copied";
        clearTimeout(copied);
        copied = setTimeout(() => {
          copyText.textContent = "Copy frame link";
          status.textContent = "";
        }, 2000);
      } catch {
        const field = document.createElement("input");
        field.value = path.href;
        field.readOnly = true;
        field.setAttribute("aria-label", "Frame link");
        status.replaceChildren(field);
        field.select();
      }
    };
    screen.addEventListener("keydown", (e) => {
      if (e.target.tagName === "INPUT" || e.metaKey || e.altKey || e.ctrlKey) return;
      if (e.key === "," || e.key === ".") {
        e.preventDefault();
        exact(frameAt(video.currentTime) + (e.key === "," ? -1 : 1));
      }
    });
    document.addEventListener("click", (e) => {
      const a = e.target.closest("[data-play]");
      if (!a || e.metaKey || e.ctrlKey || e.altKey || e.shiftKey || e.defaultPrevented) return;
      e.preventDefault();
      openMovie(a.dataset.play, Number(a.dataset.frame), a, a.hasAttribute("data-pause"));
    });
    const query = new URL(location.href).searchParams;
    for (const k of ["frame", "study"]) {
      if (/^[1-9][0-9]{0,3}$/.test(query.get(k))) {
        openMovie(k === "frame" ? "film" : k, Number(query.get(k)), null, true);
        break;
      }
    }
  }
  // The range input is also the touch, pointer, and keyboard control.
  function wireRange(panel) {
    const input = one(".wipe", panel);
    const left = one(".flag.a", panel),
      right = one(".flag.b", panel);
    function paint() {
      const x = +input.value;
      panel.style.setProperty("--pos", x + "%");
      input.setAttribute(
        "aria-valuetext",
        x + "% " + left.textContent + ", " + (100 - x) + "% " + right.textContent,
      );
      const w = panel.clientWidth;
      left.style.opacity = (w * x) / 100 < left.offsetWidth + 28 ? 0 : "";
      right.style.opacity = (w * (100 - x)) / 100 < right.offsetWidth + 28 ? 0 : "";
    }
    input.addEventListener("input", paint);
    input.addEventListener("dblclick", () => {
      input.value = 50;
      paint();
    });
    if (window.ResizeObserver) {
      const resize = new ResizeObserver(paint);
      resize.observe(panel);
      panel.dropObserver = () => resize.disconnect();
    }
    paint();
    return paint;
  }
  function zoomInto(item) {
    const panel = one(".compare", detail);
    panel.style.setProperty("--origin", item.x * 100 + "% " + item.y * 100 + "%");
    let zoomed = false;
    const zoom = one("#zoom", detail);
    const setZoom = (value) => {
      zoomed = value;
      panel.style.setProperty("--zoom", value ? item.zoom : 1);
      one("span", zoom).textContent = value ? "Full frame" : "See detail";
      zoom.setAttribute("aria-pressed", String(value));
      one("#zoom-help").textContent = value ? item.watch : "Drag the divider to compare";
      const input = one(".wipe", panel);
      input.value = Math.round(value ? clamp(item.x * 100, 20, 80) : 50);
      input.dispatchEvent(new Event("input"));
    };
    zoom.onclick = () => setZoom(!zoomed);
    one("span", zoom).textContent = "See detail";
    one("#zoom-help").textContent = "Drag the divider to compare";
    zoom.setAttribute("aria-pressed", "false");
  }
  function enlarge(panel, item, expand, kind) {
    const copy = panel.cloneNode(true);
    copy.classList.remove("busy");
    const base = kind === "plates" ? "/plates/" : "/studies/";
    const size = kind === "plates" ? 1920 : 2560;
    for (const [name, id] of [
      ["before", item.left],
      ["after", item.right],
    ]) {
      const img = one("." + name, copy);
      img.removeAttribute("srcset");
      img.removeAttribute("sizes");
      img.loading = "eager";
      img.src = base + trim(id) + "-" + size + ".webp";
    }
    one("#large").replaceChildren(copy);
    one("#detail-title").textContent = item.title || item.name;
    present(detail, expand);
    wireRange(copy);
    zoomInto(item);
  }
  function exhibit(box) {
    const choices = JSON.parse(one(".choices", box).textContent);
    const panel = one(".compare", box);
    const range = one(".wipe", panel);
    const control = wireRange(panel);
    const kind = box.dataset.collection;
    const isPlate = kind === "plates";
    const pick = all("[data-swap]", box);
    const large = one(".expand-view", box);
    const chooser = one(".effect-select", box);
    let active = +box.dataset.index || 0,
      requested = active,
      serial = 0;
    const show = async (i) => {
      const ident = ++serial;
      requested = (i + choices.length) % choices.length;
      const o = choices[requested];
      if (chooser) {
        chooser.selectedIndex = requested;
        one(".effect-name", box).textContent = o.tab;
      }
      if (active === requested) {
        panel.classList.remove("busy");
        panel.removeAttribute("aria-busy");
        return;
      }
      panel.classList.add("busy");
      panel.setAttribute("aria-busy", "true");
      one(".error", box)?.remove();
      const sm = isPlate ? 960 : 1280;
      const sources = [o.left, o.right].map((key, j) => {
        const img = one(j ? ".after" : ".before", panel).cloneNode();
        const base = "/" + kind + "/" + trim(key) + "-";
        img.loading = "eager";
        img.srcset = base + sm + ".webp " + sm + "w, " + base + sm * 2 + ".webp " + sm * 2 + "w";
        img.src = base + sm + ".webp";
        img.alt = j ? o.watch : o.test + " · " + (o.title || o.name);
        return img;
      });
      try {
        await Promise.all(sources.map((img) => img.decode()));
        if (ident !== serial) return;
        one(".before", panel).replaceWith(sources[0]);
        one(".after", panel).replaceWith(sources[1]);
        one(".flag.a", panel).textContent = o.test;
        one(".flag.b", panel).textContent = o.after;
        if (isPlate) {
          one(".fraction b", box).textContent = pad(requested + 1);
          one(".shot-name", box).textContent = o.title;
        } else {
          one(".test-text", box).textContent = o.body;
          one(".test-settings", box).textContent = o.settings;
          one(".test-link", box).href = "#test-" + o.key;
          one(".test-code", box).href = o.code;
          one(".test-code span", box).textContent = o.src;
        }
        const where = one(".where", box);
        one("span", where).textContent = o.tc;
        where.dataset.frame = o.n;
        where.href = "/media/film.mp4#t=" + ((o.n - 1) / 24).toFixed(4);
        where.setAttribute("aria-label", "Play the film from " + o.tc);
        one(".look", box).textContent = o.watch;
        pick.forEach((p, k) => p.setAttribute("aria-pressed", String(k === requested)));
        const chosen = pick[requested];
        if (chosen) {
          const row = chosen.parentElement;
          const a = row.getBoundingClientRect(),
            b = chosen.getBoundingClientRect();
          if (a.left > b.left - 2 || a.right < b.right + 2)
            row.scrollLeft += b.left - a.left - (a.width - b.width) / 2;
        }
        active = requested;
        box.dataset.index = String(active);
        // Keep a useful split after a full left or right reveal.
        if (+range.value < 8 || +range.value > 92) range.value = 50;
        control();
      } catch (err) {
        if (ident !== serial) return;
        if (chooser) {
          chooser.selectedIndex = active;
          one(".effect-name", box).textContent = choices[active].tab;
        }
        const p = document.createElement("p");
        p.className = "error";
        p.role = "alert";
        p.textContent = "This image didn’t load. Choose it again to retry.";
        box.append(p);
      } finally {
        if (ident === serial) {
          panel.classList.remove("busy");
          panel.removeAttribute("aria-busy");
        }
      }
    };
    large.onclick = () => enlarge(panel, choices[active], large, kind);
    one(".where", box).setAttribute("aria-label", "Play the film from " + choices[active].tc);
    // A PDF plate or a shared link opens the same pair, including secondary settings.
    function select(i) {
      if (!isPlate) history.replaceState(null, "", "#test-" + choices[i].key);
      return show(i);
    }
    if (!isPlate) {
      function jump() {
        const i = choices.findIndex((o) => location.hash === "#test-" + o.key);
        if (i >= 0) show(i);
      }
      window.addEventListener("hashchange", jump);
      jump();
    }
    if (chooser) chooser.onchange = () => select(chooser.selectedIndex);
    pick.forEach((p, i) => (p.onclick = () => select(i)));
    if (isPlate) {
      one(".prev", box).onclick = () => show(requested - 1);
      one(".next", box).onclick = () => show(requested + 1);
    }
    box.addEventListener("keydown", (e) => {
      if (e.target === range || e.target === chooser || !["ArrowLeft", "ArrowRight"].includes(e.key)) return;
      e.preventDefault();
      const next = (requested + (e.key === "ArrowLeft" ? -1 : 1) + choices.length) % choices.length;
      if (e.target.hasAttribute("data-swap")) pick[next].focus({ preventScroll: true });
      select(next);
    });
  }
  if (screen && detail) {
    [screen, detail].forEach((d) => {
      one("[data-close]", d).onclick = () => d.close();
      d.addEventListener("click", (e) => {
        if (e.target === d) d.close();
      });
      d.addEventListener("close", () => {
        if (d === detail) {
          one(".compare", d)?.dropObserver?.();
          one("#large").replaceChildren();
        }
        returning?.focus({ preventScroll: true });
        returning = null;
      });
    });
    all(".exhibit").forEach(exhibit);
    if (one("#relight")) setupLights(wireRange, enlarge);
    setupPlayer();
  }
})();
