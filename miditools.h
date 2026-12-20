#pragma once
static bool loadMidi(Pattern& a,File f,bool drums){
 if(f.getSize()>8388608)return false;
 FileInputStream stream(f);MidiFile file;
 if(!stream.openedOk()||!file.readFrom(stream,false)||file.getTimeFormat()<=0)return false;
 double quarter=file.getTimeFormat();
 Pattern b=a;int n=b.n(),last=-1;
 if(drums){
  std::memset(b.v,0,sizeof b.v);
  b.locks=b.followAmount=b.morph=0;
  std::fill_n(b.pulses,8,0);std::fill_n(b.cycle,8,0);
 }else std::fill_n(b.riff,64,0);
 for(int i=0;i<file.getNumTracks();i++){
  auto* tr=file.getTrack(i);
  for(int j=0;j<tr->getNumEvents();j++){
   const auto& m=tr->getEventPointer(j)->message;
   if(!m.isNoteOn()||m.getTimeStamp()<0||m.getTimeStamp()>=quarter*16)continue;
   int k=std::min(n*4-1,int(std::round(m.getTimeStamp()*n/(quarter*4))));
   int r=b.mapped(m.getNoteNumber());
   if(drums&&r<0)r=rowOf(m.getNoteNumber());
   if(drums&&r<0)continue;
   auto& v=drums?b.v[r][k]:b.riff[k];
   v=std::max(v,m.getVelocity());last=std::max(last,k);
  }
 }
 if(last<0)return false;
 if(!drums){
  b.sourceBars=std::clamp(int(std::ceil(std::min(16.,file.getLastTimestamp()/quarter)/4.)),1,4);
  b.sourceSteps=n;b.followAmount=100;b.locks&=~1;b.cycle[0]=b.pulses[0]=0;
 }
 a=b;return true;
}
static bool exportMidi(const Pattern& a,File f,int selectedBar=-1){
 if(selectedBar>=a.bars()||selectedBar< -1)return false;
 MidiMessageSequence seq;
 auto add=[&](MidiMessage m,int t){m.setTimeStamp(t);seq.addEvent(m);};
 add(MidiMessage::tempoMetaEvent(60000000/std::max(1,a.bpm)),0);add(MidiMessage::timeSignatureMetaEvent(4,4),0);
 int length=selectedBar>=0?1:a.bars();
 for(int bar=0;bar<length;bar++){
  BarPlan plan;plan.build(a,selectedBar>=0?selectedBar:bar,a.bpm);
  if(plan.section>=0&&!plan.local)add(MidiMessage::textMetaEvent(6,labels[a.parts[plan.section].label]),1920*bar);
  for(int j=0;j<plan.size;j++){
   auto h=plan.hits[j];int t=1920*bar+h.tick,n=h.note;
   add(MidiMessage::noteOn(10,n,(uint8)h.velocity),t);add(MidiMessage::noteOff(10,n),t+std::min(24,1920-h.tick));
  }
 }
 add(MidiMessage::endOfTrack(),length*1920);
 MidiFile mid;mid.setTicksPerQuarterNote(480);mid.addTrack(seq);
 TemporaryFile tmp(f);
 {FileOutputStream out(tmp.getFile());if(!out.openedOk()||!mid.writeTo(out,0))return false;out.flush();if(out.getStatus().failed())return false;}
 return tmp.overwriteTargetFileWithTemporary();
}
