# Flight scene kit

Use this optional preset for aviation explainers. It is an illustrative generic model. Do not identify it as a measured replica, real combat footage or evidence of a particular event. For other topics replace the mesh and camera plan with relevant assets.

## Assets

- Blender group 0 contains an ivory aircraft with swept wings, fins, orange bands, vents, dark canopy and glass lens. Group 1 is its animated propeller and hub.
- Group 2 contains a satellite, solar panels and dish. Group 3 is the display plinth and tick marks.
- The C++ renderer handles perspective, depth, lighting, atmospheric sky and cloud shading, the orbital horizon, formation instances and an abstract flash. The skies and flash are procedural effects. The Blender file holds editable meshes. Motion lives in Frame::draw in flight.cpp.
- Sound supplies the narration and separate air or motor effects when available. Use an existing voice only if the language and delivery fit. Ask before saving new voices. Use a fallback language only if authorized. Keep private voice IDs and episode audio out of published skill files.

## Reproduce the 50-second camera preset

Run in a fresh project directory with Blender 4.3, GNU C++17 with OpenMP, and FFmpeg. Set KIT to the absolute skill directory. Blender runs in a separate disposable session. The model script resets that session and creates Assets.blend and mesh.bin. Change aircraft.py and rebuild to update the export. Saving edits to the blend alone does not update mesh.bin.

    blender -b --factory-startup --python-exit-code 1 -P "$KIT/scripts/aircraft.py"
    g++ -std=c++17 -O3 -fopenmp "$KIT/scripts/flight.cpp" -o render
    ./render 0 1500 90 | ffmpeg -n -v error -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -vf 'scale=180:320,tile=6x3' -frames:v 1 preview.jpg
    ./render 0 1500 1 | ffmpeg -n -v error -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -c:v libx264 -threads 4 -preset veryfast -crf 16 -pix_fmt yuv420p picture.mp4
    python3 "$KIT/scripts/finish.py" --seconds 50 --no-captions

Provide mix.wav before finishing. Review the preview before the full pass. Arguments to render are first frame, exclusive end and positive stride. Edit the shot times in flight.cpp for a new story. Changing the frame count alone extends the final camera move. Use ffprobe to confirm both stream durations and listen to the entire mix.

Preset in seconds: 0 opening bank, 2.8 formation, 7.5 studio orbit, 12 overhead turn, 15.35 rotor, 18.15 satellite, 21.4 lens, 25 profile, 30 pullback, 32 abstract flash, 35 gallery, 40 overhead circle, 44.5 sunset flight.
