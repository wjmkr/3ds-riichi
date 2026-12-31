import sys,zipfile,unicodedata,subprocess,struct
with zipfile.ZipFile(sys.argv[1]) as z,open('voices.h','w') as out:
 files={}
 for path in z.namelist():
  if path.startswith('__') or not path.endswith('.wav'):continue
  try:name=path.encode('cp437').decode()
  except UnicodeError:name=path
  files[unicodedata.normalize('NFC',name.split('/')[-1].strip())]=path
 mapping=[row.rsplit(" ",1) for row in """치 チー
퐁 ポン
깡 カン
론 ロン
쯔모 ツモ
리치 立直
더블리치 ダブル立直
일발 一発
멘젠쯔모 門前清自獏和
핑후 平和
탕야오 断幺九
삼색동순 三色同順
삼색동각 三色同刻
일기통관 一気通貫
치또이츠 七対子
이페코 一盃口
량페코 二盃口
혼노두 混老頭
청노두 清老頭
자풍 自風牌
장풍 場風牌
백 白
발 發
중 中
도라 ドラ
찬타 混全帯么九
준찬타 純全帯么九
산안커 三暗刻
산깡쯔 三槓子
소삼원 小三元
또이또이 対々和
영상개화 嶺上開花
창깡 槍槓
하저로어 河底撈魚
해저모월 海底撈月
혼일색 混一色
청일색 清一色
천화 天和
지화 地和
스안커 四暗刻
스깡쯔 四槓子
자일색 字一色
녹일색 緑一色
소사희 小四喜
대사희 大四喜
대삼원 大三元
국사무쌍 国士無双
구련보등 九連宝燈
만관 満貫
하네만 跳満
배만 倍満
삼배만 三倍満
헤아림 역만 数え役満
역만 役満
적도라 赤ドラ
""".strip().splitlines()]
 mapping.append(("더블역만","dyaku"))
 print("static constexpr const char* names[]={"+",".join('"'+k+'"' for k,v in mapping)+"};",file=out)
 print("#ifdef __3DS__",file=out)
 for i,(_,key) in enumerate(mapping):
  ident=str(i)
  pcm=subprocess.run(['ffmpeg','-v','error','-i','pipe:0','-af','silenceremove=start_periods=1:start_duration=0.01:start_threshold=-55dB:start_silence=0.03,areverse,silenceremove=start_periods=1:start_duration=0.01:start_threshold=-55dB:start_silence=0.08,areverse','-ac','1','-ar','24000','-f','s16le','pipe:1'],input=open('dyaku.wav','rb').read() if key=='dyaku' else z.read(files[key+'.wav']),stdout=subprocess.PIPE,check=True).stdout
  data=struct.unpack('<%dh'%(len(pcm)//2),pcm)
  print(key,len(data)/24000,max(map(abs,data)))
  assert 2400<len(data)<96000
  print('static const short voice_'+ident+'[]={',file=out)
  for i in range(0,len(data),32):print(','.join(map(str,data[i:i+32]))+',',file=out)
  print('};',file=out)
 for typ,name,fmt in [('const short*','samples','voice_%d'),('unsigned','bytes','sizeof voice_%d')]:
  print('static constexpr '+typ+' '+name+'[]={'+','.join(fmt%i for i in range(len(mapping)))+'};',file=out)
 print('#endif',file=out)
