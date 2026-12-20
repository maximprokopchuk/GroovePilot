#include <juce_audio_utils/juce_audio_utils.h>
#include "rhythm.h"
#ifdef GP_CMAKE
#include "BinaryData.h"
#define gpbank BinaryData::bank_bin
#else
extern "C" const unsigned char gpbank[];
#endif
using namespace juce;
struct Sample {const short* data; int len;};
struct Voice {Sample sound{};double pos=0,rate=1;float gain=0;int row=0;};
static int rowOf(int note){
 for(int i=0;i<8;i++)if(notes[i]==note)return i;
 switch(note){case 35:return 0;case 40:case 37:return 1;case 44:return 2;case 53:return 4;case 57:return 5;case 50:case 47:return 6;case 43:case 45:return 7;}return -1;
}
#include "miditools.h"
class Pilot:public AudioProcessor {
public:
 std::atomic<int> currentPart{-1},currentBar{0};
 BarPlan plan;int cached=-1,offPitch[8]={};double cachedBpm=0;
 unsigned generation=1,seen=0;
 SpinLock guard; Pattern state,p;
 std::atomic<bool> run{false},host{false};
 std::atomic<int> step{-1},preview{-1},tempo{120};
 Sample samples[48];Voice voices[64];int next=0,off[8]={};
 double phase=0,sr=44100;bool playing=false;
 MidiBuffer output;
 Pilot():AudioProcessor(BusesProperties().withOutput("Out",AudioChannelSet::stereo(),true)){
  auto ptr=gpbank;
  for(auto& s:samples){s.len=(int)ByteOrder::littleEndianInt(ptr);ptr+=4;s.data=reinterpret_cast<const short*>(ptr);ptr+=4*s.len;}
  state.select(0);p=state;
 }
 Pattern read(){SpinLock::ScopedLockType lock(guard);return state;}
 void write(const Pattern& a){SpinLock::ScopedLockType lock(guard);state=a;++generation;}
 const String getName()const override{return "Groove Pilot";}
 bool acceptsMidi()const override{return true;}
 bool producesMidi()const override{return true;}
 double getTailLengthSeconds()const override{return 5;}
 int getNumPrograms()override{return 1;}
 int getCurrentProgram()override{return 0;}
 void setCurrentProgram(int)override{}
 const String getProgramName(int)override{return "Groove Pilot";}
 void changeProgramName(int,const String&)override{}
 void getStateInformation(MemoryBlock& b)override{auto a=read();b.replaceAll(&a,sizeof a);}
 void setStateInformation(const void* data,int len)override{
  Pattern a;if(decodeState(a,data,len))write(a);
 }
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
 void prepareToPlay(double rate,int block)override{sr=rate;phase=0;playing=false;output.ensureSize(4096+block);for(auto& x:voices)x={};for(int& x:off)x=0;}
 void releaseResources()override{}
 void hit(int r,int vel){
  if(r<0||p.muted)return;
  if(r==2||r==3)for(auto& v:voices)if(v.row==3)v.gain=0;
  static const float levels[]={.75,.65,.25,.24,.31,.36,.56,.58};
  auto& v=voices[next++%64];next%=64;
  v={samples[(p.kit==1?24:0)+r*3+(vel<65?0:vel<100?1:2)],0,44100/sr*(p.kit==2?(r<2?1.12:.94):1.),levels[r]*vel/(127.f*32768.f),r};
 }
 void processBlock(AudioBuffer<float>& audio,MidiBuffer& midi)override{
  ScopedNoDenormals no;
  {SpinLock::ScopedTryLockType l(guard);if(l.isLocked()&&seen!=generation){
   if(p.song!=state.song)phase=0;
   p=state;cached=-1;seen=generation;
  }}
  audio.clear();output.clear();
  int bars=p.bars();double duration=bars*1920.;bool synced=false;double bpm=p.bpm;
  if(p.autoSync)if(auto* h=getPlayHead())if(auto pos=h->getPosition())if(pos->getIsPlaying()){
   synced=true;bpm=jlimit(1.,999.,pos->getBpm().orFallback(bpm));
   if(auto ppq=pos->getPpqPosition()){phase=fmod(*ppq*480,duration);if(phase<0)phase+=duration;}
  }
  if(host.exchange(synced)&&!synced)run=false;
  bool active=synced||run.load();tempo=int(bpm+.5);
  if(!active){phase=0;step=-1;}
  if(playing&&!active)for(auto& v:voices)v={};
  playing=active;
  int len=audio.getNumSamples();double delta=bpm*8/sr;
  auto it=midi.begin();
  int r0=preview.exchange(-1);if(r0>=0)hit(r0,112);
  for(int r=0;r<8;r++)if(off[r]){
   if(off[r]<=len||!active){output.addEvent(MidiMessage::noteOff(10,offPitch[r]),active?off[r]-1:0);off[r]=0;}else off[r]-=len;
  }
  if(active){
   phase=fmod(phase,duration);
   int begin=int(phase/1920.);
   for(int b=begin;b*1920.<phase+len*delta-1e-6;b++){
    int bar=b%bars;
    if(bar!=cached||cachedBpm!=bpm){plan.build(p,bar,bpm);cached=bar;cachedBpm=bpm;}
    currentPart=plan.section;currentBar=bar;
    step=(plan.local%4)*plan.steps+int(std::max(0.,phase-b*1920.)*plan.steps/1920.);
    for(int j=0;j<plan.size;j++){
     auto h=plan.hits[j];double t=b*1920.+h.tick-phase;
     if(t< -1e-6||t>=len*delta-1e-6)continue;
     int i=std::max(0,int(t/delta+1e-6)),r=h.row;
     output.addEvent(MidiMessage::noteOn(10,p.mapping[r],(uint8)h.velocity),i);
     int end=i+std::max(1,int(24/delta));
     if(end<len)output.addEvent(MidiMessage::noteOff(10,p.mapping[r]),end);
     else{off[r]=end-len+1;offPitch[r]=p.mapping[r];}
    }
   }
   phase=fmod(phase+len*delta,duration);
  }else{currentPart=-1;currentBar=0;}
  auto gen=output.begin();
  for(int i=0;i<len;i++){
   auto trigger=[&](auto& cur,auto end){while(cur!=end&&(*cur).samplePosition<=i){auto e=*cur;if(e.numBytes==3&&(e.data[0]&240)==144&&e.data[2])hit(p.mapped(e.data[1])>=0?p.mapped(e.data[1]):rowOf(e.data[1]),e.data[2]);++cur;}};
   trigger(gen,output.end());trigger(it,midi.end());
   float mix[2]={};
   for(auto& v:voices)if(v.gain){
    int k=int(v.pos);if(k+1>=v.sound.len){v.gain=0;continue;}
    auto* a=v.sound.data+2*k;
    for(int c=0;c<2;c++)mix[c]+=v.gain*(a[c]+(a[c+2]-a[c])*float(v.pos-k));
    v.pos+=v.rate;
   }
   for(int c=0;c<audio.getNumChannels();c++)audio.setSample(c,i,p.muted?0.f:std::tanh(mix[c%2]*(p.kit==2?1.85f:1.15f)));
  }
  midi.swapWith(output);
 }
};
#include "editor.h"
AudioProcessorEditor* Pilot::createEditor(){return new Panel(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Pilot;}
