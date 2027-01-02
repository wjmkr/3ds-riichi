#pragma once
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
struct Score {
 int han=0,fu=0,total=0,child=0,parent=0;
 string names,limit;
 vector<std::pair<string,int>> items;
 int multiple=0;
};
Score pay(int h,int f,bool east,bool ts,int hon=0,int sticks=0,int yak=0,bool kiri=false){
 int b=yak?8000*yak:h>=13?8000:h>=11?6000:h>=8?4000:h>=6?3000:h>=5?2000:min(2000,f<<(h+2));
 if(kiri&&b==1920)b=2000;
 auto round100=[](int x){return (x+99)/100*100;};
 int a=round100(b*(east?2:1))+100*hon,p=round100(2*b)+100*hon;
 Score result{h,f,(ts?2*a+p:round100(b*(east?6:4))+300*hon)+sticks*1000,a,p,""};
 result.multiple=yak;
 result.limit=yak?(yak==1?"역만":to_string(yak)+"배역만"):h>=13?"헤아림 역만":h>=11?"삼배만":h>=8?"배만":h>=6?"하네만":b==2000?"만관":"";
 return result;
}
struct Group {int t,k,red=-1,called=-1;}; // sequence, triplet, open quad, concealed quad
bool edge(int t){return t>=27||t%9==0||t%9==8;}
int norm(int i){return i<34?i:4+9*(i-34);}
int nextTile(int t){return t<27?t/9*9+(t+1)%9:t<31?27+(t-26)%4:31+(t-30)%3;}
struct Hand{
 bool doubleFu=false,kiri=false; int addDora=0;
 vector<int> tiles,ind,ura;
 vector<Group> calls;
 int seat=1,wind=0,reach=0,extra=0,hon=0,sticks=0;
 bool ts=false,ipp=false;
 bool closed()const{for(auto g:calls)if(g.k!=3)return false;return true;}
 int c[34]{},all[34]{},bonus=0,w=0;
 Score best;
 void evaluate(vector<Group> &gs,int pair,int win,bool seven=false,bool kok=false){
  int h=0,y=0,f=20,seq[27]{},tri[34]{},hidden=0,quads=0,ends=0,suits=0;
  bool men=closed(),honor=false,simple=false,out=edge(pair),green=true;
  string n,yn;
  vector<std::pair<string,int>> regular,limits;
  auto add=[&](string s,int v=1){regular.emplace_back(s,v);h+=v;n+=s+" ";};
  auto yak=[&](string s,int mult=1){limits.emplace_back(s,mult);y+=mult;yn+=s+" ";};
  for(int i=0;i<34;i++)if(all[i]){
   if(i>=27)honor=true;else suits|=1<<(i/9);
   if(edge(i))ends++;else simple=true;
   if(i!=19&&i!=20&&i!=21&&i!=23&&i!=25&&i!=32)green=false;
  }
  if(extra==3&&ts&&calls.empty())yak(seat?"지화":"천화");
  if(kok){if(all[w]==2)yak("국사무쌍 13면대기",2);else yak("국사무쌍");}
  if(!suits)yak("자일색");
  if(!simple&&!honor)yak("청노두");
  if(green)yak("녹일색");
  if(suits&&!(suits&(suits-1))){
   add(honor?"혼일색":"청일색",(honor?3:6)-!men);
   if(men&&!honor&&calls.empty()){
    bool nine=true;for(int i=0;i<27;i++)if((suits>> (i/9))&1)nine&=all[i]>=(edge(i)?3:1);
    if(nine){if(all[w]>(edge(w)?3:1))yak("순정구련보등",2);else yak("구련보등");}
   }
  }
  if(!ends)add("탕야오");
  if(!simple&&honor)add("혼노두",2);
  if(reach&&men){add(reach==2?"더블리치":"리치",reach);if(ipp)add("일발");}
  if(ts&&men)add("멘젠쯔모");
  if(extra==1)add(ts?"해저모월":"하저로어");
  if(extra==2)add(ts?"영상개화":"창깡");
  if(seven){add("치또이츠",2);f=25;}
  else if(!kok){
   int wait=win<0?2:0,ns=0;
   int pf=2*((pair>=31)+(pair==27+seat)+(pair==27+wind));
   if(pf==4&&!doubleFu)pf=2;
   for(int j=0;j<(int)gs.size();j++){
    auto [t,k,red,called]=gs[j];
    if(!k){
     seq[t]++;ns++;out&=t%9==0||t%9==6;
     if(win==j&&(w==t+1||(t%9==0&&w==t+2)||(t%9==6&&w==t)))wait=2;
    }else{
     tri[t]++;out&=edge(t);
     bool hid=k==3||(j>=(int)calls.size()&&(ts||win!=j));
     hidden+=hid;quads+=k>=2;f+=(hid?4:2)*(edge(t)?2:1)*(k>=2?4:1);
     if(t>=31)add(t==31?"백":t==32?"발":"중");
     if(t==27+seat)add("자풍");
     if(t==27+wind)add("장풍");
    }
   }
   int dragons=tri[31]+tri[32]+tri[33],winds=tri[27]+tri[28]+tri[29]+tri[30];
   if(dragons==3)yak("대삼원");
   if(winds==4)yak("대사희",2);
   if(winds==3&&pair>=27&&pair<31)yak("소사희");
   if(hidden==4){if(win<0)yak("스안커 단기",2);else yak("스안커");}
   if(quads==4)yak("스깡쯔");
   if(dragons==2&&pair>=31)add("소삼원",2);
   if(hidden==3)add("산안커",2);
   if(quads==3)add("산깡쯔",2);
   if(!ns)add("또이또이",2);
   if(out&&ns)add(honor?"찬타":"준찬타",(honor?2:3)-!men);
   int same=0;for(int a:seq)same+=a/2;
   if(men&&same)add(same==2?"량페코":"이페코",same==2?3:1);
   for(int i=0;i<9;i++){
    if(seq[i]&&seq[i+9]&&seq[i+18])add("삼색동순",2-!men);
    if(tri[i]&&tri[i+9]&&tri[i+18])add("삼색동각",2);
   }
   for(int i:{0,9,18})if(seq[i]&&seq[i+3]&&seq[i+6])add("일기통관",2-!men);
   bool pin=men&&ns==4&&!pf&&!wait;
   if(pin)add("핑후");
   f+=pf+wait+(ts?(pin?0:2):(men?10:0));
   f=f==20&&!pin?30:(f+9)/10*10;
  }
  if(!h&&!y){if(!best.total)best.names="역 없음";return;}
  if(bonus)add("도라",bonus);
  auto r=pay(y?13*y:h,y?0:f,seat==0,ts,hon,sticks,y,kiri);
  r.names=y?yn:n;r.items=y?limits:regular;
  if(r.total>best.total||(r.total==best.total&&r.han>best.han))best=r;
 }
 void split(vector<Group>&g,int p){
  int i=0;while(i<34&&!c[i])i++;
  if(i==34){
   if(p==w)evaluate(g,p,-1);
   for(int j=calls.size();j<4;j++)if(w>=g[j].t&&w<=g[j].t+(g[j].k?0:2))evaluate(g,p,j);
   return;
  }
  if(c[i]>=3){c[i]-=3;g.push_back({i,1});split(g,p);g.pop_back();c[i]+=3;}
  if(i<27&&i%9<7&&c[i+1]&&c[i+2]){
   c[i]--;c[i+1]--;c[i+2]--;g.push_back({i,0});split(g,p);g.pop_back();c[i]++;c[i+1]++;c[i+2]++;
  }
 }
 Score solve(){
  best={};best.names="화료 형태 아님";
  if(tiles.size()+3*calls.size()!=14||tiles.empty())return best;
  fill(c,c+34,0);bonus=addDora;w=norm(tiles.back());
  for(int i:tiles){c[norm(i)]++;bonus+=i>=34;}
  copy(c,c+34,all);
  for(auto g:calls)bonus+=g.red>=34?1+(g.red-34)/3:0;
  for(auto [t,k,red,called]:calls)for(int j=0;j<3+(k>=2);j++)all[t+(k?0:j)]++;
  for(int i:ind)bonus+=all[nextTile(i)];
  if(reach&&closed())for(int i:ura)bonus+=all[nextTile(i)];
  auto g=calls;int pairs=0,e=0;
  for(int i=0;i<34;i++){
   pairs+=c[i]==2;e+=edge(i)&&c[i]>0;
   if(c[i]>=2){c[i]-=2;split(g,i);c[i]+=2;}
  }
  if(pairs==7)evaluate(g,0,-1,true);
  if(e==13&&pairs==1)evaluate(g,0,-1,false,true);
  stable_sort(best.items.begin(),best.items.end(),[](const auto& x,const auto& y){return x.second<y.second;});
  return best;
 }
};

