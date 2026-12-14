[![Coco. Land of the Dead. A short film by Krish Nerkar.](gh_og_share_image.png)](https://coco.krish.sh/)

# Land of the Dead

[Watch the film](https://coco.krish.sh/) · [How the city was lit](https://coco.krish.sh/lighting/) · [Technical breakdown](https://coco.krish.sh/lighting/#technical) · [Download the project](https://github.com/krishnerkar/coco-land-of-the-dead/releases/tag/v1.0.0)

**El hilo de oro** (*The Golden Thread*) is a 90-second fan film set in the world of Disney and Pixar’s *Coco*. The opening takes 23½ seconds to travel from the marigold bridge to Miguel’s guitar in a single shot.

A C++ program places 137,376 homes across the valley. The Blender project contains the editable city, animation and 18 cameras. **Luz**, a custom 3D renderer written for this film, rendered the opening on Apple Metal and the rest on two NVIDIA RTX GPUs using Vulkan. The project was built with Codex.

## Start with one shot

[Open frame 532](https://coco.krish.sh/?frame=532). Look at the blue door behind Miguel. A few lamps make the passengers stand out against a city with nearly 22 million tiny points of light. [Switch off the lamps](https://coco.krish.sh/lighting/?view=532&lights=29&compare=1#relight) and the door goes dark while most of the skyline stays put.

* [Compare 16 Blender views with the finished shots](https://coco.krish.sh/#frames).
* [Move through the opening as the light comes on](https://coco.krish.sh/?study=160).
* [Mix five lighting effects across four views](https://coco.krish.sh/lighting/#relight). All 128 combinations are separate Luz renders.
* [Measure which pixels change](https://coco.krish.sh/lighting/#measure) in 34 controlled comparisons.
* [Inspect the camera track, lamps and light transport](https://coco.krish.sh/lighting/#technical).
* [Download the 28-page illustrated lighting guide](https://coco.krish.sh/lighting/lighting-notes.pdf).
* [Build Luz, run the lighting experiments or fly the camera](luz/README.md).

## Film and project files

The [release](https://github.com/krishnerkar/coco-land-of-the-dead/releases/tag/v1.0.0) keeps the large files separate. You can get the film without installing any software.

| File | What you get |
| --- | --- |
| [5K master](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_5K.mp4) | 5120 × 2144, 24 fps, 10-bit HEVC, Rec. 709 |
| [HD screening copy](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_HD.mp4) | The same edit in H.264, 1920 × 804 |
| [Blender project](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_Blender.zip) | The city, camera animation, edit, Pepita and six wallpaper cameras |
| [First light](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/First_light_4K.mp4) | A moving comparison of the first 564 frames in 4K |
| [Stills and Blender views](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_Stills.zip) | Sixteen 5K stills with matching viewport screenshots and paired images |
| [Lighting notes](web/lighting/lighting-notes.pdf) | 15 paired renders, shader math, camera tables, cue sheet and rebuild instructions |
| [Score](https://github.com/krishnerkar/coco-land-of-the-dead/releases/download/v1.0.0/El_hilo_de_oro_Score.flac) | The stereo music mix in lossless FLAC |

Open `El hilo de oro.blend` in Blender 4.5. For the video editor, put `El_hilo_de_oro_5K.mp4` next to that file, then open `Studio/Film edit.blend`. The world works on its own. The optional Metal panel can send camera changes to Luz. Geometry and material edits in Blender stay in Blender.

## Run the website locally

The [website](web/) is static HTML, CSS and JavaScript. With Python 3.11 or newer, run these commands from the repository root.

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install aiohttp
python3 media.py --serve
```

Open [localhost:8000](http://127.0.0.1:8000/). The first run fetches about 133 MB from the release and checks each SHA-256 digest. `python3 media.py --check` verifies existing files offline. For a static server of your own, run `python3 media.py` and serve `web/` at the root with HTTP range support.

In the player, press `,` or `.` to step by a frame. **Copy frame link** opens that moment paused. The comparison dividers work with touch, a mouse or the arrow keys.

## Credits

An independent fan project by [Krish Nerkar](https://x.com/krishnerkar). No affiliation with Disney or Pixar. The characters and original designs belong to their respective owners. “Remember Me” was written by Kristen Anderson-Lopez and Robert Lopez. The pictures and sound were created for this short. See [film and sound credits](CREDITS.txt) and the [Inter Tight font license](web/fonts/OFL.txt).
