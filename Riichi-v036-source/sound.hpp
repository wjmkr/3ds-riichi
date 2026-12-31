#pragma once
namespace sound {
#include "voices.h"
using Cue=int;
enum : int {Chi,Pon,Kan,Ron,Tsumo,Reach,DoubleReach};
static std::vector<Cue> queue;
static std::string last;
static int declared=0;
static bool resume=false;
int lookup(const std::string& name){
 for(unsigned i=0;i<sizeof(names)/sizeof(*names);++i)if(name==names[i])return i;
 return -1;
}
void say(const std::string& name){
 int id=lookup(name);if(id>=0)queue.push_back(id);
}
void dropResult(){
 queue.erase(std::remove_if(queue.begin(),queue.end(),[](int c){return c>=Ron;}),queue.end());
}
void call(int k){
 dropResult();last.clear();
 if(queue.size()<6)queue.push_back(k==0?Chi:k==1?Pon:Kan);
}
void cancel(){queue.clear();last.clear();declared=0;resume=false;}
void result(const Score& r,const Hand& hand,bool manual){
 if(manual){queue.clear();resume=true;return;}
 int red=0;
 for(int t:hand.tiles)red+=t>=34;
 for(auto g:hand.calls)red+=g.red>=34?1+(g.red-34)/3:0;
 std::string key=r.total?(std::string(hand.ts?"T":"R")+r.names+r.limit+std::to_string(red)):"";
 bool changed=hand.reach!=declared;
 declared=hand.reach;
 if(resume){resume=false;last=key;return;}
 if(key==last&&!changed)return;
 bool announce=!key.empty()&&key!=last;
 bool newWin=announce&&(last.empty()||last[0]!=key[0]);
 last=key;dropResult();
 if(!announce){
  if(changed&&declared)queue.push_back(declared==2?DoubleReach:Reach);
  return;
 }
 if(newWin)queue.push_back(hand.ts?Tsumo:Ron);
 bool hasDouble=false;
 for(auto& item:r.items){
  if(r.multiple&&item.second==2){
   say(item.first=="순정구련보등"?"구련보등":item.first=="국사무쌍 13면대기"?"국사무쌍":item.first=="스안커 단기"?"스안커":item.first);
   say("더블역만");hasDouble=true;continue;
  }
  if(item.first=="도라"&&red){
   if(item.second>red)say("도라");
   say("적도라");
  }else say(item.first);
 }
 if(r.multiple){if(!hasDouble)say("역만");}else if(!r.limit.empty())say(r.limit);
}
#ifdef __3DS__
static ndspWaveBuf wave{};
static short* buffer=nullptr;
static Result initStatus=0;
static bool ready=false;
static int stage=0, played=0, pendingTone=0;
void effect(int n){pendingTone=n;}

void init(){
 stage=1;
 initStatus=ndspInit();
 if(R_FAILED(initStatus))return;
 stage=2;
 buffer=(short*)linearAlloc(std::max<size_t>(12000,*std::max_element(bytes,bytes+sizeof(bytes)/sizeof(*bytes))));
 if(!buffer){ndspExit();return;}
 ndspSetOutputMode(NDSP_OUTPUT_STEREO);
 ndspChnReset(0);
 ndspChnSetInterp(0,NDSP_INTERP_LINEAR);
 ndspChnSetRate(0,24000.f);
 ndspChnSetFormat(0,NDSP_FORMAT_MONO_PCM16);
 float mix[12]={0.85f,0.85f};
 ndspChnSetMix(0,mix);
 ready=true;stage=3;pendingTone=1;
}
void tick(){
 if(!ready){queue.clear();return;}
 if(wave.status!=NDSP_WBUF_DONE&&wave.status!=NDSP_WBUF_FREE)return;
 if(pendingTone){int n=pendingTone;pendingTone=0;unsigned count=n==1?4800:1800;unsigned period=24000/(400+n*130);for(unsigned i=0;i<count;++i){int amp=5000*(count-i)/count;buffer[i]=(i%period<period/2)?amp:-amp;}wave={};wave.data_pcm16=buffer;wave.nsamples=count;DSP_FlushDataCache(buffer,count*2);ndspChnWaveBufAdd(0,&wave);++played;return;}
 if(queue.empty())return;
 Cue c=queue.front();queue.erase(queue.begin());
 wave={};wave.data_pcm16=buffer;wave.nsamples=bytes[c]/2;
 std::copy_n(samples[c],wave.nsamples,buffer);
 DSP_FlushDataCache(buffer,bytes[c]);
 ndspChnWaveBufAdd(0,&wave);++played;
}
void close(){
 if(buffer){ndspChnWaveBufClear(0);ndspExit();linearFree(buffer);buffer=nullptr;}
 ready=false;
}
#endif
}
