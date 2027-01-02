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
 puts("PASS");
}
