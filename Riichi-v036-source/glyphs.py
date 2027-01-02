from PIL import ImageFont
import json
f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',14,index=1)
keys=sorted(set(c for c in open('main.cpp').read() if ord(c)>127))
with open('gamefont.hpp','w') as out:
 print('static const char* gameKeys[]={'+','.join(json.dumps(c,ensure_ascii=False) for c in keys)+'};',file=out)
 print('static const unsigned char gameMask[][252]={',file=out)
 for c in keys:
  m,(x,y)=f.getmask2(c,mode="L",anchor="lm");w,h=m.size;data=[0]*252
  for i,v in enumerate(bytes(m)):
   a=i%w+x;b=i//w+y+9
   if 0<=a<14 and 0<=b<18:data[b*14+a]=v
  print('{'+','.join(map(str,data))+'},',file=out)
 print('};',file=out)
