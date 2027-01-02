#pragma once
#include <random>
#include <cstdint>
#include <cstring>
namespace table {
using Byte=uint8_t;
enum Action {Idle,Drop,Reach,Win,Ron,Pass,Chi,Pon,Kan,Ankan,AddKan};
enum Stage {Lobby,Play,Claim,End};
struct Move {Byte type,arg;};
struct Order {uint32_t magic=0x524d0101,round=0,rev=0;Move move{};uint16_t pad=0;};
struct Public {
 uint32_t magic=0x524d0102,round=0,rev=0;
 int32_t points[4]={25000,25000,25000,25000},gain=0,han=0,fu=0;
 Byte humans=1,stage=Lobby,actor=0,from=0,last=0,remaining=70,winner=4,method=0;
 Byte river[4][28]{},nr[4]{},melds[4][4][4]{},nm[4]{},reach[4]{},dora[5]{},nd=1;
 Byte event=0,by=0,sticks=0;
 // hand 0..3 = East, 4..7 = South. round is the network generation.
 Byte kyoku=0,repeat=0,over=0,tenpai=0;
 uint16_t honba=0;
 int dealer()const{return kyoku%4;}
 int seatWind(int p)const{return (p+4-dealer())%4;}
 int leader()const{return max_element(points,points+4)-points;}
 int nextKyoku()const{return kyoku+!repeat;}
 int nextHonba()const{return (repeat||winner==4)?honba+1:0;}
 bool enteringSouth()const{return stage==End&&kyoku==3&&!repeat&&!over;}
};
struct View:Public {
 Byte seat=0,n=0,hand[14]{},count=0;
 Move moves[48]{};
 Byte rob=0; // Added kan has no river tile.
 bool valid()const{
  if(rob>1||kyoku>7||repeat>1||over>1||magic!=0x524d0102||stage>End||seat>=4||actor>=4||from>=4||by>=4||winner>4||n>14||count>48||nd>5||last>36)return false;
  for(int i=0;i<n;i++)if(hand[i]>36)return false;
  for(int i=0;i<nd;i++)if(dora[i]>36)return false;
  for(int p=0;p<4;p++){
   if(reach[p]>nr[p]+1||nr[p]>28||nm[p]>4)return false;
   for(int j=0;j<nr[p];j++)if(river[p][j]>36)return false;
   for(int j=0;j<nm[p];j++)for(auto t:melds[p][j])if(t>38)return false;
  }
  for(int j=0;j<count;j++)if(moves[j].type>AddKan||moves[j].arg>36)return false;
  return true;
 }
};
static_assert(sizeof(View)<1000);
struct Game {
 Public s;
 Hand h[4];
 vector<Move> legal;
 int wall[136]{},pos=0,quads=0,priority=0,distance=0;
 bool temporary[4]{},rinshan=false,robbing=false,afterCall=false;
 int forbidden=-1,otherForbidden=-1;
 static void arrange(vector<int>& v){
  sort(v.begin(),v.end(),[](int x,int y){return norm(x)==norm(y)?x<y:norm(x)<norm(y);});
 }
 void offer(int type,int arg=0){legal.push_back({Byte(type),Byte(arg)});}
 bool has(int type,int arg=0)const{
  for(auto m:legal)if(m.type==type&&m.arg==arg)return true;
  return false;
 }
 int copies(int p,int t)const{
  int n=0;for(int x:h[p].tiles)n+=norm(x)==t;return n;
 }
 int removeOne(int p,int t){
  auto& v=h[p].tiles;
  auto it=find_if(v.begin(),v.end(),[&](int x){return norm(x)==t;});
  int x=*it;v.erase(it);return x;
 }
 Score score(int p,bool self,int tile=0){
  Hand b=h[p];b.ts=self;b.sticks=s.sticks;
  if(!self)b.tiles.push_back(tile);
  b.extra=(self?rinshan:robbing)?2:!s.remaining?1:0;
  for(int i=0;i<s.nd;i++){b.ind.push_back(s.dora[i]);b.ura.push_back(norm(wall[131-2*i]));}
  return b.solve();
 }
 bool waits(Hand b,int t){
  int count=0;for(int x:b.tiles)count+=norm(x)==t;
  for(auto g:b.calls)count+=g.k?(g.t==t?3+(g.k>=2):0):(t>=g.t&&t<=g.t+2);
  if(count>=4)return false;
  b.tiles.push_back(t);b.ts=true;b.reach=0;b.extra=0;
  // A closed self draw supplies a yaku. Open waits need a shape check too.
  b.seat=1;b.wind=0;b.solve();
  return b.best.total||b.best.names=="역 없음";
 }
 bool ready(Hand b){for(int t=0;t<34;t++)if(waits(b,t))return true;return false;}
 bool furiten(int p){
  if(temporary[p])return true;
  for(int i=0;i<s.nr[p];i++)if(waits(h[p],norm(s.river[p][i])))return true;
  return false;
 }
 void settle(){
  s.stage=End;legal.clear();
  int d=s.dealer(),top=s.leader();
  bool keep=s.winner==d||(s.winner==4&&(s.tenpai&(1<<d)));
  bool target=s.points[top]>=30000;
  bool stopDealer=keep&&d==top&&((s.kyoku>=3&&target)||s.kyoku==7);
  s.repeat=keep&&!stopDealer;
  s.over=*min_element(s.points,s.points+4)<0||(!s.repeat&&((s.kyoku>=3&&target)||s.kyoku==7));
  if(s.over){s.repeat=0;s.points[top]+=s.sticks*1000;s.sticks=0;}
 }
 void exhaust(){
  int n=0;
  for(int p=0;p<4;p++)if(ready(h[p])){s.tenpai|=1<<p;++n;}
  if(n&&n<4)for(int p=0;p<4;p++)
   s.points[p]+=(s.tenpai&(1<<p))?3000/n:-3000/(4-n);
  settle();
 }
 void finish(int p,bool self){
  Score r=score(p,self,s.last);s.winner=p;s.stage=End;s.method=self?Win:Ron;
  s.han=r.han;s.fu=r.fu;s.gain=r.total;s.points[p]+=r.total;
  if(self){for(int q=0;q<4;q++)if(q!=p)s.points[q]-=(q==s.dealer()?r.parent:r.child);}
  else s.points[s.from]-=r.total-1000*s.sticks;
  s.sticks=0;settle();
 }
 void own(int p){
  s.stage=Play;s.actor=p;legal.clear();auto& v=h[p].tiles;
  if(!afterCall&&score(p,true).total)offer(Win);
  for(int i=0;i<int(v.size());i++){
   int t=norm(v[i]);if(t==forbidden||t==otherForbidden)continue;
   if(s.reach[p]&&i+1!=int(v.size()))continue;
   offer(Drop,i);
   if(!s.reach[p]&&h[p].closed()&&s.remaining>=4&&s.points[p]>=1000){
    Hand b=h[p];b.tiles.erase(b.tiles.begin()+i);
    if(ready(b))offer(Reach,i);
   }
  }
  if(!afterCall&&quads<4&&s.remaining&&!s.reach[p]){
   for(int t=0;t<34;t++)if(copies(p,t)==4)offer(Ankan,t);
   for(auto g:h[p].calls)if(g.k==1&&copies(p,g.t))offer(AddKan,g.t);
  }
 }
 void draw(int p,bool replacement=false){
  if(!s.remaining){exhaust();return;}
  if(!s.reach[p])temporary[p]=false;
  rinshan=replacement;afterCall=false;forbidden=otherForbidden=-1;
  auto& v=h[p].tiles;arrange(v);v.push_back(replacement?wall[136-quads]:wall[pos++]);
  --s.remaining;own(p);
 }
 void start(unsigned seed,int humans){
  Public prev=s;
  *this=Game{};s.round=prev.round+1;s.rev=1;s.humans=humans;
  if(prev.stage==End&&!prev.over){
   copy(prev.points,prev.points+4,s.points);s.sticks=prev.sticks;
   s.kyoku=prev.nextKyoku();
   s.honba=prev.nextHonba();
  }
  for(int i=0;i<136;i++)wall[i]=i/4;
  for(int i=0;i<3;i++)wall[(4+9*i)*4]=34+i;
  mt19937 rng(seed);shuffle(wall,wall+136,rng);
  for(int p=0;p<4;p++){
   h[p].seat=s.seatWind(p);h[p].wind=s.kyoku/4;h[p].hon=s.honba;
   for(int j=0;j<13;j++)h[p].tiles.push_back(wall[pos++]);
   arrange(h[p].tiles);
  }
  s.dora[0]=norm(wall[130]);draw(s.dealer());
 }
 void revealKan(int p){
  for(auto& b:h)b.ipp=false;
  ++quads;s.dora[s.nd++]=norm(wall[130-2*quads]);draw(p,true);
 }
 void updateRed(int p,int i){
  auto& g=h[p].calls[i];int reds=0,id=0;
  for(auto t:s.melds[p][i])if(t>=34&&t<=36){reds++;id=t;}
  g.red=reds?id+3*(reds-1):-1;
 }
 void nextClaim(){
  legal.clear();int t=norm(s.last);
  // Nearest seat first within each priority class (head bump).
  for(;priority<3;priority++,distance=0){
   while(distance<3){
    int p=(s.from+(++distance))%4;
    if(priority==0){
     if(score(p,false,s.last).total&&!furiten(p))offer(Ron);
    }else if(!robbing&&s.remaining&&!s.reach[p]&&h[p].calls.size()<4){
     if(priority==1){
      if(copies(p,t)>=2)offer(Pon,t);
      if(copies(p,t)==3&&quads<4)offer(Kan,t);
     }else if(distance==1&&t<27){
      for(int b=max(t/9*9,t-2);b<=min(t,t/9*9+6);b++){
       bool ok=true;for(int k=b;k<b+3;k++)if(k!=t&&!copies(p,k))ok=false;
       int swap=t==b&&b%9<6?b+3:t==b+2&&b%9>0?b-1:-1;
       int freeTiles=h[p].tiles.size()-2-copies(p,t)-(swap<0?0:copies(p,swap));
       if(ok&&freeTiles>0)offer(Chi,b);
      }
     }
    }
    if(!legal.empty()){offer(Pass);s.actor=p;s.stage=Claim;return;}
   }
  }
  if(robbing){
   int p=s.from;robbing=false;
   for(int i=0;i<s.nm[p];i++)if(h[p].calls[i].k==1&&h[p].calls[i].t==t){
    h[p].calls[i].k=2;s.melds[p][i][3]=removeOne(p,t);updateRed(p,i);break;
   }
   revealKan(p);
  }else draw((s.from+1)%4);
 }
 void meld(int p,Move m){
  for(auto& b:h)b.ipp=false;
  int k=m.type==Chi?0:m.type==Pon?1:m.type==Kan?2:3;
  int i=s.nm[p]++,t=m.arg,called=norm(s.last);
  auto& face=s.melds[p][i];face[3]=38;
  for(int j=0;j<3+(k>=2);j++){
   int id=k?t:t+j;
   face[j]=k!=3&&(k?j==0:id==called)?s.last:removeOne(p,id);
  }
  h[p].calls.push_back({t,k});updateRed(p,i);
  if(k==3)face[0]=face[3]=37;
  else taken[s.from][s.nr[s.from]-1]=true;
  if(k>=2){revealKan(p);return;}
  afterCall=true;rinshan=false;forbidden=called;otherForbidden=-1;
  if(!k)otherForbidden=called==t&&t%9<6?t+3:called==t+2&&t%9>0?t-1:-1;
  arrange(h[p].tiles);own(p);
 }
 bool taken[4][28]{};
 bool act(int p,Order o){
  auto m=o.move;
  if(o.magic!=0x524d0101||o.round!=s.round||o.rev!=s.rev||p!=s.actor||!has(m.type,m.arg))return false;
  ++s.rev;s.event=m.type;s.by=p;
  if(m.type==Pass){if(has(Ron))temporary[p]=true;nextClaim();}
  else if(m.type==Win||m.type==Ron)finish(p,m.type==Win);
  else if(m.type==AddKan){
   s.from=p;robbing=true;priority=distance=0;
   for(int x:h[p].tiles)if(norm(x)==m.arg)s.last=x;
   nextClaim();
  }else if(m.type>=Chi)meld(p,m);
  else{
   auto& v=h[p].tiles;s.from=p;s.last=v[m.arg];v.erase(v.begin()+m.arg);arrange(v);
   s.river[p][s.nr[p]++]=s.last;
   h[p].ipp=m.type==Reach;
   if(m.type==Reach){h[p].reach=1;s.reach[p]=s.nr[p];s.points[p]-=1000;++s.sticks;}
   priority=distance=0;robbing=false;nextClaim();
  }
  return true;
 }
 Order order(Move m)const{return {0x524d0101,s.round,s.rev,m,0};}
 Move cpu(){
  for(auto m:legal)if(m.type==Win||m.type==Ron||m.type==Reach||m.type==Ankan||m.type==AddKan||m.type==Kan)return m;
  if(s.stage==Claim){
   for(auto m:legal)if(m.type==Pon&&(m.arg>=31||m.arg==27+h[s.actor].seat||m.arg==27+h[s.actor].wind))return m;
   // Open a sequence when a value triplet already guarantees a yaku.
   auto value=[&](int t){return t>=31||t==27+h[s.actor].wind||t==27+h[s.actor].seat;};
   bool secured=false;
   for(auto g:h[s.actor].calls)if(g.k&&value(g.t))secured=true;
   for(int t=27;t<34;t++)if(value(t)&&copies(s.actor,t)>=3)secured=true;
   if(secured)for(auto m:legal)if(m.type==Chi||m.type==Pon)return m;
   return {Pass,0};
  }
  int best=999;Move pick{};
  for(auto m:legal)if(m.type==Drop){
   int x=h[s.actor].tiles[m.arg],t=norm(x);
   int value=copies(s.actor,t)*6+8*(x>=34);
   if(t<27)for(int j:{-2,-1,1,2})if(t%9+j>=0&&t%9+j<9)value+=copies(s.actor,t+j)*(3-abs(j));
   if(value<best){best=value;pick=m;}
  }
  return pick;
 }
 View view(int p)const{
  View v{};static_cast<Public&>(v)=s;v.seat=p;v.rob=robbing&&s.stage==Claim;
  for(int q=0;q<4;q++){
   v.nr[q]=0;memset(v.river[q],0,sizeof v.river[q]);
   // One-based declaration position. If claimed, mark the next visible discard.
   for(int j=0;j<s.nr[q];j++){
    if(j+1==s.reach[q])v.reach[q]=v.nr[q]+1;
    if(!taken[q][j])v.river[q][v.nr[q]++]=s.river[q][j];
   }
  }
  for(int x:h[p].tiles)v.hand[v.n++]=x;
  if(s.actor==p)for(auto m:legal)v.moves[v.count++]=m;
  return v;
 }
};
}
