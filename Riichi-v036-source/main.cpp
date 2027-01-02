#include "score.hpp"
#include <array>
#ifdef __3DS__
#include <3ds.h>
#else
#include <cstdio>
#endif
#include "art.h"
#include "localize.hpp"
#include "v037_art.h"
#include "start.h"
#include "sound.hpp"
using S=string;
using U=unsigned char;
U *buf;int width;
const int bg=0xf5f7f8,ink=0x142e32,accent=0x087f72,warm=0x932721,box=0xe1efeb,focus=0xea451c,rack=0xc6dfd7;
void pixel(int x,int y,int col){
 if(x<0||x>=width||y<0||y>=240)return;
 U*p=buf+3*(x*240+239-y);p[0]=col;p[1]=col>>8;p[2]=col>>16;
}
void rect(int x,int y,int a,int b,int col){
 for(int i=0;i<a;i++)for(int j=0;j<b;j++)pixel(x+i,y+j,col);
}
void rounded(int x,int y,int w,int h,int r,int color){
 r=min(r,min(w,h)/2);
 rect(x+r,y,w-2*r,h,color);
 for(int i=0;i<r;i++){
  rect(x+i,y+r,1,h-2*r,color);
  rect(x+w-1-i,y+r,1,h-2*r,color);
  for(int j=0;j<r;j++){
   int dx=2*(r-i)-1,dy=2*(r-j)-1;
   int a=clamp(128+(4*r*r-dx*dx-dy*dy)*64/r,0,256);
   if(!a)continue;
   for(int xx:{x+i,x+w-1-i})for(int yy:{y+j,y+h-1-j}){
    if(xx<0||xx>=width||yy<0||yy>=240)continue;
    U* dst=buf+3*(xx*240+239-yy);
    for(int c=0;c<3;c++)dst[c]=(dst[c]*(256-a)+((color>>(8*c))&255)*a)>>8;
   }
  }
 }
}
#include "latin.h"
#include "dpad.hpp"
bool useLatin(U c){return language==1&&c>=32&&c<=126;}
int advanceFor(U c){
 if(useLatin(c))return latin[c-32].advance;
 return c<128?8:c==0xee?18:c>=192?14:0;
}
int textWidth(const S& s){int len=0;for(U c:s)len+=advanceFor(c);return len;}
void label(int x,int y,S s,int col=ink,int scale=1,int maxW=1000){
 s=localized(s);
 int end=x+maxW;
 for(size_t i=0;i<s.size();){
  int l=(U)s[i]<128?1:3;
  auto key=s.substr(i,l);i+=l;
  const bool latinText=scale==1&&useLatin((U)key[0]);
  const int advance=scale==2&&l==1?16:advanceFor((U)key[0])*scale;
  if(x+advance>end)break;
  if(latinText){
   const auto& g=latin[(U)key[0]-32];
   for(int v=0;v<g.h;v++)for(int u=0;u<g.w;u++){
    int xx=x+g.left+u,yy=y+g.top+v,alpha=g.mask[v*g.w+u];
    if(!alpha||xx<0||xx>=min(width,end)||yy<0||yy>=240)continue;
    U* dst=buf+3*(xx*240+239-yy);
    for(int ch=0;ch<3;ch++)dst[ch]=(dst[ch]*(255-alpha)+((col>>(8*ch))&255)*alpha+127)/255;
   }
   x+=advance;continue;
  }
  if(l==3&&(U)key[0]==0xee&&(U)key[1]==0x80&&(U)key[2]<=0x86){
   auto icon=(U)key[2]==0x86?directionPad:padIcons[(U)key[2]-128];
   for(int v=0;v<18;v++)for(int u=0;u<18;u++){
    int xx=x+u,yy=y+v,idx=4*(v*18+u),alpha=icon[idx+3];
    if(xx<0||xx>=width||yy<0||yy>=240)continue;
    U* dst=buf+3*(xx*240+239-yy);
    for(int ch=0;ch<3;ch++)dst[ch]=(dst[ch]*(255-alpha)+icon[idx+2-ch]*alpha+127)/255;
   }
   x+=18;continue;
  }
  int j=0;while(j<glyphCount&&key!=keys[j])j++;
  int id=key=="판"?10:key=="부"?11:(l==1&&key[0]>='0'&&key[0]<='9'?key[0]-'0':-1);
  bool big=scale==2&&id>=0&&id<12;
  int size=big?2:1,step=scale/size;
  const U* mask=big?largeFont[id]:j<glyphCount?font[j]:nullptr;
  if(!mask){for(int k=0;k<extraGlyphCount;k++)if(key==extraKeys[k]){mask=extraFont[k];break;}}
  if(mask)for(int v=0;v<18*size;v++)for(int u=0;u<(l==1?8:14)*size;u++){
   int alpha=mask[v*14*size+u],xx=x+u*step,yy=y+v*step;
   if(!alpha||xx<0||xx>=width||yy<0||yy>=240)continue;
   U* dst=buf+3*(xx*240+239-yy);
   int rgb=0;
   for(int ch=0;ch<3;ch++)rgb|=((dst[ch]*(255-alpha)+((col>>(8*ch))&255)*alpha+127)/255)<<(8*ch);
   rect(xx,yy,step,step,rgb);
  }
  x+=advance;
 }
}
// Reserve space for the widest state of a control so taps do not move it.
int widest(initializer_list<S> keys){
 int w=0;
 for(const auto& key:keys)w=max(w,textWidth(localized(key)));
 return w;
}
struct Row {
 int edge[5]={};
 Row(initializer_list<int> labels,int span=320,int minimum=48,int padding=12){
  int n=labels.size(),total=0,i=0;
  for(int w:labels)total+=max(minimum,w+padding);
  int used=0;
  for(int w:labels){
   used+=max(minimum,w+padding);
   ++i;
   edge[i]=total<=span?used+(span-total)*i/n:used*span/total;
  }
 }
 int x(int i)const{return edge[i];}
 int w(int i)const{return edge[i+1]-edge[i];}
};
// Measure the rendered translation, including the wider button icons.
void centered(int x,int y,int w,const S& key,int color=ink){
 const S text=localized(key);
 int len=textWidth(text);
 label(x+max(0,(w-len)/2),y,text,color,1,w);
}
#include "tiles.hpp"
Hand a;
vector<Hand> hist;
int mode=0,h=3,fi=3;
int fu[]={20,25,30,40,50,60,70,80,90,100,110};
bool hints=true;
bool manual=false,settings=false;
S winds[]={"동","남","서","북"},modes[]={"손패","치","퐁","밍깡","안깡","도라표시","뒷표시"};
S msg;
S num(int i){return to_string(i);}
void beginChi(int tileIndex,bool tail);
void put(int t,int called=-1,int chiRed=-1){
 if(mode==1&&called<0){beginChi(t,false);return;}
 Hand b=a;msg="";
 if(mode>=5){
 auto &v=mode==5?b.ind:b.ura;if(v.size()>=5)return;v.push_back(norm(t));
 }else if(!mode){
 if(b.tiles.size()+3*b.calls.size()>=14)return;
 b.tiles.push_back(t);
 }else{
 if(b.calls.size()>=4||b.tiles.size()+3*b.calls.size()>11||t>=34||(mode==1&&(t>=27||t%9>6))){msg="치 첫 패 또는 일반패를 선택하세요";return;}
 b.calls.push_back({t,mode-1,chiRed,called});
 }
 int counts[34]{},red[3]{};
 for(int i:b.tiles){counts[norm(i)]++;if(i>=34)red[i-34]++;}
 for(auto g:b.calls)if(g.red>=34)red[(g.red-34)%3]+=1+(g.red-34)/3;
 for(auto [i,k,r,called]:b.calls)for(int j=0;j<3+(k>=2);j++)counts[i+(k?0:j)]++;
 for(int i:b.ind)counts[i]++;
 for(int i:b.ura)counts[i]++;
 if(*max_element(counts,counts+34)>4||*max_element(red,red+3)>4){msg="같은 패는 4장까지";return;}
 if(b.calls.size()>a.calls.size())sound::call(b.calls.back().k);
 hist.push_back(a);a=b;if(!a.closed()){a.reach=0;a.ipp=false;}
}
void undo(){
 if(hist.empty())return;
 if(a.calls.size()>hist.back().calls.size()&&a.tiles.size()<hist.back().tiles.size()){a=hist.back();hist.pop_back();msg="";return;}
 a.tiles=hist.back().tiles;a.calls=hist.back().calls;a.ind=hist.back().ind;a.ura=hist.back().ura;hist.pop_back();msg="";
}
int cursor=0,panel=0,choice=0;
constexpr int lime=0xbaff32,ice=0x82efff,amberLed=0xffce54;
void points(int x,int y,S text,bool big=false){
 text=localized(text);
 int w=big?23:10,h=big?32:15,color=big?lime:ice;
 for(size_t i=0;i<text.size();){
  char c=text[i];
  if(c<'0'||c>'9'){
   int len=(U)c<128?1:3;
   label(x,y-2,text.substr(i,len),0xe0edff);i+=len;x+=language==1?advanceFor((U)c):(len==1?6:14);continue;
  }
  int skip=c=='1'?(big?12:5):0; x-=skip;
  const U* mask=big?totalDigits[c-'0']:payDigits[c-'0'];
  for(int v=0;v<h;v++)for(int u=skip;u<w;u++){
   int alpha=mask[v*w+u],rgb=0;
   for(int shift:{0,8,16})
    rgb|=((((color>>shift)&255)*alpha+127)/255)<<shift;
   pixel(x+u,y+v,rgb);
  }
  i++;x+=w+1;
 }
 if(big&&x+3+textWidth(localized("점"))<=175)label(x+3,y+16,"점",0xffffff);
}
int detailPage=0;
void scoreCell(int x,int y,int w,int height,S s,int color,int fill,int scale=1){
 int len=textWidth(localized(s));
 int radius=min(11,height/4);
 rounded(x,y,w,height,radius,color);
 rounded(x+1,y+1,w-2,height-2,radius-1,fill);
 if(language&&scale==2){
  // Keep English and Japanese units at native resolution beside large numerals.
  auto n=s.find_first_not_of("0123456789");
  if(n!=S::npos){
   S unit=localized(s.substr(n));
   int digits=int(n)*16, left=x+(w-digits-6-textWidth(unit))/2;
   label(left,y+(height-36)/2,s.substr(0,n),color,2);
   label(left+digits+6,y+(height-18)/2+3,unit,color);
   return;
  }
 }
 if(len*scale>w-4)scale=1;
 label(x+max(2,(w-len*scale)/2),y+(height-18*scale)/2,s,color,scale,w-4);
}
Score shown;
vector<int> savedInput;
vector<int> inputs(){
 vector<int> v={manual,h,fi,a.seat,a.wind,a.reach,a.extra,a.hon,a.sticks,a.ts,a.ipp,a.doubleFu,a.kiri,a.addDora};
 for(auto& list:{&a.tiles,&a.ind,&a.ura}){
  v.push_back(-2);v.insert(v.end(),list->begin(),list->end());
 }
 for(auto g:a.calls)v.insert(v.end(),{g.t,g.k,g.red});
 return v;
}
bool current(){return !savedInput.empty()&&savedInput==inputs();}
void shoulder(bool ts){
 if(a.ts!=ts){a.ts=ts;a.extra=0;}
 msg="";detailPage=0;
 if(!manual&&a.tiles.size()+3*a.calls.size()!=14){
  msg="먼저 손패를 완성하세요";return;
 }
 savedInput=inputs();
 shown=manual?pay(h,fu[fi],!a.seat,a.ts,a.hon,a.sticks,0,a.kiri):a.solve();
 sound::last.clear();sound::resume=false;
 sound::result(shown,a,manual);
}
constexpr int ronColor=0xc1293e, tsumoColor=0x1856c9;
// Display order must never affect the winning tile, undo or Y meld input.
std::array<int,14> orderedRack(const Hand& hand){
 std::array<int,14> display{};
 const int n=int(hand.tiles.size());
 copy(hand.tiles.begin(),hand.tiles.end(),display.begin());
 const bool complete=n+3*int(hand.calls.size())==14;
 sort(display.begin(),display.begin()+n-int(complete),[](int left,int right){
  int l=norm(left),r=norm(right);
  return l==r?left<right:l<r;
 });
 return display;
}
S yakuValue(int value,bool multiple){
 if(language==1)return multiple?(value==2?"2x Yakuman":"Yakuman"):num(value)+" han";
 return multiple?(value==2?"2배역만":"역만"):num(value)+"판";
}
struct YakuGrid {
 int cols=1,tag=40,cell=384,stride=388;
 explicit YakuGrid(const Score& r){
  int longest=0;
  for(const auto& item:r.items){
   longest=max(longest,textWidth(localized(item.first)));
   tag=max(tag,textWidth(localized(yakuValue(item.second,r.multiple)))+14);
  }
  // Use the widest name and value across all pages, even if on different rows.
  const int need=longest+14+tag;
  if(r.items.size()>4&&need<=125)cols=3;
  else if(r.items.size()>1&&need<=190)cols=2;
  stride=388/cols;
  cell=stride-4;
 }
};
void top(){
 if(a.extra==3&&!a.calls.empty())a.extra=0;
 if(a.extra==2&&a.ts){a.ipp=false;if(none_of(a.calls.begin(),a.calls.end(),[](Group g){return g.k>=2;}))a.extra=0;}
 if(!current()){
  savedInput.clear();shown={};
  sound::result(shown,a,manual);
 }
 bool ready=!savedInput.empty();
 width=400;rect(0,0,400,240,bg);
 rect(0,0,400,28,ink);
 #ifdef __3DS__
 rounded(8,6,4,16,2,sound::ready?0x42d6a4:0xf04425);
#else
 rounded(8,6,4,16,2,amberLed);
#endif
 label(18,5,manual?"수동 계산":ready?"판정 결과":"패 입력",0xffffff);
 centered(159,5,105,language==1?localized(winds[a.wind])+" / "+localized(winds[a.seat]):winds[a.wind]+"장  "+winds[a.seat]+"가",0xffffff);
 rounded(266,3,58,22,10,ready?(a.ts?tsumoColor:ronColor):box);
 centered(266,5,58,ready?(a.ts?"쯔모":"론"):"대기",ready?0xffffff:ink);
 label(333,5,language==1?"H "+num(a.hon):num(a.hon)+"본장",0xffffff);
 int x=5;
 if(!manual){
 rect(0,28,400,42,rack);
 const int meldColors[]={0x006984,0x385497,0x604491,0x37465e};
 for(auto [t,k,r,called]:a.calls){
 int rc=r>=34?1+(r-34)/3:0;if(rc)r=34+(r-34)%3;
 rounded(x-2,29,79,56,6,meldColors[k]);
 if(k==2){
  // Four 24px faces at 17px intervals fit the 75px meld slot.
  for(int j=0;j<4;j++)tile(x+j*17,32,j>=4-rc?r:t);
 }else if(k==3){
 tile(x,32,37);tile(x+51,32,37);
 tile(x+13,32,r<0?t:r);tile(x+38,32,rc>=2?r:t);
 }else for(int j=0;j<3;j++)tile(x+j*25,32,r>=34&&(k?j>=3-rc:t+j==norm(r))?r:t+(k?0:j));
 if(!k&&called>=0)rounded(x+25*called+1,66,22,3,1,0xffd358);
 centered(x-2,68,79,modes[k+1],0xffffff);x+=81;}
 const auto display=orderedRack(a);
 const int slots=14-3*int(a.calls.size());
 for(int i=0;i<slots;i++,x+=27){
  bool last=i==slots-1;
  if(last){
   x+=10;
   rounded(x-3,28,32,42,6,0xf04425);
  }
  if(i<int(a.tiles.size()))tile(x,30,display[i],true);
  else if(last)rounded(x-1,30,28,38,5,0xffe4da);
  else{
   rounded(x,31,26,37,5,0x779aa9);
   rounded(x+1,32,24,35,4,0xd6e7ec);
  }
 }
 }else{scoreCell(8,44,188,62,num(h)+"판",accent,0xffffff,2);scoreCell(204,44,188,62,num(fu[fi])+"부",ink,rack,2);}
 int count=a.tiles.size()+3*a.calls.size();
 Score r=shown;
 if(!ready&&(manual||count==14)){
  rounded(8,135,384,68,10,box);
  centered(8,159,384," 론 또는  쯔모를 눌러 계산하세요",accent);
 }
 if(!manual&&count<14)r.names=num(count)+" / 14"+(hints?"   마지막 손패가 화료패":"");
 if(!manual&&!r.total)label(10,91,r.names);
 const YakuGrid grid(r);
 const int cap=2*grid.cols;
 const int pages=(int(r.items.size())+cap-1)/cap;
 if(pages<=1)detailPage=0;
 else {detailPage%=pages;label(126,5,num(detailPage+1)+"/"+num(pages),amberLed);}
 const int start=a.calls.empty()?74:86;
 for(int i=0;i<cap&&detailPage*cap+i<int(r.items.size());++i){
  const auto &[name,value]=r.items[detailPage*cap+i];
  const int left=8+(i%grid.cols)*grid.stride,y=start+i/grid.cols*25;
  const int divider=left+grid.cell-grid.tag;
  const int border=r.multiple?0x803813:accent;
  // A single outer outline and a straight divider share the same height.
  rounded(left,y,grid.cell,22,5,border);
  rounded(left+1,y+1,grid.cell-2,20,4,r.multiple?0xfff1cf:box);
  rounded(divider,y,grid.tag,22,5,border);
  rect(divider,y,6,22,border);
  label(left+7,y+2,name,ink,1,grid.cell-grid.tag-14);
  centered(divider,y+2,grid.tag,yakuValue(value,r.multiple),0xffffff);
 }
 int y0=135;
 if(r.total){
  rounded(6,y0,388,68,9,0);
  rect(176,143,1,52,0x637894);
  if(r.multiple)scoreCell(16,139,148,22,r.limit,amberLed,0);
  else{
   Row scoreRow({widest({num(r.han)+"판"}),widest({num(r.fu)+"부"})},148,44,14);
   scoreCell(16,139,scoreRow.w(0)-2,22,num(r.han)+"판",lime,0);
   scoreCell(18+scoreRow.x(1),139,scoreRow.w(1)-2,22,num(r.fu)+"부",ice,0);
  }
  if(!r.multiple)label(185,139,r.limit,amberLed);
  points(16,166,num(r.total),true);
  points(184,162,a.ts?(!a.seat?"각 "+num(r.child):"자 "+num(r.child)+" / 친 "+num(r.parent)):"론 "+num(r.total-a.sticks*1000));
  label(184,181,"공탁 "+num(a.sticks)+"개 포함",0xe6efff);
 }
 rect(0,207,400,33,0xe1ecf1);
 if(msg.size())label(8,211,msg,warm);
 else if(pages>1)label(10,211,"SELECT+R  다음 역 목록",accent);
 else if(panel)label(10,211," 이동      선택      닫기",accent);
 else if(manual||settings){
  label(10,211,"  돌아가기");
  for(int j=0;j<20;j++)for(int i=0;i<70;i++){
   const U* p=startRGB+3*(70*j+i);
   pixel(138+i,210+j,(p[0]<<16)|(p[1]<<8)|p[2]);
  }
  label(216,211,"종료");
 }
 else if(a.ind.empty()&&a.ura.empty()&&!hints)return;
 else if(a.ind.empty()&&a.ura.empty())label(8,213," 이동    입력    후로    상황역    취소",accent);
 else{
 label(8,213,"표시");x=42;for(int i:a.ind){tile(x,204,i);x+=25;}
 centered(169,213,30,"뒷");x=200;for(int i:a.ura){tile(x,204,i);x+=25;}
 label(334,213," 취소");
 }
}
int tx=-1,ty=-1;
bool button(int x,int y,int w,int ht,S s,bool on=false,bool selected=false){
 int r=min(13,ht/3),pad=selected?5:2;
 if(selected)rounded(x+2,y+2,w-4,ht-4,r,focus);
 bool ron=s==" 론"||s=="론",tsumo=s==" 쯔모"||s=="쯔모";
 int tone=ron?ronColor:tsumo?tsumoColor:accent;
 int pale=ron?0xffdce1:tsumo?0xd6e6ff:s=="초기화"?0xffdad2:box;
 rounded(x+pad,y+pad,w-2*pad,ht-2*pad,r-pad+2,on?tone:pale);
 S shownText=localized(s);
 if(language==1&&s=="더블리치"&&textWidth(shownText)>w-10)shownText="D. Riichi";
 if(language==2&&s=="더블리치"&&textWidth(shownText)>w-10)shownText="Wリーチ";
 if(language==1&&s=="밍깡 >")shownText="Kan >";
 if(language==1&&s=="도라표시 >")shownText="Dora >";
 if(language==1&&s=="뒷표시 >")shownText="Ura >";
 if(language&&(ron||tsumo)&&textWidth(shownText)>w-8)shownText=localized(ron?"론":"쯔모");
 int len=textWidth(shownText);
 label(x+max(2,(w-len)/2),y+(ht-18)/2,shownText,on?0xffffff:(ron||tsumo?tone:s=="초기화"?warm:ink),1,w-4);
 return tx>=x&&tx<x+w&&ty>=y&&ty<y+ht;
}

