#include "main.cpp"
#include <cassert>
U screen[400*240*3];
int main(){
 assert(pay(3,40,false,false).total==5200);
 assert(pay(4,30,true,false).total==11600);
 assert(pay(3,30,false,true,1,1).total==5300);
 assert(pay(5,30,true,true).total==12000);
 a.tiles={0,8,9,17,18,26,27,28,29,30,31,32,33,33};
 assert(a.solve().total==64000);
 a.tiles={0,0,2,2,9,9,12,12,22,22,27,27,31,31};
 assert(a.solve().total==1600);
 a.tiles={0,1,2,12,13,14,21,22,23,27,27,5,6,7};
 a.ind={0};assert(a.solve().total==0);
 a.tiles[9]=a.tiles[10]=29;a.ind.clear();
 assert(a.solve().total==1000);
 a.ts=true;assert(a.solve().total==1500);
 a.reach=1;assert(a.solve().total==2700);
 buf=screen;
 FILE *fp=fopen("/tmp/frame","wb");
 top();fwrite(buf,1,400*240*3,fp);
 bottom();fwrite(buf,1,320*240*3,fp);fclose(fp);
 a={};a.calls={{31,1}};a.tiles={0,1,2,12,13,14,21,22,23,29,29};
 assert(a.solve().total==1000);
 a={};cursor=0;
 movePad(-1,0,true);assert(a.tiles.back()==34);undo();
 movePad(0,-1,false);assert(cursor==36);
 movePad(0,1,false);assert(cursor==6);
 for(int i=0;i<4;i++){
  cursor=6;
  a={};openPanel(1);movePad(i%2,0,false);movePad(0,i/2,true);
  if(i==0){assert(panel==4);selectItem(6);}
  assert(!panel&&a.calls[0].k==i&&a.calls[0].t==6);
 }
 a={};a.tiles={0,1,2,12,13,14,21,22,23,29,29,5,6,7};
 openPanel(2);selectItem(3);assert(a.solve().total==48000);
 selectItem(4);assert(a.solve().total==32000);
 selectItem(1);selectItem(2);assert(a.solve().han==5);
 selectItem(6);assert(!a.ts&&a.solve().names.find("하저로어")!=string::npos);
 selectItem(9);assert(a.solve().han==1);
 fp=fopen("/tmp/pads","wb");
 for(int p:{0,1,2}){panel=p;bottom();fwrite(buf,1,320*240*3,fp);}fclose(fp);
 panel=mode=0; a={};cursor=6;
 for(int i:{1,4,5,6})put(i);
 smartY();assert(panel==4);selectItem(2);assert(!panel&&a.calls.size()==1&&a.calls[0].t==4&&a.tiles.size()==1);
 undo();assert(a.tiles.size()==4&&a.calls.empty());
 a={};for(int i:{34,5,6})put(i);
 smartY();selectItem(0);assert(a.calls[0].red==34);put(34);assert(a.tiles.size()==1&&a.tiles.back()==34);
 a={};cursor=4;for(int i=0;i<3;i++)put(4);
 smartY();assert(panel==3);
 fp=fopen("/tmp/triple","wb");bottom();fwrite(buf,1,320*240*3,fp);fclose(fp);
 for(int k=1;k<=3;k++){
  if(!panel)smartY();
  selectItem(k-1);assert(a.calls.size()==1&&a.calls[0].k==k&&a.tiles.empty());undo();
 }
 put(4);smartY();assert(!panel&&a.calls.size()==1&&a.closed());assert(a.calls[0].k==3&&a.tiles.empty());
 undo();assert(a.tiles.size()==4&&a.calls.empty());
 a={};a.tiles={7,8,9};cursor=10;smartY();assert(panel==1&&a.calls.empty());
 assert(pay(4,30,false,false,0,0,0,true).total==8000);
 assert(pay(3,60,true,false,0,0,0,true).total==12000);
 a={};a.seat=0;a.reach=1;a.tiles={0,0,0,1,2,3,9,10,11,27,27,21,22,23};
 assert(a.solve().fu==40);a.doubleFu=true;assert(a.solve().fu==50);
 a.addDora=2;assert(a.solve().han==3);
 panel=0;settings=true;
 auto tap=[](int x,int y){tx=x;ty=y;bottom();tx=ty=-1;};
 tap(22,62);assert(!a.doubleFu);tap(200,62);assert(a.kiri);
 tap(295,108);assert(a.seat==3);tap(260,140);assert(a.reach==2);
 tap(300,228);assert(!hints&&a.tiles.size()==14);
 a.ts=false;a.extra=1;shoulder(false);assert(!a.ts&&a.extra==1);
 shoulder(true);assert(a.ts&&!a.extra);
 a.extra=3;shoulder(true);assert(a.ts&&a.extra==3);
 shoulder(false);assert(!a.ts&&!a.extra);
 tap(30,15);tap(195,214);assert(a.ts);tap(123,214);assert(!a.ts);
 assert(pay(4,30,false,false,0,0,0,true).limit=="만관");
 assert(pay(6,30,false,false).limit=="하네만");
 assert(pay(8,30,false,false).limit=="배만");
 assert(pay(11,30,false,false).limit=="삼배만");
 assert(pay(13,30,false,false).limit=="헤아림 역만");
 assert(pay(26,0,false,false,0,0,2).limit=="2배역만");
 sound::cancel();manual=settings=false;panel=mode=0;
 a={};a.tiles={4,5,6};cursor=6;smartY();assert(sound::queue.empty());selectItem(2);
 assert(sound::queue==vector<sound::Cue>{sound::Chi});
 for(int k=1;k<=3;k++){
  sound::cancel();a={};mode=k+1;put(27);
  assert(sound::queue.size()==1&&sound::queue.front()==(k==1?sound::Pon:sound::Kan));
  put(27);assert(sound::queue.size()==1);
 }
 sound::cancel();a={};mode=0;
 a.tiles={0,1,2,9,10,11,18,19,20,22,22,5,6};
 top();assert(sound::queue.empty());put(7);top();top();assert(!current()&&!shown.total&&sound::queue.empty());shoulder(false);top();assert(shown.total>0);
 assert(sound::queue.front()==sound::Ron&&sound::queue.size()==3);
 sound::queue.clear();a.hon++;top();assert(!current()&&!shown.total&&sound::queue.empty());
 shoulder(true);top();top();assert(sound::queue.front()==sound::Tsumo&&sound::queue.size()==4);
 sound::cancel();manual=true;top();assert(sound::queue.empty());

 sound::cancel();manual=false;a={};a.reach=1;top();top();
 assert(sound::queue==vector<int>{sound::Reach});
 a.reach=2;top();assert(sound::queue==vector<int>{sound::DoubleReach});
 a.tiles={0,1,2,9,10,11,18,19,20,22,22,5,6,7};a.ts=true;shoulder(true);top();
 assert(sound::queue.front()==sound::Tsumo&&sound::queue[1]==sound::lookup("멘젠쯔모")&&sound::queue[2]==sound::lookup("핑후")&&sound::queue[3]==sound::DoubleReach&&sound::queue[4]==sound::lookup("삼색동순"));
 assert(sound::queue.back()==sound::lookup("하네만"));
 a={};a.ts=true;a.tiles={31,31,31,32,32,32,33,33,33,27,27,27,28,28};
 sound::cancel();shoulder(true);top();top();assert(sound::queue.size()==5&&sound::queue.back()==sound::lookup("더블역만"));

 manual=true;top();assert(!shown.total);tap(232,50);top();assert(shown.total>0&&sound::queue.empty());
 tap(285,175);top();assert(!shown.total);
 manual=false;top();assert(!shown.total);tap(200,218);top();assert(shown.total==128000);
 auto checkDouble=[](Hand b,int mult,int clips){
  sound::cancel();auto r=b.solve();assert(r.multiple==mult);
  sound::result(r,b,false);
  assert(count(sound::queue.begin(),sound::queue.end(),sound::lookup("더블역만"))==clips);
  if(!clips)assert(sound::queue.back()==sound::lookup("역만"));
 };
 a={};a.tiles={0,0,0,1,2,3,4,5,6,7,8,8,8,4};checkDouble(a,2,1);
 swap(a.tiles[3],a.tiles.back());checkDouble(a,1,0);
 a.tiles={0,8,9,17,18,26,27,28,29,30,31,32,33,33};checkDouble(a,2,1);
 swap(a.tiles[0],a.tiles.back());checkDouble(a,1,0);
 a.tiles={0,0,0,10,10,10,20,20,20,32,32,32,6,6};checkDouble(a,2,1);
 swap(a.tiles[0],a.tiles.back());a.ts=true;checkDouble(a,1,0);
 a={};a.calls={{27,1}};a.tiles={28,28,28,29,29,29,30,30,30,4,4};checkDouble(a,2,1);
 a.calls={{31,1}};a.tiles={32,32,32,33,33,33,27,27,27,28,28};checkDouble(a,2,0);
 a={};a.tiles={27,27,27,28,28,28,29,29,29,30,30,30,31,31};checkDouble(a,5,2);

 // v0.37: red fives share the physical four-copy limit with normal fives.
 a={}; mode=panel=0; for(int i=0;i<4;i++)put(34);
 assert(a.tiles.size()==4); put(34); put(4); assert(a.tiles.size()==4);
 a={}; put(4);for(int i=0;i<4;i++)put(34);assert(a.tiles.size()==4);
 a={}; assert(a.tiles.empty()&&a.calls.empty());
 for(language=0;language<3;language++){
   assert(!localized("패 입력").empty());
   buf=screen; top(); bottom();
 }
 language=1;assert(localized("패 입력")=="Tiles");
 language=2;assert(localized("패 입력")=="牌入力");
 language=0;

 for(language=0;language<3;language++){
  a={};panel=mode=0;manual=settings=false;tx=ty=-1;
  a.reach=2;a.hon=a.sticks=a.addDora=99;
  for(mode=0;mode<7;mode++)bottom();
  mode=0;settings=true;bottom();settings=false;manual=true;bottom();top();manual=false;
  for(int k=1;k<=4;k++)assert(textWidth(localized(modes[k]))<=79);
  tap(0,35);tap(31,74);assert(a.tiles==vector<int>({0,0}));
 }
 language=0;

 // v0.39: only sort the display, including before the winning slot fills.
 a={};hist.clear();mode=panel=0;manual=settings=false;
 for(int t:{33,35,27,36,34,4,13,22,31,32,9,18,0})put(t);
 auto before=a.tiles;
 auto rackView=orderedRack(a);
 assert((rackView==std::array<int,14>{0,4,34,9,13,35,18,22,36,27,31,32,33,0}));
 put(1);top();assert(orderedRack(a)[13]==1&&a.tiles.back()==1);
 undo();assert(a.tiles==before);assert(orderedRack(a)==rackView);
 a={};hist.clear();cursor=6;for(int t:{30,6,4,5})put(t);
 cursor=5;top();smartY();selectItem(1);assert(a.calls.size()==1&&a.calls[0].t==4);
 assert(a.tiles==vector<int>{30});
 for(int t:{29,28,27,22,21,20,19,18,9,0})put(t);
 assert(orderedRack(a)[10]==0&&orderedRack(a)[0]==9);
 top();undo();assert(a.tiles.back()==9&&orderedRack(a)[0]==9);

 language=1;
 assert(textWidth("iii")<textWidth("WWW"));
 assert(textWidth(" Tsumo")<=69);
 assert(textWidth("D. Riichi")<=76);
 assert(textWidth("Double wind")<150);
 assert(textWidth("Dora 99")<=88);
 for(int c=32;c<=126;c++){
  const auto& g=latin[c-32];
  assert(g.advance>0&&g.w*g.h<=256&&g.top>=0&&g.top+g.h<=18);
 }
 language=0;assert(textWidth("iii")==24);
 language=2;assert(textWidth("WWW")==24);
 language=0;

 for(language=0;language<3;language++){
  a={};manual=settings=false;mode=panel=0;hist.clear();
  Row tabs=controlGrid();
  assert(tabs.x(0)==0&&tabs.x(4)==320);
  assert(tabs.x(2)==160&&tabs.w(0)==tabs.w(3)&&tabs.w(1)==tabs.w(2));
  assert(tabs.w(2)>=widest({" 쯔모"})+8);
  Row grid=panelGrid();
  assert(grid.x(1)==160&&grid.w(0)==grid.w(1));
  panel=2;tap(159,45);assert(a.reach==1);
  tap(160,45);assert(a.reach==2);
  for(int i=0;i<6;i++){
   a={};panel=2;choice=0;
   tap(grid.x(1)-1,45+35*i);
   assert(panel==2);
   panel=2;tap(grid.x(1),45+35*i);
   if(i==5)assert(panel==0);
  }
  panel=0;a={};manual=settings=false;
  for(int i=0;i<4;i++)assert(tabs.w(i)>=40);
  tap(tabs.x(1),15);assert(settings&&!manual);
  Row choices=reachGrid();
  for(int i=0;i<3;i++)assert(choices.w(i)==106);
  assert(widest({"없음","리치","더블리치"})<=98);
  for(int x:{1,106,107,212,213,318}){
   tap(x,135);assert(a.reach==(x-1)/106);
  }
  tap(tabs.x(2),15);assert(manual&&!settings);
  tap(tabs.x(1)-1,15);assert(!manual&&!settings);
  a.tiles={0,1,2,9,10,11,18,19,20,22,22,5,6,7};
  shoulder(true);top();detailPage++;top();assert(shown.total>0);
 }
 language=0;

 for(language=0;language<3;language++){
  const S names[]={"도라","Dora","ドラ"};
  assert(localized("도라")==names[language]);
  for(bool limit:{false,true}){
   Score sample;sample.multiple=limit?3:0;
   for(const auto& word:translations){
    S key=word.ko;
    if(key=="국사무쌍 13면대기"||key=="순정구련보등"||key=="스안커 단기"||
       key=="삼색동순"||key=="멘젠쯔모"||key=="도라"||key=="더블리치")
      sample.items.emplace_back(key,limit?2:123);
   }
   for(;!sample.items.empty();sample.items.pop_back()){
    YakuGrid g(sample);
    assert((g.cols-1)*g.stride+g.cell<=384);
    for(const auto& item:sample.items){
     assert(textWidth(localized(item.first))<=g.cell-g.tag-14);
     assert(textWidth(localized(yakuValue(item.second,limit)))<=g.tag-14);
    }
   }
  }
  a={};manual=false;settings=true;panel=0;
  tap(145,165);assert(a.addDora==1);tap(15,165);assert(a.addDora==0);
 }
 language=0;
 for(int suit=0;suit<3;suit++)for(int rank=0;rank<9;rank++){
  a={};hist.clear();mode=panel=0;cursor=suit*10+rank;smartY();selectItem(0);
  assert(panel==4&&int(chiRows.size())==min({rank+1,9-rank,3}));
  for(int row:chiRows)assert(row/9==suit&&row%9<=6&&row<=suit*9+rank&&row+2>=suit*9+rank);
  movePad(1,1,true);assert(a.calls.size()==1&&a.calls[0].called==choice%3);
  undo();assert(a.calls.empty());
 }
 a={};cursor=9;smartY();selectItem(0);selectItem(4);
 assert(a.calls[0].t==3&&a.calls[0].called==1&&a.calls[0].red==34);
 undo();cursor=30;smartY();selectItem(0);assert(panel==1&&a.calls.empty());smartY();
}
