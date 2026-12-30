#!/usr/bin/env bash
# Optional: render the live engine for the README or a separate local video.
set -euo pipefail
cd "$(dirname "$0")/.."
clang++ -O2 -std=c++17 -Ibuild/generated -fobjc-arc -framework AppKit -framework CoreText \
    -framework ImageIO tools/Showcase.mm -o build/showcase
if [[ "${1:-all}" == readme ]]; then
    mkdir -p docs
    build/showcase build/media readme | ffmpeg -v error -y -f rawvideo -pixel_format rgba -video_size 1120x288 \
        -framerate 24 -i - -filter_complex "split[a][b];[a]palettegen=stats_mode=diff[p];[b][p]paletteuse=dither=bayer:bayer_scale=4:diff_mode=rectangle" \
        -loop 0 docs/may.gif
else
    mkdir -p dist
    build/showcase build/media all | ffmpeg -v error -y -f rawvideo -pixel_format rgba -video_size 1920x1080 \
        -framerate 60 -i - -c:v libx264 -pix_fmt yuv420p -crf 16 -preset fast -movflags +faststart \
        dist/五月之约-39款互动预览.mp4
fi
