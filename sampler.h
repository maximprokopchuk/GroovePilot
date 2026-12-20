#pragma once
#include <vector>
#include <memory>
#include <array>
#include <thread>

struct Sample {
 const int16_t* data=nullptr;
 int len=0, rate=44100, width=2;
};
struct Take {
 int rate=0, width=2;
 std::vector<int16_t> pcm;
 Sample view()const{return {pcm.data(),int(pcm.size()/width),rate,width};}
};
using UserKit=std::array<std::shared_ptr<const Take>,8>;
struct Snapshot {Pattern beat;UserKit user;};
static constexpr int userLimit=6*96000;
static constexpr int maxProject=sizeof(Pattern)+8*(userLimit*4+8);
static void encodeProject(const Snapshot& s,MemoryBlock& block){
 block.replaceAll(&s.beat,sizeof(Pattern));
 for(int r=0;r<8;r++)if(s.beat.mix.channel[r].source==7&&s.user[r]){
  auto& t=*s.user[r];int header[]={t.rate,int(t.pcm.size()/2)};
  block.append(header,sizeof header);block.append(t.pcm.data(),t.pcm.size()*2);
 }
}
static bool decodeProject(Snapshot& out,const void* bytes,int len){
 if(!bytes||len<4||len>maxProject)return false;
 Snapshot s;
 int version;std::memcpy(&version,bytes,4);
 int base=version==1?sizeof(BaseBeat):version==2?23280:version==3||version==4?oldPatternSize:version==5?v5Size:sizeof(Pattern);
 if(len<base)return false;
 if(!decodeState(s.beat,bytes,base))return false;
 auto* cur=static_cast<const char*>(bytes)+base;len-=base;
 for(int r=0;r<8;r++)if(s.beat.mix.channel[r].source==7){
  if(len<8)return false;
  int h[2];std::memcpy(h,cur,8);len-=8;cur+=8;
  if(h[0]<8000||h[0]>192000||h[1]<2||h[1]>userLimit||4*h[1]>len)return false;
  auto t=std::make_shared<Take>();t->rate=h[0];t->pcm.resize(2*h[1]);
  std::memcpy(t->pcm.data(),cur,h[1]*4);len-=4*h[1];cur+=4*h[1];s.user[r]=t;
 }
 if(len)return false;
 out=std::move(s);return true;
}
static std::unique_ptr<AudioFormatReader> waveReader(File f){
 WavAudioFormat format;
 std::unique_ptr<AudioFormatReader> r(format.createReaderFor(new FileInputStream(f),true));
 if(!r||r->numChannels<1||r->numChannels>2||r->lengthInSamples<2||
    !(r->sampleRate>=8000&&r->sampleRate<=192000))return {};
 return r;
}
static std::shared_ptr<const Take> importTake(File file){
 auto r=waveReader(file);if(!r||r->lengthInSamples>userLimit)return {};
 int n=int(r->lengthInSamples);
 AudioBuffer<float> tmp(2,n);if(!r->read(&tmp,0,n,0,true,true))return {};
 auto t=std::make_shared<Take>();t->rate=int(r->sampleRate);t->pcm.resize(n*2);
 for(int i=0;i<n;i++)for(int c=0;c<2;c++){
  float x=tmp.getSample(r->numChannels==1?0:c,i);
  if(!std::isfinite(x))return {};
  t->pcm[2*i+c]=int16_t(std::clamp(x,-1.f,1.f)*32767);
 }
 return t;
}

