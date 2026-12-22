#!/bin/bash
set -eu
python - <<'PY'
from pathlib import Path
assert len(list(Path('frames').glob('*.ppm')))==222
for i in range(222):
    f=Path('frames')/f'{i:04}.ppm'
    assert f.stat().st_size==1920*840*3+len('P6\n1920 840\n255\n'), f
PY
out=Solar-Flight.mp4
ffmpeg -hide_banner -y -loglevel warning -framerate 24 -start_number 0 -i frames/%04d.ppm -i mix.wav -vf "scale=in_range=full:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_inp,format=yuv420p,setsar=1" -c:v libx264 -threads 4 -crf 14 -tune film -preset medium -profile:v high -level 4.2 -color_range tv -colorspace bt709 -color_trc bt709 -color_primaries bt709 -x264-params "keyint=72:aq-mode=3" -c:a aac -b:a 256k -ar 48000 -metadata title="逐日 · SOLAR FLIGHT" -metadata comment="Original 3D animation. Music excerpt from King Gnu — 飛行艇." -movflags +faststart "$out"
ffprobe -v error -show_entries stream=codec_name,duration,avg_frame_rate,width,height,channels,sample_rate,nb_frames:format=size,duration -of json "$out"
ffmpeg -v error -xerror -i "$out" -f null -
