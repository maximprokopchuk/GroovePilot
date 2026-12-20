#pragma once
#include <array>
constexpr int maxParts=16;
constexpr const char* labels[]={"Intro","Verse","Pre","Chorus","Bridge","Solo","Break","Outro","Build","Drop"};
struct Clip:BaseBeat {
 int morph=0,target=-1,followAmount=0,sourceSteps=16,sourceBars=0,human=0;
 int cycle[8]={},pulses[8]={};
 unsigned char riff[64]={};
 BaseBeat other;
 void select(int i){
  BaseBeat::select(i);
  morph=0;followAmount=0;
  std::fill_n(cycle,8,0);std::fill_n(pulses,8,0);
 }
 void preset(int j){
  auto& a=*this;int i=id;a.select(i);a.seed=10+j+i*16;
  if(j%4==1)a.feel=0;
  if(j%4==2)a.feel=2;
  if(j%4==3)a.pulse=3;
  switch(j/4){
  case 0:a.d[0]=42;a.d[8]=0;a.d[9]=12;break;
  case 1:a.d[0]=60;a.d[3]=30;a.d[5]=40;a.d[8]=30;break;
  case 2:a.d[0]=65;a.d[2]=0;a.d[3]=0;a.d[4]=50;a.d[5]=50;a.d[8]=50;break;
  case 3:a.d[0]=70;a.d[6]=35;a.d[7]=30;a.d[8]=80;a.d[9]=35;break;
  }
  a.generate();
 }
 int value(int row,int s)const{
  int k=cycle[row]?s%std::min(cycle[row],4*n()):s%(4*n());
  int v0=v[row][k];
  if(locks>>row&1)return v0;
  if(target>=0&&morph){
   int b=0;for(int i=0;i<4*other.n();i++)if(std::min(4*n()-1,(i*n()+other.n()/2)/other.n())==k)b=std::max(b,int(other.v[row][i]));
   if(v0&&b)v0=(v0*(100-morph)+b*morph)/100;
   else if(int(hash32(k+row*97u+seed)%100)<morph)v0=b;
  }
  if(row==0&&sourceBars&&followAmount){
   int pos=k%(n()*sourceBars),b=0;
   for(int i=0;i<sourceSteps*sourceBars;i++)
    if(std::min(n()*sourceBars-1,(i*n()+sourceSteps/2)/sourceSteps)==pos)b=std::max(b,int(riff[i]));
   if(v0&&b)v0=(v0*(100-followAmount)+b*followAmount)/100;
   else if(int(hash32(k+831u)%100)<followAmount)v0=b;
  }
  return v0;
 }
};
struct Part {
 Clip clip;
 int label=1,bars=4,level=100,fill=0;
};
#include "mixstate.h"
#include "performance.h"
struct Capture {
 int packs=0,bleed=0,wires=0,opening=0,pedal=0,natural=1,stemsOnly=0;
 bool valid()const{
  return unsigned(packs)<=3&&unsigned(bleed)<=100&&unsigned(wires)<=100&&
         unsigned(opening)<=100&&unsigned(pedal)<=1&&unsigned(natural)<=1&&unsigned(stemsOnly)<=1;
 }
};
struct Pattern:Clip {
 int count=0,song=0;
 int mapping[8]={36,38,42,46,51,49,48,41};
 int mapped(int note)const{for(int r=0;r<8;r++)if(mapping[r]==note)return r;return -1;}
 Part parts[maxParts];
 Mix mix;
 Performance player;
 Capture capture;
 void select(int i){
  Clip::select(i);
  if(i>=composed){player.enabled=0;capture.natural=1;human=0;}
 }
 Pattern(){version=6;kit=3;}
 int bars()const{
  if(!song||!count)return 4;
  int b=0;for(int i=0;i<count;i++)b+=parts[i].bars;return b;
 }
 int locate(int& bar)const{
  if(song)for(int i=0;i<count;i++){
   if(bar<parts[i].bars)return i;
   bar-=parts[i].bars;
  }
  return -1;
 }
 void recall(int index){
  int speed=bpm,sync=autoSync,mute=muted,bank=kit;
  static_cast<Clip&>(*this)=parts[index].clip;
  version=6;bpm=speed;autoSync=sync;muted=mute;kit=bank;song=0;
 }
 void append(int label){
  if(count>=maxParts)return;
  parts[count++]={static_cast<const Clip&>(*this),label,4,100,0};
 }
 void arrange(){
  count=0;
  int types[]={0,1,2,3,1,3,4,3,7},lengths[]={4,8,4,8,8,8,4,8,4};
  int levels[]={70,85,94,110,88,110,80,115,78};
  for(int j=0;j<9;j++){
   append(types[j]);auto& part=parts[j];part.bars=lengths[j];part.level=levels[j];part.fill=j!=8;
   auto& c=part.clip;
   for(int s=0;s<4*c.n();s++){
    if(types[j]==3&&!(locks&20)){c.v[4][s]=std::max(c.v[4][s],c.v[2][s]);c.v[2][s]=0;}
    if(types[j]==0&&s%2&&!(locks&1))c.v[0][s]=0;
    if(types[j]==4&&!(locks&2))c.v[1][s]=(s%c.n()==c.n()/2?110:0);
    if(types[j]==3&&s==0&&!(locks&32))c.v[5][s]=115;
   }
  }
  song=1;
 }
};
inline bool validBeat(const BaseBeat& a){
 if(unsigned(a.autoSync)>1||unsigned(a.muted)>1||unsigned(a.seed)>100000000||unsigned(a.id)>=total||unsigned(a.kit)>11||unsigned(a.feel)>2||unsigned(a.pulse)>3||a.bpm<30||a.bpm>300)return false;
 for(auto x:a.d)if(unsigned(x)>100)return false;
 for(auto& row:a.v)for(auto x:row)if(x>127)return false;
 return true;
}
inline bool validClip(const Clip& c){
 if(!validBeat(c)||!validBeat(c.other)||unsigned(c.morph)>100||c.target< -1||c.target>=total||
 unsigned(c.followAmount)>100||unsigned(c.human)>1||unsigned(c.sourceBars)>4||(c.sourceSteps!=12&&c.sourceSteps!=16))return false;
 for(int i:c.cycle)if(unsigned(i)>64)return false;
 for(int i:c.pulses)if(unsigned(i)>16)return false;
 for(auto v:c.riff)if(v>127)return false;
 return true;
}
constexpr int oldPatternSize=23560;
constexpr int v5Size=23612;
static_assert(v5Size==oldPatternSize+sizeof(Performance)&&sizeof(Pattern)==v5Size+sizeof(Capture));
inline bool decodeState(Pattern& dest,const void* bytes,int len){
 if(!bytes||len<4)return false;
 int version;std::memcpy(&version,bytes,4);
 Pattern a;
 if((version==1&&len==sizeof(BaseBeat))||(version==2&&len==23280)){
  std::memcpy(&a,bytes,len);
  if(unsigned(a.kit)>2)return false;
  a.mix.legacy();
 }else if((version==3||version==4)&&len==oldPatternSize){
  std::memcpy(&a,bytes,len);
  if(version==3&&(a.kit>5||a.id>=originals))return false;
 }else if(version==5&&len==v5Size)std::memcpy(&a,bytes,len);
 else if(version==6&&len==sizeof(Pattern))std::memcpy(&a,bytes,len);
 else return false;
 a.version=6;
 if(!a.capture.valid()||!a.player.valid()||!a.mix.valid()||unsigned(a.count)>maxParts||unsigned(a.song)>1||(a.song&&!a.count)||!validClip(a))return false;
 for(const auto& part:a.parts)if(unsigned(part.label)>=10||part.bars<1||part.bars>32||
 unsigned(part.level)>150||unsigned(part.fill)>1||!validClip(part.clip))return false;
 for(int i=0;i<8;i++)if(unsigned(a.mapping[i])>127||a.mapped(a.mapping[i])!=i)return false;
 dest=a;return true;
}
struct Strike {int tick,row,velocity,note,offset=0;bool ghost=false;};
struct BarPlan {
 std::array<Strike,288> hits;
 int size=0,section=-1,local=0,steps=16,bank=0;
 void build(const Pattern& a,int bar,double bpm){
  local=bar;section=a.locate(local);
  const Part* part=section<0?nullptr:&a.parts[section];
  const Clip& c=part?part->clip:static_cast<const Clip&>(a);
  steps=c.n();bank=c.kit;size=0;
  bool real=a.capture.natural&&c.id>=composed&&c.pulse==library[c.id].pulse&&c.feel==library[c.id].feel;
  bool fill=part&&part->fill&&local==part->bars-1;
  for(int r=0;r<8;r++){
   int div=c.pulses[r]?c.pulses[r]:steps;
   for(int k=0;k<div;k++){
    int s=local*div+k;
    int vel=c.value(r,s);
    if(c.pulses[r]&&!c.cycle[r])vel=k?82:108;
    int t=c.pulses[r]?1920*k/div:std::max(0,c.tick(s%(4*steps))-1920*(local%4));
    if(fill&&k*4>=div*3&&!(c.locks>>r&1)&&!c.pulses[r]){
     if(r==6||r==7)vel=r==(k<div-2?6:7)?110:0;
     else if(r!=0)vel=0;
    }
    if(part)vel=std::min(127,vel*part->level/100);
    if(!vel)continue;
    int start=size;
    if(real&&!c.pulses[r]&&!c.cycle[r]&&!(fill&&k*4>=div*3)){
     // Several quiet strokes can belong to a single grid cell. Preserve
     // their individual timing and relative velocities when editing it.
     int step=s%(4*steps),peak=0;
     for(auto e=firstPlayed(c.id);e!=lastPlayed(c.id);e++)if(e->row==r&&e->step==step)
      peak=std::max(peak,int(e->velocity));
     if(peak)for(auto e=firstPlayed(c.id);e!=lastPlayed(c.id);e++)if(e->row==r&&e->step==step){
      int shift=c.tick(step)-step*(1920/steps);
      int pos=std::clamp(e->tick%1920+shift,0,1919);
      int note=a.mapping[r];
      if(note==notes[r]&&a.mapped(e->note)<0&&!a.mix.channel[r].articulation)note=e->note;
      hits[size++]={pos,r,std::clamp((vel*e->velocity+peak/2)/peak,1,127),note};
     }
    }
    if(start==size)hits[size++]={t,r,vel,a.mapping[r]};
   }
  }
  sortHits();
  if(c.human)limitLimbs(bpm);
  if(a.player.enabled)perform(a,c,bar,bpm);
  if(real){
   int next[8];std::fill_n(next,8,1945);
   for(int i=size-1;i>=0;i--){
    auto& h=hits[i];h.tick=std::min(h.tick,next[h.row]-26);next[h.row]=h.tick;
   }
   int prev[8];std::fill_n(prev,8,-26);
   for(int i=0;i<size;i++){
    auto& h=hits[i];h.tick=std::max(h.tick,prev[h.row]+26);prev[h.row]=h.tick;
   }
   sortHits();
  }
 }
 void sortHits(){
  std::sort(hits.begin(),hits.begin()+size,[](auto x,auto y){
   if(x.tick!=y.tick)return x.tick<y.tick;
   if(x.velocity!=y.velocity)return x.velocity>y.velocity;
   return x.row<y.row;
  });
 }
 void limitLimbs(double bpm){
  // A kick uses a foot. Other notes occupy one hand each.
  int last[2]={-10000,-10000},prev[2]={1,2},hat=-10000,kick=-10000,used=0;
  for(int i=0;i<size;i++){
   auto h=hits[i];int r=h.row;
   if(r==0){
    if(h.tick-kick<bpm*8*.045)continue;
    kick=h.tick;
   }else{
    if((r==2||r==3)&&h.tick-hat<bpm*8*.035)continue;
    int hand=last[0]<=last[1]?0:1;
    auto ready=[&](int side){return h.tick-last[side]>=bpm*8*(prev[side]==r?.072:.105);};
    if(!ready(hand))hand=1-hand;
    if(!ready(hand))continue;
    if(r==2||r==3)hat=h.tick;
    last[hand]=h.tick;prev[hand]=r;
   }
   hits[used++]=h;
  }
  size=used;
 }
 // The same deterministic performance is rendered for audition, host MIDI
 // and file export. Keep the 24-tick note-off inside its original bar.
 void perform(const Pattern& a,const Clip& c,int bar,double bpm){
  using P=Performance;
  const auto& player=a.player;
  const int* v=player.amount;
  const unsigned take=hash32(player.seed*11939u+bar*7919u+c.seed*11u+c.id);
  auto noise=[](unsigned n){return (int(hash32(n)%2001)-1000)/1000.;};
  const double ticks=bpm*.008; // ticks per millisecond at 480 PPQ
  int prev[8];std::fill_n(prev,8,-10000);
  for(int i=0;i<size;i++){
   auto& h=hits[i];int r=h.row,t=h.tick;
   if(c.locks>>r&1)continue;
   const int beat=(t+60)/480;
   const bool strong=std::abs(t-beat*480)<=36;
   const bool brass=r>=2&&r<=5;
   unsigned key=take+t*313u+r*3719u;
   double pocket=r==1?v[P::snare]:brass?v[P::cymbals]:0;
   // Small common motion per beat plus independent strokes. Anchor the
   // first kick and limit displacement at very fast host tempos.
   double jitter=.45*noise(take+beat)+.55*noise(key);
   int shift=std::clamp(int(std::round(ticks*(pocket+v[P::time]*jitter*(r==0?.45:1.)))),-30,30);
   int lower=std::clamp(prev[r]+26,0,1896);
   h.tick=std::clamp(t+(r==0&&t==0?0:shift),lower,1896);
   h.offset=h.tick-t;
   double gap=(h.tick-prev[r])/ticks;
   prev[r]=h.tick;
   double contour=brass?(strong?6:-11):strong?3:-3;
   if(h.velocity<64)contour=-4;
   double recovery=std::clamp((155.-gap)/95.,0.,1.);
   h.velocity=std::clamp(h.velocity+int(std::round((contour+noise(key+1)*6)*v[P::touch]*.01
          -recovery*v[P::rebound]*.16)),1,127);
   const auto& channel=a.mix.channel[r];
   int kit=sourceKit(channel.source,a.kit);
   if(!player.articulate||channel.articulation||kit<3||kit==11||a.mapping[r]!=notes[r])continue;
   int alt=-1;
   if(r==1&&strong&&h.velocity>=117&&kit==4)alt=40;
   if(r==4&&strong&&h.velocity>=96&&kit!=5&&(beat+bar)%2==0)alt=53;
   if(r==5&&((bar+beat)&1))alt=57;
   if(alt>=0&&a.mapped(alt)<0)h.note=alt;
  }
  // A light lead-in uses an empty subdivision before a real backbeat.
  // Never create a snare in a silent row and never displace another stroke.
  const int primary=size;
  if(v[P::ghosts]&&!(c.locks&2)&&!c.pulses[1]){
   for(int i=0;i<primary;i++){
    auto h=hits[i];
    if(h.row!=1||h.velocity<80)continue;
    unsigned key=hash32(take+293u*i);
    if(int(key%100)>=v[P::ghosts])continue;
    int pos=h.tick-1920/steps;
    if(pos<26||pos<ticks*75)continue;
    int hands=0;bool free=true;
    for(int j=0;j<size;j++){
     auto other=hits[j];if(!other.row)continue;
     int distance=std::abs(other.tick-pos);
     if(other.row==1&&distance<std::max(32.,ticks*75.))free=false;
     if(c.human&&distance<ticks*105.)hands++;
    }
    if(free&&hands<2)hits[size++]={pos,1,h.velocity*(25+int(key/100%12))/100,a.mapping[1],h.offset,true};
   }
  }
  sortHits();
 }
};
