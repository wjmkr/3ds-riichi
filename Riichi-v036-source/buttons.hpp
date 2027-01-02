#pragma once
// A, B, X, Y, L, R, D-pad (18x18 each), then START (64x18).
extern "C" const unsigned char buttonsRGBA[(7*18+64)*18*4];
asm(".pushsection .rodata\n.balign 4\n.global buttonsRGBA\nbuttonsRGBA:\n"
    ".incbin \"buttons.rgba\"\n.popsection\n");
void startButton(int x,int y){
 auto p=buttonsRGBA+7*18*18*4;
 for(int j=0;j<18;j++)for(int i=0;i<64;i++,p+=4){
  if(x+i<0||x+i>=width||y+j<0||y+j>=240)continue;
  U* d=buf+3*((x+i)*240+239-y-j);
  for(int c=0;c<3;c++)d[c]=(d[c]*(255-p[3])+p[2-c]*p[3]+127)/255;
 }
}
