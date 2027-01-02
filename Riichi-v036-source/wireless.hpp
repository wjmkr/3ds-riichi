#pragma once
#ifdef __3DS__
#include <3ds/services/uds.h>
namespace radio {
using namespace table;
constexpr u32 app=0x524D4A31;
constexpr char key[]="Riichi Table 3DS 01";
constexpr u8 channel=1;
udsBindContext binding{};
bool live=false,server=false,started=false;
int me=0,mask=1,quiet=0,clockFrame=0;
Result error=0;
alignas(8) u8 scan[0x4000];
alignas(8) u8 packet[0x600];
Order pending{};
void leave(){
 if(live){
  if(server)udsDestroyNetwork();else udsDisconnectNetwork();
  udsUnbind(&binding);
 }
 if(started)udsExit();
 started=live=server=false;me=quiet=clockFrame=0;mask=1;pending={};
}
bool openRoom(bool host){
 leave();server=host;error=udsInit(0x3000,nullptr);
 if(R_FAILED(error))return false;
 started=true;udsNetworkStruct net{};
 if(host){
  udsGenerateDefaultNetworkStruct(&net,app,1,4);
  error=udsCreateNetwork(&net,key,sizeof key,&binding,channel,UDS_DEFAULT_RECVBUFSIZE);
 }else{
  udsNetworkScanInfo *list=nullptr;size_t n=0;
  error=udsScanBeacons(scan,sizeof scan,&list,&n,app,1,nullptr,false);
  bool found=false;
  if(R_SUCCEEDED(error))for(size_t i=0;i<n;i++){
   auto& candidate=list[i].network;
   if(candidate.total_nodes<4&&!(candidate.attributes&UDSNETATTR_DisableConnectClients)){
    net=candidate;found=true;break;
   }
  }
  free(list);
  if(!found){leave();return false;}
  error=udsConnectNetwork(&net,key,sizeof key,&binding,UDS_BROADCAST_NETWORKNODEID,UDSCONTYPE_Client,channel,UDS_DEFAULT_RECVBUFSIZE);
 }
 if(R_FAILED(error)){leave();return false;}
 live=true;return true;
}
bool poll(Game& game,View& view){
 ++clockFrame;
 if(clockFrame%12==1){
  udsConnectionStatus status{};
  error=udsGetConnectionStatus(&status);
  if(R_FAILED(error)||status.cur_NetworkNodeID<1||status.cur_NetworkNodeID>4||!(status.node_bitmask&1))return false;
  me=status.cur_NetworkNodeID-1;mask=status.node_bitmask&15;
  if(server){
   if(game.s.stage==Lobby)game.s.humans=mask;
   else game.s.humans&=mask;
  }
 }
 for(int i=0;i<16;i++){
  size_t size=0;u16 src=0;
  error=udsPullPacket(&binding,packet,sizeof packet,&size,&src);
  if(R_FAILED(error))return false;
  if(!size)break;
  if(server&&size==sizeof(Order)&&src>=2&&src<=4&&(game.s.humans&(1<<(src-1)))){
   Order cmd;memcpy(&cmd,packet,size);game.act(src-1,cmd);
  }else if(!server&&src==1&&size==sizeof(View)){
   View v;memcpy(&v,packet,size);
   if(v.valid()&&v.seat==me&&(v.round>view.round||(v.round==view.round&&v.rev>=view.rev))){
    view=v;quiet=0;if(pending.rev!=v.rev||pending.round!=v.round)pending={};
   }
  }
 }
 if(server){
  view=game.view(0);
  if(clockFrame%6==1)for(int p=1;p<4;p++)if(game.s.humans&(1<<p)){
   View v=game.view(p);
   udsSendTo(p+1,channel,UDS_SENDFLAG_Default,&v,sizeof v);
  }
 }else{
  if(++quiet>600)return false;
  if(pending.move.type&&clockFrame%6==1)udsSendTo(1,channel,UDS_SENDFLAG_Default,&pending,sizeof pending);
 }
 return true;
}
}
#endif
