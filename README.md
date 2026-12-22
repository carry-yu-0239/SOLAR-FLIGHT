# 逐日 · SOLAR FLIGHT

机械隼在日蚀前展翼，贴着峡谷水面飞向日轮。短片全长 9.25 秒，24 fps，使用 C++ 和 Intel Embree 4 渲染。

![机械隼在日蚀前展翼](media/poster.jpg)

- [高清成片 · 1920 × 840](media/Solar-Flight.mp4)
- [手机轻量版 · 1280 × 560](media/Solar-Flight-Mobile.mp4)
- [宽幅壁纸 · 3840 × 1680](media/Solar-Flight-4K.png)

配乐节选自 King Gnu《飛行艇》。重新混音时需要自备原曲音频文件。

## 从源码渲染

需要 Linux、支持 OpenMP 的 GCC、Embree 4 开发库、FFmpeg，以及装有 NumPy 和 SciPy 的 Python 3。在仓库根目录运行以下命令，将音频路径替换为本地文件路径。

```bash
cd src
./build.sh
mkdir -p frames out
./film 1920 1 @0 222
ffmpeg -y -ss 192.9 -t 9.25 -i "/path/to/飛行艇.mp3" \
  -vn -ar 48000 -ac 2 -f f32le clip.raw
python3 sound.py
./encode.sh
```

`film` 的第一个参数指定画面宽度，第二个参数传入 `1` 开启额外抗锯齿采样。`@0 222` 渲染第 0 至 221 帧。也可按时间渲染单帧，例如 `./film 1920 1 3.774` 会输出 `out/3.774.ppm`。完整视频输出到 `src/Solar-Flight.mp4`。
