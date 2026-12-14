"""Measure all controlled lighting comparisons from the original 8-bit renders.

Run ./make-film tests first. This program reads only the test PNGs. The index
contains exact full-frame counts, one for each possible absolute change in the
strongest RGB channel. The lossless gray images contain those changes in place.
"""
import argparse
from pathlib import Path
import json
import subprocess

import numpy as np

WORK = Path(__file__).resolve().parent / "cut.nosync" / "fieldbook"
WIDTH, HEIGHT = 2560, 1072
# Keys are public, one-based film frame numbers. Within each strip filenames
# start at zero. Every test except deck is a variation on the base shader.
SHOTS = {
    52: "vuelo_51",
    78: "vuelo_77",
    161: "vuelo_160",
    221: "vuelo_220",
    439: "vuelo_438",
    532: "vuelo_531",
    712: "train_99",
    1036: "photo_67",
    1242: "gift_64",
    1844: "skull_67",
}
CASES = {
    "deck": [52, 78],
    "direct": [221, 439, 532],
    "points": [161, 221, 439, 532],
    "bloom": [161, 221, 439, 532, 1844],
    "clear": [161, 221, 439, 532],
    "scatter": [221, 439, 532],
    "field": [161, 221, 439, 532],
    "mixing": [221, 532],
    "tracing": [532, 1242],
    "long": [221, 712],
    "wax": [1036],
    "cool": [1242],
    "flashes": [1844],
}


def read(path):
    data = subprocess.check_output([
        "ffmpeg", "-nostdin", "-v", "error", "-threads", "1", "-i", str(path),
        "-frames:v", "1", "-pix_fmt", "rgb24", "-f", "rawvideo", "pipe:1",
    ])
    return np.frombuffer(data, np.uint8).reshape(HEIGHT, WIDTH, 3)


def measure(first, second):
    # Subtract as signed integers to avoid wraparound at dark pixels.
    delta = np.abs(np.subtract(second, first, dtype=np.int16)).max(axis=2).astype(np.uint8)
    hist = np.bincount(delta.ravel(), minlength=256)
    return delta, hist.tolist()


def encode(delta, dest):
    # Lossless RGB with equal channels avoids a quantizing YUV conversion.
    header = f"P6\n{WIDTH} {HEIGHT}\n255\n".encode()
    data = np.repeat(delta[:, :, None], 3, axis=2).tobytes()
    subprocess.run(
        ["cwebp", "-quiet", "-lossless", "-m", "5", "-q", "80", "-o", dest, "--", "-"],
        input=header + data, check=True,
    )
    if not np.array_equal(read(dest)[:, :, 0], delta):
        raise ValueError(f"Error round-tripping {dest.name}")


def build(slides, dest):
    dest.mkdir(exist_ok=True, parents=True)
    entries = []
    for number, shot in SHOTS.items():
        base = "bridge" if number in CASES["deck"] else "reference"
        original = read(slides / base / f"{shot}.png")
        for variant, frames in CASES.items():
            if number not in frames:
                continue
            image = read(slides / variant / f"{shot}.png")
            delta, counts = measure(original, image)
            encode(delta, dest / f"{variant}-{number}.webp")
            # The close-up shaders add a treatment to the base. For the ray
            # test at frame 1242, both sides deliberately use the base material.
            off, on = (base, variant) if variant in ("wax", "cool") else (variant, base)
            entries.append({
                "frame": number, "case": variant, "test": off, "control": on, "counts": counts,
            })
            print(f"{number:4d} {variant:9}  >= 8 in {sum(counts[8:]) / delta.size:.2%} of the image", flush=True)
    data = {"width": WIDTH, "height": HEIGHT, "pairs": entries}
    (dest / "index.json").write_text(json.dumps(data, separators=(",", ":")) + "\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--slides", type=Path, default=WORK / "slides")
    parser.add_argument("--output", type=Path, default=WORK / "measurements")
    args = parser.parse_args()
    build(args.slides, args.output)
