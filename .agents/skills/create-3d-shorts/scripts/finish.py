"""Finish a 60-second episode from picture.mp4, mix.wav and captions.srt."""
import argparse
import json
import re
import subprocess as sp
from fractions import Fraction
from pathlib import Path


def require(ok, message):
    if not ok:
        raise SystemExit(message)


def stream(path, selector):
    result = sp.check_output(["ffprobe", "-v", "error", "-select_streams",
                              selector, "-show_streams", "-of", "json", path])
    tracks = json.loads(result)["streams"]
    require(tracks, f"Missing {selector} in {path}")
    track = tracks[0]
    require(abs(float(track.get("duration", 0)) - 60) < 0.034,
            f"Expected 60 seconds in {path}, found {track.get('duration')}")
    return track


def picture(path):
    v = stream(path, "v:0")
    require((v["width"], v["height"]) == (1080, 1920), "Expected 1080x1920")
    require(Fraction(v["avg_frame_rate"]) == 30 and v.get("nb_frames") == "1800",
            "Render 1800 frames at 30 fps")
    return v


def stamp(value):
    require(re.fullmatch(r"00:00:[0-5]\d,\d{3}|00:01:00,000", value),
            f"Bad SRT timestamp {value}")
    return int(value[3:5])*60000 + int(value[6:8])*1000 + int(value[9:])


def captions():
    data = Path("captions.srt").read_text(encoding="utf-8-sig").strip()
    last = 0
    for cue in re.split(r"\n[ \t]*\n+", data):
        lines = cue.splitlines()
        require(3 <= len(lines) <= 4 and lines[0].isdigit(), f"Bad cue {cue}")
        times = lines[1].split(" --> ")
        require(len(times) == 2, f"Bad timing {cue}")
        start, end = map(stamp, times)
        require(last <= start < end, f"Overlapping or reversed cue {cue}")
        last = end


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--burn", action="store_true")
    p.add_argument("--font", default="DejaVu Sans")
    a = p.parse_args()
    require(re.fullmatch(r"[\w -]+", a.font), "Use a simple font family name")
    captions()
    picture("picture.mp4")
    stream("mix.wav", "a:0")
    args = ["ffmpeg", "-nostdin", "-v", "error", "-xerror", "-n", "-i",
            "picture.mp4", "-i", "mix.wav", "-map", "0:v:0", "-map", "1:a:0"]
    if a.burn:
        style = (f"FontName={a.font},FontSize=12,Bold=1,Outline=1,Shadow=0,"
                 "Alignment=2,MarginV=78,MarginL=24,MarginR=40")
        args += ["-vf", f"subtitles=captions.srt:force_style='{style}'"]
    out = "short.mp4"
    sp.run(args + ["-t", "60", "-r", "30", "-c:v", "libx264", "-threads", "4",
                   "-preset", "veryfast", "-crf", "17", "-pix_fmt", "yuv420p",
                   "-c:a", "aac", "-b:a", "192k", "-ar", "48000", "-movflags",
                   "+faststart", out], check=True)
    require(picture(out)["codec_name"] == "h264" and
            stream(out, "a:0")["codec_name"] == "aac", "Check output codecs")
    print("Technical checks passed. Review short.mp4 for sync and readability.")


if __name__ == "__main__":
    main()
