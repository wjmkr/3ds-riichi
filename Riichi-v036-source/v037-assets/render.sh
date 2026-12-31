#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
# Banner: render at 4x, then downsample for the actual 3DS texture.
magick -size 1024x512 canvas:'#103b3d' \
  -fill '#195052' -draw 'roundrectangle 20,20 1003,491 32,32' \
  -fill '#103b3d' -draw 'roundrectangle 36,36 987,475 24,24' \
  -fill '#dedbd0' -draw 'roundrectangle 64,363 484,402 20,20' \
  -fill '#fffdf4' -draw 'roundrectangle 64,354 484,392 20,20' \
  -fill '#a91e23' -draw 'circle 274,373 285,373' "$tmp/base.png"
for n in 31 32 33; do
  magick "$n.webp" -trim +repage -resize 132x212! "$tmp/$n.png"
done
magick "$tmp/base.png" \
  "$tmp/31.png" -geometry +64+99 -composite \
  "$tmp/32.png" -geometry +208+99 -composite \
  "$tmp/33.png" -geometry +352+99 -composite \
  -font Noto-Sans-Bold -pointsize 96 -fill '#fffdf4' -annotate +540+142 'RIICHI' \
  -font Noto-Sans-CJK-KR-Bold -pointsize 68 -fill '#fffdf4' -annotate +540+237 '마작 계산기' \
  -font Noto-Sans-Regular -pointsize 37 -fill '#d0e8df' -annotate +544+306 'Mahjong Calculator' \
  -font Noto-Sans-CJK-JP -pointsize 43 -fill '#d0e8df' -annotate +544+376 '麻雀点数計算機' \
  -alpha off -depth 8 PNG24:banner-preview.png
magick banner-preview.png -filter Lanczos -resize 256x128! PNG24:banner.png
# Icon: high-contrast tile and calculator, no fine print at 24px.
magick -size 384x384 canvas:'#103b3d' \
  -fill '#195052' -draw 'roundrectangle 10,10 373,373 48,48' \
  -fill '#103b3d' -draw 'roundrectangle 24,24 359,359 38,38' \
  -fill '#092829' -draw 'roundrectangle 195,78 355,332 26,26' \
  -fill '#f4f2e8' -draw 'roundrectangle 184,67 343,321 25,25' \
  -fill '#265a52' -draw 'roundrectangle 202,85 325,143 10,10' \
  -fill '#daf0d7' -draw 'roundrectangle 218,103 307,124 5,5' \
  -fill '#71918a' -draw 'roundrectangle 202,160 254,197 8,8 roundrectangle 270,160 322,197 8,8 roundrectangle 202,214 254,251 8,8 roundrectangle 270,214 322,251 8,8 roundrectangle 202,268 254,305 8,8' \
  -fill '#bd382e' -draw 'roundrectangle 270,268 322,305 8,8' \
  -fill '#fffdf4' -draw 'rectangle 284,279 308,285 rectangle 284,289 308,295' "$tmp/icon.png"
magick 33.webp -trim +repage -resize 148x235! "$tmp/icon-tile.png"
magick "$tmp/icon.png" "$tmp/icon-tile.png" -geometry +32+74 -composite -alpha off PNG24:icon-preview.png
for n in 24 48; do
  magick icon-preview.png -filter Lanczos -resize "${n}x${n}!" "PNG24:icon-$n.png"
done
