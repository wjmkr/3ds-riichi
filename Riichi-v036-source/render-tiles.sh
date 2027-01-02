#!/usr/bin/env bash
# Usage: bash render-tiles.sh directory-of-SVGs
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
faces=(Man{1..9} Pin{1..9} Sou{1..9} Ton Nan Shaa Pei Haku Hatsu Chun {Man,Pin,Sou}5-Dora Back)
for n in Front "${faces[@]}"; do
 inkscape "$1/$n.svg" -w 300 -o "$tmp/$n.png"
done
for n in "${faces[@]}"; do
 if [[ $n != Back ]]; then
  magick "$tmp/Front.png" \( "$tmp/$n.png" -resize 264x352 \) -gravity center -composite "$tmp/$n.png"
 fi
done
for size in 24x36 26x39 14x21 21x28 10x14; do
 for n in "${faces[@]}"; do
  magick "$tmp/$n.png" -filter Lanczos -resize "$size" -background none -gravity center -extent "$size" -depth 8 RGBA:-
 done
done > "$tmp/tiles.rgba"
test "$(wc -c < "$tmp/tiles.rgba")" -eq $((38*4*(864+1014+294+588+140)))
cp "$tmp/tiles.rgba" tiles.rgba
