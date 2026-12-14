# Luz

Luz is the renderer for [El hilo de oro](https://coco.krish.sh/). It builds the city in C++, runs the film camera at 24 fps and shades the picture in Metal or Vulkan. The tools here let you inspect a single exposure, render a controlled comparison or make the full cut.

[Inspect all 2,160 frames and the lighting calculations](https://coco.krish.sh/lighting/#technical) · [Read the illustrated PDF](../web/lighting/lighting-notes.pdf)

## Render a frame

The primary build uses macOS 14 or later on an Apple silicon Mac with hardware ray tracing. It was tested on an M3 Max. Install the Xcode Command Line Tools and Python 3.11. Start from the repository root.

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r luz/requirements.txt
cd luz
./make-film build
./make-film frame 532 -w 1280 -s 12
```

Open `cut.nosync/frames/frame-0532.png`. The numbers run from 1 to 2160. Use `./make-film frame 532 -w 5120` to keep the full shot sample count. Omit `-s` for the production sampling schedule. A still is a fresh exposure from the scene. Small platform and encoding differences can show up against a frame decoded from the movie.

Use `./make-film cameras` to see the edit. The second column is the zero-based start of each shot. `./make-film scout train -s 6` renders three quick views of the tram.

## Change one thing at a time

[How the city was lit](https://coco.krish.sh/lighting/) shows 15 comparisons. To try the first one, run the control and the two variations.

```sh
./make-film tests reference clear scatter
```

Open the PNGs in `cut.nosync/fieldbook/slides/`. Compare `vuelo_438.png` in each of the three folders. It is frame 439, since the files within a shot start at zero. The arch reads differently when the air no longer absorbs light, or when the streetlights stop illuminating the mist.

| Cases | What to look at |
| --- | --- |
| `reference`, `clear`, `scatter` | How depth and lit air affect the viaduct |
| `points`, `bloom`, `direct` | The difference between a visible bulb, a halo on the image and a lamp on a wall |
| `field`, `mixing`, `tracing` | Stored indirect light, exchange between adjacent cells and local ray queries |
| `bridge`, `deck` | The bed of marigolds and the color it casts upward |
| `wax`, `cool` | Light crossing the candle and a cool edge on Miguel’s face |
| `long` | A half-frame shutter on the flight and tram |
| `flashes` | What the sky, rooftops and smoke receive from the fireworks |

Run `./make-film tests` for all 44 exposures. Each case starts from a fresh shader. Use `bridge` as the control for `deck`. For the two close-ups, `wax` and `cool` add the final treatments to `reference`. Other comparisons restore the light with `reference`. The test images are 2560 × 1072. ImageMagick is optional for JPEG copies. [switches.py](switches.py) contains the exact changes.

## Rebuild the interactive lighting controls

The [lighting controls](https://coco.krish.sh/lighting/#relight) use 128 fully shaded pictures. At each of four camera positions, five switches give 32 combinations. Turning off a bulb also affects the bloom it creates. The browser selects an image for each combination.

From `luz/`, run the commands below after building the renderer. Install FFmpeg and the WebP command-line tools for `ffmpeg` and `cwebp`. On macOS with Homebrew, use `brew install ffmpeg webp`.

```sh
./make-film relight
./make-film tests
python3 measure.py
```

[relight.py](relight.py) writes 1280- and 2560-pixel WebP images under `cut.nosync/fieldbook/relight/`. Pass a mask to rebuild a single combination across the four views. The bits enable light points (1), direct light (2), the indirect light grid (4), haze (8) and bloom (16). For example, `./make-film relight 29` disables only direct light. The sky and emissive materials remain even with all five switches off.

[measure.py](measure.py) writes the [34 difference maps](https://coco.krish.sh/lighting/#measure) and their histograms under `cut.nosync/fieldbook/measurements/`. It takes the largest absolute difference across R, G and B at each pixel of two original PNGs and verifies the lossless map by decoding it again. The units are 8-bit code values after grading.

## Rebuild the film

Install FFmpeg with ffprobe and 10-bit libx265. From `luz/`, fetch the screening copy for its final stereo mix. The pictures come from the renderer. The following commands list the 44 strips and expose the first two seconds at proof settings.

```sh
python3 ../media.py
./make-film render --list
./make-film render vuelo_0000 --width 960 --samples 1
```

`./make-film render --all --width 960 --samples 1` is a low-sample proof of the entire edit. Expect noise and thin edges. To use the full 5K settings, run `./make-film render --all`. It takes much longer. A named shot such as `./make-film render gift` renders just that shot. The film is saved as `cut.nosync/print-5120-original/film.mp4` at full settings.

[negative.py](negative.py) keeps the entire camera curve available to the renderer for every strip. It checks the recorded timing, renderer, shader, encoder settings and movie checksum before reusing a strip. The final pass checks every presentation time and muxes the HD release’s AAC track without another lossy encode. A rebuilt print can differ slightly from the released master, which came from two GPU backends and used the original PCM mix.

This path uses the locked camera marks in [impressions/rtx/marks](impressions/rtx/marks). The single-frame, scout and lighting commands use [reel.py](impressions/reel.py) directly. For changes to the edit, regenerate the marks and timing digests before relying on the strip renderer.

### Vulkan option

The released master used the Mac for the first 564 frames and two NVIDIA RTX PRO 6000 Blackwell GPUs for the remaining 1,596. The port needs the Mac’s static geometry to keep the buildings identical. The dynamic rigs and shutter run on the worker. Export the scene and generate the three Metal programs on the Mac.

```sh
./make-film shaders
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -Isrc -Iimpressions impressions/rtx/freeze.cpp -o cut.nosync/freeze
cut.nosync/freeze > cut.nosync/scene.geo
```

Copy `src/` and `impressions/` to a Linux machine, including the generated `impressions/*.metal` files. Place `scene.geo` inside `impressions/rtx/`. The binary scene uses the little-endian layout shared by the arm64 Mac and x86-64 worker. Use fresh directories for different builds.

The worker needs a Vulkan 1.3 loader and headers, an NVIDIA graphics driver with ray queries, clang++ 18, Python 3, the Slang compiler `slangc` and FFmpeg with 10-bit libx265. Run these commands from the copied `luz/` directory using Bash.

```sh
cd impressions/rtx
for shader in rushes table rushes-azul; do
    python3 convert.py "$shader" || exit 1
done
clang++-18 -O3 -Wno-c++11-narrowing -march=x86-64-v3 -ffast-math -fno-math-errno -std=c++20 -I../../src -I.. main.cpp -o listo -l:libvulkan.so.1
python3 -u worker.py 2 $(cat queue.txt)
```

The worker count is the number of devices starting at index zero. Use `1` on a single GPU. The queue contains just the 32 strips after the opening. To pause after active jobs, create `HALT` in the worker directory. Remove it and repeat the command to resume the same build. The worker checks each completed file against its digest.

Copy the returned `finished/` folder into `luz/impressions/rtx/` on the Mac. From `luz/` run `./make-film render vuelo`, followed by `./make-film render --vulkan after-opening`. For an all-Vulkan print, render every job key from `jobs.json` and run `./make-film render --vulkan all` instead.

## Fly the camera

After running `python3 ../media.py`, install ImageMagick. `./make-film player` builds and locally signs **Mirador**. The command prints the path to the app. Its interactive preview favors speed. The still and film commands use the higher quality offline path.

`./make-film study` uses FFmpeg and the screening movie to compare the lit flight with a newly rendered studio view. The default proof is 960 pixels wide. `./make-film study ../web/media/film.mp4 1920 8` renders an HD comparison.

For Blender, download the [project archive](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_Blender.zip). The optional panel in [panel/](panel/) can use a local build of `cut.nosync/project`. Follow the instructions inside the archive for the filename and location. It passes camera changes to the renderer. A mesh edit in Blender stays local to Blender.

## Source map

| File | Role |
| --- | --- |
| [src/mundo.hpp](src/mundo.hpp) | City assembly and instancing |
| [src/space.hpp](src/space.hpp) | Lamp lists and the grid used to transport indirect light |
| [src/metal.hpp](src/metal.hpp) | GPU resources, render passes and accumulation |
| [src/luz.metal](src/luz.metal) | Atmosphere, shading, ray queries, the light field, bloom and grading |
| [impressions/project.mm](impressions/project.mm) | Offline renderer entry point |
| [impressions/reel.py](impressions/reel.py) | Shot boundaries, retiming and exposure schedule |
| [impressions/material.py](impressions/material.py) and [cera.py](impressions/cera.py) | Material variants for the pool and close-ups |
| [impressions/rtx](impressions/rtx) | Vulkan implementation, shader translation and timing tables |
| [mirador/](mirador/) | Cocoa and Metal viewer, camera playback and studio-light pass |

[Credits and source acknowledgments](../CREDITS.txt)