int tileId(int p){return p%10==9?34+p/10:p/10*9+p%10;}
void openPanel(int p){
 manual=settings=false;panel=panel==p?0:p;choice=0;msg="";
}
constexpr int pendingCount=3;
void convertTail(int start,int kind,int count,int called=-1){
 Hand b=a;
 int red=-1,redCount=0;
 for(auto it=b.tiles.end()-count;it!=b.tiles.end();++it)if(*it>=34){red=*it;++redCount;}
 if(redCount)red+=3*(redCount-1);
 b.tiles.resize(b.tiles.size()-count);
 if(kind>=2&&count==3){
  for(int t:b.tiles)if(norm(t)==start){msg="같은 패는 4장까지";return;}
  for(auto g:b.calls)if(g.k?g.t==start:start>=g.t&&start<=g.t+2){msg="같은 패는 4장까지";return;}
  if(find(b.ind.begin(),b.ind.end(),start)!=b.ind.end()||find(b.ura.begin(),b.ura.end(),start)!=b.ura.end()){msg="표시패 포함 4장 초과";return;}
 }
 b.calls.push_back({start,kind,red,called});
 if(!b.closed()){b.ipp=false;b.reach=0;}
 if(b.extra==3)b.extra=0;
 if(b.calls.size()>a.calls.size())sound::call(b.calls.back().k);
 hist.push_back(a);a=b;panel=mode=0;msg="";
}
// Rows are sequences containing the cursor. Columns select the claimed tile.
vector<int> chiRows;
int chiRed=-1;
bool chiTail=false;
void beginChi(int tileIndex,bool tail){
 int t=norm(tileIndex);
 if(t>=27){msg="수패를 선택하세요";return;}
 if(!tail&&(a.calls.size()>=4||a.tiles.size()+3*a.calls.size()>11)){
  msg="묶음을 넣을 공간이 부족합니다";return;
 }
 chiRows.clear();chiTail=tail;chiRed=tileIndex>=34?tileIndex:-1;
 if(tail){
  chiRows.push_back(t);choice=norm(a.tiles.back())-t;
  for(auto it=a.tiles.end()-3;it!=a.tiles.end();++it)if(*it>=34)chiRed=*it;
 }else{
  for(int s=max(t/9*9,t-2);s<=min(t,t/9*9+6);s++)chiRows.push_back(s);
  choice=t-chiRows.front();
 }
 panel=4;msg="";
}
void confirmChi(int i){
 if(i<0||i>=int(chiRows.size())*3)return;
 if(chiTail){convertTail(chiRows[i/3],0,3,i%3);return;}
 int old=mode;mode=1;size_t before=hist.size();
 put(chiRows[i/3],i%3,chiRed);mode=old;
 if(hist.size()!=before){panel=mode=0;a.extra=a.extra==3?0:a.extra;}
}
void smartY(){
 if(panel==1||panel==3||panel==4){panel=0;msg="";return;}
 int n=a.tiles.size();
 if(!panel&&!manual&&!settings&&!mode&&n>=3&&norm(a.tiles.back())==norm(tileId(cursor))){
  int v[]={norm(a.tiles[n-3]),norm(a.tiles[n-2]),norm(a.tiles[n-1])};
  sort(v,v+3);
  if(v[0]<27&&v[0]/9==v[2]/9&&v[1]==v[0]+1&&v[2]==v[0]+2){
   beginChi(v[0],true);return;
  }
  if(v[0]==v[2]){
   if(n>=4&&norm(a.tiles[n-4])==v[0]){convertTail(v[0],3,4);return;}
   openPanel(3);return;
  }
 }
 openPanel(1);
}
void selectItem(int i){
 if(panel==4){confirmChi(i);return;}
 if(panel==1&&i==0){beginChi(tileId(cursor),false);return;}
 msg="";
 if(panel==3){convertTail(norm(a.tiles.back()),i+pendingCount-2,pendingCount);return;}
 if(panel==1){
  int old=mode;mode=i+1;size_t n=hist.size();put(tileId(cursor));
  mode=old;
  if(n==hist.size()){if(msg.empty())msg="묶음을 넣을 공간이 부족합니다";return;}
  panel=mode=0;return;
 }
 if(i<=2){
  if(!a.closed()){msg="후로 후 리치 불가";return;}
  if(a.extra==3)a.extra=0;
  if(i==2){if(!a.reach)a.reach=1;a.ipp=!a.ipp;if(a.ipp&&a.extra==2)a.extra=0;}
  else{a.reach=a.reach==i+1?0:i+1;if(!a.reach)a.ipp=false;}
 }else if(i<=4){
  if(!a.calls.empty()){msg="천화와 지화는 첫 쯔모만 가능";return;}
  if(a.extra==3&&(!a.seat)==(i==3))a.extra=0;
  else{a.reach=0;a.ipp=false;a.ts=true;a.extra=3;a.seat=i==3?0:max(1,a.seat);}
 }else if(i<=8){
  int e=i<=6?1:2;bool ts=i==5||i==7;
  if(i==7&&none_of(a.calls.begin(),a.calls.end(),[](Group g){return g.k>=2;})){msg="먼저 깡을 입력하세요";return;}
  a.extra=(a.extra==e&&a.ts==ts)?0:e;a.ts=ts;
  if(e==2&&ts)a.ipp=false;
 }else if(i==9){a.extra=a.reach=0;a.ipp=false;}
 else if(i==10){{a.ts=!a.ts;a.extra=0;}a.extra=0;}
 else panel=0;
}
 
