#define GP_TEST
#include "main.cpp"
#include <iostream>
#include <fstream>
#include "demo.h"
#include "v2tests.h"
#include "v3tests.h"
#include "v4tests.h"
#include "v5tests.h"
#include "v6tests.h"
int main(){
 ScopedJuceInitialiser_GUI gui; SharedResourcePointer<StudioBank> bank;CHECK_GP(bank->ready&&bank->classic&&bank->sessions&&bank->tama);
 if(int rc=v6suite())return rc;
 if(int rc=v5suite())return rc;
 if(int rc=v4suite())return rc;
 if(int rc=v3suite())return rc;
 if(int rc=suite())return rc;
 if(int code=renderDemo())return code; Pilot p;p.prepareToPlay(48000,512);
 File dir=File::getCurrentWorkingDirectory();
 for(int i=0;i<originals;i++){
  Pattern a;a.select(i);a.kit=i%3;
  if(!exportMidi(a,dir.getChildFile("Grooves/"+String(library[i].style)+" - "+library[i].name+".mid")))return 1;
  p.write(a);p.run=true;
  double peak=0;int hits=0,stops=0,expected=0;
  for(auto& row:a.v)for(auto x:row)expected+=x>0;
  for(int j=0;j<750;j++){
   AudioBuffer<float>b(2,512);MidiBuffer m;p.processBlock(b,m);
   peak=std::max(peak,double(b.getMagnitude(0,512)));
   for(auto e:m){hits+=e.getMessage().isNoteOn();stops+=e.getMessage().isNoteOff();}
  }
  std::cout<<i<<" "<<hits<<" "<<stops<<" "<<expected<<" "<<peak<<std::endl;
  if(hits!=expected||stops!=hits||!(peak>.1&&peak<=1))return 2;
  MemoryBlock mem;p.getStateInformation(mem);p.write(Pattern{});p.setStateInformation(mem.getData(),mem.getSize());auto b=p.read();if(memcmp(&a,&b,sizeof a))return 3;
 }
 Pattern a;a.select(originals);p.write(a);p.step=-1;p.run=false;
 std::unique_ptr<AudioProcessorEditor> panel(p.createEditor());
 auto img=panel->createComponentSnapshot(panel->getLocalBounds());
 FileOutputStream out(dir.getChildFile("Pilot.png"));out.setPosition(0);out.truncate();PNGImageFormat().writeImageToStream(img,out);
}
