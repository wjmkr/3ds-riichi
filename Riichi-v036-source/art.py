from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
import json
f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',14,index=1)
g=ImageFont.truetype('/usr/share/fonts/truetype/noto/NotoSansSymbols2-Regular.ttf',32)
keys=sorted(set(chr(i) for i in range(32,127))|{c for p in ['main.cpp','score.hpp'] for c in Path(p).read_text() if ord(c)>127})
with open('art.h','w') as o:
 def out(s):print(s,file=o)
 digits=ImageFont.truetype('DS-DIGII.TTF',200)
 for name,w,h in [('totalDigits',23,32),('payDigits',10,15)]:
  out(f'const unsigned char {name}[][{w*h}]={{')
  for c in '0123456789':
   mask=Image.new('L',(160,200))
   ImageDraw.Draw(mask).text((20,0),c,font=digits,fill=255)
   if c=='0': ref=mask.getbbox()
   # Preserve the same pixel scale for the narrow 1 and align its right segments.
   right=mask.getbbox()[2]
   bounds=(right-(ref[2]-ref[0]),ref[1],right,ref[3]) if c=='1' else mask.getbbox()
   glyph=mask.crop(bounds).resize((w,h),Image.Resampling.LANCZOS)
   cell=Image.new('L',(w,h));cell.paste(glyph,(w-glyph.width,0))
   out('{'+','.join(map(str,cell.tobytes()))+'},')
  out('};')
 import subprocess,tempfile
 out('const unsigned char padIcons[][1296]={')
 with tempfile.TemporaryDirectory() as tmp:
  for stem in ['A_Button','B_Button','X_Button','Y_Button','3DS_L_Button','3DS_R_Button','Wii_+Control_Pad']:
   path=tmp+'/icon.png'
   subprocess.run(['inkscape',stem+'.svg','--export-area-drawing','-w','144','-o',path],check=True,stderr=subprocess.PIPE)
   glyph=Image.open(path).convert('RGBA')
   glyph.thumbnail((18,18),Image.Resampling.LANCZOS)
   cell=Image.new('RGBA',(18,18))
   cell.paste(glyph,((18-glyph.width)//2,(18-glyph.height)//2))
   out('{'+','.join(map(str,cell.tobytes()))+'},')
 out('};')
 out('const int glyphCount=%d;const char*keys[]={'%len(keys)+','.join(json.dumps(k,ensure_ascii=False) for k in keys)+'};const unsigned char font[][252]={')
 for k in keys:
  im=Image.new('L',(14,18));ImageDraw.Draw(im).text((0,9),k,font=f,anchor='lm',fill=255)
  if k.isascii() and im.getbbox() and im.getbbox()[2]>8:
   im=im.crop((0,0,im.getbbox()[2],18)).resize((7,18),Image.Resampling.LANCZOS)
   cell=Image.new('L',(14,18));cell.paste(im);im=cell
  out('{'+','.join(map(str,im.tobytes()))+'},')
 out('};const unsigned char largeFont[][1008]={')
 big=f.font_variant(size=28)
 for k in '0123456789판부':
  im=Image.new('L',(28,36));ImageDraw.Draw(im).text((0,18),k,font=big,anchor='lm',fill=255)
  out('{'+','.join(map(str,im.tobytes()))+'},')
 out('};const unsigned char art[][864][3]={')
 for i in range(38):
  t=0 if i==37 else i if i<34 else 4+9*(i-34)
  idx=7+t if t<9 else 25+t-9 if t<18 else 16+t-18 if t<27 else [0,1,2,3,6,5,4][t-27]
  im=Image.new('RGB',(24,36),'#fff7df')
  m=Image.new('L',(80,80));ImageDraw.Draw(m).text((40,40),chr(0x1f000+idx),font=g,anchor='mm',fill=255)
  im.paste('#cc2424' if i>=34 or i==33 else '#006445' if 18<=i<27 or i==32 else '#112337',(0,0,24,36),m.crop(m.getbbox()).resize(im.size))
  p=Path('tiles/%02d.png'%i)
  if p.exists():
   im=Image.new('RGB',(24,36),'#10232c');src=Image.open(p).convert('RGBA');src=src.crop(src.getbbox()).resize(im.size,Image.Resampling.LANCZOS);im.paste(src,(0,0),src)
  out('{'+','.join('{%d,%d,%d}'%v for v in im.getdata())+'},')
 out('};')
