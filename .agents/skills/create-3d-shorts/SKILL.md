---
name: create-3d-shorts
description: Create original one-minute vertical 3D YouTube Shorts from an idea, question, script or reference video. Use for how-it-works animations, build challenges, what-if science stories, Tamil or English voiceovers, 3D storyboards, rendering, captions and YouTube upload copy.
---

# 3D Shorts Studio

Produce a finished original Short when asked for a video. For a script, prompt pack, or storyboard request, stop at that deliverable. Honor the supplied timeline. Default to 60 seconds, portrait 1080×1920, 30 fps. Follow the requested narration language, otherwise match the brief. Use conversational Tamil with familiar English technical terms for mixed Tamil briefs. Preserve supplied branding. Never publish without an explicit upload request.

## Design one visual question

1. Identify the answer and the physical change that proves it before writing the hook. If no topic is given, pick a visually testable question. Verify factual claims with reliable sources and keep a claim-to-URL list. Mark speculation and compressed time or scale. Treat reference clips as creative direction. Use fresh wording, staging, models and narration. Never imitate a real person's voice.
2. Pick a structure from references/direction.md. Write three distinct first lines, then use the strongest one that the opening action can demonstrate. Start in motion. Skip greetings, logos and empty suspense. Write about 120–145 English words as a first pass. Time Tamil aloud. Read numbers and units naturally.
3. Record or synthesize a clear original voice using available speech tools. Measure the take before locking cuts. Revise crowded lines and leave room for the last image. When captions are disabled, skip all subtitle generation, checks and delivery. Otherwise generate UTF-8 captions.srt from speech timestamps, correcting words by ear. Use short phrases, two lines maximum, high contrast and a font that shapes the script correctly. Keep important details clear of the bottom quarter and right controls.

## Direct and render

4. Maintain a project folder per episode. Save script.txt, sources.md and shots.json. Reuse a single asset sheet of IDs, dimensions, materials, colors, rig limits, scale, light direction and screen direction. For each shot specify start frame inclusive, end exclusive, spoken cue, visible cause and effect, lens and move, assets, incoming and outgoing pose, sound cue and render path. Cover frames from zero to duration × 30 exclusive exactly once. Match the decisive motion to the stressed word.
5. Use actual 3D geometry for every subject. Use procedural environments and effects when useful. Overlay only subtitles and explanatory labels. Prefer Blender with a custom Python scene builder. Check installed tools first. If unavailable, use another real 3D renderer such as Three.js with deterministic frame stepping. Use generated stills only for design references. Never substitute pans across static pictures. Render the first, reveal and closing poses and a low-resolution motion pass before the final. Fix occlusions, drifting objects, sliding contacts, impossible anatomy and lighting changes. Keep editable scene sources.
6. For aerial subjects read references/flight.md for the Blender meshes and CPU renderer. Use references/direction.md for shot construction, Blender commands and optional AI Story or AI Canvas handoff. If rendering or speech is unavailable, complete the remaining assets, provide runnable scene code, state what is missing and label any partial preview accurately.
7. Mix narration and synchronized effects into mix.wav at 48 kHz. Keep effects below speech, check peaks and listen on a phone-sized speaker when possible. Use original or cleared audio only. Keep music optional. Assemble the silent continuous render as picture.mp4. Run the bundled scripts/finish.py from the episode folder using its absolute path. It validates timing and encodes the master. Pass --seconds with the episode duration and --no-captions for a clean export without subtitles. Use --burn only for requested open captions.

## Review and deliver

Watch the result with and without sound. Check the first second, every cut, factual labels, Tamil glyphs, audio sync, intelligibility, final syllable and replay boundary. Verify that the viewer can follow the mechanism silently. Fix failures and re-export. Report any checks you could not perform.

Return the MP4, optional SRT, narration, editable scene and shot plan, plus upload copy with one recommended title, two alternatives, a short accurate description, three to five relevant hashtags, a cover-frame timestamp and a specific pinned question. Avoid invented trends or performance promises. Flag realistic synthetic depictions for disclosure review. Keep project files and secrets separate.
