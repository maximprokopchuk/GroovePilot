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
 unsigned counter[9][16][8]={};
 Ambience ambience;
 struct Variation {
  unsigned serial=0;
  int last=-1,previous=-1;
  int choose(int count,int vel,int width,unsigned key){
   // Weight neighbouring recorded takes by distance in velocity. Keep the
   // attack of one take intact. Do not mix unrelated microphone phases.
   float centre=std::clamp(vel*count/128.f-.5f,0.f,float(count-1));
   width=std::min(width,count);
   int begin=std::clamp(int(centre-(width-1)*.5f+.5f),0,count-width);
   float weights[5]={},sum=0;
   for(int j=0;j<width;j++){
    int i=begin+j;
    if(i==last)continue;
    float dist=std::abs(i-centre);
    weights[j]=(i==previous?.42f:1.f)/(1.f+dist*dist*2.7f);
    sum+=weights[j];
   }
   float x=(hash32(++serial*653u+key)%65536)/65536.f*sum;
   int index=begin;
   for(int j=0;j<width;j++)if(weights[j]>0){
    index=begin+j;
    x-=weights[j];if(x<0)break;
   }
   previous=last;last=index;
   return index;
  }
 } pool[9][16][2];
 int takeIndex(int id,int art,int vel,int count,int width,int side=0){
  return pool[id][art][side].choose(count,vel,width,p.player.seed*3109u+id*983u+art*131u+side);
 }
 int previousLayer[5][16]={};
 float envelope=0,release=0,attack=0,choke=0;
 std::atomic<float> peaks[8]{};
 float panGain[8][2]{},peak[8]{},body=1,air=0,space=0,glue=0,outputGain=1;
 void coefficients(){
  ambience.update(p.player,sr);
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
  ambience.prepare(sr);
  for(auto& kit:pool)for(auto& group:kit)for(auto& side:group)side={};
  std::memset(counter,0,sizeof counter);std::memset(previousLayer,0,sizeof previousLayer);cursor=0;envelope=0;hatCC=-1;
  release=float(std::exp(-1/(sr*.115)));attack=float(std::exp(-1/(sr*.004)));
  choke=float(std::exp(-1/(sr*.007)));coefficients();
 }
 void chokeHat(float speed=0){for(auto& v:voices)if(v.row==3&&v.gain)v.fall=std::min(v.fall,speed>0?speed:choke);}
 void hit(int r,int vel,int art=-1){
  if(unsigned(r)>=8||!vel||p.muted)return;
  auto& ch=p.mix.channel[r];
  if(r==2||r==3)chokeHat();
  static constexpr float levels[]={.75f,.65f,.25f,.24f,.31f,.36f,.56f,.58f};
  static constexpr float live[]={.81f,.78f,.21f,.20f,.255f,.29f,.62f,.66f};
  int kit=sourceKit(ch.source,p.kit);
  bool vary=p.player.enabled&&p.player.variations;
  Sample sound;float level=levels[r]*vel/127.f;double pitch=1;
  if(ch.source==7&&activeKit[r])sound=activeKit[r]->view();
  else if(kit>=7&&bank->sessions){
   int id=kit-3;
   if(art<0)art=ch.articulation?ch.articulation:r;
   auto& layers=bank->hits[id][art];
   if(layers.size()!=5)return;
   int target=std::min(4,vel*5/128),index=target;
   // AVL supplies five distinct dynamics. Alternate a repeated strike
   // with a neighbouring layer, keeping gain tied to incoming velocity.
   int& prev=previousLayer[id-4][art];
   if(vary)index=takeIndex(id,art,vel,5,3);
   else if(prev==target+1){
    bool up=target==0||(target<4&&counter[id][art][target]++%2==0);
    index+=up?1:-1;
   }
   prev=index+1;sound=layers[index].view();
   level=live[r]*std::pow(vel/127.f,1.3f)*1.12f;
  }else if(kit>=3&&kit<=6&&bank->has(kit)){
   int id=kit-3;
   if(art<0)art=ch.articulation?ch.articulation:r;
   if(bank->hits[id][art].empty()){if(id==2)id=0;else art=r;}
   auto& variations=bank->hits[id][art];
   if(variations.empty())return;
   int size=int(variations.size()),rr=(size%2!=0||(art<=2&&size%3==0))?3:2;
   if(size<rr||size%rr||size/rr>8)return;
   int groups=size/rr;
   int band=std::min(groups-1,vel*groups/128);
   auto& serial=counter[id][art][band];
   int index=band*rr+int(serial%rr);
   if((id==1||id==3)&&art==0){
    // Crocell and Muldjord have separate left and right pedal recordings. Alternate across velocity changes.
    int side=int(pedal++%2);
    if(vary)index=2*takeIndex(id,art,vel,size/2,4,side)+side;
    else{
    int base=band*rr;
    index=base+((base%2==side)?int(serial%2)*2:1);
    if(index!=base+1)++serial;
    }
   }else if(vary)index=takeIndex(id,art,vel,size,rr+2);
   else ++serial;
   sound=variations[index].view();
   level=live[r]*std::pow(vel/127.f,1.35f);
   if(id==2&&r!=0)level*=.88f;
  }else if(bank->classic){
   sound=bank->legacy[(kit==1?24:0)+r*3+(vel<65?0:vel<100?1:2)];
   if(kit==2)pitch=r<2?1.12:.94;
  }
  if(!sound.data)return;
  if(p.player.enabled&&(r<2||r>=6)&&p.player.amount[Performance::rebound]){
   // A new stroke damps the ringing head. Leave the cymbal wash alone.
   float damping=float(std::exp(-p.player.amount[Performance::rebound]/(.095*sr*100.)));
   for(auto& prev:voices)if(prev.row==r&&prev.gain)prev.fall=std::min(prev.fall,damping);
  }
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
    float s=(stride==5?body*at(0)+air*at(c+1)+space*at(c+3):body*at(stride==1?0:c))*v.gain*panGain[v.row][c];
    peak[v.row]=std::max(peak[v.row],std::abs(s));mix[c]+=s;
   }
   v.pos+=v.rate;v.gain*=v.fall;
  }
  ambience.add(mix);
  float pk=std::max(std::abs(mix[0]),std::abs(mix[1]));
  envelope=pk+(envelope-pk)*(pk>envelope?attack:release);
  float gain=outputGain*(1+.28f*glue)/(1+glue*3.4f*std::max(0.f,envelope-.12f));
  for(int c=0;c<dest.getNumChannels();c++)
   dest.setSample(c,frame,p.muted?0.f:std::tanh(mix[c%2]*gain));
 }
