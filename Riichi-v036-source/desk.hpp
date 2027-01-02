#pragma once
namespace desk {
constexpr int gold=0xffd779,night=0x0c242b,ivory=0xfff9ec,mint=0x9deacb;
constexpr int normal=38*(864+1014),tiny=38*(864+1014+294+588);
// Cache the felt and rails once, in native rotated BGR framebuffer order.
void felt(){
 static U surface[400*240*3];
 static bool ready=false;
 if(!ready){
  U* saved=buf;buf=surface;
  unsigned seed=17;
  for(int y=0;y<240;y++)for(int x=0;x<400;x++){
   seed=1664525u*seed+1013904223u;
   int d=(x-200)*(x-200)/1100+(y-120)*(y-120)/510;
   int light=46-d+int(seed>>29)-3;
   int edge=min({x,399-x,y,239-y});
   int c=(12+light/5)*65536+(84+light)*256+73+light*4/5;
   pixel(x,y,edge<2?0x102029:edge==2?0x997646:edge==3?0x102f32:c);
  }
  buf=saved;ready=true;
 }
 memcpy(buf,surface,sizeof surface);
}
// Seat-local coordinates run left to right, then out from the centre.
void place(int q,int u,int d,int t,bool sideways=false,bool compact=false,bool highlight=false){
 if(t==38)return;
 int w=compact?10:14,h=compact?14:21;
 int a=sideways?h:w,b=sideways?w:h;
 int x=200+(q==0?u:q==1?d:q==2?-u-a:-d-b);
 int y=120+(q==0?d:q==1?-u-a:q==2?-d-b:u);
 int rw=q%2?b:a,rh=q%2?a:b;
 rounded(x,y+2,rw,rh-1,2,0x053d38);
 if(t==37)rounded(x,y+1,rw,rh,2,0xf6e6be);
 if(highlight)rounded(x-1,y-1,rw+2,rh+2,3,gold);
 drawFace(x,y,t,w,h,compact?tiny:normal,(4-q+sideways)%4);
}
void river(int q,int p){
 bool dense=v.nr[p]>18;
 int cols=dense?7:6,step=dense?11:15,depth=dense?15:20;
 int u=0;
 for(int i=0;i<v.nr[p];i++){
  if(i%cols==0)u=-(cols*step)/2;
  bool turned=v.reach[p]==i+1;
  int d=(q%2?51:33)+depth*(i/cols);
  bool latest=p==v.from&&i+1==v.nr[p]&&v.river[p][i]==v.last&&
   (v.event==Drop||v.event==Reach||v.event==Pass);
  place(q,u,d+(turned?(dense?2:4):0),v.river[p][i],turned,dense,latest);
  u+=step+(turned?(dense?4:7):0);
 }
}
void rackAt(int q,int p){
 int n=q?13-3*v.nm[p]+(v.stage==Play&&v.actor==p):v.n;
 bool draw=v.stage==Play&&v.actor==p&&v.event!=Chi&&v.event!=Pon;
 int count=n;
 for(int m=0;m<v.nm[p];m++)for(int t:v.melds[p][m])count+=t!=38;
 int pitch=min(15,(224-4*v.nm[p]-5*draw)/max(1,count));
 int u=-(pitch*count+4*v.nm[p]+5*draw)/2;
 int d=q%2?174:94;
 for(int i=0;i<n;i++){
  if(draw&&i==n-1)u+=5;
  place(q,u,d,q?37:v.hand[i],false,false,!q&&draw&&i==selected);
  u+=pitch;
 }
 for(int m=0;m<v.nm[p];m++){
  u+=4;
  for(int t:v.melds[p][m])if(t!=38){place(q,u,d,t);u+=pitch;}
 }
}
void stick(int x,int y,int w){
 rounded(x,y+1,w,7,3,0x08202a);
 rounded(x,y,w,6,3,ivory);rounded(x+w/2-2,y,5,6,2,0xc52e27);
}
void player(int q,int p){
 const int xs[]={313,313,27,27},ys[]={158,93,27,93};
 int x=xs[q],y=ys[q],w=60;
 bool active=v.stage==End?p==v.winner:p==v.actor;
 rounded(x,y+2,w,47,6,0x063831);rounded(x,y,w,47,6,active?gold:0x43877b);
 rounded(x+1,y+1,w-2,45,5,active?0x493922:night);
 S who=p==v.seat?tr("나","You","自分"):(v.humans&(1<<p))?"P"+to_string(p+1):"CPU";
 rounded(x+4,y+4,18,18,4,p==v.dealer()?0xc24634:0x2a655f);
 centered(x+4,y+4,18,wind(v.seatWind(p)),ivory);
 centered(x+22,y+4,w-24,who,active?gold:mint);
 centered(x,y+24,w,to_string(v.points[p]),ivory);
 if(v.reach[p])stick(x+4,y+51,w-8);
}
// Two-digit live wall counter on the centre unit.
void counter(int value){
 static const int mask[]={63,6,91,79,102,109,125,7,127,111};
 for(int k=0;k<2;k++){
  int bits=mask[(value/(k?1:10))%10],x=188+13*k,y=110;
  for(int s=0;s<7;s++){
   int col=bits&(1<<s)?0xacefd9:0x214548;
   if(s==0||s==3||s==6)rect(x+2,y+(s==0?0:s==3?16:8),7,2,col);
   else rect(x+(s<3?9:0),y+(s==1||s==5?1:9),2,7,col);
  }
 }
}
void hub(){
 rounded(151,89,98,64,9,0x052d30);
 rounded(151,88,98,64,9,0xcdab66);
 rounded(152,89,96,62,8,night);
 rounded(155,92,90,56,6,0x173940);
 centered(155,92,90,roundName(v.kyoku),gold);
 counter(v.remaining);
 stick(176,135,27);label(207,129,"x"+to_string(v.sticks),mint);
 if(v.stage!=End){
  int side=(v.actor+4-v.seat)%4;
  if(side%2)rounded(side==1?245:151,107,4,26,2,gold);
  else rounded(182,side==0?148:88,36,4,2,gold);
 }
}
void draw(){
 felt();
 for(int q=0;q<4;q++){
  int p=(v.seat+q)%4;
  rackAt(q,p);river(q,p);player(q,p);
 }
 hub();
 rounded(285,26,86,41,6,night);
 centered(285,27,86,tr("도라","Dora","ドラ"),gold);
 for(int j=0;j<5;j++)small(288+16*j,44,j<v.nd?v.dora[j]:37);
 if(v.stage==End){
  rounded(29,173,112,40,6,night);
  centered(29,174,112,v.winner==4?tr("유국","Draw","流局"):wind(v.seatWind(v.winner))+" "+caption(v.method),gold);
  if(v.winner<4)centered(29,192,112,"+"+to_string(v.gain),ivory);
 }else if(v.stage==Claim||v.event==Drop||v.event==Pass||v.event==Reach){
  rounded(29,173,85,40,6,night);
  tile(35,175,v.last);
  centered(60,175,52,wind(v.seatWind(v.from)),mint);
  centered(60,193,52,rankName(v.last),gold);
 }
}
}
