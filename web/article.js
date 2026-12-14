(() => {
  const contents = document.querySelector(".contents");
  const bar = document.querySelector("#progress");
  const clips = document.querySelectorAll("[data-burst]");
  const example = document.querySelector("#explosion");
  const chapters = Array.from(document.querySelectorAll(".menu a")).map((link) => ({
    link,
    section: document.querySelector(link.hash),
  }));
  function position() {
    const length = document.documentElement.scrollHeight - innerHeight;
    const value = length > 0 ? Math.max(0, Math.min(1, scrollY / length)) : 0;
    bar.style.transform = "scaleX(" + value + ")";
    const current = chapters.findLast(
      (c) => c.section.getClientRects().length && c.section.getBoundingClientRect().top < innerHeight * 0.3,
    );
    chapters.forEach((c) => {
      if (c === current) c.link.setAttribute("aria-current", "location");
      else c.link.removeAttribute("aria-current");
    });
  }
  let drawing = false;
  function progress() {
    if (drawing) return;
    drawing = true;
    requestAnimationFrame(() => {
      drawing = false;
      position();
    });
  }
  if (bar) {
    position();
    addEventListener("scroll", progress, { passive: true });
    addEventListener("resize", progress);
    if (window.ResizeObserver) new ResizeObserver(progress).observe(document.body);
  }
  if (contents) {
    document.addEventListener("click", (e) => {
      if (!contents.contains(e.target) || e.target.closest("a")) contents.open = false;
    });
    document.addEventListener("focusin", (e) => {
      if (!contents.contains(e.target)) contents.open = false;
    });
    document.addEventListener("keydown", (e) => {
      if (e.key === "Escape" && contents.open) {
        contents.open = false;
        contents.querySelector("summary").focus();
      }
    });
  }
  if (example) {
    const label = document.querySelector("#impact");
    clips.forEach(
      (c) =>
        (c.onclick = () => {
          const version = c.dataset.burst;
          clips.forEach((k) => k.setAttribute("aria-pressed", String(k === c)));
          label.textContent =
            version === "near"
              ? "The first impact now lands with the flash."
              : "The first impact follows the flash by just over five frames.";
          const name = "/media/burst-" + version;
          if (example.getAttribute("src") !== name + ".mp4") {
            example.src = name + ".mp4";
            example.querySelector("track").src = name + ".vtt";
            example.load();
          } else example.currentTime = 0;
          example.play().catch((e) => {
            if (e.name !== "AbortError") label.textContent = "Press play on the clip to start it.";
          });
        }),
    );
    if (window.IntersectionObserver)
      new IntersectionObserver(([entry]) => {
        if (!entry.isIntersecting && !document.fullscreenElement && !example.webkitDisplayingFullscreen)
          example.pause();
      }).observe(example);
  }
})();
