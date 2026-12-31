from PIL import Image
with open('hand_art.h','w') as f:
 print('const unsigned char handArt[][26*39][3]={',file=f)
 for i in range(37):
  src=Image.open('tiles/%02d.png'%i).convert('RGBA')
  src=src.crop(src.getbbox()).resize((26,39),Image.Resampling.LANCZOS)
  im=Image.new('RGB',src.size,'#10232c')
  im.paste(src,(0,0),src)
  print('{'+','.join('{%d,%d,%d}'%v for v in im.getdata())+'},',file=f)
 print('};',file=f)
