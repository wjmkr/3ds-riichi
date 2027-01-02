#include "score.hpp"
#include <array>
#ifdef __3DS__
#include <3ds.h>
#else
#include <cstdio>
#endif
#include "art.h"
#include "gamefont.hpp"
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
   auto icon=padIcons[(U)key[2]-128];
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
  if(!mask)for(size_t k=0;k<sizeof(gameKeys)/sizeof(*gameKeys);++k)if(key==gameKeys[k]){mask=gameMask[k];break;}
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
#include "hand_art.h"
void tile(int x,int y,int t,bool hand=false){
 int w=hand?26:24,h=hand?39:36;
 rounded(x,y+1,w,h-2,5,0x506e7b);
 rounded(x+1,y+2,w-2,h-4,4,t==37?0xffcf57:0xffffff);
 for(int v=2;v<h-2;v++)for(int u=1;u<w-1;u++){
 int dx=max(0,9-2*min(u,w-1-u)),dy=max(0,11-2*min(v,h-1-v));
 if(dx*dx+dy*dy>64)continue;
 
 auto p=(t>=31&&t<=33)?(hand?dragonHand[t-31][v*w+u]:dragonArt[t-31][v*w+u]):(hand?handArt[t][v*w+u]:art[t][v*w+u]);
 int col=p[0]*65536+p[1]*256+p[2];
 if(t!=37){int lift=min(33,max(0,min({int(p[0]),int(p[1]),int(p[2])})-160));
 col=(min(255,p[0]+lift)<<16)|(min(255,p[1]+lift)<<8)|min(255,p[2]+lift);}
 pixel(x+u,y+v,col);}
}
