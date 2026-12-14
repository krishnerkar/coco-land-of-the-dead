"""Expose the locked edit on Metal, or conform checked Metal and Vulkan strips."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess as sp

from cera import workbench
from material import cenote

RTX = Path("impressions/rtx")
SPEC = json.loads((RTX / "jobs.json").read_text())
JOBS = sorted(SPEC["jobs"].values(), key=lambda job: job["start"])
ROOT = Path("cut.nosync")
AUDIO = Path("../web/media/film.mp4")
FF = ["ffmpeg", "-nostdin", "-loglevel", "error", "-y"]


COLOR = ["-tag:v", "hvc1", "-colorspace", "bt709", "-color_primaries", "bt709",
         "-color_trc", "bt709", "-color_range", "tv",
         "-movflags", "+faststart+write_colr", "-video_track_timescale", "12288"]


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def verify(path, count, width):
    info = json.loads(sp.check_output([
        "ffprobe", "-v", "error", "-select_streams", "v:0",
        "-show_streams", "-of", "json", path,
    ]))["streams"][0]
    expected = dict(width=width, height=width*67//160, codec_name="hevc",
                    pix_fmt="yuv420p10le", codec_tag_string="hvc1",
                    nb_frames=str(count), avg_frame_rate="24/1",
                    color_space="bt709", color_transfer="bt709", color_primaries="bt709")
    for key, value in expected.items():
        if info.get(key) != value:
            raise ValueError(f"{path} has {key} = {info.get(key)}, expected {value}")


def expose(job, folder, width, samples):
    name = job["name"]
    marks = RTX / "marks" / (name + ".txt")
    if digest(marks) != job["timing"]:
        raise ValueError(f"Camera timing changed for {name}")
    if samples:
        header, rest = marks.read_text().split("\n", 1)
        fields = header.split()
        fields[3] = str(samples)
        marks = folder / marks.name
        marks.write_text(" ".join(fields) + "\n" + rest)
    shader = ROOT / (job["shader"] + ".metal")
    engine = ROOT / "project"
    movie = folder / (name + ".mp4")
    note = movie.with_suffix(".json")
    tmp = movie.with_suffix(".part.mp4")
    log = movie.with_suffix(".log")
    h = width*67//160
    flags = [f"{width}x{h}" if s == "5120x2144" else s for s in SPEC["encode"]]
    key = dict(job=job, shader=digest(shader), marks=digest(marks),
               renderer=digest(engine), encode=flags)
    if movie.is_file() and note.is_file():
        cached = json.loads(note.read_text())
        if cached.get("key") == key and cached.get("digest") == digest(movie):
            print("Verified", name)
            return
    print("Rendering", name, job["frames"], "frames", flush=True)
    command = [engine, marks, str(width), str(h), "2", "2.01", shader, "1", "-", "3"]
    with log.open("wb") as log_file:
        with sp.Popen(command, env={**os.environ, "LUZ_DEPTH": "16"},
                      stderr=log_file, stdout=sp.PIPE) as source:
            try:
                with sp.Popen(FF + flags + [tmp], stdin=source.stdout, stderr=log_file) as enc:
                    source.stdout.close()
                    if enc.wait() or source.wait():
                        raise RuntimeError(f"Could not expose {name}. See {log}.")
            finally:
                if source.poll() is None:
                    source.terminate()
    # Explicitly mark the container too. Some x265 builds omit two colr fields.
    tagged = movie.with_suffix(".tagged.mp4")
    sp.run(FF + ["-i", tmp, "-map", "0:v", "-c:v", "copy"] + COLOR + [tagged], check=True)
    verify(tagged, job["frames"], width)
    tagged.replace(movie)
    tmp.unlink()
    note.write_text(json.dumps(dict(key=key, digest=digest(movie)), indent=2))


def assemble(folder, width, vulkan):
    if not AUDIO.is_file():
        raise FileNotFoundError("Fetch the final audio track with python3 ../media.py")
    lines = ["ffconcat version 1.0"]
    first = 0
    for job in JOBS:
        name = job["name"]
        gpu = vulkan and (vulkan == "all" or job["start"] >= 564)
        path = (RTX / "finished" if gpu else folder) / (name + ".mp4")
        data = json.loads(path.with_suffix(".json").read_text())
        cached = data if gpu else data["key"]
        if job["start"] != first or job != cached["job"] or digest(path) != data["digest"]:
            raise ValueError(f"Invalid strip at {name}")
        verify(path, job["frames"], width)
        first += job["frames"]
        rel = os.path.relpath(path, folder)
        lines.extend([f"file '{rel}'", "duration %.9f" % (job["frames"] / 24)])
    if first != 2160:
        raise ValueError("Incomplete cut")
    manifest = folder / "film.ffconcat"
    manifest.write_text("\n".join(lines) + "\n")
    tmp = folder / "film.part.mp4"
    # The release screening copy already has a precisely timed stereo mix.
    sp.run(FF + ["-f", "concat", "-safe", "0", "-i", manifest, "-i", AUDIO,
                 "-map", "0:v:0", "-map", "1:a:0", "-map_metadata", "-1",
                 "-map_chapters", "-1", "-c", "copy", *COLOR,
                 "-metadata", "title=El hilo de oro", tmp], check=True)
    verify(tmp, first, width)
    timing = sp.check_output(["ffprobe", "-v", "error", "-select_streams", "v:0",
                              "-show_entries", "packet=pts", "-of", "csv=p=0", tmp], text=True)
    if sorted(int(s.split(",")[0]) for s in timing.splitlines() if s) != list(range(0, 2160*512, 512)):
        raise ValueError("The print has missing or overlapping presentation times")
    out = folder / "film.mp4"
    tmp.replace(out)
    print("Verified 2,160 frames at 24 fps in", out)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("names", nargs="*", help="Shot or strip names, e.g. vuelo_0000 gift")
    cli.add_argument("--width", type=int, choices=[960, 1920, 5120], default=5120)
    cli.add_argument("--samples", type=int, default=0, help="Zero uses the shot's recorded samples")
    cli.add_argument("--all", action="store_true", help="Render the entire edit and assemble it")
    cli.add_argument("--assemble", action="store_true", help="Join the strips and add the final mix")
    cli.add_argument("--vulkan", choices=["after-opening", "all"], help="Assemble with RTX jobs")
    cli.add_argument("--list", action="store_true")
    args = cli.parse_args()
    if args.list:
        for j in JOBS:
            print(j["name"], j["start"] + 1, j["frames"], j["spp"], j["shader"])
        return
    if args.vulkan and (args.width != 5120 or args.samples or args.all or args.names):
        cli.error("Use --vulkan only to assemble production strips at 5K")
    if not 0 <= args.samples <= 1024:
        cli.error("Samples must be in the range 0 to 1024")
    if not (args.names or args.all or args.assemble or args.vulkan):
        cli.error("Select a shot or run with --list to see the strip names")
    for name in args.names:
        if not any(name in (j["scene"], j["name"]) for j in JOBS):
            cli.error("Unknown shot or strip " + name)
    folder = ROOT / f"print-{args.width}-{args.samples or 'original'}"
    folder.mkdir(exist_ok=True)
    if args.names or args.all:
        workbench(ROOT)
        cenote(ROOT / "rushes.metal")
        for j in JOBS:
            if args.all or j["name"] in args.names or j["scene"] in args.names:
                expose(j, folder, args.width, args.samples)
    if args.all or args.assemble or args.vulkan:
        assemble(folder, args.width, args.vulkan)


if __name__ == "__main__":
    main()
