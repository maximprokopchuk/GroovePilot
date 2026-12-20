#pragma once
static Pattern v5example(int j){
 int ids[]={37,1436,2536},sets[]={3,4,5};
 Pattern a;a.select(ids[j]);a.kit=sets[j];a.bpm=library[a.id].tempo;
 a.player.set(j);
 if(j==1){
  for(int s=0;s<64;s++)if(a.v[2][s]){a.v[4][s]=a.v[2][s];a.v[2][s]=0;}
 }
 return a;
}
static int checkPerformanceMidi(Pilot& p,File dir){
 auto a=p.read();a.select(1436);a.kit=4;a.player.set(1);
 a.arrange();a.bpm=120;
 a.player.amount[4]=100;
 CHECK_GP(a.song&&a.bars()==56);
 int alt=0,ghost=0;
 for(int k=0;k<a.bars();k++){
  BarPlan plan;plan.build(a,k,120);
  auto path=dir.getChildFile("Song-bar.mid");CHECK_GP(exportMidi(a,path,k));
  MidiFile f;FileInputStream in(path);CHECK_GP(f.readFrom(in)&&f.getLastTimestamp()==1920);
  int n=0;
  for(auto e:*f.getTrack(0))if(auto m=e->message;m.isNoteOn()){
   CHECK_GP(n<plan.size);
   auto h=plan.hits[n++];CHECK_GP(h.tick==m.getTimeStamp()&&h.note==m.getNoteNumber()&&h.velocity==m.getVelocity());
   alt+=h.note!=a.mapping[h.row];ghost+=h.ghost;
  }
  CHECK_GP(n==plan.size);
 }
 std::cout<<"Song exports with alternate articulations "<<alt<<", ghost notes "<<ghost<<std::endl;
 a.song=0;a.player.amount[Performance::room]=0;
 p.write(a);p.prepareToPlay(48000,64);
 AudioBuffer<float>b(2,64);MidiBuffer m;
 m.addEvent(MidiMessage::noteOn(10,49,(uint8)112),0);
 m.addEvent(MidiMessage::noteOn(10,46,(uint8)117),5);
 p.processBlock(b,m);CHECK_GP(p.voices[0].fall==1&&p.voices[1].fall==1);
 m.clear();m.addEvent(MidiMessage::aftertouchChange(10,49,116),0);
 m.addEvent(MidiMessage::controllerEvent(10,4,66),4);p.processBlock(b,m);
 CHECK_GP(p.voices[0].fall<1&&p.voices[1].fall<1&&p.voices[1].fall>p.voices[0].fall);
 float softer=p.voices[1].fall;
 m.clear();m.addEvent(MidiMessage::controllerEvent(10,4,127),0);p.processBlock(b,m);
 CHECK_GP(p.voices[1].fall<softer);
 std::cout<<"Pedal closure and cymbal choke OK"<<std::endl;
 return 0;
}
int v5suite(){
 auto dir=File::getCurrentWorkingDirectory();
 Pattern a=v5example(0);
 Snapshot copy;MemoryBlock bytes;
 encodeProject({a,{}},bytes);
 CHECK_GP(decodeProject(copy,bytes.getData(),int(bytes.getSize()))&&copy.beat.player.enabled);
 a.version=4;a.mix.channel[5].source=7;
 auto wave=std::make_shared<Take>();wave->rate=48000;wave->pcm.resize(1024,33);
 UserKit user;user[5]=wave;
 encodeProject({a,user},bytes);
 bytes.removeSection(oldPatternSize,sizeof(Performance)+sizeof(Capture));
 CHECK_GP(decodeProject(copy,bytes.getData(),int(bytes.getSize()))&&!copy.beat.player.enabled);
 CHECK_GP(copy.user[5]->pcm==wave->pcm&&copy.beat.version==6);
 CHECK_GP(!decodeProject(copy,bytes.getData(),int(bytes.getSize())-1));
 a=Pattern{};a.version=3;
 CHECK_GP(decodeProject(copy,&a,oldPatternSize)&&!copy.beat.player.enabled);
 a.version=6;a.player.amount[3]=-1;CHECK_GP(!decodeProject(copy,&a,sizeof a));
 std::cout<<"Project migration, embedded WAV, bad range and truncated data OK. v6 bytes "<<sizeof(a)<<std::endl;
 int totalGhost=0,totalAlt=0;
 for(int i=0;i<composed;i++){
  a.select(i);a.player.set(i%4);a.player.amount[4]=100;
  for(int bar=0;bar<4;bar++){
   a.bpm=bar==0?30:bar==3?300:library[i].tempo;
   BarPlan x,y;x.build(a,bar,a.bpm);y.build(a,bar,a.bpm);
   CHECK_GP(x.size==y.size&&x.size<=144);
   int last[128];std::fill_n(last,128,-25);
   for(int k=0;k<x.size;k++){
    auto h=x.hits[k],other=y.hits[k];totalGhost+=h.ghost;totalAlt+=h.note!=a.mapping[h.row];
    CHECK_GP(h.tick==other.tick&&h.note==other.note&&h.velocity==other.velocity);
    CHECK_GP(h.tick>=0&&h.tick<=1896&&h.velocity>0&&h.velocity<=127);
    CHECK_GP(h.tick-last[h.note]>24);last[h.note]=h.tick;
   }
  }
 }
 CHECK_GP(totalGhost&&totalAlt);
 std::cout<<"14544 bar plans, range, determinism and note-offs OK. "<<totalGhost<<" ghosts and "<<totalAlt<<" alternate hits"<<std::endl;
 a=v5example(0);a.d[9]=0;a.player.amount[Performance::ghosts]=100;a.player.amount[Performance::time]=0;
 std::memset(a.v,0,sizeof a.v);
 a.v[0][4]=112;a.v[1][4]=116;a.v[2][4]=99;a.v[4][8]=112;
 BarPlan x;x.build(a,0,120);CHECK_GP(x.size==5&&x.hits[0].ghost&&x.hits[1].tick<480&&x.hits[2].tick==480&&x.hits[3].tick>480&&x.hits[4].note==53);
 a.locks=2;a.mapping[6]=53;x.build(a,0,120);
 CHECK_GP(x.size==4&&x.hits[1].tick==480&&x.hits[1].velocity==116&&x.hits[3].note==51);
 Pilot p;p.prepareToPlay(48000,512);
 for(int kit=3;kit<=11;kit++){
  p.p.kit=kit;
  for(int r=0;r<8;r++){
   std::set<const int16_t*> takes;
   const int16_t* prev=nullptr;
   for(int i=0;i<64;i++){
    p.hit(r,99);auto* data=p.voices[(p.cursor+95)%96].sound.data;
    CHECK_GP(data&&data!=prev);
    if(!r&&(kit==4||kit==6)){
     bool matches=false;
     for(int j=i%2;j<18;j+=2)matches|=data==p.bank->hits[kit-3][0][j].pcm.data();
     CHECK_GP(matches);
    }
    takes.insert(data);prev=data;
   }
   CHECK_GP(takes.size()>=3);
  }
 }
 for(double rate:{44100.,48000.,96000.}){
  Ambience room;room.prepare(rate);room.update(a.player,rate);
  float tail=0,diff=0;
  for(int k=0;k<int(rate*2);k++){
   float lr[2]={float(!k),float(!k)};room.add(lr);
   if(k<rate*.011)CHECK_GP(lr[0]==float(!k));
   diff+=std::abs(lr[0]-lr[1]);if(k>rate*1.9)tail+=std::abs(lr[0]);
  }
  CHECK_GP(diff>.001&&tail<.0001);
 }
 std::cout<<"Locks, MIDI map collision, repeated dynamics, pedal sides and stereo decay at 44.1/48/96 kHz OK"<<std::endl;
 auto current=v5example(0);
 p.write(current);
 auto panel=std::unique_ptr<Panel>(static_cast<Panel*>(p.createEditor()));
 panel->setTestPage(5);
 auto shot=[&](String name){
  auto im=panel->createComponentSnapshot(panel->getLocalBounds());
  FileOutputStream out(dir.getChildFile(name+".png"));out.setPosition(0);out.truncate();PNGImageFormat().writeImageToStream(im,out);
 };
 shot("Drummer");
 panel->playerClick(250,148,false);CHECK_GP(!p.read().player.enabled);
 panel->playerClick(708,142,false);CHECK_GP(p.read().player.style==2&&p.read().player.enabled);
 panel->playerClick(936,148,false);CHECK_GP(p.read().player.seed==2);
 panel->playerClick(204,524,false);CHECK_GP(p.read().player.amount[0]==-24);
 panel->playerClick(204,524,true);CHECK_GP(p.read().player.amount[0]==16);
 panel->playerClick(404,733,false);CHECK_GP(p.read().human);
 for(int j=0;j<3;j++)for(int enabled=0;enabled<2;enabled++){
  auto b=v5example(j);b.player.enabled=enabled;
  String name=String(j==0?"Rock":j==1?"Metal":"Blues")+(enabled?"-B":"-A");
  CHECK_GP(dir.getChildFile(name+".gpilot").replaceWithData(&b,sizeof b));
  auto path=dir.getChildFile(name+".mid");CHECK_GP(exportMidi(b,path));
  FileInputStream stream(path);MidiFile mf;CHECK_GP(mf.readFrom(stream)&&mf.getLastTimestamp()==7680);
  std::vector<std::array<int,3>> expected,actual;
  for(auto e:*mf.getTrack(0)){
   auto& m=e->message;
   if(m.isNoteOn())expected.push_back({int(std::floor(m.getTimeStamp()*6000/b.bpm+1e-6)),m.getNoteNumber(),m.getVelocity()});
  }
  p.restore({b,{}});p.prepareToPlay(48000,257);p.run=true;
  int end=int(48000.*960/b.bpm),duration=end+48000;
  std::ofstream out("/tmp/gp5-"+name.toStdString()+".raw",std::ios::binary);
  float peak=0;double sum=0;
  for(int i=0;i<duration;){
   int n=std::min(257,(i<end?end:duration)-i);
   if(i==end){Pattern silent=b;std::memset(silent.v,0,sizeof silent.v);p.write(silent);}
   AudioBuffer<float> audio(2,n);MidiBuffer midi;p.processBlock(audio,midi);
   for(auto e:midi){auto m=e.getMessage();if(m.isNoteOn())actual.push_back({i+e.samplePosition,m.getNoteNumber(),m.getVelocity()});}
   for(int k=0;k<n;k++)for(int c=0;c<2;c++){
    float s=audio.getSample(c,k)*std::min(1.f,(duration-i-k)/12000.f);
    CHECK_GP(std::isfinite(s));peak=std::max(peak,std::abs(s));sum+=s*s;out.write((char*)&s,4);
   }
   i+=n;
  }
  CHECK_GP(actual==expected&&peak>.1&&peak<1);
  std::cout<<name<<" "<<b.bpm<<" bpm, "<<actual.size()<<" hits, peak "<<peak<<" RMS "<<std::sqrt(sum/(duration*2))<<std::endl;
 }
 p.run=false;
 return checkPerformanceMidi(p,dir);
}