#include "deep.h"
struct StudioBank {
 DeepBank deep[2];
 std::vector<Take> hits[9][16];
 MemoryBlock old;Sample legacy[48];
 bool ready=false,classic=false,tama=false,sessions=false;
 bool has(int kit)const{return kit<3?classic:kit<6?ready:kit==6?tama:sessions;}
 StudioBank(){
  auto dir=File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Groove Pilot");
  if(!dir.getChildFile("Live.gpb").existsAsFile()){
   #if JUCE_MAC
    dir=File("/Library/Application Support/Groove Pilot");
   #elif JUCE_WINDOWS
    dir=File::getSpecialLocation(File::globalApplicationsDirectory).getChildFile("Groove Pilot");
   #else
    dir=File("/usr/share/groove-pilot");
   #endif
  }
  if(!dir.getChildFile("Live.gpb").existsAsFile())
   dir=File::getSpecialLocation(File::currentExecutableFile).getParentDirectory();
  auto file=dir.getChildFile("bank.bin");
  if(file.getSize()==14191340&&file.loadFileAsData(old)){
   auto* cur=static_cast<const char*>(old.getData());int len=int(old.getSize());
   for(auto& s:legacy){
    if(len<4)return;
    int frames=int(ByteOrder::littleEndianInt(cur));
    if(frames<=0||frames>(len-4)/4)return;
    s={reinterpret_cast<const int16_t*>(cur+4),frames};cur+=4+4*frames;len-=4+4*frames;
   }
   classic=true;
  }
  ready=decode(dir.getChildFile("Live.gpb"),0x334c5047,376,0,3);
  tama=decode(dir.getChildFile("Tama.gpb"),0x34545047,104,3,4);
  sessions=decode(dir.getChildFile("Sessions.gpb"),0x34535047,400,4,9);
  for(int k=0;k<2;k++)deep[k].reopen(k);
 }
 bool decode(File path,int magic,int num,int first,int limit){
  const int width=first==4?1:5;
  FileInputStream input(path);
  if(!input.openedOk()||input.readInt()!=magic||input.readInt()!=num)return false;
  struct Job { int kit,art,index,frames,rate;int64 offset; };
  std::vector<Job> jobs;
  int64 frames=0;
  for(int j=0;j<num;j++){
   int bank=input.readByte(),art=input.readByte(),i=input.readByte(),n=input.readByte();
   int rate=input.readInt(),count=input.readInt();
   if(bank<first||bank>=limit||unsigned(art)>=16||i!=int(hits[bank][art].size())||n>24||i>=n||
      (rate!=44100&&rate!=48000)||count<2||count>310000||(frames+=count)>53000000)return false;
   jobs.push_back({bank,art,i,count,rate,input.getPosition()});
   hits[bank][art].emplace_back();
   for(int k=0;k<(width==5?3:1);k++){
    int size=input.readInt();
    if(size<1||size>2000000||!input.setPosition(input.getPosition()+size))return false;
   }
  }
  std::atomic<int> next{0},done{0};
  auto load=[&]{
   OggVorbisAudioFormat format;
   FileInputStream stream(path);
   while(true){
    int j=next++;
    if(j>=int(jobs.size()))return;
    auto [kit,art,index,count,rate,offset]=jobs[j];
    if(!stream.setPosition(offset))return;
    auto& t=hits[kit][art][index];
    t.width=width;t.rate=rate;t.pcm.resize(width*count);
    int pos=0;
    for(int stem=0;stem<(width==5?3:1);stem++){
     int size=stream.readInt(),channels=stem==0?1:2;
     if(size<1||size>2000000)return;
     MemoryBlock data;
     if(stream.readIntoMemoryBlock(data,size)!=size)return;
     std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(new MemoryInputStream(data,false),true));
     if(!reader||reader->numChannels!=channels||reader->lengthInSamples!=count||reader->sampleRate!=rate)return;
     AudioBuffer<float> b(channels,count);
     if(!reader->read(&b,0,count,0,true,true))return;
     for(int c=0;c<channels;c++,pos++){
      auto* p=b.getReadPointer(c);
      for(int k=0;k<count;k++)t.pcm[k*width+pos]=int16_t(std::clamp(p[k],-1.f,1.f)*32767);
     }
    }
    done++;
   }
  };
  // Decode before audio starts, once per loaded module, shared across tracks.
  std::vector<std::thread> workers;
  for(unsigned i=1;i<std::min(4u,std::thread::hardware_concurrency());i++)workers.emplace_back(load);
  load();
  for(auto& worker:workers)worker.join();
  if(done!=num)return false;
  for(int id=first;id<limit;id++)for(int art=0;art<8;art++)if(hits[id][art].empty())return false;
  return true;
 }
};
struct Voice{
 Sample sound;
 double pos=0,rate=1;
 float gain=0,fall=1;
 int row=0;
 bool custom=false,wash=false;
 double micPos=0;
};
static int extraArt(int note){
 switch(note){
  case 37:return 8;case 44:return 9;case 53:return 11;case 57:return 12;
  case 45:case 47:return 13;case 52:return 14;case 40:return 15;
 }
 return -1;
}
