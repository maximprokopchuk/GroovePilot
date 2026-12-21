 // Mics view. A pack is shared across instances, while its use and levels
 // belong to the current project.
 int micKnob=-1;
 int& micValue(int i){
  return i==0?a.capture.bleed:i==1?a.capture.wires:a.capture.opening;
 }
 void microphones(Graphics& g){
  rect(g,16,112,1088,223,bg,12);
  title(g,"Microphones",35,124,235);
  left(g,"Optional multitrack recordings   /   Download, extract, then link the kit folder.",283,127,755);
  for(int j=0;j<2;j++){
   auto& set=proc.bank->deep[j];
   int x=35+j*532,progress=set.progress.load();
   bool enabled=(a.capture.packs>>j)&1;
   rect(g,x,167,517,149,ink,9);
   text(g,j?"Crocell Metal":"DRS Rock & Brushes",x+17,179,311,29,white,19,true,Justification::centredLeft);
   text(g,j?"5.65 GB ZIP":"2.80 GB ZIP",x+350,180,146,26,faint,14,true,Justification::centredRight);
   left(g,j?"413 takes   /   98 snare hits   /   Two kick drums":"352 takes   /   Sticks and brushes   /   13 source mics",x+17,212,492);
   auto color=j?gold:mint;
   button(g,"Get ZIP",x+16,237,106,white);
   bool ready=progress==100;
   String label=ready?(enabled?"Deep on":"Use deep"):progress>0?String(progress)+"%":"Link folder";
   button(g,label,x+130,237,129,color,ready&&enabled);
   button(g,j?"Metal":"Rock",x+277,237,j?222:107,color,a.kit==3+j);
   if(!j)button(g,"Brushes",x+392,237,107,color,a.kit==5);
   String info=ready?(!set.saved?"Linked for this run only":enabled?"Recorded bleed and snare wires":"Compact kit active"):
      progress<0?"Check the folder and extract all WAV files":
      progress>0?"Loading WAVs in the background":enabled?"Link this kit to restore deep samples":"Compact kit ready";
   text(g,info,x+17,278,490,24,progress<0?gold:faint,14,false,Justification::centredLeft);
  }
  rect(g,16,348,538,221,bg,12);rect(g,565,348,539,221,bg,12);
  title(g,"Kit interaction",35,363,335);
  title(g,"Hi-hat",585,363,275);
  button(g,"CC4 pedal",946,362,136,mint,a.capture.pedal);
  for(int j=0;j<3;j++){
   int x=j==2?586:35,y=j==1?470:424;
   text(g,j==0?"Bleed":j==1?"Snare wires":"Opening",x,y-14,126,28,white,16,true,Justification::centredLeft);
   meter(g,x+129,y-3,292,micValue(j),100);
  }
  left(g,"Bleed adds other close mics. Snare wires captures",35,501,499);
  left(g,"the response of the snare to the kick, toms and cymbals.",35,527,507);
  left(g,"Affects closed hat strokes. CC4 overrides Opening.",585,459,504);
  left(g,"CC4   /   0 open, 127 closed. Toggle off for classic hats.",585,486,504);
  left(g,"Deep Metal adds a loose position before half-open.",585,513,501);
  rect(g,16,582,1088,209,bg,12);
  title(g,"DAW outputs",35,596,202);
  unsigned mask=proc.connected.load();
  int active=0;for(int i=0;i<13;i++)active+=(mask>>i)&1;
  left(g,String(active)+grooveUI::text(" of 13 stereo sends active"),236,599,311);
  button(g,"Mix + stems",748,594,161,mint,!a.capture.stemsOnly);
  button(g,"Stems only",919,594,161,lilac,a.capture.stemsOnly);
  for(int j=0;j<13;j++){
   int x=35+(j<8?j*132:(j-8)*211),y=j<8?644:684,w=j<8?124:203;
   bool on=mask>>j&1;
   rect(g,x,y,w,32,on?mint:ink);
   text(g,String(j+1)+"   "+grooveUI::text(busNames[j]),x+1,y,w-2,32,on?ink:faint,14,true);
  }
  left(g,"Enable stereo outputs in your DAW. Stems tap the mix before master processing.",35,727,1045);
  left(g,mask?"Stems only silences the main mix. Keep all required sends enabled.":"Only the main mix is connected. Standalone always plays the stereo mix.",35,754,1045);
 }
 void changeMic(int x){
  micValue(micKnob)=jlimit(0,100,roundToInt((x-(micKnob==2?715:164))*100./292));commit();
 }
 void micClick(int x,int y,bool right){
  if(y>=237&&y<269){
   int j=x>=567,u=x-35-j*532;
   if(u>=16&&u<122){
    URL(j?"https://drumgizmo.org/kits/CrocellKit/CrocellKit1_1.zip":"https://drumgizmo.org/kits/DRSKit/DRSKit2_1.zip").launchInDefaultBrowser();
   }else if(u>=130&&u<259){
    auto& set=proc.bank->deep[j];
    if(set.ready()){remember();a.capture.packs^=1<<j;commit();return;}
    if(set.progress>0)return;
    chooser=std::make_unique<FileChooser>(grooveUI::text(j?"Link CrocellKit":"Link DRSKit"),File::getSpecialLocation(File::userMusicDirectory));
    chooser->launchAsync(FileBrowserComponent::openMode|FileBrowserComponent::canSelectDirectories,
      [self=Component::SafePointer<Panel>(this),j](const FileChooser& fc){
       if(!self||!fc.getResult().isDirectory())return;
       self->proc.bank->deep[j].start(fc.getResult(),j,true);
       self->remember();self->a.capture.packs|=1<<j;self->a.kit=3+j;self->commit();
      });
   }else if(u>=277&&u<499){remember();a.kit=j?4:u>=392?5:3;commit();}
   return;
  }
  if(y>=362&&y<394&&x>=946&&x<1082){
   remember();a.capture.pedal^=1;commit();return;
  }
  if(y>=594&&y<626&&x>=748&&x<1080){
   remember();a.capture.stemsOnly=x>=919;commit();return;
  }
  for(int j=0;j<3;j++){
   int start=j==2?715:164,cy=j==1?470:424;
   if(x<start-7||x>start+299||std::abs(y-cy)>18)continue;
   remember();
   if(right){micValue(j)=j==0?15:j==1?19:0;commit();}
   else {if(j==2)a.capture.pedal=1;micKnob=j;changeMic(x);}
   return;
  }
 }
