from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
import json
base=Path(__file__).parent
f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',14,index=0)
chars=sorted({c for c in (base/'localize.hpp').read_text() if ord(c)>127 and not (0xac00<=ord(c)<=0xd7a3) and not (0xe000<=ord(c)<=0xe0ff)})
with open(base/'v037_art.h','w') as out:
 def pr(s): print(s,file=out)
 pr('const int extraGlyphCount=%d;const char* extraKeys[]={'%len(chars)+','.join(json.dumps(c,ensure_ascii=False) for c in chars)+'};')
 pr('const unsigned char extraFont[][252]={')
 for c in chars:
  i=Image.new('L',(14,18)); ImageDraw.Draw(i).text((0,9),c,font=f,anchor='lm',fill=255)
  pr('{'+','.join(map(str,i.tobytes()))+'},')
 pr('};')
 for n,w,h in [('dragonArt',24,36),('dragonHand',26,39)]:
  pr(f'const unsigned char {n}[][{w*h}][3]={{')
  for t in (31,32,33):
   i=Image.open(base/f'v037-assets/{t}.webp').convert('RGBA')
   i=i.crop(i.getbbox()).resize((w,h),Image.Resampling.LANCZOS)
   b=Image.new('RGB',i.size,'#10232c');b.paste(i,(0,0),i)
   pr('{'+','.join('{%d,%d,%d}'%v for v in b.getdata())+'},')
  pr('};')
