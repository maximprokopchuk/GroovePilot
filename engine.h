// Included in Pilot. The audio thread owns voices and dynamics state.
// Keep imported PCM alive until it can be reclaimed on the editor/state thread.
 SharedResourcePointer<StudioBank> bank;
 UserKit user,activeKit,retired;
 Snapshot snapshot(){SpinLock::ScopedLockType lock(guard);return {state,user};}
 void restore(const Snapshot& s){
  UserKit previous,trash;
  SpinLock::ScopedLockType lock(guard);
  previous.swap(user);trash.swap(retired);user=s.user;state=s.beat;++generation;
 }
 Voice voices[96];int cursor=0,hatCC=-1;
 unsigned counter[3][16][8]={};
 float envelope=0,release=0,attack=0,choke=0;
 std::atomic<float> peaks[8]{};
 float panGain[8][2]{},peak[8]{},body=1,air=0,space=0,glue=0,outputGain=1;
 void coefficients(){
  auto& m=p.mix;
  bool solo=false;
  for(auto& c:m.channel)solo|=bool(c.solo);
  for(int r=0;r<8;r++){
   auto& c=m.channel[r];
   float level=c.mute||(solo&&!c.solo)?0:c.level*.01f;
   for(int i=0;i<2;i++)panGain[r][i]=level*std::sqrt(1+(i?1:-1)*.01f*c.pan);
  }
  body=m.direct*.01f;air=m.overhead*.01f;space=m.room*.01f;
  glue=m.glue*.01f;outputGain=m.master*.01f*(1+m.drive*.016f)*(p.kit==2?1.85f:1.15f);
 }
 void resetAudio(){
  for(auto& v:voices)v={};
  std::memset(counter,0,sizeof counter);cursor=0;envelope=0;hatCC=-1;
  release=float(std::exp(-1/(sr*.115)));attack=float(std::exp(-1/(sr*.004)));
  choke=float(std::exp(-1/(sr*.007)));coefficients();
 }
 void chokeHat(){for(auto& v:voices)if(v.row==3&&v.gain)v.fall=std::min(v.fall,choke);}
 void hit(int r,int vel,int art=-1){
  if(unsigned(r)>=8||!vel||p.muted)return;
  auto& ch=p.mix.channel[r];
  if(r==2||r==3)chokeHat();
  static constexpr float levels[]={.75f,.65f,.25f,.24f,.31f,.36f,.56f,.58f};
  static constexpr float live[]={.81f,.78f,.21f,.20f,.255f,.29f,.62f,.66f};
  int kit=ch.source==0?p.kit:ch.source<=3?ch.source+2:ch.source-4;
  Sample sound;float level=levels[r]*vel/127.f;double pitch=1;
  if(ch.source==7&&activeKit[r])sound=activeKit[r]->view();
  else if(kit>=3&&bank->ready){
   int id=kit-3;
   if(art<0)art=ch.articulation?ch.articulation:r;
   if(bank->hits[id][art].empty())id=0;
   auto& variations=bank->hits[id][art];
   if(variations.empty())return;
   int size=int(variations.size()),rr=(size%2!=0||(art<=2&&size%3==0))?3:2;
   if(size<rr||size%rr||size/rr>8)return;
   int groups=size/rr;
   int band=std::min(groups-1,vel*groups/128);
   auto& serial=counter[id][art][band];
   int index=band*rr+int(serial%rr);
   if(id==1&&art==0){
    // Crocell has separate left and right pedal recordings. Alternate across velocity changes.
    int side=int(pedal++%2);
    int base=band*rr;
    index=base+((base%2==side)?int(serial%2)*2:1);
    if(index!=base+1)++serial;
   }else ++serial;
   sound=variations[index].view();
   level=live[r]*std::pow(vel/127.f,1.35f);
   if(id==2&&r!=0)level*=.88f;
  }else if(bank->classic){
   sound=bank->legacy[(kit==1?24:0)+r*3+(vel<65?0:vel<100?1:2)];
   if(kit==2)pitch=r<2?1.12:.94;
  }
  if(!sound.data)return;
  auto& v=voices[cursor];cursor=(cursor+1)%96;
  float fall=ch.decay==100?1.f:float(std::exp(-.002*(100-ch.decay)*(100-ch.decay)/sr));
  v={sound,0,sound.rate/sr*pitch*std::exp2(ch.tune/12.),level/32768.f,fall,r,ch.source==7};
 }
 unsigned pedal=0;
 void renderFrame(AudioBuffer<float>& dest,int frame){
  float mix[2]={};
  for(auto& v:voices)if(v.gain){
   int k=int(v.pos),stride=v.sound.width;
   if(k+1>=v.sound.len||v.gain<1.e-10f){v.gain=0;continue;}
   auto* a=v.sound.data+k*stride;
   auto at=[&](int i){return a[i]+float(v.pos-k)*(a[i+stride]-a[i]);};
   for(int c=0;c<2;c++){
    float s=(stride==5?body*at(0)+air*at(c+1)+space*at(c+3):body*at(c))*v.gain*panGain[v.row][c];
    peak[v.row]=std::max(peak[v.row],std::abs(s));mix[c]+=s;
   }
   v.pos+=v.rate;v.gain*=v.fall;
  }
  float pk=std::max(std::abs(mix[0]),std::abs(mix[1]));
  envelope=pk+(envelope-pk)*(pk>envelope?attack:release);
  float gain=outputGain*(1+.28f*glue)/(1+glue*3.4f*std::max(0.f,envelope-.12f));
  for(int c=0;c<dest.getNumChannels();c++)
   dest.setSample(c,frame,p.muted?0.f:std::tanh(mix[c%2]*gain));
 }
