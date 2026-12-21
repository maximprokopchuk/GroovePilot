#include "Language.h"
class Panel:public AudioProcessorEditor,private Timer,public DragAndDropContainer {
 TextButton language;
 bool displayedRussian=grooveUI::russian();
 void showLanguage(){
  displayedRussian=grooveUI::russian();
  language.setButtonText(displayedRussian?"EN":String::fromUTF8("РУС"));
  const auto label=String::fromUTF8(displayedRussian?"Switch to English":"Переключить на русский");
  language.setTitle(label);language.setTooltip(label);
  query.setTextToShowWhenEmpty(grooveUI::text("Search grooves or parts"),faint);
  repaint();
 }
 Pilot& proc;Pattern a;int bar=0,top=0,slider=-1,filter=0;bool follow=true,dragged=false;
 std::vector<int> list;UserKit user;std::vector<Snapshot> history;
 std::unique_ptr<FileChooser> chooser;
 StringArray genres{"All styles"};
 const Colour mint{0xff61ebc5},lilac{0xffc7abff},gold{0xffffbb65},ink{0xff101519},bg{0xff1a2127},faint{0xff99aab7},white{0xfff0f5f7};
 Colour accent(int r){return r==1||r>=6?lilac:r>=3?gold:mint;}
 void refresh(){
  list.clear();for(int i=0;i<total;i++)if(!filter||genres[filter]==library[i].style)list.push_back(i);
  top=0;quickFraction=0;
 }
 void timerCallback()override{
  if(displayedRussian!=grooveUI::russian())showLanguage();
  auto snap=proc.snapshot();auto& b=snap.beat;if(memcmp(&a,&b,sizeof a)||user!=snap.user){a=b;user=snap.user;page=a.song?2:0;velRow=-1;syncFields();selected=0;filter=0;refresh();top=std::min(a.id,total-6);}
  if(follow&&proc.step>=0)bar=jlimit(0,3,proc.step.load()/a.n());
  repaint();
 }
 void commit(){syncFields();proc.restore({a,user});repaint();}
 void remember(){if(history.size()>50)history.erase(history.begin());history.push_back({a,user});}
 void text(Graphics& g,String s,int x,int y,int w,int h,Colour c,float sz=14,bool bold=false,int align=Justification::centred){
  g.setColour(c);g.setFont(Font(FontOptions(sz,bold?Font::bold:Font::plain)));g.drawFittedText(grooveUI::translated(s),x,y,w,h,align,1,0.78f);
 }
 void rect(Graphics& g,int x,int y,int w,int h,Colour c,float rad=6){
  g.setColour(c);g.fillRoundedRectangle(float(x),float(y),float(w),float(h),rad);
 }
 void button(Graphics& g,String s,int x,int y,int w,Colour color,bool on=false){
  rect(g,x,y,w,32,on?color:Colour(0xff29343d));text(g,s,x,y,w,32,on?ink:color,15,true);
 }
 void fader(Graphics& g,int r,int x,int y,int width){
  rect(g,x,y,width,5,ink,2);rect(g,x,y,width*a.d[r]/100,5,accent(r),2);
  g.setColour(white);g.fillEllipse(float(x+width*a.d[r]/100-5),float(y-3),11,11);
  text(g,String(a.d[r]),x+width+9,y-9,33,22,faint,14);
 }
 static constexpr const char* kits[]={"Colombo","Pacific","Colombo Drive","DRS Rock","Crocell Metal","DRS Brushes","Muldjord","Black Pearl","Red Zeppelin","Blonde Bop","Bop Hot Rods","Busk Cajon"};
 static constexpr const char* extra[]={"Fills","Humanize","Swing","Energy"};
 static constexpr const char* pulse[]={"1/4","1/8","1/16","Triplet"};
 static constexpr const char* feels[]={"Half","Normal","Double"};
 static constexpr int drums[][3]={{616,226,64},{558,277,49},{495,239,36},{502,164,43},{724,169,61},{567,143,51},{629,175,40},{710,274,53}};
 #include "pages.h"
 #include "mixer.h"
 #include "drummer.h"
 #include "microphones.h"
 #include "controls.h"
 #include "browser.h"
public:
#ifdef GP_TEST
 friend int v4suite();
 friend int v5suite();
 friend int v6suite();
 void setTestPage(int i){setPage(i);}
#endif
 Panel(Pilot& p):AudioProcessorEditor(p),proc(p),a(p.read()),user(p.snapshot().user){
  for(int j=composed;j<total;j++)playedStyles.addIfNotAlreadyThere(library[j].style);
  for(const auto& g:library)genres.addIfNotAlreadyThere(g.style);refresh();top=std::min(a.id,total-6);
  addAndMakeVisible(language);language.setComponentID("interfaceLanguage");
  language.setColour(TextButton::buttonColourId,Colour(0xff29343d));
  language.setColour(TextButton::textColourOffId,mint);
  language.onClick=[this]{grooveUI::setRussian(!grooveUI::russian());showLanguage();};
  page=a.song?2:0;initFields();showLanguage();syncFields();setSize(1120,808);setResizable(true,true);setResizeLimits(784,566,1792,1293);
  if(auto* c=getConstrainer())c->setFixedAspectRatio(1120./808);
  startTimerHz(20);
 }
 void paint(Graphics& g)override{
  g.fillAll(ink);g.addTransform(AffineTransform::scale(getWidth()/1120.f,getHeight()/808.f));
  text(g,"GROOVE",14,12,116,40,white,27,true);text(g,"PILOT",129,12,81,40,mint,27,true);
  button(g,String(kits[a.kit])+"   v",280,16,169,white);
  button(g,a.muted?"MIDI only":"Audio + MIDI",460,16,114,mint);
  button(g,"-",607,16,32,white);text(g,String(proc.host?proc.tempo.load():a.bpm)+" BPM",640,16,85,32,white,16,true);button(g,"+",726,16,32,white);
  button(g,a.autoSync?"Sync":"Free",764,16,60,mint,a.autoSync);button(g,"Undo",832,16,78,history.empty()?faint:white);
  button(g,proc.host?"DAW sync":proc.run?"Pause":proc.paused?"Resume":"Play",922,16,121,mint,true);
  button(g,"Stop",1049,16,53,white);
  text(g,"6",210,11,18,32,gold,17,true);
  nav(g);
  if(page==6){microphones(g);return;}
  if(page==5){drummer(g);return;}
  if(page==4){browse(g);return;}
  if(page==3){mixer(g);return;}
  if(page==1){studio(g);return;}
  if(page==2){songView(g);return;}
  g.addTransform(AffineTransform::translation(0,48));
  rect(g,16,64,419,284,bg,12);rect(g,445,64,345,284,bg,12);rect(g,800,64,304,284,bg,12);
  text(g,"GROOVES",30,74,95,32,white,18,true);button(g,grooveUI::translated(genres[filter])+"  v",139,74,134,mint);
  button(g,"<",348,74,32,white);button(g,">",387,74,32,white);
  text(g,String(list.size()),282,74,57,32,faint);
  drawScroll(g,false);
  g.saveState();g.reduceClipRegion(25,115,382,228);
  for(int j=0;j<7&&top+j<int(list.size());j++){
   int i=list[top+j],y=115+j*38-roundToInt(quickFraction*38);bool sel=i==a.id;
   rect(g,25,y,379,34,sel?mint:Colour(0xff222c34));
   g.setColour(sel?ink:mint);g.fillPath(triangle(40,y+11));
   text(g,library[i].name,61,y,158,34,sel?ink:white,16,true,Justification::centredLeft);
   Pattern mini;mini.select(i);if(sel)mini=a;
   for(int k=0;k<mini.n();k++)for(int r=0;r<3;r++)if(mini.v[r][k]||(r==2&&(mini.v[4][k]||mini.v[3][k])))
    rect(g,222+int(145.*k/mini.n()),y+7+r*8,6,4,sel?ink:accent(r),1);
   text(g,"4b",370,y,30,34,sel?ink:faint,12);
  }
  g.restoreState();
  for(int r:{0,6,7,1,3,5,2,4}){
   auto [x,y,z]=drums[r];bool cym=r>=2&&r<=5;auto c=cym?Colour(0xffc79750):r==1?Colour(0xffbecad0):Colour(0xff627780);
   if(proc.step>=0&&a.value(r,std::max(0,proc.step.load())%64))c=accent(r);
   g.setColour(ink);g.fillEllipse(x-z-4,y-z-2,z*2+8,z*2+10);
   ColourGradient grad(c.brighter(.6f),x-z*.4f,y-z*.45f,c.darker(1.7f),x+z*.8f,y+z*.9f,false);
   grad.addColour(.52,c);g.setGradientFill(grad);g.fillEllipse(x-z,y-z,2*z,2*z);
   g.setColour(white.withAlpha(.6f));g.drawEllipse(x-z,y-z,2*z,2*z,1.4f);
   for(int k=z-4;k>7;k-=cym?3:80){g.setColour(ink.withAlpha(.24f));g.drawEllipse(x-k,y-k,2*k,2*k,1);}
   if(cym){g.setColour(ink);g.fillEllipse(x-4,y-4,8,8);}
   else for(int h=0;h<8;h++){g.setColour(white);g.fillEllipse(float(x+(z-3)*cos(.7854*h)-2),float(y+(z-3)*sin(.7854*h)-2),4,4);}
  }
  text(g,"DENSITY",815,73,100,26,white,17,true,Justification::centredLeft);
  text(g,"LOCK",1049,73,48,26,faint,11,true);
  for(int r=0;r<8;r++){
   int y=114+30*r;text(g,names[r],815,y-12,80,24,white,15,false,Justification::centredLeft);
   fader(g,r,898,y-2,110);bool locked=a.locks>>r&1;
   rect(g,1061,y-10,23,20,locked?gold:Colour(0xff354049),4);text(g,"L",1061,y-10,23,20,locked?ink:faint,13,true);
  }
  text(g,"PULSE",16,360,61,32,faint,13,true);
  for(int i=0;i<4;i++)button(g,pulse[i],80+68*i,360,63,mint,i==a.pulse);
  text(g,"FEEL",363,360,54,32,faint,13,true);
  for(int i=0;i<3;i++)button(g,feels[i],421+81*i,360,76,lilac,i==a.feel);
  button(g,"Variation",684,360,123,gold,true);button(g,"Simplify",816,360,99,white);
  button(g,"16 groove presets",925,360,179,mint,true);
  rect(g,16,404,1088,48,bg);
  for(int r=0;r<4;r++){text(g,extra[r],25+270*r,410,85,36,white,15,true);fader(g,8+r,120+270*r,426,110);}
  text(g,"BAR",19,462,44,32,faint,13,true);
  for(int b=0;b<4;b++)button(g,String(b+1),65+b*40,462,34,mint,b==bar);
  button(g,"Follow",231,462,75,mint,follow);
  text(g,String(library[a.id].style)+"   /   "+library[a.id].name,320,462,270,32,white,17,true,Justification::centredLeft);
  g.saveState();g.addTransform(AffineTransform::translation(0,-48));velocityStrip(g);g.restoreState();
  int w=960/a.n();
  for(int k=0;k<a.n();k++){
   int x=138+k*w,s=bar*a.n()+k;
   bool first=k%(a.n()/4)==0;
   text(g,first?String(1+k/(a.n()/4)):(a.n()==12?"-":k%2?".":"+"),x,494,w,22,s==proc.step?mint:first?white:faint,15,true);
   for(int r=0;r<8;r++){
    int y=517+29*r,v=a.value(r,s);
    if(k==0)text(g,names[r],24,y,102,24,accent(r),16,true,Justification::centredLeft);
    rect(g,x+3,y,w-6,24,s==proc.step?Colour(0xff526575):first?Colour(0xff344149):Colour(0xff252e36),4);
    if(v){
     int h=6+v*18/127;rect(g,x+3,y+24-h,w-6,h,accent(r).withAlpha(.46f+v*.004f),4);
     text(g,String(v),x+3,y,w-6,24,h>=15?ink:white,12,true);
     if(velRow==r&&velStep==s){g.setColour(white);g.drawRoundedRectangle(x+3.f,y+0.f,w-6.f,24.f,4.f,2.f);}
    }
   }
  }
 }
 Path triangle(float x,float y){Path p;p.addTriangle(x,y,x+10,y+6,x,y+12);return p;}
 void change(int x){
  int r=slider;a.d[r]=jlimit(0,100,(x-(r<8?898:120+270*(r-8)))*100/110);
  if(r<8)a.generate(r);else if(r==8){a.generate(6);a.generate(7);}else if(r!=10)a.generate();
  commit();
 }
 void scroll(int dir){quickFraction=0;top=jlimit(0,std::max(0,int(list.size())-6),top+dir);repaint();}
 void mouseWheelMove(const MouseEvent& e,const MouseWheelDetails& w)override{
  int x=e.x*1120/getWidth(),y=e.y*808/getHeight();
  if(!w.deltaY)return;
  if((page==0&&x<440&&y>=115&&y<393)||(page==4&&x>=290&&y>=190&&y<735)){
   moveScroll(page==4,-w.deltaY*(w.isSmooth?5.0:7.0));
  }else if(page==0&&y>=565&&y<797&&x>=138&&x<1098){
   int r=(y-565)/29,s=bar*a.n()+(x-138)/(960/a.n());
   if(a.v[r][s]){pickVelocity(r,s);remember();setVelocity(a.v[r][velStep]+(w.deltaY>0?1:-1));}
  }
  else if(e.y*808/getHeight()<64){a.bpm=jlimit(30,300,a.bpm+(w.deltaY>0?1:-1));commit();}
 }
 void mouseDrag(const MouseEvent& e)override{
  if(scrollGrab){dragScroll(e.y*808/getHeight());return;}
  if(velRail){setVelocity((e.x*1120/getWidth()-760)*127/172);return;}
  if(velocityDrag){
   if(e.getDistanceFromDragStart()>3){velocityDelete=false;setVelocity(velStart-e.getDistanceFromDragStartY()/(e.mods.isShiftDown()?4:1));}
   return;
  }
  if(micKnob>=0){changeMic(e.x*1120/getWidth());return;}
  if(playerKnob>=0){changePlayer(e.x*1120/getWidth());return;}
  if(mixIndex>=0){changeMix(e.x*1120/getWidth());return;}
  if(adjust>=0){setAmount(e.x*1120/getWidth());return;}
  if(slider>=0)change(e.x*1120/getWidth());
  else if(dragged&&e.getDistanceFromDragStart()>5){
   dragged=false;auto f=File::getSpecialLocation(File::tempDirectory).getNonexistentChildFile(midiName(),".mid");
   auto b=a;if(proc.host)b.bpm=proc.tempo;
   if(exportMidi(b,f,dragBar))performExternalDragDropOfFiles({f.getFullPathName()},false,this);
  }
 }
 void mouseUp(const MouseEvent&)override{
  scrollGrab=false;playerKnob=-1;micKnob=-1;releaseNote();mixIndex=-1;adjust=-1;slider=-1;if(!dragged)return;dragged=false;
  auto b=a;if(proc.host)b.bpm=proc.tempo;
  chooser=std::make_unique<FileChooser>(grooveUI::text("Save MIDI"),File::getSpecialLocation(File::userDocumentsDirectory).getChildFile(midiName()+".mid"),"*.mid");
  chooser->launchAsync(FileBrowserComponent::saveMode|FileBrowserComponent::canSelectFiles|FileBrowserComponent::warnAboutOverwriting,[b,range=dragBar](const FileChooser& fc){
   auto f=fc.getResult();if(f!=File()&&!exportMidi(b,f.withFileExtension("mid"),range))AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,grooveUI::text("MIDI"),grooveUI::text("Cannot write file"));
  });
 }
 void mouseDown(const MouseEvent& e)override{
  int x=e.x*1120/getWidth(),y=e.y*808/getHeight();bool right=e.mods.isRightButtonDown();
  if(isShowing())grabKeyboardFocus();
  if(y>=60&&y<108){navClick(x);return;}
  if(y>=108){
   if(page==6){micClick(x,y,right);return;}
   if(page==5){playerClick(x,y,right);return;}
   if(page==4){browserClick(x,y);return;}
   if(page==3){mixClick(x,y,right);return;}
   if(page==1){studioClick(x,y,right);return;}
   if(page==2){songClick(x,y,right);return;}
   y-=48;
  }
  if(y<60){
   if(x>=1049&&!proc.host){proc.run=false;proc.paused=false;}
   else if(x>=922&&!proc.host)playPause();
   else if(x>=764&&x<824){a.autoSync=!a.autoSync;proc.run=false;proc.paused=false;}
   else if(x>=832&&x<910&&!history.empty()){velRow=-1;a=history.back().beat;user=history.back().user;if(page!=5&&page!=3&&page!=6)page=a.song?2:page==2&&a.count?0:page;selected=std::min(selected,std::max(0,a.count-1));history.pop_back();filter=0;refresh();top=std::min(total-6,a.id);}
   else if(x>=280&&x<449){
    PopupMenu menu;
    for(int k:{6,7,8,9,10,11,3,4,5,0,1,2}){
     if(k==6||k==3||k==0)menu.addSectionHeader(grooveUI::text(k==6?"Sessions":k==3?"Studio":"Classic"));
     menu.addItem(k+1,kits[k],proc.bank->has(k),k==a.kit);
    }
    menu.showMenuAsync(PopupMenu::Options().withTargetScreenArea({e.getScreenX(),e.getScreenY(),1,1}),[self=Component::SafePointer<Panel>(this)](int id){
     if(!id||!self)return;self->remember();self->a.kit=id-1;
     for(auto& c:self->a.mix.channel)if(c.articulation==14&&!c.source&&id!=5)c.articulation=0;
     self->commit();
    });return;
   }
   else if(x>=460&&x<574)a.muted=!a.muted;
   else if(x>=607&&x<758)a.bpm=jlimit(30,300,a.bpm+(x<680?-1:1)*(e.mods.isShiftDown()?10:1));
  }else if(y>=64&&y<348){
   if(x<435){
    if(y<112){
     if(x>=139&&x<274){
      PopupMenu menu;for(int j=0;j<genres.size();j++)menu.addItem(j+1,grooveUI::translated(genres[j]),true,j==filter);
      menu.showMenuAsync(PopupMenu::Options().withTargetScreenArea({e.getScreenX(),e.getScreenY(),1,1}),[self=Component::SafePointer<Panel>(this)](int id){if(id&&self){self->filter=id-1;self->refresh();self->repaint();}});
     }else if(x>=348)scroll(x<387?-6:6);
    }else if(y>=115&&y<343){
     if(x>=406){grabScroll(false,y+48);return;}
     int i=top+int((y-115)/38.+quickFraction);
     if(i<list.size()){remember();a.select(list[i]);bar=0;velRow=-1;if(x<60&&!proc.host){proc.paused=false;proc.run=true;}}
    }
   }else if(x<800){for(int r:{4,2,5,3,1,7,6,0}){auto [cx,cy,z]=drums[r];if(std::hypot(x-cx,y-cy)<z){proc.preview=r;break;}}}
   else if(y>=99&&y<339){int r=(y-99)/30;
    if(x>=1050){remember();a.locks^=1<<r;}
    else if(x>=888&&x<=1020&&!(a.locks>>r&1)){remember();slider=r;change(x);}
    else proc.preview=r;
   }
  }else if(y>=360&&y<392){
   velRow=-1;if(x>=925){presetMenu();return;}
   remember();
   if(x>=80&&x<352){
    int q=(x-80)/68;if((q==3)!=(a.pulse==3)){
     int old=a.n(),n=q==3?12:16;Pattern copy=a;
     for(int r=0;r<8;r++)if(a.locks>>r&1){memset(a.v[r],0,64);for(int k=0;k<4*old;k++){int i=k*n/old;a.v[r][i]=std::max(a.v[r][i],copy.v[r][k]);}}
    }a.pulse=q;for(auto& length:a.cycle)length=std::min(length,a.n()*4);
   }else if(x>=421&&x<664)a.feel=(x-421)/81;
   else if(x>=684&&x<810){a.seed++;for(int r=0;r<8;r++)if(!(a.locks>>r&1)&&a.d[r]>0)a.d[r]=jlimit(1,100,a.d[r]+int(hash32(a.seed+r)%23)-9);}
   else if(x>=816&&x<916){for(int r=0;r<=8;r++)if(!(a.locks>>r&1))a.d[r]=a.d[r]*3/4;}
   else return;
   a.generate();
  }else if(y>=404&&y<452&&x>=110){int i=(x-110)/270;if((x-110)%270<130&&i<4){slider=i+8;remember();change(x);}}
  else if(y>=462&&y<495){if(x>=65&&x<225){velRow=-1;follow=false;bar=(x-65)/40;}else if(x>=231&&x<306){velRow=-1;follow=!follow;}
   else if(velRow>=0&&x>=755){
    remember();
    if(x<=938){velRail=true;setVelocity((x-760)*127/172);}
    else setVelocity(a.v[velRow][velStep]+(x<990?-1:1));
   }}
  else if(y>=517&&y<749){int r=(y-517)/29;
   if(x<138)proc.preview=r;
   else if(x<1098){clickNote(r,bar*a.n()+(x-138)/(960/a.n()),right);return;}
  }
  commit();
 }
};
