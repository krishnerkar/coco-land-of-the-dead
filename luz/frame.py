"""Expose one or more frames on the production camera path."""
import argparse
import subprocess
from pathlib import Path

from cera import workbench
from material import prepare, cenote
from reel import SHOTS, D


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("frames", type=int, nargs="+", help="One-based frame number, 1 to 2160")
    ap.add_argument("-w", "--width", type=int, default=1920)
    ap.add_argument("-s", "--samples", type=int, help="Override the original sample count")
    args = ap.parse_args()
    if not 320 <= args.width <= 8192:
        ap.error("Use a width between 320 and 8192")
    if args.samples is not None and not 1 <= args.samples <= 1024:
        ap.error("Use 1 to 1024 samples")
    if any(n < 1 or n > 2160 for n in args.frames):
        ap.error("Use frame numbers from 1 to 2160")
    output = D / "frames"
    output.mkdir(parents=True, exist_ok=True)
    main_shader = prepare(D / "rushes.metal")
    portrait = workbench(D)
    water = cenote(main_shader)
    height = round(args.width * 201 / 960) * 2
    for take in SHOTS:
        local = sorted({n - take.first - 1 for n in args.frames if take.first < n <= take.stop})
        if not local:
            continue
        marks = output / (take.name + ".txt")
        marks.write_text(take.write(args.samples or 0, local))
        shader = portrait if take.id in (51, 57) else water if take.id == 56 else main_shader
        subprocess.run([D/"project", marks, str(args.width), str(height),
                        "2", "2.01", shader, "1", output, "3"], check=True)
        for index in local:
            src = output / f"{take.name}_{index}.png"
            name = output / f"frame-{take.first + index + 1:04d}.png"
            src.replace(name)
            print(name)


if __name__ == "__main__":
    main()