void movePad(int dx,int dy,bool accept){
 if(panel==4){
  int rows=int(chiRows.size());
  choice=3*((choice/3+rows+dy)%rows)+(choice%3+3+dx)%3;
  if(accept)confirmChi(choice);return;
 }
 if(panel){
  if(panel==3){
   int numOptions=6-pendingCount;
   choice=(choice+numOptions+(dx?dx:dy))%numOptions;
   if(accept)selectItem(choice);
   return;
  }
  int n=panel==1?4:12;
  choice=(choice+n+(dx?(choice%2?-1:1):2*dy))%n;
  if(accept)selectItem(choice);
 }else if(!manual&&!settings){
  int row=(cursor/10+dy+4)%4,cols=row==3?7:10;
  cursor=row*10+(min(cursor%10,cols-1)+dx+cols)%cols;
  if(accept)put(tileId(cursor));
 }
}
// One mirrored grid for all four-button rows. Keep the centre at x=160.
Row controlGrid(){
 int modeWidth=language==1?widest({"Ankan >","Hand >","Dora >"}):widest({"도라표시 >","손패 >"});
 int reachWidth=language==1?widest({"D. Riichi","No riichi"}):widest({"더블리치","리치 없음"});
 int outer=max({80,modeWidth+12,reachWidth+10});
 int inner=widest({" 쯔모","장풍 서","수동"})+8;
 outer=min(outer,160-inner);
 return Row({outer,160-outer,160-outer,outer},320,0,0);
}
Row panelGrid(){return Row({160,160});}
// Centre three equal 106px cells on the 320px lower screen.
Row reachGrid(){return Row({106,106,106},318);}
void popup(){
 if(panel==4){
  centered(0,5,320,"치  |  상대 패 선택",accent);
  int n=int(chiRows.size());
  for(int r=0;r<n;r++){
   int y=29+49*r+(3-n)*24;
   rounded(10,y,300,47,8,r==choice/3?accent:box);
   int rank=chiRows[r]%9+1;
   centered(10,y+14,86,num(rank)+"-"+num(rank+2),r==choice/3?0xffffff:ink);
   for(int j=0;j<3;j++){
    int x=96+j*70,t=chiRows[r]+j;
    if(tx>=x&&tx<x+70&&ty>=y&&ty<y+47){choice=3*r+j;msg="";}
    if(choice==3*r+j)rounded(x+9,y+2,52,43,7,0xffd358);
    tile(x+22,y+4,chiRed>=34&&norm(chiRed)==t?chiRed:t,true);
   }
  }
  if(!msg.empty())centered(0,176,320,msg,warm);
  if(button(8,196,152,42,language==1?" Cancel":" 취소")){panel=0;msg="";return;}
  if(button(160,196,152,42," 치",true))confirmChi(choice);
  return;
 }
 if(panel==3){
  label(16,12,"  같은 패 묶기     결정     취소",accent);
  for(int j=0;j<pendingCount;j++)tile(160-pendingCount*14+j*28,48,a.tiles[a.tiles.size()-pendingCount+j]);
  const int optionWidth=clamp(widest({"퐁","밍깡  (+1장)","안깡  (+1장)"})+112,208,296);
  for(int j=0;j<6-pendingCount;j++){
   int k=j+pendingCount-2;
   S option=modes[k+1]+(k>=2&&pendingCount==3?"  (+1장)":"");

   if(button((320-optionWidth)/2,95+j*46,optionWidth,44,option,choice==j)){selectItem(j);return;}
  }
  return;
 }
 bool meld=panel==1;
 label(8,6,meld?"  후로      입력     취소":"  상황역     전환     닫기",accent);
 S opts[]={"리치","더블리치","일발","천화","지화","해저모월","하저로어","영상개화","창깡","상황역 해제",a.ts?"쯔모":"론","완료"};
 bool active[]={a.reach==1,a.reach==2,a.ipp,a.extra==3&&!a.seat,a.extra==3&&a.seat!=0,a.extra==1&&a.ts,a.extra==1&&!a.ts,a.extra==2&&a.ts,a.extra==2&&!a.ts,false,false,false};
 if(meld){tile(146,40,tileId(cursor));centered(0,204,320," 이동      선택      닫기");}
 const Row row=panelGrid();
 for(int i=0;i<(meld?4:12);i++){
  int y=(meld?88:29)+i/2*(meld?52:35),ht=meld?52:35;
  bool tap=button(row.x(i%2),y,row.w(i%2),ht,meld?modes[i+1]:opts[i],!meld&&active[i],i==choice);
  if(tap){selectItem(i);return;}
 }
}
void conditions(){
 const int paper=bg,blue=accent,amber=0xffc554,white=box,navy=ink;
 rect(0,34,320,206,paper);
 auto tab=[&](int x,int y,int w,int ht,S s,int fill){
  rounded(x+2,y+2,w-4,ht-4,8,fill);

  int len=textWidth(localized(s));
  label(x+max(2,(w-len)/2),y+(ht-18)/2,s,fill==white||fill==amber?navy:0xffffff,1,w-4);
  return tx>=x&&tx<x+w&&ty>=y&&ty<y+ht;
 };
 const Row grid=controlGrid();
 centered(0,34,160,"연풍패 머리",navy);centered(160,34,160,"절상만관",navy);
 for(int i=0;i<2;i++){
  if(tab(grid.x(i),52,grid.w(i),27,i?"4부":"2부",a.doubleFu==bool(i)?amber:white))a.doubleFu=i;
  if(tab(grid.x(i+2),52,grid.w(i+2),27,i?"없음":"적용",a.kiri==!i?amber:white))a.kiri=!i;
 }
 centered(0,79,160,"장풍",navy);centered(160,79,160,"자풍",navy);
 for(int i=0;i<4;i++){
  if(tab(i*40,97,40,27,winds[i],a.wind==i?blue:white))a.wind=i;
  if(tab(160+i*40,97,40,27,winds[i],a.seat==i?blue:white)){
   if(a.seat!=i&&a.extra==3)a.extra=0;
   a.seat=i;
  }
 }
 const Row reachRow=reachGrid();
 for(int i=0;i<3;i++){
  if(tab(1+reachRow.x(i),124,reachRow.w(i),29,i==0?"없음":i==1?"리치":"더블리치",a.reach==i?amber:white)){
   if(i&&!a.closed()){msg="후로 후 리치 불가";return;}
   msg="";a.reach=i;if(!i)a.ipp=false;else if(a.extra==3)a.extra=0;
  }
 }
 auto counter=[&](int x,int y,S name,int &v){
  if(tab(x,y,36,29,"-",white))v=max(0,v-1);
  if(tab(x+124,y,36,29,"+",white))v=min(99,v+1);
  centered(x+36,y+5,88,localized(name)+" "+num(v),navy);
 };
 counter(0,153,"도라",a.addDora);
 if(tab(160,153,160,29," 상황역 "+num(int(a.ipp)+(a.extra!=0)),a.extra||a.ipp?blue:white))openPanel(2);
 counter(0,182,"본장",a.hon);counter(160,182,"공탁",a.sticks);
 if(tab(0,211,320,29,hints?"도움말 ON":"도움말 OFF",hints?blue:navy))hints=!hints;

}
void bottom(){
 width=320;rect(0,0,320,240,bg);if(panel){popup();return;}
 const Row tabs=controlGrid();
 if(button(tabs.x(0),0,tabs.w(0),34,"패 입력",!manual&&!settings)){manual=settings=false;msg="";}
 if(button(tabs.x(1),0,tabs.w(1),34,"조건",settings)){settings=true;manual=false;msg="";}
 if(button(tabs.x(2),0,tabs.w(2),34,"수동",manual)){manual=true;settings=false;msg="";}
 if(button(tabs.x(3),0,tabs.w(3),34,"초기화")){savedInput.clear();sound::cancel();a=Hand{};hist.clear();mode=0;msg="";h=3;fi=3;}
 if(!manual&&!settings){
 rect(0,35,320,160,rack);
 rect(288,35,32,120,0xfbd1bd);
 for(int row=1;row<4;row++)rect(0,35+40*row,320,1,0xa4bbb5);
 for(int i=0;i<37;i++){
 int pos=i<27?i/9*10+i%9:i<34?30+i-27:10*(i-34)+9;
 int x=pos%10*32,y=35+pos/10*40;
 if(pos==cursor){rounded(x+1,y,30,40,8,0xb92313);rounded(x+2,y+1,28,38,7,0xff701d);}
 tile(x+3,y,i,true);
 if(tx>=x&&tx<x+32&&ty>=y&&ty<y+40){cursor=pos;put(i);}
 }
 if(button(224,155,96,40," 취소"))undo();
 const Row& actions=tabs;
 if(button(actions.x(0),196,actions.w(0),44,modes[mode]+" >",true))mode=(mode+1)%7;
 if(button(actions.x(1),196,actions.w(1),44," 론",current()&&!a.ts))shoulder(false);
 if(button(actions.x(2),196,actions.w(2),44," 쯔모",current()&&a.ts))shoulder(true);
 if(button(actions.x(3),196,actions.w(3),44,!a.closed()?"후로":a.reach==2?"더블리치":a.reach?"리치 선언":"리치 없음",a.reach)&&a.closed()){if(a.extra==3)a.extra=0;a.reach=(a.reach+1)%3;if(!a.reach)a.ipp=false;}
 return;
 }
 if(settings){conditions();return;}
 const Row& manualRow=tabs;
 if(button(manualRow.x(0),36,manualRow.w(0),39,"자풍 "+winds[a.seat])){a.seat=(a.seat+1)%4;if(a.extra==3)a.extra=0;}
 if(button(manualRow.x(1),36,manualRow.w(1),39,"장풍 "+winds[a.wind]))a.wind=(a.wind+1)%4;
 if(button(manualRow.x(2),36,manualRow.w(2),39," 론",current()&&!a.ts))shoulder(false);
 if(button(manualRow.x(3),36,manualRow.w(3),39," 쯔모",current()&&a.ts))shoulder(true);
 auto step=[&](int y,S s,int&v,int lo,int hi){
 const int side=tabs.w(0),field=320-2*side;
 if(button(0,y,side,40,"-"))v=max(lo,v-1);
 if(y>=158)scoreCell(side+2,y+2,field-4,36,s,accent,0xffffff);else centered(side,y+11,field,s,accent);
 if(button(side+field,y,320-side-field,40,"+"))v=min(hi,v+1);
 };
 step(76,"본장   "+num(a.hon),a.hon,0,99);
 step(117,"공탁   "+num(a.sticks),a.sticks,0,99);
 if(manual){step(158,"판수   "+num(h),h,1,13);step(199,"부수   "+num(fu[fi]),fi,0,10);}

}
#ifdef __3DS__
int main(){
 gfxInitDefault();
 a=Hand{};savedInput.clear();hist.clear();manual=settings=false;mode=panel=0;msg="";
 sound::init();
 while(aptMainLoop()){
 hidScanInput();auto k=hidKeysDown();
 static int repeat=0,previous=0;
 circlePosition cp;hidCircleRead(&cp);
 int direction=0;
 if(abs(cp.dx)>45||abs(cp.dy)>45){if(abs(cp.dx)>=abs(cp.dy))direction=cp.dx>0?KEY_DRIGHT:KEY_DLEFT;else direction=cp.dy>0?KEY_DUP:KEY_DDOWN;}
 if(direction!=previous){repeat=0;previous=direction;if(direction)k|=direction;}else if(direction){++repeat;if(repeat>=18&&(repeat-18)%5==0)k|=direction;}
 if(k&KEY_START)break;
 if(k&KEY_SELECT) sound::effect(1);
 else if(k&KEY_B) sound::effect(2);
 else if(k&(KEY_L|KEY_R)) sound::effect(5);
 else if(k&(KEY_A|KEY_TOUCH)) sound::effect(4);
 else if(k&(KEY_DUP|KEY_DDOWN|KEY_DLEFT|KEY_DRIGHT)) sound::effect(3);
 static bool selectUsed=false;
 if(k&KEY_SELECT)selectUsed=false;
 if((k&KEY_R)&&(hidKeysHeld()&KEY_SELECT)){detailPage++;selectUsed=true;k&=~KEY_R;}
 if((hidKeysUp()&KEY_SELECT)&&!selectUsed)language=(language+1)%3;
 if(k&KEY_L)shoulder(false);else if(k&KEY_R)shoulder(true);
 if(k&KEY_X)openPanel(2);
 else if(k&KEY_Y)smartY();
 else if(k&KEY_B){msg="";if(panel)panel=0;else if(settings||manual)settings=manual=false;else undo();}
 else movePad(bool(k&KEY_DRIGHT)-bool(k&KEY_DLEFT),bool(k&KEY_DDOWN)-bool(k&KEY_DUP),k&KEY_A);
 tx=ty=-1;
 if(k&KEY_TOUCH){touchPosition p;hidTouchRead(&p);tx=p.px;ty=p.py;}
 buf=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,NULL,NULL);bottom();
 buf=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,NULL,NULL);top();
 sound::tick();
 gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();
 }
 sound::close();
 gfxExit();
}
#endif

