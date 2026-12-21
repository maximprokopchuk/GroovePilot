#pragma once
static int checkLive(File dir){
 auto folder=dir.getChildFile("Played");
 CHECK_GP(folder.createDirectory().wasOk());
 int count=0;
 for(int id=composed;id<total;id++){
  Pattern a;a.player.set(0);a.select(id);a.bpm=library[id].tempo;
  CHECK_GP(!a.player.enabled&&a.capture.natural);
  auto path=folder.getChildFile(String(library[id].name)+".mid");
  CHECK_GP(exportMidi(a,path));
  MidiFile f;FileInputStream in(path);
  CHECK_GP(f.readFrom(in)&&f.getLastTimestamp()==7680);
  std::vector<std::array<int,3>> src,actual;
  for(auto e=firstPlayed(id);e!=lastPlayed(id);e++)src.push_back({e->tick,e->note,e->velocity});
  for(auto e:*f.getTrack(0)){
   auto& m=e->message;
   if(m.isNoteOn())actual.push_back({int(m.getTimeStamp()),m.getNoteNumber(),m.getVelocity()});
  }
  std::sort(src.begin(),src.end());std::sort(actual.begin(),actual.end());
  if(src!=actual)std::cerr<<"Live timing mismatch "<<id<<std::endl;
  CHECK_GP(src==actual);count+=int(actual.size());
  a.player.set(2);a.player.amount[4]=100;
  for(int j=0;j<4;j++){
   BarPlan plan;plan.build(a,j,300);
   int last[128];std::fill_n(last,128,-25);
   for(int i=0;i<plan.size;i++){
    auto h=plan.hits[i];CHECK_GP(h.tick>=0&&h.tick<1920&&h.tick-last[h.note]>24);last[h.note]=h.tick;
   }
  }
 }
 std::cout<<total-composed<<" live performances, "<<count<<" hits re-read with exact timestamps and velocity"<<std::endl;
 return 0;
}
static int checkStems(Pilot& p){
 CHECK_GP(p.getBusCount(false)==14&&p.getTotalNumOutputChannels()==2);
 p.enableAllBuses();CHECK_GP(p.getTotalNumOutputChannels()==28);
 p.prepareToPlay(48000,257);Pattern a=p.read();a.capture={0,55,50,45,1,1,0};
 a.player.set(0);p.write(a);
 float maximum[14]={};
 for(int k=0;k<120;k++){
  AudioBuffer<float> audio(28,257);MidiBuffer midi;
  if(k%10==0&&k<80)midi.addEvent(MidiMessage::noteOn(10,notes[k/10],(uint8)110),0);
  p.processBlock(audio,midi);
  for(int j=0;j<14;j++)for(int c=0;c<2;c++)maximum[j]=std::max(maximum[j],audio.getMagnitude(2*j+c,0,257));
 }
 for(int j=0;j<14;j++)CHECK_GP(std::isfinite(maximum[j])&&maximum[j]>.0001f);
 CHECK_GP(p.connected==8191);
 a.capture.stemsOnly=1;p.write(a);
 AudioBuffer<float> audio(28,2048);MidiBuffer m;
 m.addEvent(MidiMessage::noteOn(10,36,(uint8)127),0);p.processBlock(audio,m);
 CHECK_GP(audio.getMagnitude(0,0,2048)==0&&audio.getMagnitude(2,0,2048)>.01);
 a.muted=1;p.write(a);p.processBlock(audio,m);CHECK_GP(audio.getMagnitude(0,2048)==0);
 p.disableNonMainBuses();CHECK_GP(p.getTotalNumOutputChannels()==2);
 a.muted=0;p.write(a);AudioBuffer<float> stereo(2,2048);
 m.addEvent(MidiMessage::noteOn(10,36,(uint8)127),0);p.processBlock(stereo,m);
 CHECK_GP(stereo.getMagnitude(0,2048)>.01);
 p.prepareToPlay(48000,512);p.hit(2,115);CHECK_GP(p.cursor==2&&p.voices[0].wash&&p.voices[1].wash);
 p.hatCC=127;p.hit(2,115);CHECK_GP(p.cursor==3&&p.voices[0].fall<1.f);
 std::cout<<"Main stereo and 13 stereo sends, MIDI-only mute, fallback, CC4 interpolation OK"<<std::endl;
 return 0;
}
int v6suite(){
 auto dir=File::getCurrentWorkingDirectory();
 if(int rc=checkLive(dir))return rc;
 Pilot p;
 if(int rc=checkStems(p))return rc;
 Pattern b;b.version=5;b.player.set(2);
 Snapshot test;CHECK_GP(decodeProject(test,&b,v5Size)&&test.beat.player.style==2&&test.beat.capture.bleed==0&&test.beat.version==6);
 b.version=6;b.capture.wires=101;CHECK_GP(!decodeProject(test,&b,sizeof b));
 auto folder=SystemStats::getEnvironmentVariable("GP_KITS",{});
 if(folder.isNotEmpty()){
  File f(folder);
  for(int k=0;k<2;k++){
   auto& set=p.bank->deep[k];
   if(!set.ready())set.start(f.getChildFile(k?"crocellkit_data":"drskit_data"),k,false);
   if(set.worker.joinable())set.worker.join();
   CHECK_GP(set.ready());
   int num=0;
   for(auto& kit:set.layers)for(auto& art:kit)for(auto& t:art){
    auto sound=t.view();CHECK_GP(sound.width==7&&sound.len>64);
    int peak[7]={};
    for(int i=0;i<sound.len;i++)for(int j=0;j<7;j++)peak[j]=std::max(peak[j],std::abs(int(sound.data[i*7+j])));
    for(int j=0;j<6;j++)CHECK_GP(peak[j]>0);
    num++;
   }
   CHECK_GP(num==set.count(k));std::cout<<"Deep kit "<<k<<" "<<num<<" takes OK"<<std::endl;
  }
  p.p.capture.packs=3;p.p.kit=4;p.prepareToPlay(48000,257);
  std::set<const int16_t*> hits;
  for(int j=0;j<80;j++){
   p.hit(1,111);auto s=p.voices[(p.cursor+95)%96].sound;
   CHECK_GP(s.width==7);hits.insert(s.data);
   p.hit(0,116);auto& kicks=p.bank->deep[1].layers[1][j%2?18:0];
   CHECK_GP(std::any_of(kicks.begin(),kicks.end(),[&](const Take& t){return t.pcm.data()==p.voices[(p.cursor+95)%96].sound.data;}));
  }
  CHECK_GP(hits.size()>=6);
 }
 auto project=[](int j){
  int ids[]={composed+81,1436,composed+130};
  Pattern a;a.select(ids[j]);a.kit=j+3;a.bpm=library[a.id].tempo;
  a.capture={3,26,34,8,1,1,0};
  if(j==1){a.player.set(1);a.mix.room=16;}
  return a;
 };
 p.write(project(0));
 auto panel=std::unique_ptr<Panel>(static_cast<Panel*>(p.createEditor()));
 const auto wasRussian=grooveUI::russian();
 const auto beforeSwitch=p.read();
 panel->query.setText("Rock",false);
 for(bool ru:{false,true}){
  grooveUI::setRussian(ru,false);panel->showLanguage();
  CHECK_GP(panel->query.getText()=="Rock");
  CHECK_GP(grooveUI::text("Mixer")==String::fromUTF8(ru?"Микшер":"Mixer"));
  CHECK_GP(grooveUI::bars(22)==String::fromUTF8(ru?"22 такта":"22 bars"));
  CHECK_GP(grooveUI::part("Player 7")==String::fromUTF8(ru?"Музыкант 7":"Player 7"));
  auto afterSwitch=p.read();CHECK_GP(std::memcmp(&beforeSwitch,&afterSwitch,sizeof beforeSwitch)==0);
 }
 panel->query.clear();grooveUI::setRussian(wasRussian,false);panel->showLanguage();
 auto shot=[&](String name){
  auto im=panel->createComponentSnapshot(panel->getLocalBounds());
  FileOutputStream out(dir.getChildFile(name+".png"));out.setPosition(0);out.truncate();PNGImageFormat().writeImageToStream(im,out);
 };
 panel->setTestPage(6);shot("Mics");
 panel->micClick(310,424,false);CHECK_GP(p.read().capture.bleed==50);
 panel->setTestPage(4);panel->browserClick(900,143);
 CHECK_GP(panel->liveOnly&&panel->matches.size()==total-composed);
 panel->firstMatch=79;shot("Played");panel->pickMatch(composed+81,false);
 CHECK_GP(p.read().id==composed+81&&!p.read().player.enabled);
 for(int j=0;j<3;j++)for(int full=0;full<=int(folder.isNotEmpty());full++){
  auto a=project(j);
  if(!full)a.capture.packs=a.capture.bleed=a.capture.wires=a.capture.pedal=0;
  auto name=String(j==0?"Rock":j==1?"Metal":"Blues")+(full?"-Deep":"-Compact");
  CHECK_GP(dir.getChildFile(name+".gpilot").replaceWithData(&a,sizeof a));
  CHECK_GP(exportMidi(a,dir.getChildFile(name+".mid")));
  p.restore({a,{}});p.prepareToPlay(48000,257);p.run=true;
  int end=int(48000.*960/a.bpm),duration=end+48000;
  std::ofstream out("/tmp/gp6-"+name.toStdString()+".raw",std::ios::binary);
  float peak=0;double sum=0;
  for(int i=0;i<duration;){
   int n=std::min(257,(i<end?end:duration)-i);
   if(i==end){Pattern silent=a;std::memset(silent.v,0,sizeof silent.v);p.write(silent);}
   AudioBuffer<float> audio(2,n);MidiBuffer midi;p.processBlock(audio,midi);
   for(int k=0;k<n;k++)for(int c=0;c<2;c++){
    float s=audio.getSample(c,k)*std::min(1.f,(duration-i-k)/12000.f);
    CHECK_GP(std::isfinite(s));peak=std::max(peak,std::abs(s));sum+=s*s;out.write((char*)&s,4);
   }
   i+=n;
  }
  CHECK_GP(peak>.1&&peak<1);
  std::cout<<name<<" "<<a.bpm<<" bpm, peak "<<peak<<" RMS "<<std::sqrt(sum/(duration*2))<<std::endl;
 }
 return 0;
}
