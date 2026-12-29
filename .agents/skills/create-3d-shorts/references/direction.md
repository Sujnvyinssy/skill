# Directing the minute

Use these as editable timing targets. Let speech and motion motivate cuts.

| Seconds | Build a system | Explain a mechanism | Change one rule |
| --- | --- | --- | --- |
| 0–3 | Show the finished object failing | Freeze attention on an odd result | Show an unexpected consequence |
| 3–10 | Establish the first constraint | Trace the input | State one assumption |
| 10–24 | Assemble the smallest solution | Cut through the housing | Follow the first physical effect |
| 24–39 | Expose the next bottleneck | Follow one moving part | Show a second consequence |
| 39–53 | Connect and test the parts | Change one input and compare | Show the limit of the scenario |
| 53–60 | Repeat the test successfully | Explain the opening result | Return to the first view with the answer |

Aim for 12–18 shots, including inserts. Hold long enough to understand important contact. A change in scale should answer a question.

## Example directions

- Mars settlement. Start with an empty pressure gauge inside a shelter. Pull back through a cutaway to reveal the exposed habitat. Add power, air processing and storage in distinct passes. Interrupt sunlight and show storage keeping the system running. Mark this as a concept and avoid implying a complete survival design.
- Hydropower. Open on a lamp beside still reservoir water. Ask “தண்ணீர் தேங்கி நிக்குது. அப்போ இந்த பல்ப் எப்படி எரியுது?” Track a cyan tracer down the intake to a turbine. Follow the shaft into a generator, then trace the electrical path to the lamp. Show water leaving downstream. Distinguish the water path from the electric circuit.
- Hidden mechanism. Follow a single orange zipper tooth through a transparent slider. Hold its neighbor blue. Replay from underneath to show interlocking, then reverse the slider. Keep the cloth tension and tooth spacing consistent.

## Shot card example

    {"start":300,"end":390,"cue":"through the turbine","assets":["runner01","pipe01"],"in":"cyan tracer enters left","action":"flow turns runner and coupled shaft","camera":"50 mm, track right, settle on bearing","out":"shaft centered, clockwise as viewed from generator","sfx":"water rush at 306","path":"shots/04"}

For an AI design prompt, expand the card with the locked material sheet, start and end composition, one movement, duration, lighting and exclusions (no lettering, logo, extra parts or changes in identity). Reuse a chosen asset reference across shots. If using AI Story, map the script to storyboard, camera previews and edit tracks. In AI Canvas, link common props to shot cards and check camera positions in 3D. Treat these as optional manual workflows. Verify installed interfaces before attempting automation.

## Blender render recipe

Use metric scale and a portrait camera. Favor a 35 mm establishing view, a 50 mm action view and a longer lens for tiny contacts. Give bevels enough width to catch the key light. Separate the subject with a soft rim and ground it with contact shadows. Use a sectional mesh to expose the interior. Keep one accent color for the path being explained.

Write build.py to create and save episode.blend in the episode folder. Map frame index i to Blender frame i+1. Set frames 1–1800, 30 fps, resolution 1080 by 1920 at 100%, RGB PNG. Keyframe the camera and objects independently. Use linear interpolation for constant rotation and acceleration curves for driven motion. Bake simulations before splitting renders. Choose a tested engine, using Cycles CPU when headless GPU rendering is unavailable.

    blender -b --factory-startup --python-exit-code 1 -P build.py
    blender -b episode.blend -o //frames/###### -F PNG -a
    ffmpeg -n -framerate 30 -start_number 1 -i frames/%06d.png -c:v libx264 -crf 15 -pix_fmt yuv420p picture.mp4
    python3 /absolute/path/to/scripts/finish.py --burn

Run from a fresh episode directory. The finishing script requires Python 3, FFmpeg and ffprobe, plus libass for burned captions. Use --font "Noto Sans Tamil" with a verified installed font for Tamil. Keep the original lossless frames until the master passes review.
