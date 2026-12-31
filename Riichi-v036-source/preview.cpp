#include "main.cpp"
#include <cassert>
int main(){
 static U frame[400*240*3];buf=frame;
 a.tiles={0,1,2,9,10,11,18,19,20,22,22,5,6,7};
 a.ts=true;a.reach=1;cursor=7;
 for(int j=0;j<2;j++){
  if(j){a={};a.ts=true;a.tiles={31,31,31,32,32,32,33,33,33,27,27,27,28,28};cursor=31;}
  Score r=a.solve();
  assert(r.total==(j?128000:8000));
  assert(r.limit==(j?"4배역만":"만관"));
  int sum=0;for(auto item:r.items)sum+=item.second;
  assert(sum==(j?4:5));
  settings=j;shoulder(true);top();fwrite(frame,1,400*720,stdout);
  bottom();fwrite(frame,1,320*720,stdout);
 }
}
