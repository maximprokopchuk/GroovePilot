#pragma once
// The original DrumGizmo archives stay outside the plug-in. Load once on
// a worker, publish immutable takes and keep them alive until module teardown.
struct DeepBank {
 struct Entry {int kit,art;const char* path;};
 inline static constexpr Entry sources[]={
 #include "sound/layers.inc"
 };
 static constexpr int count(int pack){return pack?413:352;}
 std::vector<Take> layers[3][19];
 std::atomic<int> progress{0};
 std::atomic<bool> stop{false};
 std::thread worker;
 ~DeepBank(){stop=true;if(worker.joinable())worker.join();}
 bool ready()const{return progress.load()==100;}
 static File bookmark(int pack){
  return File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Groove Pilot")
      .getChildFile(pack?"CrocellKit.path":"DRSKit.path");
 }
 void reopen(int pack){
  auto f=bookmark(pack);
  if(f.getSize()<=0||f.getSize()>8192)return;
  auto path=f.loadFileAsString().trim();
  if(File::isAbsolutePath(path))start(File(path),pack,false);
 }
 void start(File root,int pack,bool save){
  if(progress>0)return;
  if(worker.joinable())worker.join();
  progress=1;
  worker=std::thread([this,root,pack,save]{
   auto dir=root;
   String folder=pack?"CrocellKit":"DRSKit";
   if(root.getChildFile(folder).isDirectory())dir=root.getChildFile(folder);
   int n=0;int64 frames=0;
   for(auto& e:sources)if((e.kit==1)==bool(pack)){
    if(stop)return;
    auto& t=layers[e.kit][e.art].emplace_back();
    if(!read(dir.getChildFile(e.path),e,t,frames)){
     for(auto& kit:layers)for(auto& art:kit)art.clear();
     progress=-1;return;
    }
    progress=1+97*(++n)/count(pack);
   }
   if(save){
    auto f=bookmark(pack);
    f.getParentDirectory().createDirectory();
    saved=f.replaceWithText(dir.getFullPathName());
   }
   progress=100;
  });
 }
 std::atomic<bool> saved{true};
 static bool read(File file,const Entry& entry,Take& take,int64& frames){
  WavAudioFormat format;
  std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(new FileInputStream(file),true));
  bool metal=entry.kit==1;
  if(!reader||reader->numChannels!=(metal?15:13)||reader->sampleRate!=(metal?48000:44100)||
     reader->lengthInSamples<64||reader->lengthInSamples>2000000||
     (frames+=reader->lengthInSamples)>55000000)return false;
  int n=int(reader->lengthInSamples),art=entry.art;
  int rows[]={0,1,2,3,4,5,6,7,1,2,3,4,5,6,5,1,2,3,0};
  int row=rows[art];
  AudioBuffer<float> in(int(reader->numChannels),n);
  if(!reader->read(in.getArrayOfWritePointers(),in.getNumChannels(),0,n))return false;
  // Source channel order from DRSKit 2.1 / CrocellKit 1.1 instrument XML.
  int oh=metal?8:5,hat=metal?4:2,kick=metal?5:3,ride=metal?10:7;
  int snare=metal?12:9,tom=metal?13:10,floor=metal?3:12;
  int spot[]={kick,snare,hat,hat,ride,art==5?oh:oh+1,art==13?(metal?2:11):tom,floor};
  auto channels=in.getArrayOfReadPointers();
  auto at=[&](int ch,int i){return channels[ch][i];};
  take.rate=int(reader->sampleRate);take.width=7;
  take.pcm.resize(n*7);
  float peak[5]={},rms[5]={};
  AudioBuffer<float> mix(7,n);
  constexpr int group[]={0,1,1,2,2,3,4};
  int window=std::min(n,take.rate/9);
  for(int i=0;i<n;i++){
   float direct=at(spot[row],i);
   if(row==0)direct+=.35f*at(kick+1,i);
   if(row==1)direct-=.29f*at(snare-1,i);
   float spill=0;
   for(int mic:{kick,hat,ride,tom,floor})if(mic!=spot[row])spill+=at(mic,i);
   float x[]={direct,at(oh,i),at(oh+1,i),at(0,i),at(1,i),spill*.25f,row==1?0.f:at(snare-1,i)};
   for(int j=0;j<7;j++){
    if(!std::isfinite(x[j])||std::abs(x[j])>16)return false;
    mix.setSample(j,i,x[j]);
    int g=group[j];peak[g]=std::max(peak[g],std::abs(x[j]));
    if(i<window)rms[g]+=x[j]*x[j];
   }
  }
  if(peak[0]<1.e-7f)return false;
  float scale[5];
  for(int j=0;j<5;j++){
   float power=std::sqrt(rms[j]/(window*(j==1||j==2?2:1)));
   scale[j]=std::min(.87f/std::max(.000001f,peak[j]),.145f/(.000001f+power+.063f*peak[j]));
   if(j>=3)scale[j]=std::min(scale[j],scale[0]*2.5f);
  }
  int fade=std::min(n/4,take.rate/25);
  for(int i=0;i<n;i++)for(int j=0;j<7;j++)
   take.pcm[i*7+j]=int16_t(32767.f*mix.getSample(j,i)*scale[group[j]]*std::min(1.f,(n-i-1)/float(fade)));
  return true;
 }
};
