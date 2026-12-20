#include <juce_audio_utils/juce_audio_utils.h>
#include "rhythm.h"
using namespace juce;
#include "sampler.h"
#include "follow.h"
static int rowOf(int note){
 for(int i=0;i<8;i++)if(notes[i]==note)return i;
 switch(note){case 35:return 0;case 40:case 37:return 1;case 44:return 2;case 53:return 4;case 52:case 57:return 5;case 50:return 6;case 47:case 43:case 45:return 7;}return -1;
}
#include "miditools.h"
#include "ambience.h"
inline constexpr const char* busNames[]={"Kick","Snare","Hi-hat","Open hat","Ride","Crash","High tom","Floor tom","Overheads","Room","Bleed","Snare wires","Ambience"};
inline constexpr int16_t spill[8][22050]={
#include "sound/spill.inc"
};
class Pilot:public AudioProcessor {
public:
 std::atomic<int> currentPart{-1},currentBar{0};
 BarPlan plan;int cached=-1,offPitch[8]={};double cachedBpm=0;
 unsigned generation=1,seen=0;
 SpinLock guard; Pattern state,p;
 std::atomic<bool> run{false},host{false},paused{false};
 std::atomic<int> step{-1},preview{-1},tempo{120};
 int off[8]={};
 #include "engine.h"
 double phase=0,sr=44100;bool playing=false;
 MidiBuffer output;
 static BusesProperties routing(){
  BusesProperties b;b.addBus(false,"Out",AudioChannelSet::stereo(),true);
  for(auto name:busNames)b.addBus(false,name,AudioChannelSet::stereo(),false);
  return b;
 }
 bool isBusesLayoutSupported(const BusesLayout& layout)const override{
  if(!layout.inputBuses.isEmpty()||layout.outputBuses.size()!=14||
     layout.outputBuses[0]!=AudioChannelSet::stereo())return false;
  for(const auto& set:layout.outputBuses)if(!set.isDisabled()&&set!=AudioChannelSet::stereo())return false;
  return true;
 }
 Pilot():AudioProcessor(routing()){
  state.select(originals);state.player.set(0);state.capture={0,15,19,0,1,1,0};p=state;
 }
 Pattern read(){SpinLock::ScopedLockType lock(guard);return state;}
 void write(const Pattern& a){SpinLock::ScopedLockType lock(guard);state=a;++generation;}
 const String getName()const override{return "Groove Pilot";}
 bool acceptsMidi()const override{return true;}
 bool producesMidi()const override{return true;}
 double getTailLengthSeconds()const override{return 13;}
 int getNumPrograms()override{return 1;}
 int getCurrentProgram()override{return 0;}
 void setCurrentProgram(int)override{}
 const String getProgramName(int)override{return "Groove Pilot";}
 void changeProgramName(int,const String&)override{}
 void getStateInformation(MemoryBlock& b)override{encodeProject(snapshot(),b);}
 void setStateInformation(const void* data,int len)override{
  Snapshot a;if(decodeProject(a,data,len))restore(a);
 }
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
 void prepareToPlay(double rate,int block)override{sr=rate;phase=0;cached=-1;playing=false;output.ensureSize(4096+block);resetAudio();pedal=0;for(int& x:off)x=0;}
 void releaseResources()override{}
 void processBlock(AudioBuffer<float>& audio,MidiBuffer& midi)override{
  ScopedNoDenormals no;
  {SpinLock::ScopedTryLockType l(guard);if(l.isLocked()&&seen!=generation){
   if(p.song!=state.song)phase=0;
   if(user!=activeKit){
    for(auto& v:voices)if(v.custom)v={};
    retired.swap(activeKit);activeKit=user;
   }
   p=state;cached=-1;seen=generation;coefficients();
  }}
  audio.clear();output.clear();connectOutputs(audio);
  int bars=p.bars();double duration=bars*1920.;bool synced=false;double bpm=p.bpm;
  if(p.autoSync)if(auto* h=getPlayHead())if(auto pos=h->getPosition())if(pos->getIsPlaying()){
   synced=true;bpm=jlimit(1.,999.,pos->getBpm().orFallback(bpm));
   if(auto ppq=pos->getPpqPosition()){phase=fmod(*ppq*480,duration);if(phase<0)phase+=duration;}
  }
  if(synced)paused=false;
  if(host.exchange(synced)&&!synced){run=false;paused=false;}
  bool active=synced||run.load();tempo=int(bpm+.5);
  if(!active&&!paused){phase=0;step=-1;}
  if(playing&&!active){for(auto& v:voices)v={};ambience.clear();}
  playing=active;
  int len=audio.getNumSamples();double delta=bpm*8/sr;
  auto it=midi.begin();
  int r0=preview.exchange(-1);if(r0>=0)hit(r0%8,r0<8?112:r0/8);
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
     output.addEvent(MidiMessage::noteOn(10,h.note,(uint8)h.velocity),i);
     int end=i+std::max(1,int(std::min(24,1920-h.tick)/delta));
     if(end<len)output.addEvent(MidiMessage::noteOff(10,h.note),end);
     else{off[r]=end-len+1;offPitch[r]=h.note;}
    }
   }
   phase=fmod(phase+len*delta,duration);
  }else if(!paused){currentPart=-1;currentBar=0;}
  auto gen=output.begin();
  for(int i=0;i<len;i++){
   auto trigger=[&](auto& cur,auto end,bool external){
    while(cur!=end&&(*cur).samplePosition<=i){
     auto e=*cur;++cur;if(e.numBytes!=3)continue;
     int kind=e.data[0]&240,note=e.data[1],vel=e.data[2];
     if(kind==176&&note==4){
      if((p.capture.pedal||p.player.enabled)&&vel>hatCC&&vel>=40){
       // Progressive closure. A hard closure stops the wash sooner.
       chokeHat(float(std::exp(-1/(sr*(.005+.082*(127-vel)/87.)))));
      }else if(vel>95)chokeHat();
      hatCC=vel;
     }
     if(kind==160&&vel&&p.player.enabled){
      int row=p.mapped(note);if(row<0)row=rowOf(note);
      if(row==4||row==5)for(auto& v:voices)if(v.row==row&&v.gain)v.fall=std::min(v.fall,choke);
     }
     if(kind==176&&(note==120||note==123))for(auto& v:voices)v.fall=choke;
     if(kind!=144||!vel)continue;
     int r=p.mapped(note),art=-1;
     if(r<0){r=rowOf(note);art=extraArt(note);}
     if(!p.capture.pedal&&external&&r==2&&note==42&&hatCC>=0&&hatCC<96){r=3;art=hatCC<40?3:10;}
     hit(r,vel,art);
    }
   };
   trigger(gen,output.end(),false);trigger(it,midi.end(),true);
   renderFrame(audio,i);
  }
  for(int r=0;r<8;r++){peaks[r].store(peak[r]);peak[r]*=float(std::exp(-len/(.18*sr)));}
  midi.swapWith(output);
 }
};
#include "editor.h"
AudioProcessorEditor* Pilot::createEditor(){return new Panel(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Pilot;}
