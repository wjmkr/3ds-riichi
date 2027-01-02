#include "main.cpp"
unsigned char screen[400*240*3];
void dump(int n){
 char path[64];sprintf(path,"/tmp/g%d.ppm",n);FILE* f=fopen(path,"wb");fprintf(f,"P6\n%d 240\n255\n",width);
 for(int y=0;y<240;y++)for(int x=0;x<width;x++)for(int c=2;c>=0;c--)fputc(buf[3*(x*240+239-y)+c],f);fclose(f);
}
int main(){using namespace play;buf=screen;language=0;upper();dump(0);lower();dump(1);
 game.start(96,3);inRoom=true;host=true;
 v=game.view(0);selected=v.n-1;upper();dump(10);lower();dump(11);
 for(int i=0;i<32;i++)game.act(game.s.actor,game.order(game.cpu()));
 v=game.view(game.s.actor);selected=v.n-1;upper();dump(2);lower();dump(3);
 for(language=1;language<3;language++){upper();dump(2+language*2);lower();dump(3+language*2);}
 language=1;width=256;rect(0,0,256,128,0x093b38);
 centered(0,14,256,"R I I C H I   /   L O C A L",0xffda80);
 for(int i=0;i<3;i++)tile(81+i*34,43,31+i,true);
 rounded(74,95,108,9,4,0xfff9e7);rounded(124,96,8,7,3,0xb22424);dump(8);
 width=48;rect(0,0,48,48,0x093b38);tile(11,2,33,true);
 rounded(4,42,40,4,2,0xfff9e7);rect(22,42,4,4,0xb22424);dump(9);
 language=0;
 for(int seed=1;seed<=100;seed++){
  game.start(seed,3);
  while(game.s.stage!=End&&!game.s.reach[0])
   game.act(game.s.actor,game.order(game.cpu()));
  if(game.s.reach[0]&&game.s.nr[0]>=5&&norm(game.s.last)<27&&game.s.stage!=End){
   v=game.view(0);selected=0;upper();dump(12);lower();dump(13);break;
  }
 }
 solo=true;host=true;
 for(int seed=1;seed<300;seed++){
  game=Game{};
  for(int n=0;n<3;n++){
   game.start(seed*251+n,1);
   if(game.s.kyoku!=0)break;
   v=game.view(0);selected=13;
   if(n==2){
    for(language=0;language<3;language++){upper();dump(32+language);lower();dump(35+language);}
    break;
   }
   while(game.s.stage!=End)game.act(game.s.actor,game.order(game.cpu()));
   if(n==1&&game.s.repeat){v=game.view(0);upper();dump(30);lower();dump(31);}
  }
  if(game.s.honba==2&&game.s.kyoku==0)break;
 }
 language=0;
 for(int seed=1;seed<100;seed++){
  game=Game{};
  for(int n=0;n<80;n++){
   game.start(seed*251+n,1);
   while(game.s.stage!=End)game.act(game.s.actor,game.order(game.cpu()));
   if(game.s.enteringSouth()){
    v=game.view(0);
    for(language=0;language<3;language++){lower();dump(20+language);}
    game.start(seed*251+n+1,1);v=game.view(0);language=0;selected=13;
    upper();dump(23);lower();dump(24);return 0;
   }
   if(game.s.over)break;
  }
 }
 return 1;
}
