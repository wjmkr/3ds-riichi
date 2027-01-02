#pragma once
// Five RGBA atlases in game tile ID order, including the back at 37.
extern "C" const unsigned char tileData[];
asm(".pushsection .rodata\n.balign 4\n.global tileData\ntileData:\n"
    ".incbin \"tiles.rgba\"\n.popsection\n");
void drawFace(int x,int y,int t,int w,int h,int offset,int rotation=0){
 if(t<0||t>=38)return;
 const U* p=tileData+4*(offset+t*w*h);
 for(int j=0;j<h;++j)for(int i=0;i<w;++i,p+=4){
  int px=x+(rotation==1?h-1-j:rotation==2?w-1-i:rotation==3?j:i);
  int py=y+(rotation==1?i:rotation==2?h-1-j:rotation==3?w-1-i:j);
  if(!p[3]||px<0||px>=width||py<0||py>=240)continue;
  U* d=buf+3*(px*240+239-py);
  if(t==37){
   // Preserve the uploaded back silhouette and highlights, with a honey finish.
   int light=(int(p[1])-55)/2+(int(p[0])-255)/3+9-18*j/h;
   int edge=min(min(i,w-1-i),min(j,h-1-j));
   if(edge==0)light-=30;else if(edge==1)light+=12;
   const int base[]={66,157,211};
   for(int c=0;c<3;c++)d[c]=(clamp(base[c]+light,0,255)*p[3]+d[c]*(255-p[3])+127)/255;
   continue;
  }
  if(p[3]==255){d[0]=p[2];d[1]=p[1];d[2]=p[0];}
  else for(int c=0;c<3;c++)d[c]=(p[2-c]*p[3]+d[c]*(255-p[3])+127)/255;
 }
}
void tile(int x,int y,int t,bool hand=false){
 if(hand)drawFace(x,y,t,26,39,38*864);
 else drawFace(x,y,t,24,36,0);
}
