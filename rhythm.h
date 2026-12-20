#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
struct Groove { const char *style,*name; unsigned kick; int pulse,feel,lead;
 const char* family="Original";const char* form="Classic";
 int tempo=120,kit=3;
 uint64_t row[8]={},ghost=0;
};
constexpr int originals=36;
inline constexpr Groove library[]={
{"Rock","Backbeat Drive",0x0541,1,1,0},{"Rock","Straight Eights",0x0101,1,1,0},{"Rock","Open Hat Lift",0x4141,1,1,1},{"Rock","Broken Sixteenths",0x2549,2,1,0},{"Rock","Tom Stomp",0x1111,0,1,3},{"Rock","Arena Lights",0x0505,1,0,2},{"Rock","Garage Rush",0x4145,1,2,1},{"Rock","Heavy Steps",0x0925,1,0,0},
{"Metal","Iron Gallop",0xdddd,1,1,2},{"Metal","Heavy Breakdown",0x084b,0,0,1},{"Metal","Twin Engine",0xffff,1,1,2},{"Metal","Chain Reaction",0x3333,1,2,0},{"Metal","China March",0x0f0f,1,0,1},{"Metal","Offset Chug",0x9249,1,0,0},{"Metal","Blast Run",0x5555,2,2,2},{"Metal","Triplet Storm",0x0fff,3,1,2},
{"Blues","Porch Shuffle",0x0145,3,1,2},{"Blues","Slow Train",0x0041,3,0,0},{"Blues","Midnight Walk",0x0249,3,1,2},{"Blues","Texas Turn",0x0861,3,1,0},{"Blues","Back Alley",0x0545,1,1,2},{"Blues","Dusty Road",0x0945,3,1,1},
{"Funk","Pocket Change",0x2489,2,1,0},{"Funk","Side Street",0x4981,2,1,1},{"Pop","Neon Pulse",0x1111,1,1,0},{"Pop","Glass Heart",0x0141,2,0,0},{"Punk","Fast Lane",0x1515,1,2,1},{"Punk","D-Beat",0x4949,1,2,0},{"Jazz","Late Set",0x0201,3,1,2},{"Jazz","After Hours",0x0049,3,1,2},{"Electronic","Four Floor",0x1111,2,1,1},{"Electronic","Broken Circuit",0x4285,2,0,0},{"Soul","Warm Tape",0x0549,1,1,0},{"Country","Two Step",0x0501,1,2,0},{"Indie","Low Tide",0x4109,1,1,3},{"Hip Hop","Loose Ends",0x0481,2,0,0},
#include "catalogue/phrases.inc"
#include "catalogue/players.inc"
};
constexpr int total=sizeof library/sizeof *library;
constexpr int composed=3636;
struct PlayedHit {uint16_t tick;uint8_t step,row,note,velocity;};
struct PlayedRange {int offset,count;};
inline constexpr PlayedHit playedHits[]={
#include "catalogue/played.inc"
};
inline constexpr PlayedRange performances[]={
#include "catalogue/ranges.inc"
};
static_assert(total-composed==sizeof(performances)/sizeof(PlayedRange));
inline const PlayedHit* firstPlayed(int id){return playedHits+performances[id-composed].offset;}
inline const PlayedHit* lastPlayed(int id){return firstPlayed(id)+performances[id-composed].count;}
constexpr const char* names[]={"Kick","Snare","Hi-hat","Open hat","Ride","Crash","High tom","Floor tom"};
constexpr int notes[]={36,38,42,46,51,49,48,41};
inline unsigned hash32(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;return x^(x>>16);}
struct BaseBeat {
 int version=1,id=0,bpm=120,pulse=1,feel=1,kit=0,seed=1,locks=0,muted=0,autoSync=1;
 int d[12]={50,50,50,10,0,14,0,0,40,15,0,70};
 unsigned char v[8][64]={};
 int n()const{return pulse==3?12:16;}
 int tick(int s)const{
  int k=s%n(), off=(k%2&&n()==16?d[10]*60/100:0);
  if(s)off+=((int)(hash32(seed+s*173)%29)-14)*d[9]/100;
  return s*(1920/n())+off;
 }
 void generate(int only=-1){
  const auto& g=library[id]; int N=n(),q=N/4;
  if(id>=originals){
   if(id>=composed&&pulse==g.pulse&&feel==g.feel){
    unsigned char grid[8][64]={};
    for(auto e=firstPlayed(id);e!=lastPlayed(id);e++)
     grid[e->row][e->step]=std::max(grid[e->row][e->step],e->velocity);
    for(int r=0;r<8;r++)if(!(locks>>r&1)&&(only<0||only==r)){
     std::fill_n(v[r],64,0);
     for(int s=0;s<4*N;s++){
      int strike=grid[r][s];
      unsigned h=hash32(seed*127u+r*31u+s*131u+id*173u);
      if(d[r]<50&&int(h%100)>=2*d[r])strike=0;
      if(!strike&&d[r]>50&&int(h%100)<d[r]-50)strike=80;
      if(r>=6&&d[8]>0&&s>=4*N-d[8]*N/100&&((s%N)/2)%2==r-6)strike=99;
      if(strike)v[r][s]=std::clamp(strike+(d[11]-70)/2+(int(h/100%25)-12)*d[9]/35,1,127);
     }
    }
    return;
   }
   // Recall the exact phrase at neutral density. A pulse change re-grids
   // all four bars. Feel edits move backbeats while retaining ghost notes.
   const int old=g.pulse==3?12:16;
   for(int r=0;r<8;r++){
    if((locks>>r&1)||(only>=0&&r!=only))continue;
    std::memset(v[r],0,64);
    for(int s=0;s<4*N;s++){
     int k=s%N,b=k/q,t=k%q;
     int original=s/N*old+std::min(old-1,(k*old+N/2)/N);
     bool hit=((g.row[r]>>original)&1)!=0;
     if(N!=old){
      hit=false;
      for(int j=0;j<old;j++)if(std::min(N-1,(j*N+old/2)/old)==k&&(g.row[r]>>(s/N*old+j)&1))hit=true;
     }
     bool soft=r==1&&(g.ghost>>original&1);
     if(r==1&&feel!=g.feel)hit=soft||(feel==0?k==q*2:feel==1?(!t&&b%2):t==q-1-(q==4));
     if((r==2||r==4)&&g.row[r]&&pulse!=g.pulse)
      hit=pulse==0?!t:pulse==1?k%2==0:pulse==2||t!=1;
     unsigned h=hash32(seed*127u+r*31u+s*131u+id*173u);
     if(d[r]<50&&int(h%100)>=2*d[r]&&!(r==0&&!k))hit=false;
     if(d[r]>50&&int(h%100)<(d[r]-50)*(r==0?2:1))hit=true;
     if(!d[r])hit=false;
     if(r>=6&&d[8]>0&&s>=4*N-d[8]*N/100&&((s%N)/2)%2==r-6)hit=true;
     int base=soft?43:r==0?113:r==1?111:r==5?108:r>=6?102:96;
     int accent=soft?0:!t?3:t*2==q||t==2?-10:-17;
     int velocity=base+accent+(d[11]-70)/2+(int(h/100%25)-12)*d[9]/35;
     v[r][s]=hit?std::clamp(velocity,1,127):0;
    }
   }
   for(int s=0;s<4*N;s++)if(v[3][s]&&!(locks&4))v[2][s]=0;
   return;
  }
  for(int r=0;r<8;r++){
   if((locks>>r&1)||(only>=0&&only!=r))continue;
   for(int s=0;s<4*N;s++){
    int k=s%N,b=k/q,t=k%q;
    auto randAt=[&](int a){return int(hash32(seed*731u+s*271u+r*1327u+a)%100);};
    bool hit=false;
    switch(r){
     case 0: hit=g.kick>>(N==(g.pulse==3?12:16)?k:int(std::round(k*(g.pulse==3?12.:16.)/N))%16)&1;break;
     case 1:hit=feel==0?k==2*q:feel==1?(!t&&b%2):t==2;break;
     case 2:hit=pulse==0?!t:pulse==1?k%2==0:pulse==2?true:t!=1;break;
     case 3:hit=k==N-(q==3?1:2);break;
     case 4:hit=pulse==3?t!=1:pulse==0?!t:pulse==2||k%2==0;break;
     case 5:hit=k==0;break;
     default:hit=(k%2==0&&b%2==7-r);break;
    }
    int level=d[r];
    bool anchor=(r==0&&!k)||(r==1&&hit);
    bool play=level>0&&(anchor||randAt(0)<(hit?level*2:std::max(0,level-50)*(r==5?0:1)));
    if(r==5&&level>50&&k==2*q)play=randAt(9)<level-50;
    if(r==0&&level==100)play=true;

    if(r==1&&!hit&&level>0&&randAt(4)<d[9]/3)play=true;
    if((r==6||r==7)&&s>=4*N-d[8]*N/100&&d[8]>0&&((s%N)/2)%2==r-6)play=true;
    int vel=54+d[11]*3/5-(t?17:0)+(randAt(6)-50)*d[9]/250;
    if(r==1&&!hit)vel=38+randAt(5)%20;
    v[r][s]=play?std::clamp(vel,1,127):0;
   }
  }
  for(int s=0;s<4*N;s++)if(v[3][s]&&!(locks&4)&&(only<0||only==3))v[2][s]=0;
 }
 void select(int i){
  id=i;const auto& g=library[i];pulse=g.pulse;feel=g.feel;locks=0;seed=1;
  if(i>=originals){
   for(int r=0;r<8;r++)d[r]=g.row[r]?50:0;
   d[8]=0;d[9]=i>=composed?0:i<1236?22:i<2436?12:34;d[10]=0;d[11]=70;
   generate();return;
  }
  int a[]={50,50,g.lead>=2?0:50,g.lead==1?50:0,g.lead==2?50:0,15,g.lead==3?50:0,g.lead==3?50:0};
  std::copy(a,a+8,d);generate();
 }
};
#include "arranger.h"
