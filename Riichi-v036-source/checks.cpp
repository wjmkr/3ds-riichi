#include "score.hpp"
#include "table.hpp"
#include <cassert>
#include <cstdio>
using namespace table;
int main(){
 for(int humans=2;humans<=4;humans++)for(int seed=1;seed<=30;seed++){
  Game g;g.start(seed,(1<<humans)-1);
  for(int i=0;i<300&&g.s.stage!=End;i++){
   int p=g.s.actor;
   for(int q=0;q<4;q++){View v=g.view(q);assert(v.valid()&&v.n==g.h[q].tiles.size()&&(q==p||!v.count));}
   auto cmd=g.order(g.cpu());assert(!g.act((p+1)%4,cmd));assert(g.act(p,cmd));assert(!g.act(p,cmd));
  }
  assert(g.s.stage==End);
  int total=g.s.sticks*1000;for(int x:g.s.points)total+=x;assert(total==100000);
 }
 Game g;g.start(8,3);g.h[0].tiles={0,0,0,0,1,2,3,9,10,11,18,19,20,31};g.own(0);
 assert(g.act(0,g.order({Ankan,0})));assert(g.s.nd==2&&g.h[0].tiles.size()==11&&g.h[0].closed());
 g.start(7,3);g.h[0].tiles={0,0,0,1,2,3,9,10,11,18,19,20,31,31};g.own(0);assert(g.has(Win));assert(g.act(0,g.order({Win,0})));
 for(int type:{Chi,Pon,Kan}){
  g.start(9,3);g.h[1].tiles={0,1,2,3,4,5,9,9,9,18,19,20,31};
  g.h[2].tiles=g.h[3].tiles={0,1,2,3,4,5,6,7,8,10,11,12,13};
  g.s.from=0;g.s.last=type==Chi?3:9;g.s.nr[0]=1;g.priority=1;g.distance=0;g.nextClaim();
  assert(g.s.actor==1&&g.act(1,g.order({Byte(type),Byte(type==Chi?1:9)})));
  assert(g.s.nm[1]==1&&g.view(1).nr[0]==0&&g.s.stage==Play);
 }
 // A player can rob an added kan. A pass completes it exactly once.
 g.start(49,15);
 g.h[0].calls={{2,1}};g.s.nm[0]=1;
 g.s.melds[0][0][0]=g.s.melds[0][0][1]=g.s.melds[0][0][2]=2;
 g.s.melds[0][0][3]=38;
 g.h[0].tiles={2,8,9,10,11,12,13,14,15,16,17};
 g.h[1].tiles={0,1,3,4,5,9,10,11,18,19,20,31,31};
 g.h[2].tiles=g.h[3].tiles={0,0,1,1,3,4,9,12,14,16,22,25,26};
 g.own(0);
 assert(g.act(0,g.order({AddKan,2})));
 assert(g.robbing&&g.s.actor==1&&g.has(Ron)&&g.s.nd==1);
 assert(g.view(1).rob==1);
 Game pass=g;
 assert(g.act(1,g.order({Ron,0}))&&g.s.stage==End&&g.s.winner==1&&g.s.nd==1);
 assert(pass.act(1,pass.order({Pass,0})));
 assert(pass.s.nd==2&&pass.s.actor==0&&pass.s.stage==Play&&pass.h[0].calls[0].k==2&&pass.rinshan);
 assert(pass.h[0].tiles.size()==11&&pass.temporary[1]);
 // A pon outranks a chi, and other players cannot chi.
 g.start(89,15);
 g.h[1].tiles={0,1,4,5,7,8,12,14,16,21,23,25,27};
 g.h[2].tiles={2,2,4,5,7,8,12,14,16,21,23,25,27};
 g.h[3].tiles=g.h[1].tiles;
 g.s.from=0;g.s.last=2;g.s.nr[0]=1;g.priority=g.distance=0;g.nextClaim();
 assert(g.s.actor==2&&g.has(Pon,2)&&!g.has(Chi,0));
 assert(g.act(2,g.order({Pass,0}))&&g.s.actor==1&&g.has(Chi,0));
 assert(g.act(1,g.order({Pass,0}))&&g.s.stage==Play&&g.s.actor==1);
 g.start(55,1);
 g.h[1].tiles={0,1,4,5,7,8,12,14,16,21,31,31,31};
 g.s.from=0;g.s.last=2;g.s.nr[0]=1;g.priority=2;g.distance=0;g.nextClaim();
 assert(g.s.actor==1&&g.cpu().type==Chi&&g.act(1,g.order(g.cpu())));
 assert(g.h[1].calls[0].k==0&&g.s.actor==1&&g.s.stage==Play);
 g.start(87,15);
 g.h[0].tiles={0,1,2,3,4,5,9,10,11,18,19,20,31,28};
 g.s.nr[0]=3;g.taken[0][0]=true;g.own(0);
 assert(g.act(0,g.order({Reach,13})));
 assert(g.s.points[0]==24000&&g.s.sticks==1&&g.h[0].reach==1);
 for(int p=0;p<4;p++){
  View a=g.view(p);assert(a.valid()&&a.reach[0]==3&&a.river[0][2]==28);
 }
 g.taken[0][3]=true;
 assert(g.view(1).nr[0]==2&&g.view(1).reach[0]==3&&g.view(1).valid());
 g.s.river[0][g.s.nr[0]++]=12;
 assert(g.view(1).reach[0]==3&&g.view(1).river[0][2]==12);
 // East 4, extension, dealer precedence and carry.
 Game m;m.start(30,1);m.s.kyoku=3;m.s.winner=1;
 m.s.points[1]=29900;m.s.points[2]=19100;m.s.sticks=1;
 m.settle();assert(m.s.enteringSouth()&&!m.s.over);
 auto stale=m.order({Drop,0});m.start(31,1);
 assert(m.s.kyoku==4&&m.s.points[1]==29900&&m.s.sticks==1&&m.h[0].wind==1&&!m.act(0,stale));
 m.s.points[1]=30000;m.s.winner=1;m.settle();assert(m.s.over);
 m.start(32,1);assert(m.s.kyoku==0&&m.s.points[1]==25000&&!m.s.sticks);
 m.s.kyoku=3;m.s.points[0]=30000;m.s.winner=1;m.settle();assert(m.s.over&&!m.s.enteringSouth());
 m.s.winner=3;m.settle();assert(m.s.repeat&&!m.s.over);m.start(33,1);
 assert(m.s.actor==3&&m.s.honba==1&&m.h[3].seat==0&&m.h[0].seat==1);
 m.s.kyoku=7;m.s.winner=2;m.s.points[0]=25000;m.settle();assert(m.s.over);
 int overtimeCount=0,hands=0;
 for(int humans=1;humans<=4;humans++)for(int seed=1;seed<=12;seed++){
  Game sim;
  for(int n=0;n<80;n++){
   sim.start(seed*251+n,(1<<humans)-1);hands++;
   assert(sim.s.actor==sim.s.dealer());
   for(int i=0;i<300&&sim.s.stage!=End;i++)assert(sim.act(sim.s.actor,sim.order(sim.cpu())));
   assert(sim.s.stage==End&&sim.view(0).valid());
   int all=sim.s.sticks*1000;for(int score:sim.s.points)all+=score;assert(all==100000);
   if(sim.s.enteringSouth())overtimeCount++;
   if(sim.s.over)break;
  }
  assert(sim.s.over);
 }
 printf("48 matches %d hands %d extensions\n",hands,overtimeCount);
 Game b;b.start(201,1);
 for(int i=1;i<=2;i++){
  b.s.winner=0;b.settle();assert(b.s.nextKyoku()==0&&b.s.nextHonba()==i);
  b.start(201+i,1);assert(b.s.kyoku==0&&b.s.honba==i);
  for(int q=0;q<4;q++)assert(b.view(q).honba==i&&b.h[q].hon==i);
 }
 b.s.winner=4;b.s.tenpai=2;b.settle();b.start(204,1);
 assert(b.s.kyoku==1&&b.s.honba==3);
 b.s.winner=4;b.s.tenpai=2;b.settle();b.start(205,1);
 assert(b.s.kyoku==1&&b.s.honba==4);
 b.s.winner=2;b.settle();b.start(206,1);
 assert(b.s.kyoku==2&&b.s.honba==0);
 for(bool east:{true,false}){
  assert(pay(2,30,east,false,2).total-pay(2,30,east,false).total==600);
  assert(pay(2,30,east,true,2).total-pay(2,30,east,true).total==600);
 }
 puts("PASS");
}
