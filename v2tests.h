#pragma once
#define CHECK_GP(x) do {if(!(x)){std::cerr<<"Failed at "<<__LINE__<<" "<<#x<<std::endl;return 5;}}while(false)
int suite(){
 File dir=File::getCurrentWorkingDirectory();
 Pattern a;a.select(0);
 BaseBeat legacy=a;legacy.version=1;legacy.kit=0;
 static_assert(sizeof(BaseBeat)==600);
 Pilot pilot;pilot.setStateInformation(&legacy,sizeof legacy);
 CHECK_GP(pilot.read().version==6&&pilot.read().kit==0&&pilot.read().count==0&&pilot.read().v[0][0]==legacy.v[0][0]);
 Pattern wrong=a;wrong.count=17;CHECK_GP(!decodeState(a,&wrong,sizeof wrong));
 wrong=a;wrong.mapping[2]=wrong.mapping[1];CHECK_GP(!decodeState(a,&wrong,sizeof wrong));
 for(int i=0;i<composed;i++)for(int j=0;j<16;j++){
  a.select(i);a.preset(j);CHECK_GP(validClip(a));
 }
 a=Pattern{};a.select(0);a.target=8;a.other.select(8);
 for(int r=0;r<8;r++)for(int i=0;i<64;i++){
  a.morph=0;CHECK_GP(a.value(r,i)==a.v[r][i]);
  a.morph=100;CHECK_GP(a.value(r,i)==a.other.v[r][i]);
 }
 a.locks=1;CHECK_GP(a.value(0,2)==a.v[0][2]);a.locks=0;
 a.morph=0;a.cycle[0]=7;a.pulses[4]=5;
 CHECK_GP(a.value(0,28)==a.v[0][0]);
 BarPlan plan;plan.build(a,1,120);
 int n=0;for(int j=0;j<plan.size;j++)if(plan.hits[j].row==4)CHECK_GP(plan.hits[j].tick==384*n++);
 CHECK_GP(n==5);
 auto dense=a;dense.human=1;
 for(int i=0;i<8;i++){dense.pulses[i]=16;dense.cycle[i]=0;}
 plan.build(dense,0,300);CHECK_GP(plan.size<=48&&plan.size>0);
 int hands=0,last=-1;for(int i=0;i<plan.size;i++){
  auto h=plan.hits[i];if(last!=h.tick)hands=0;last=h.tick;
  if(h.row)CHECK_GP(++hands<=2);
 }
 auto file=dir.getChildFile("Example-riff.mid");
 {MidiFile mf;MidiMessageSequence seq;
 for(int k:{0,3,7,10,12}){
  auto m=MidiMessage::noteOn(1,45,(uint8)112);m.setTimeStamp(240*k);seq.addEvent(m);
  m=MidiMessage::noteOff(1,45);m.setTimeStamp(240*k+60);seq.addEvent(m);
 }
 auto end=MidiMessage::endOfTrack();end.setTimeStamp(3840);seq.addEvent(end);
 mf.setTicksPerQuarterNote(960);mf.addTrack(seq);
 FileOutputStream out(file);out.setPosition(0);out.truncate();CHECK_GP(mf.writeTo(out,0));}
 CHECK_GP(loadMidi(a,file,false));CHECK_GP(a.sourceBars==1&&a.value(0,19)==112&&a.value(0,1)==0);
 CHECK_GP(exportMidi(a,dir.getChildFile("Four.mid")));Pattern drums;CHECK_GP(loadMidi(drums,dir.getChildFile("Four.mid"),true));
 CHECK_GP(drums.v[0][3]==112&&drums.v[0][1]==0);
 a.followAmount=82;a.morph=25;a.human=1;a.arrange();CHECK_GP(a.bars()==56&&a.count==9);
 for(int i=0;i<a.count;i++)a.parts[i].bars=1;
 a.parts[3].clip.select(16);a.parts[6].clip.select(9);a.parts[6].bars=2;
 a.mapping[0]=35;
 CHECK_GP(a.bars()==10);
 auto song=dir.getChildFile("GroovePilot-2.mid");CHECK_GP(exportMidi(a,song));
 CHECK_GP(dir.getChildFile("Example.gpilot").replaceWithData(&a,sizeof a));
 pilot.write(a);MemoryBlock mb;pilot.getStateInformation(mb);pilot.write(Pattern{});pilot.setStateInformation(mb.getData(),int(mb.getSize()));
 auto copy=pilot.read();CHECK_GP(!memcmp(&copy,&a,sizeof a));
 MidiFile mf;FileInputStream in(song);CHECK_GP(mf.readFrom(in));CHECK_GP(mf.getLastTimestamp()==19200);
 std::vector<std::array<int,3>> expected,actual;
 int markers=0;
 for(auto e:*mf.getTrack(0)){
  auto m=e->message;if(m.isNoteOn())expected.push_back({int(m.getTimeStamp())*50,m.getNoteNumber(),m.getVelocity()});
  if(m.isMetaEvent()&&m.getMetaEventType()==6)markers++;
 }
 CHECK_GP(markers==a.count);
 pilot.prepareToPlay(48000,503);pilot.run=true;
 std::ofstream out("/tmp/demo2.raw",std::ios::binary);
 for(int k=0;k<960000;k+=503){
  int samples=std::min(503,960000-k);AudioBuffer<float> audio(2,samples);MidiBuffer midi;
  pilot.processBlock(audio,midi);
  for(auto e:midi){auto m=e.getMessage();if(m.isNoteOn())actual.push_back({k+e.samplePosition,m.getNoteNumber(),m.getVelocity()});}
  for(int j=0;j<samples;j++)for(int r=0;r<2;r++){float x=audio.getSample(r,j)*std::min(1.f,(960000-k-j)/2000.f);out.write((char*)&x,4);}
 }
 CHECK_GP(actual.size()==expected.size());
 for(int i=0;i<actual.size();i++){
  CHECK_GP(abs(actual[i][0]-expected[i][0])<=1);
  CHECK_GP(actual[i][1]==expected[i][1]&&actual[i][2]==expected[i][2]);
 }
 std::cout<<"Song OK: "<<markers<<" markers and "<<actual.size()<<" hits"<<std::endl;
 pilot.run=false;pilot.step=-1;pilot.currentPart=-1;pilot.currentBar=0;
 std::unique_ptr<Panel> panel(static_cast<Panel*>(pilot.createEditor()));
 for(int page:{2,3,1}){
  panel->setTestPage(page);
  auto img=panel->createComponentSnapshot(panel->getLocalBounds());
  FileOutputStream outImg(dir.getChildFile(page==2?"Song.png":page==3?"Mixer.png":page==4?"Library.png":"Studio.png"));
  outImg.setPosition(0);outImg.truncate();PNGImageFormat().writeImageToStream(img,outImg);
 }
 // Exercise actual editor hit targets, including the resized Groove view.
 auto click=[&](int x,int y){
  Point<float> at(x*panel->getWidth()/1120.f,y*panel->getHeight()/808.f);
  auto now=Time::getCurrentTime();
  MouseEvent event(Desktop::getInstance().getMainMouseSource(),at,ModifierKeys(ModifierKeys::leftButtonModifier),
                   0,0,0,0,0,panel.get(),panel.get(),now,at,now,1,false);
  panel->mouseDown(event);panel->mouseUp(event);
 };
 click(206,421);CHECK_GP(pilot.read().cycle[0]==0);
 click(320,421);CHECK_GP(pilot.read().cycle[0]==1);
 click(298,76);click(805,135);
 CHECK_GP(pilot.read().bars()==56);
 click(997,137);CHECK_GP(pilot.read().count==10);
 click(1046,338);CHECK_GP(pilot.read().bars()==61);
 click(997,505);CHECK_GP(pilot.read().count==11);
 click(693,698);CHECK_GP(pilot.read().count==10);
 click(865,30);CHECK_GP(pilot.read().count==11);
 click(683,562);CHECK_GP(!pilot.read().song);
 panel->setSize(896,646);
 CHECK_GP(pilot.read().cycle[0]==1); // the second step repeats source step zero
 int before=pilot.read().v[0][0];click(220,577);
 CHECK_GP(bool(before)!=bool(pilot.read().v[0][0]));
 click(298,76);click(970,562);CHECK_GP(pilot.read().parts[9].clip.v[0][0]==pilot.read().v[0][0]);
 click(403,82);click(670,140);CHECK_GP(pilot.read().song&&pilot.read().kit==4&&pilot.read().mix.room==14);
 click(1014,229);CHECK_GP(pilot.read().mix.channel[0].mute==1);
 click(1057,278);CHECK_GP(pilot.read().mix.channel[1].solo==1);
 click(791,229);CHECK_GP(pilot.read().mix.channel[0].tune>0);
 click(856,679);CHECK_GP(pilot.read().mix.room>30&&pilot.read().mix.room<40);
 click(862,29);CHECK_GP(pilot.read().mix.room==14);
 // Restoring a song via Undo also returns to the Song page.
 click(403,82);click(805,141);CHECK_GP(pilot.read().kit==5&&pilot.read().mix.channel[1].solo==0);
 click(860,29);CHECK_GP(pilot.read().kit==4&&pilot.read().mix.channel[1].solo==1);
 std::cout<<"Mixer presets, mute, solo, tuning, room and undo OK"<<std::endl;
 std::cout<<"Editor: cycle, generate, append, length, duplicate, delete, undo, edit, replace OK"<<std::endl;
 return 0;
}
