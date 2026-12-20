#pragma once
#include <set>
int v4suite(){
 auto dir=File::getCurrentWorkingDirectory();
 Pilot p;p.prepareToPlay(48000,512);
 int count=0;
 for(int k=3;k<9;k++){
  for(int art=0;art<16;art++){
   auto& hits=p.bank->hits[k][art];
   if(art<8)CHECK_GP(!hits.empty());
   for(auto& t:hits){
    auto s=t.view();CHECK_GP(s.len>30&&s.width==(k==3?5:1));
    for(int m=0;m<s.width;m++){
     int pk=0;for(int i=0;i<s.len;i++)pk=std::max(pk,std::abs(int(s.data[i*s.width+m])));
     CHECK_GP(pk>100);
    }
    count++;
   }
  }
  p.p.kit=k+3;
  for(int r=0;r<8;r++){
   const int16_t* last=nullptr;
   for(int i=0;i<9;i++){
    p.hit(r,106);auto sample=p.voices[(p.cursor+95)%96].sound;
    CHECK_GP(last!=sample.data);last=sample.data;
   }
  }
 }
 CHECK_GP(count==504);
 std::cout<<"Six banks, 504 slots, all channels and repeated notes OK"<<std::endl;
 Pattern a;a.select(originals);a.bpm=120;p.write(a);
 p.prepareToPlay(48000,512);p.run=false;
 auto block=[&](){AudioBuffer<float> audio(2,512);MidiBuffer midi;p.processBlock(audio,midi);};
 block();
 auto panel=std::unique_ptr<Panel>(static_cast<Panel*>(p.createEditor()));
 auto event=[&](int x,int y,bool right=false,int startY=-1){
  Point<float> at(x,y),down(x,startY<0?y:startY);
  auto now=Time::getCurrentTime();
  return MouseEvent(Desktop::getInstance().getMainMouseSource(),at,ModifierKeys(right?ModifierKeys::rightButtonModifier:ModifierKeys::leftButtonModifier),
                   0,0,0,0,0,panel.get(),panel.get(),now,down,now,1,startY>=0);
 };
 auto click=[&](int x,int y,bool right=false){auto e=event(x,y,right);panel->mouseDown(e);panel->mouseUp(e);};
 auto space=[&]{panel->spaceHeld=false;return panel->keyPressed(KeyPress(KeyPress::spaceKey));};
 CHECK_GP(space()&&p.run);for(int i=0;i<14;i++)block();auto ticks=p.phase;
 CHECK_GP(ticks>0&&space()&&!p.run&&p.paused);block();block();CHECK_GP(p.phase==ticks);
 CHECK_GP(space()&&p.run);block();CHECK_GP(p.phase>ticks);
 click(1060,30);block();CHECK_GP(!p.run&&!p.paused&&p.phase==0);
 click(160,576,true);CHECK_GP(panel->number.isVisible());
 panel->number.setText("71");panel->number.onFocusLost();CHECK_GP(p.read().v[0][0]==71);
 click(1061,526);CHECK_GP(p.read().v[0][0]==72);
 auto start=event(160,576);panel->mouseDown(start);auto drag=event(160,558,false,576);
 panel->mouseDrag(drag);panel->mouseUp(drag);CHECK_GP(p.read().v[0][0]==90);
 panel->number.setText("130");panel->number.onFocusLost();CHECK_GP(p.read().v[0][0]==127);
 panel->number.setText("1");panel->number.onFocusLost();CHECK_GP(p.read().v[0][0]==1);
 panel->number.setText("97");panel->number.onFocusLost();
 auto shot=[&](String name){
  auto im=panel->createComponentSnapshot(panel->getLocalBounds());
  FileOutputStream out(dir.getChildFile(name+".png"));out.setPosition(0);out.truncate();PNGImageFormat().writeImageToStream(im,out);
 };
 shot("Velocity");
 click(156,528);CHECK_GP(panel->bar==2&&!panel->follow);
 auto btn=event(885,79);panel->mouseDown(btn);CHECK_GP(panel->dragged&&panel->dragBar==2);panel->dragged=false;
 auto otherBtn=event(1012,79);panel->mouseDown(otherBtn);CHECK_GP(panel->dragged&&panel->dragBar==-1);panel->dragged=false;
 click(504,82);CHECK_GP(panel->page==4&&panel->matches.size()==total);
 click(134,274);CHECK_GP(panel->matches.size()==1200);
 panel->query.setText("Power",false);panel->filterLibrary();CHECK_GP(panel->matches.size()==100);
 panel->moveScroll(true,.4);CHECK_GP(panel->firstMatch==.4);
 panel->grabScroll(true,715);CHECK_GP(panel->firstMatch>80);panel->scrollGrab=false;
 panel->firstMatch=0;
 click(67,700);click(202,701);click(401,214);
 CHECK_GP(p.read().id==originals+1400&&p.read().kit==6&&p.read().bpm==160);
 p.run=false;
 panel->query.clear();panel->filterLibrary();panel->firstMatch=200;shot("Library");
 click(949,753);CHECK_GP(panel->page==0);
 panel->moveScroll(false,-.5);CHECK_GP(panel->quickFraction==.5);
 std::cout<<"Pause, resume, stop, numeric velocity, drag, scroll, filter, audition and bar selection OK"<<std::endl;
 auto libraryDir=dir.getChildFile("Library");
 std::set<std::string> seen;
 for(int i=originals;i<composed;i++){
  const auto& g=library[i];Pattern b;b.select(i);b.bpm=g.tempo;
  auto path=libraryDir.getChildFile(String(g.style)+"/"+g.family+"/"+g.name+" - "+g.form+".mid");
  if(i%100==originals)CHECK_GP(path.getParentDirectory().createDirectory().wasOk());
  CHECK_GP(exportMidi(b,path));MidiFile midi;FileInputStream in(path);
  CHECK_GP(midi.readFrom(in)&&midi.getTimeFormat()==480&&midi.getLastTimestamp()==7680);
  std::string grid(8*192,0);
  for(auto e:*midi.getTrack(0)){
   auto& m=e->message;if(!m.isNoteOn())continue;
   int t=roundToInt(m.getTimeStamp()/40.),r=b.mapped(m.getNoteNumber());
   CHECK_GP(t>=0&&t<192&&r>=0);grid[t*8+r]=1;
  }
  CHECK_GP(seen.insert(grid).second);
 }
 std::cout<<seen.size()<<" exported four-bar files with distinct note grids"<<std::endl;
 for(int id:{36,1236,2436}){
  Pattern b;b.select(id);b.d[9]=32;b.generate();
  for(int j=0;j<4;j++){
   auto path=dir.getChildFile("Single-"+String(id)+"-"+String(j+1)+".mid");
   CHECK_GP(exportMidi(b,path,j));MidiFile midi;FileInputStream in(path);
   CHECK_GP(midi.readFrom(in)&&midi.getLastTimestamp()==1920);
   BarPlan plan;plan.build(b,j,b.bpm);int idx=0;
   for(auto e:*midi.getTrack(0))if(e->message.isNoteOn()){
    CHECK_GP(idx<plan.size);
    auto h=plan.hits[idx++];auto& m=e->message;
    CHECK_GP(h.tick==m.getTimeStamp()&&b.mapping[h.row]==m.getNoteNumber()&&h.velocity==m.getVelocity());
   }
   CHECK_GP(idx==plan.size);
  }
 }
 std::cout<<"All 12 individual bar exports start at zero and end at tick 1920"<<std::endl;
 // Four-bar arrangements with a final tail. Do not process the render externally.
 int ids[]={37,138,1436,2536,2639,2836};
 for(int j=0;j<6;j++){
  Pattern b;b.select(ids[j]);b.kit=6+(j==0?1:j==1?2:j==2?0:j);b.bpm=library[ids[j]].tempo;
  auto stem=String("Session-")+String(j+1);
  CHECK_GP(dir.getChildFile(stem+".gpilot").replaceWithData(&b,sizeof b));
  CHECK_GP(exportMidi(b,dir.getChildFile(stem+".mid")));
  p.restore({b,{}});p.prepareToPlay(48000,512);p.run=true;
  int end=int(48000.*960/b.bpm),duration=end+48000;
  std::ofstream out("/tmp/session4-"+std::to_string(j)+".raw",std::ios::binary);
  float peak=0;double sum=0;
  for(int i=0;i<duration;){
   int n=std::min(512,(i<end?end:duration)-i);
   if(i==end){Pattern silent=b;std::memset(silent.v,0,sizeof silent.v);p.write(silent);}
   AudioBuffer<float> audio(2,n);MidiBuffer midi;p.processBlock(audio,midi);
   for(int k=0;k<n;k++)for(int c=0;c<2;c++){
    float s=audio.getSample(c,k)*std::min(1.f,(duration-i-k)/14000.f);
    CHECK_GP(std::isfinite(s));peak=std::max(peak,std::abs(s));sum+=s*s;out.write((char*)&s,4);
   }
   i+=n;
  }
  CHECK_GP(peak>.1&&peak<1);
  std::cout<<"Session "<<j+1<<" "<<library[ids[j]].name<<" "<<b.bpm<<" kit "<<b.kit<<" peak "<<peak<<" RMS "<<std::sqrt(sum/(duration*2))<<std::endl;
 }
 return 0;
}
