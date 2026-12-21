 // Mixer view. Each control uses the same range for hit-testing and drawing.
 int mixRow=-1,mixIndex=-1;
 static constexpr const char* artNames[]={"Kick","Centre","Closed","Open","Bow","Left","High","Floor","Cross stick","Pedal","Half open","Bell","Right","Mid","China","Rimshot"};
 static constexpr int altRow[]={1,2,3,4,5,6,5,1};
 int& setting(int r,int j){
  auto& m=a.mix;
  if(r<8){auto& c=m.channel[r];return j==0?c.level:j==1?c.pan:j==2?c.tune:c.decay;}
  return j==0?m.direct:j==1?m.overhead:j==2?m.room:j==3?m.glue:j==4?m.drive:m.master;
 }
 struct Rail{int x,y,w,lo,hi;};
 Rail rail(int r,int j){
  if(r<8)return {466+j*130,229+r*49,80,j==1?-100:j==2?-12:0,j==0?150:j==2?12:100};
  return {39+(j%3)*362,679+j/3*72,257,0,j==5?150:100};
 }
 void drawMixValue(Graphics& g,int r,int j,Colour c){
  auto [x,y,w,lo,hi]=rail(r,j);int v=setting(r,j);
  int pos=x+(v-lo)*w/(hi-lo),start=lo<0?x+w/2:x;
  rect(g,x,y-2,w,5,ink,2);
  if(pos!=start)rect(g,std::min(pos,start),y-2,std::abs(pos-start),5,c,2);
  g.setColour(white);g.fillEllipse(float(pos-5),float(y-5),11,11);
  String s=String(v);
  if(r<8&&j==1)s=v==0?"C":String(std::abs(v))+(v>0?"R":"L");
  if(r<8&&j==2&&v>0)s="+"+s;
  text(g,s,x+w+6,y-15,r<8?38:56,30,white,14,true);
 }
 void changeMix(int x){
  auto [leftEdge,y,w,lo,hi]=rail(mixRow,mixIndex);
  setting(mixRow,mixIndex)=jlimit(lo,hi,int(std::round(lo+(x-leftEdge)*double(hi-lo)/w)));commit();
 }
 int rowKit(int r)const{
  int src=a.mix.channel[r].source;return sourceKit(src,a.kit);
 }
 String artLabel(int k,int j){
  if(k!=11&&j==3&&grooveUI::russian())return grooveUI::text("Open stroke");
  return grooveUI::text(artName(k,j));
 }
 const char* artName(int k,int j){
  static const char* busk[]={"Cajon","Slap L","Shaker","Tamb.","Bell","Cymbal","Conga","Conga","Snaps","Stomp","Tamb. hit","Cowbell","Claps","Conga R","Claves","Slap R"};
  if(k==11)return busk[j];
  if(j==14&&(k==7||k==8))return "Crash 3";
  if(j==15&&k>=7)return "Edge";
  if(j==13&&k>=7)return "Tom edge";
  if(j==15&&k!=4)return "Rim";
  return artNames[j];
 }
 void mixer(Graphics& g){
  rect(g,16,114,1088,490,bg,12);
  title(g,"Drum mixer",34,128,172);
  left(g,a.kit>=7?"AVL   /   Direct channel":"Click a drum to audition",206,131,222);
  button(g,"Room rock",467,127,141,mint,a.kit==3);
  button(g,"Tight metal",616,127,141,gold,a.kit==4);
  button(g,"Brush club",765,127,141,lilac,a.kit==5);
  button(g,"Reset mix",944,127,139,white);
  const char* titles[]={"Instrument","Source","Hit","Level","Pan","Tune (st)","Decay"};
  int xs[]={37,199,342,465,595,725,855};
  for(int j=0;j<7;j++)left(g,titles[j],xs[j],172,120);
  for(int r=0;r<8;r++){
   auto& c=a.mix.channel[r];int y=229+r*49;
   auto color=accent(r);
   rect(g,26,y-22,1068,44,Colour(r%2?0xff212a32:0xff253039),5);
   text(g,names[r],39,y-20,123,26,color,16,true,Justification::centredLeft);
   rect(g,39,y+8,124,4,ink,2);
   float pk=proc.peaks[r].load();
   if(pk>.0005f)rect(g,39,y+8,int(124*std::min(1.f,std::sqrt(pk))),4,pk>=1?gold:color,2);
   button(g,c.source==7?"My WAV":c.source==0?"Kit":kits[rowKit(r)],184,y-16,141,c.source?color:white);
   bool other=rowKit(r)>=3&&r!=0&&r!=7&&!(rowKit(r)==6&&(r==2||r==3));
   button(g,other?artLabel(rowKit(r),c.articulation?c.articulation:r):"Default",333,y-16,110,other?white:faint);
   for(int j=0;j<4;j++)drawMixValue(g,r,j,color);
   button(g,"M",999,y-16,36,Colour(0xffff9595),c.mute);
   button(g,"S",1043,y-16,36,gold,c.solo);
  }
  rect(g,16,616,1088,176,bg,12);
  const char* fx[]={"Direct","Overheads","Room","Compression","Drive","Master"};
  for(int j=0;j<6;j++){
   auto railPos=rail(8,j);auto color=j<3?mint:j==5?gold:lilac;
   text(g,fx[j],railPos.x,railPos.y-36,240,26,color,16,true,Justification::centredLeft);
   drawMixValue(g,8,j,color);
  }
 }
 void mixClick(int x,int y,bool right){
  if(y>=127&&y<159&&x>=467&&x<1083){
   if(x<906){
    remember();a.kit=3+(x-467)/149;a.mix=Mix{};
    if(a.kit==3){a.mix.room=42;a.mix.glue=36;}
    if(a.kit==4){a.mix.room=14;a.mix.overhead=36;a.mix.glue=44;a.mix.drive=17;a.mix.channel[0].decay=68;}
    if(a.kit==5){a.mix.room=36;a.mix.overhead=57;a.mix.glue=10;a.mix.drive=3;}
   }else if(x>=944){remember();a.mix=Mix{};}
   commit();return;
  }
  if(y<205)return;
  int r=std::min(8,(y-205)/49);
  if(r<8){
   auto& c=a.mix.channel[r];
   if(x<177){proc.preview=r;return;}
   if(x>=999&&x<=1080){remember();if(x<1040)c.mute=!c.mute;else c.solo=!c.solo;commit();return;}
   if(x>=184&&x<325){
    PopupMenu menu;menu.addItem(1,grooveUI::text("Follow kit"),true,!c.source);
    for(int src:{8,9,10,11,12,13,1,2,3,4,5,6}){
     int k=sourceKit(src,0);menu.addItem(src+20,kits[k],proc.bank->has(k),c.source==src);
    }
    menu.addSeparator();menu.addItem(8,grooveUI::text("Import WAV..."));
    if(user[r])menu.addItem(9,grooveUI::text("My WAV"),true,c.source==7);
    menu.showMenuAsync(PopupMenu::Options(),[self=Component::SafePointer<Panel>(this),r](int id){
     if(!id||!self)return;
     if(id==8){self->chooseWave(r);return;}
     self->remember();auto& s=self->a.mix.channel[r];s.source=id==9?7:id==1?0:id-20;s.articulation=0;
     self->commit();self->proc.preview=r;
    });return;
   }
   if(x>=333&&x<443&&rowKit(r)>=3&&r!=0&&r!=7){
    PopupMenu m;m.addItem(1,artLabel(rowKit(r),r),true,!c.articulation);
    for(int j=8;j<16;j++)if(altRow[j-8]==r&&(j!=14||rowKit(r)==4||rowKit(r)>=6)&&!(rowKit(r)==6&&(j==9||j==10||j==15)))
     m.addItem(j,artLabel(rowKit(r),j),true,c.articulation==j);
    m.showMenuAsync(PopupMenu::Options(),[self=Component::SafePointer<Panel>(this),r](int id){
     if(!id||!self)return;self->remember();self->a.mix.channel[r].articulation=id==1?0:id;self->commit();self->proc.preview=r;
    });return;
   }
  }
  for(int j=0;j<(r<8?4:6);j++){
   auto s=rail(r,j);
   if(x>=s.x-6&&x<=s.x+s.w+6&&std::abs(y-s.y)<18){
    remember();
    if(right){auto old=a.mix;a.mix=Mix{};int value=setting(r,j);a.mix=old;setting(r,j)=value;commit();}
    else {mixRow=r;mixIndex=j;changeMix(x);}
    return;
   }
  }
 }
 void chooseWave(int r){
  chooser=std::make_unique<FileChooser>(grooveUI::text(r<0?"Audio Follow":"Load one-shot"),File::getSpecialLocation(File::userMusicDirectory),"*.wav");
  chooser->launchAsync(FileBrowserComponent::openMode|FileBrowserComponent::canSelectFiles,[self=Component::SafePointer<Panel>(this),r](const FileChooser& fc){
   if(!self||fc.getResult()==File())return;
   auto f=fc.getResult();
   if(r<0){
    auto b=self->a;
    if(followAudio(b,f,self->proc.host?self->proc.tempo.load():b.bpm)){
     self->remember();self->a=b;self->statusFromAudio=true;self->status=f.getFileName();self->commit();return;
    }
   }else if(auto t=importTake(f)){
    self->remember();self->user[r]=t;self->a.mix.channel[r].source=7;self->a.mix.channel[r].articulation=0;
    self->commit();self->proc.preview=r;return;
   }
   AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,grooveUI::text("Groove Pilot"),grooveUI::text(r<0?"No attacks found. Use a mono or stereo WAV aligned to the project tempo.":"Use a mono or stereo WAV up to 576000 frames."));
  });
 }
