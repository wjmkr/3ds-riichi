#include "paint.hpp"
#include "table.hpp"
#include "wireless.hpp"
namespace play {
using namespace table;
Game game;
View v;
int selected=0,action=0,menu=0;
bool inRoom=false,host=false,solo=false,declaring=false;
S message;
S tr(S ko,S en,S ja){return language==0?ko:language==1?en:ja;}
S wind(int p){return tr("동남서북", "ESWN","東南西北").substr(p*(language==1?1:3),language==1?1:3);}
S rankName(int t){
 int x=norm(t);
 if(x<27)return to_string(t>=34?0:x%9+1)+S(1,"mps"[x/9]);
 if(x<31)return wind(x-27);
 return x==31?tr("백","White","白"):x==32?tr("발","Green","發"):tr("중","Red","中");
}
S caption(int k){
 switch(k){
 case Reach:return tr("리치","Riichi","リーチ");
 case Win:return tr("쯔모","Tsumo","ツモ");
 case Ron:return tr("론","Ron","ロン");
 case Pass:return tr("패스","Pass","パス");
 case Chi:return tr("치","Chi","チー");
 case Pon:return tr("퐁","Pon","ポン");
 case Kan:return tr("대명깡","Open kan","大明槓");
 case Ankan:return tr("안깡","Ankan","暗槓");
 case AddKan:return tr("가깡","Add kan","加槓");
 default:return tr("버리기","Discard","打牌");
 }
}
S roundName(int k){
 S n=to_string(k%4+1);
 return (k<4?tr("동","East ","東"):tr("남","South ","南"))+n+tr("국","","局");
}
S overtime(){return tr("연장전","Overtime","延長戦");}
S honbaName(int n){return to_string(n)+tr("본장"," honba","本場");}
S handName(){return (v.kyoku>=4?overtime()+"  ":"")+roundName(v.kyoku)+"   "+honbaName(v.honba);}
S tableName(){
 S shortRound=wind(v.kyoku/4)+to_string(v.kyoku%4+1);
 S title=(language==1?shortRound:roundName(v.kyoku))+" "+honbaName(v.honba);
 return textWidth(title)<=90?title:shortRound+" "+honbaName(v.honba);
}
S person(int p){return wind(v.seatWind(p))+"  "+(p==v.seat?tr("나","You","自分"):(v.humans&(1<<p))?"P"+to_string(p+1):"CPU");}
void chip(int x,int y,int w,int h,S t,bool on){
 rounded(x+2,y+2,w-4,h-4,7,on?accent:box);centered(x,y+(h-18)/2,w,t,on?0xffffff:ink);
}
void small(int x,int y,int t){drawFace(x,y,t,14,21,38*(864+1014));}
// DS-Digital italic masks shared with the calculator, 10 x 15 pixels per digit.
void scoreDigits(int x,int y,int w,S digits,int color){
 int n=int(digits.size());
 if(!n)return;
 int step=min(11,w/n);
 int start=x+(w-step*n+1)/2;
 for(int k=0;k<n;k++){
  int left=start+k*step;
  char c=digits[k];
  if(c=='+'||c=='-'){
   rect(left+1,y+7,step-3,2,color);
   if(c=='+')rect(left+(step-2)/2,y+4,2,8,color);
   continue;
  }
  const U *mask=payDigits[c-'0'];
  for(int j=0;j<15;j++)for(int i=0;i<step-1;i++){
   int alpha=mask[10*j+((2*i+1)*5)/(step-1)];
   U* dst=buf+3*((left+i)*240+239-y-j);
   for(int ch=0;ch<3;ch++)dst[ch]=(dst[ch]*(255-alpha)+((color>>(8*ch))&255)*alpha+127)/255;
  }
 }
}
void scoreLine(int y,S text,S digits,int color){
 int w=11*int(digits.size()),left=(320-textWidth(text)-12-w)/2;
 label(left,y,text,color);
 scoreDigits(left+textWidth(text)+12,y+1,w,digits,color);
}
#include "desk.hpp"
void upper(){
 width=400;rect(0,0,400,240,0x093b38);
 if(!inRoom||v.stage==Lobby){
  centered(0,27,400,"R I I C H I    /    L O C A L",0x9ce9cc);
  for(int i=0;i<3;i++)tile(153+i*34,63,31+i,true);
  rounded(146,115,108,9,4,0xfff9e7);rounded(196,116,8,7,3,0xb22424);
  if(!inRoom)centered(0,162,400,menu==0?tr("1인 모드  /  나 + CPU 3명","Solo  /  You + 3 CPUs","1人モード  /  自分 + CPU 3人"):tr("로컬 통신  /  4인 마작","Local wireless  /  Four players","ローカル通信  /  四人麻雀"),0xffffff);
  else for(int p=0;p<4;p++)centered(100*p,163,100,person(p),0xffffff);
  centered(0,208,400,message.empty()?"SELECT   KR / EN / JP":message,0xffda80);return;
 }
 desk::draw();
}
bool allowed(int k,int arg=0){
 for(int i=0;i<v.count;i++)if(v.moves[i].type==k&&v.moves[i].arg==arg)return true;
 return false;
}
vector<Move> options(){
 vector<Move> list;
 if(v.stage==Play&&v.actor==v.seat){
  list.push_back({Drop,0});
  if(declaring){list.push_back({Pass,0});return list;}
  bool reach=false;
  for(int i=0;i<v.count;i++){
   auto m=v.moves[i];if(m.type==Reach)reach=true;else if(m.type!=Drop)list.push_back(m);
  }
  if(reach)list.push_back({Reach,0});
 }else if(v.stage==Claim)for(int i=0;i<v.count;i++)list.push_back(v.moves[i]);
 return list;
}
// Use the same geometry for the visible tiles and their touch targets.
struct HandRow {
 int count,gap,left;
 explicit HandRow(const View& state):count(state.n){
  bool drew=state.stage==Play&&state.actor==state.seat&&state.event!=Chi&&state.event!=Pon;
  gap=drew?6:0;
  left=(320-22*count-gap)/2;
 }
 int x(int i)const{return left+22*i+(i==count-1?gap:0);}
 int hit(int px,int py)const{
  if(py>=52&&py<134)for(int i=0;i<count;i++)
   if(px>=x(i)&&px<x(i)+22)return i;
  return -1;
 }
};
void lower(){
 width=320;rect(0,0,320,240,bg);
 if(!inRoom){
  S choices[]={tr("1인 모드","Single player","1人モード"),tr("방 만들기","Host room","部屋を作る"),tr("방 찾기","Join nearby","部屋を探す")};
  for(int i=0;i<3;i++)chip(25,18+60*i,270,54,choices[i],menu==i);
  centered(16,208,127,"    OK",accent);startButton(156,208);label(230,208,"EXIT",accent);return;
 }
 if(v.stage==End){
  centered(0,6,320,handName(),accent);
  if(v.winner<4){
   scoreLine(32,person(v.winner)+"  "+caption(v.method),"+"+to_string(v.gain),ink);
   centered(0,56,320,to_string(v.han)+tr("판"," han","翻")+"   "+to_string(v.fu)+tr("부"," fu","符"),ink);
  }else centered(0,42,320,tr("유국","Draw","流局")+"   "+((v.tenpai&(1<<v.seat))?tr("텐파이","Tenpai","聴牌"):tr("노텐","Noten","ノーテン")),ink);
  bool south=v.enteringSouth();
  S info=tr("대국 종료","Game over","対局終了");
  if(!v.over){
   S prefix=south?overtime()+"  ":v.repeat?tr("친 연장  ","Dealer repeats  ","連荘  "):"";
   info=prefix+roundName(v.nextKyoku())+"  "+honbaName(v.nextHonba());
  }
  rounded(12,82,296,59,8,south?0x103e3d:box);
  centered(12,89,296,info,south?0xffd779:accent);
  scoreLine(114,tr("1위  ","1st  ","1位  ")+person(v.leader()),to_string(v.points[v.leader()]),south?0xffffff:ink);
  S next=v.over?tr("새 대국","New game","新規対局"):tr("다음 국","Next hand","次局");
  chip(16,148,288,50,host?"  "+next:tr("방장 대기","Waiting for host","親機を待つ"),host);
  centered(0,207,320,tr("  나가기","  Leave","  戻る"));return;
 }
 if(v.stage==Lobby){
  centered(0,23,320,tr("대기실","Lobby","待機室"),accent);
  centered(0,75,320,tr("빈자리는 CPU가 참여","CPU fills empty seats","空席はCPU"),ink);
  chip(16,130,288,55,host?tr("시작","Start","開始"):tr("방장 대기","Waiting for host","親機を待つ"),host);
  centered(0,203,320,tr("  나가기","  Leave","  戻る"));return;
 }
 bool mine=v.actor==v.seat;
 auto list=options();
 bool chiMenu=!list.empty()&&list.front().type==Chi;
 bool previewChi=chiMenu&&action<int(list.size())&&list[action].type==Chi;
 bool used[14]{};
 if(previewChi){
  int start=list[action].arg;
  for(int t=start;t<start+3;t++)if(t!=norm(v.last)){
   for(int i=0;i<v.n;i++)if(norm(v.hand[i])==t){used[i]=true;break;}
  }
 }
 rect(0,0,320,41,ink);
 if(!v.rob)centered(0,11,134,(v.kyoku>=4?tr("연장전 ","OT ","延長戦 "):"")+tableName(),0xffd779);
 if(v.rob){tile(8,2,v.last);label(42,11,wind(v.seatWind(v.from))+"  "+rankName(v.last),0xffffff);}
 centered(v.stage==Claim?100:134,11,v.stage==Claim?220:186,declaring?tr("리치할 패 선택","Riichi discard","リーチ打牌"):mine?tr("내 차례","Your turn","自分の手番"):tr("대기","Waiting","待機"),0xffffff);
 HandRow row(v);
 rounded(0,52,320,82,8,0x114b48);
 for(int i=0;i<v.n;i++){
  int x=row.x(i);
  bool marked=used[i]||(i==selected&&mine&&v.stage==Play);
  int tone=used[i]?0xffd358:focus;
  if(marked)rounded(x,65,22,56,5,tone);
  drawFace(x,79,v.hand[i],21,28,38*(864+1014+294));
  if(declaring&&allowed(Reach,i))rect(x+2,124,17,4,0x9ce9cc);
 }
 if(list.empty()){centered(0,166,320,person(v.actor),accent);}
 else for(int i=0;i<int(list.size());i++){
  auto m=list[i];S t=caption(m.type);
  if(m.type==Chi)t+=" "+to_string(m.arg%9+1)+"-"+to_string(m.arg%9+3);
  if(m.type==Ankan||m.type==AddKan)t+=" "+rankName(m.arg);
  if(declaring)t=i?tr("취소","Cancel","取消"):caption(Reach);
  int cols=list.size()>3?3:int(list.size()),w=318/cols;
  chip(1+i%cols*w,146+i/cols*34,w,34,t,i==action);
 }
 centered(0,218,320,message.empty()?(chiMenu?" "+caption(Chi)+"         OK":"    /   |   OK  |   BACK"):message,warm);
}
}
#ifdef __3DS__
namespace play {
void reset(){
 radio::leave();game=Game{};v=View{};inRoom=host=solo=declaring=false;action=selected=0;message="";
}
void start(){
 if(!solo&&!(radio::mask&14)){message=tr("한 명 더 필요","Need another player","参加者待ち");return;}
 if(!solo&&game.s.stage==Lobby&&R_FAILED(udsSetNewConnectionsBlocked(true,true,false))){message="UDS: LOCK ERROR";return;}

 game.start(unsigned(svcGetSystemTick()^osGetTime()),solo?1:radio::mask);
 v=game.view(0);message="";
}
void input(u32 k){
 int x=-1,y=-1;
 if(k&KEY_TOUCH){touchPosition t;hidTouchRead(&t);x=t.px;y=t.py;}
 if(k&KEY_SELECT){language=(language+1)%3;message="";}
 bool ok=k&KEY_A;
 if(!inRoom){
  if(k&KEY_DOWN)menu=(menu+1)%3;
  if(k&KEY_UP)menu=(menu+2)%3;
  if(x>=25&&x<295&&y>=18&&y<198&&(y-18)%60<54){menu=(y-18)/60;ok=true;}
  if(ok){
   host=menu!=2;solo=menu==0;
   if(!solo&&!radio::openRoom(host)){
    char tmp[40];snprintf(tmp,sizeof tmp,"UDS %08lX",(unsigned long)radio::error);
    message=radio::error?S(tmp):tr("방 없음","No room found","部屋なし");return;
   }
   inRoom=true;message="";v=View{};game=Game{};
   if(solo)start();
  }
  return;
 }
 if(v.stage==Lobby||v.stage==End){
  if(k&KEY_B){reset();return;}
  int top=v.stage==End?148:130;
  if(host&&(ok||(x>=16&&x<304&&y>=top&&y<top+(v.stage==End?50:55))))start();
  return;
 }
 if(v.actor!=v.seat||radio::pending.move.type)return;
 auto list=options();int count=list.size();if(!count)return;
 if(k&KEY_B){declaring=false;action=0;message="";return;}
 if(list.front().type==Chi){
  if(k&KEY_Y){action=(action+1)%count;if(list[action].type!=Chi)action=0;return;}
  if(k&KEY_LEFT)action=(action+count-1)%count;
  if(k&KEY_RIGHT)action=(action+1)%count;
 }else if(v.n){
  if(k&KEY_LEFT)selected=(selected+v.n-1)%v.n;
  if(k&KEY_RIGHT)selected=(selected+1)%v.n;
  int i=HandRow(v).hit(x,y);
  if(i>=0&&v.stage==Play){selected=i;action=0;message="";}
 }
 if(k&KEY_L)action=(action+count-1)%count;
 if(k&KEY_R)action=(action+1)%count;
 int cols=min(3,count),w=318/cols;
 if(y>=146&&y<214&&x>=1&&x<1+w*cols){
  int i=(y-146)/34*cols+(x-1)/w;if(i<count){action=i;ok=true;}
 }
 if(!ok)return;
 Move m=list[action%count];
 if(m.type==Reach){declaring=true;action=0;return;}
 if(declaring&&m.type==Pass){declaring=false;action=0;return;}
 if(m.type==Drop)m={Byte(declaring?Reach:Drop),Byte(selected)};
 if(!allowed(m.type,m.arg)){message=tr("다른 패 선택","Choose another tile","別の牌を選択");return;}
 Order cmd{0x524d0101,v.round,v.rev,m,0};
 if(host)game.act(0,cmd);else radio::pending=cmd;
 action=0;declaring=false;message="";
}
}
int main(){
 using namespace play;
 gfxInitDefault();sound::init();language=0;
 unsigned lastRev=0,lastRound=0;int delay=0;
 while(aptMainLoop()){
  hidScanInput();u32 k=hidKeysDown();
  if(k&KEY_START)break;
  if(inRoom&&!solo&&!radio::poll(game,v)){reset();message="UDS: DISCONNECTED";}
  if(host&&inRoom){
   if((game.s.stage==Play||game.s.stage==Claim)&&!(game.s.humans&(1<<game.s.actor))){
    if(++delay>=38){game.act(game.s.actor,game.order(game.cpu()));delay=0;}
   }else delay=0;
   v=game.view(0);
  }
  if(lastRev!=v.rev||lastRound!=v.round){
   lastRound=v.round;lastRev=v.rev;selected=max(0,int(v.n)-1);action=0;declaring=false;message="";
   if(v.event==Chi||v.event==Pon||v.event>=Kan)sound::call(v.event==Chi?0:v.event==Pon?1:2);
   else if(v.event==Reach)sound::queue.push_back(sound::Reach);
   else if(v.event==Win||v.event==Ron)sound::queue.push_back(v.event==Win?sound::Tsumo:sound::Ron);
   else if(v.event==Drop)sound::effect(4);
  }
  input(k);
  buf=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,NULL,NULL);upper();
  buf=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,NULL,NULL);lower();
  sound::tick();gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();
 }
 radio::leave();sound::close();gfxExit();return 0;
}
#endif
