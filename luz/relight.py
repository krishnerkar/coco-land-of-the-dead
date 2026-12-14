"""Rebuild the four interactive lighting views for the website.

Each bit enables one part of the actual production shader. A combination
is a separate 68-sample exposure, so occlusion, bloom, tone mapping and
the interactions between passes are preserved. No browser compositing.
"""
import argparse
import json
import shutil
import subprocess
from pathlib import Path

from switches import B, D, SHOTS, base, batch, digest, get_shader

FRAMES = (161, 221, 439, 532)
LAYERS = ("points", "direct", "field", "clear", "bloom")


def reuse(case, n, source):
    """Allow an existing matching single-switch test to supply a frame."""
    track = B / "src" / (case + ".json")
    path = B / "slides" / case / f"vuelo_{n-1}.png"
    if not track.exists() or not path.is_file():
        return None
    cfg = json.loads(track.read_text())
    seq = [r["frame"] - 1 for r in cfg["frames"] if r["shot"] == "vuelo"]
    if n-1 not in seq or cfg["binary"] != digest(D / "project"):
        return None
    if source != track.with_suffix(".metal").read_text():
        return None
    if not track.with_suffix(".txt").read_text().startswith(SHOTS[0].write(0, seq)):
        return None
    return path


def encode(path, stem, out):
    for w, quality in [(2560, 91), (1280, 87)]:
        target = out / f"{stem}-{w}.webp"
        if target.exists() and path.stat().st_mtime <= target.stat().st_mtime:
            continue
        work = target.with_suffix(".part")
        subprocess.run(
            ["cwebp", "-quiet", "-metadata", "none", "-m", "5", "-sharp_yuv",
             "-q", str(quality), "-resize", str(w), "0", path, "-o", work],
            check=True,
        )
        work.replace(target)


def expose(mask, out):
    disabled = [key for i, key in enumerate(LAYERS) if not mask & (1 << i)]
    source = base.read_text()
    for key in disabled:
        source = get_shader(key, source)
    variant = f"lights-{mask}"
    test = disabled[0] if len(disabled) == 1 else "reference"
    files = {}
    if len(disabled) <= 1:
        files = {n: reuse(test, n, source) for n in FRAMES}
    todo = [n for n in FRAMES if not files.get(n)]
    if todo:
        batch(variant, todo, shader=source, jpeg=False)
    for n in FRAMES:
        path = files.get(n) or B / "slides" / variant / f"vuelo_{n-1}.png"
        key = variant if len(disabled) > 1 else ("base" if not disabled else test)
        encode(path, f"{key}-{n}", out)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--output", type=Path, default=B / "relight")
    ap.add_argument("masks", nargs="*", type=int, choices=None, help="Active layers as a number from 0 to 31")
    args = ap.parse_args()
    if any(m < 0 or m >= 1 << len(LAYERS) for m in args.masks):
        ap.error("Select a combination from 0 to 31")
    if not shutil.which("cwebp"):
        ap.error("Install cwebp from libwebp first")
    args.output.mkdir(parents=True, exist_ok=True)
    for m in args.masks or range(1 << len(LAYERS)):
        expose(m, args.output)
        print(f"Lighting {m:05b} ready")


if __name__ == "__main__":
    main()
