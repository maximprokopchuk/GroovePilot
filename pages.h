// Included in Panel so that the views share editing and undo state.
 int page=0,selected=0,adjust=-1;
 String status;
 bool statusFromAudio=false;
 void nav(Graphics& g){
  const char* tabs[]={"Groove","Studio","Song","Mixer","Library"};
  for(int j=0;j<5;j++)button(g,tabs[j],16+j*99,65,94,j==4?gold:mint,page==j);
  button(g,"Mics",511,65,62,mint,page==6);
  button(g,"Open",579,65,63,white);button(g,"Save",648,65,60,white);
  button(g,"Drummer",714,65,95,lilac,page==5);
  if(a.song)dragButton(g,"Drag MIDI song",820,282);
  else {dragButton(g,grooveUI::text("Drag MIDI  Bar ")+String(bar+1),820,134);dragButton(g,"Drag MIDI  4 bars",960,142);}
  if(!proc.bank->has(a.kit))text(g,"Bank missing",235,46,206,18,gold,12,true);
 }
 void meter(Graphics& g,int x,int y,int width,int v,int max){
  rect(g,x,y,width,6,ink,3);rect(g,x,y,width*v/max,6,mint,3);
  g.setColour(white);g.fillEllipse(x+width*v/max-6,y-3,12,12);
  text(g,String(v)+"%",x+width+12,y-13,58,32,mint,15,true);
 }
 void title(Graphics& g,String s,int x,int y,int width){
  text(g,s,x,y,width,28,white,20,true,Justification::centredLeft);
 }
 void left(Graphics& g,String s,int x,int y,int width){
  text(g,s,x,y,width,24,faint,15,false,Justification::centredLeft);
 }
 void studio(Graphics& g){
  rect(g,16,115,536,197,bg,12);rect(g,568,115,536,197,bg,12);
  title(g,"Morph",34,128,212);
  left(g,"A   /   "+String(library[a.id].name),34,169,216);
  button(g,a.target<0?"Choose groove B":String("B   /   ")+library[a.target].name,254,165,276,lilac);
  meter(g,40,227,409,a.morph,100);
  left(g,"Mix A and B. Locked rows stay on A.",34,266,494);
  title(g,"Audio & MIDI Follow",588,128,250);
  button(g,"Load WAV",586,165,117,mint,true);button(g,"MIDI riff",709,165,112,mint);
  button(g,"Import drums",827,165,136,white);
  button(g,"Clear riff",969,165,115,white);
  meter(g,592,227,410,a.followAmount,100);
  left(g,a.sourceBars?String(a.sourceBars)+grooveUI::text(" bar riff   /   100% replaces the kick rhythm"):"Match BPM first. Load a guitar or bass WAV from beat one.",588,266,500);
  rect(g,16,326,1088,417,bg,12);
  title(g,"Rhythm & MIDI map",34,338,320);
  left(g,"Cycle repeats the first N steps. Pulses divide one bar evenly.",385,341,680);
  const char* cols[]={"Instrument","Cycle length","Pulses / bar","MIDI note","Result   /   first bar"};
  int xs[]={36,203,384,559,750};
  for(int k=0;k<5;k++)left(g,cols[k],xs[k],379,175);
  BarPlan plan;plan.build(a,0,a.bpm);
  for(int r=0;r<8;r++){
   int y=411+36*r;
   text(g,names[r],36,y,145,32,accent(r),16,true,Justification::centredLeft);
   for(int j=0;j<3;j++){
    int x=195+180*j,v=j==0?a.cycle[r]:j==1?a.pulses[r]:a.mapping[r];
    button(g,"-",x,y,34,white);button(g,"+",x+112,y,34,white);
    text(g,!v&&j<2?"Off":String(v),x+35,y,75,32,white,15,true);
   }
   rect(g,750,y+5,328,22,ink,4);
   for(int k=0;k<plan.size;k++)if(plan.hits[k].row==r)
    rect(g,752+plan.hits[k].tick*320/1920,y+9,6,14,accent(r),2);
  }
  left(g,status.isEmpty()?"Drummer has limb limits. Shift-click +/- for steps of four.":grooveUI::text(statusFromAudio?"Audio Follow   /   ":"Loaded   /   ")+status,34,707,800);
  button(g,"Reset GM",930,704,147,white);
 }
 void songView(Graphics& g){
  rect(g,16,115,1088,122,bg,12);
  title(g,"Arrangement",34,125,240);
  left(g,a.song?grooveUI::text("Bar ")+String(proc.currentBar.load()+1)+" / "+String(a.bars()):"Add your first section or generate a song.",247,127,470);
  button(g,"Generate song",744,123,167,gold,true);button(g,"+ Add groove",923,123,161,mint,true);
  int pos=0;
  for(int i=0;i<a.count;i++){
   auto& part=a.parts[i];int x=34+1052*pos/a.bars();pos+=part.bars;
   int w=34+1052*pos/a.bars()-x;
   auto c=part.label==3?gold:part.label==1?mint:lilac;
   rect(g,x,168,std::max(1,w-3),49,c.withAlpha(selected==i?1.f:.65f),5);
   if(w>35)text(g,labels[part.label],x,168,w-3,49,ink,14,true);
   if(i==proc.currentPart)rect(g,x,221,std::max(1,w-3),4,white);
  }
  rect(g,16,250,590,494,bg,12);rect(g,619,250,485,494,bg,12);
  title(g,"Sections",34,267,223);left(g,String(a.count)+" / 16",264,269,133);
  button(g,"1 - 8",409,265,80,mint,selected<8);button(g,"9 - 16",498,265,85,mint,selected>=8);
  if(!a.count){
   left(g,"Start in Groove, then add a snapshot here.",34,331,544);
   title(g,"Current groove",641,269,420);
   left(g,library[a.id].name,641,317,405);
   left(g,"Generate song creates a 56-bar arrangement.",641,356,435);
   return;
  }
  for(int i=selected/8*8;i<std::min(a.count,selected/8*8+8);i++){
   auto& p=a.parts[i];int y=316+i%8*51;bool sel=i==selected;
   rect(g,30,y,560,45,sel?mint:Colour(0xff263139));
   auto c=sel?ink:white;
   text(g,String(i+1),32,y,43,45,c,14,true);
   text(g,labels[p.label],84,y,109,45,c,16,true,Justification::centredLeft);
   text(g,library[p.clip.id].name,202,y,201,45,c,15,false,Justification::centredLeft);
   text(g,grooveUI::bars(p.bars),404,y,85,45,c);
   text(g,String(p.level)+"%",493,y,85,45,c,15,true);
  }
  auto& s=a.parts[selected];
  title(g,grooveUI::text("Section ")+String(selected+1),642,267,236);
  button(g,labels[s.label],842,265,238,lilac);
  left(g,"Length",642,329,139);button(g,"-",842,325,54,white);button(g,"+",1026,325,54,white);
  text(g,grooveUI::bars(s.bars),899,325,126,32,white,16,true);
  left(g,"Energy",642,381,138);meter(g,774,390,230,s.level,150);
  left(g,"Last beat",642,435,150);button(g,s.fill?"Tom fill":"As played",842,431,238,gold,s.fill);
  button(g,"Move up",642,490,138,white);button(g,"Move down",791,490,138,white);button(g,"Duplicate",940,490,140,white);
  button(g,"Edit in Groove",642,547,207,mint);button(g,"Replace with draft",864,547,216,gold);
  left(g,grooveUI::text("Draft   /   ")+String(library[a.id].name),642,593,430);
  left(g,"Edit a copy, then replace the selected part.",642,623,435);
  button(g,"Remove section",642,684,203,Colour(0xffff9393));
  left(g,"Undo restores the last edit.",858,689,229);
 }
 void setPage(int value){
  page=value;if(page!=3&&page!=5&&page!=6)a.song=page==2&&a.count;
  if(page==4)filterLibrary();
  if(page!=0)velRow=-1;
  syncFields();commit();
 }
 void setAmount(int x){
  if(adjust==0&&a.target>=0)a.morph=jlimit(0,100,(x-40)*100/409);
  if(adjust==1&&a.sourceBars)a.followAmount=jlimit(0,100,(x-592)*100/410);
  if(adjust==2&&selected<a.count)a.parts[selected].level=jlimit(0,150,(x-774)*150/230);
  commit();
 }
 void chooseFile(int mode){
  bool save=mode==3;
  chooser=std::make_unique<FileChooser>(grooveUI::text(save?"Save project":mode==2?"Open project":"Choose MIDI"),File::getSpecialLocation(File::userDocumentsDirectory),mode<2?"*.mid;*.midi":"*.gpilot");
  chooser->launchAsync((save?FileBrowserComponent::saveMode|FileBrowserComponent::warnAboutOverwriting:FileBrowserComponent::openMode)|FileBrowserComponent::canSelectFiles,
   [self=Component::SafePointer<Panel>(this),mode](const FileChooser& fc){
    if(!self)return;
    auto f=fc.getResult();if(f==File())return;
    if(mode==3){
     MemoryBlock data;encodeProject({self->a,self->user},data);
     if(!f.withFileExtension("gpilot").replaceWithData(data.getData(),data.getSize()))AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,grooveUI::text("Groove Pilot"),grooveUI::text("Could not save project"));
     return;
    }
    Snapshot snapshot{self->a,self->user};auto& b=snapshot.beat;MemoryBlock mem;
    bool ok=mode==2?(f.getSize()<=maxProject&&f.loadFileAsData(mem)&&decodeProject(snapshot,mem.getData(),int(mem.getSize()))):loadMidi(b,f,mode==1);
    if(!ok){AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,grooveUI::text("Groove Pilot"),grooveUI::text(mode==2?"Invalid project":"Use a PPQ MIDI file with notes in the first four bars."));return;}
    self->remember();self->a=b;self->user=snapshot.user;self->selected=0;self->filter=0;self->refresh();self->top=std::min(b.id,total-6);
    self->statusFromAudio=false;self->status=f.getFileName();self->setPage(mode==2?(b.song?2:0):mode==1?0:1);
   });
 }
 void navClick(int x){
  if(x>=16&&x<576)setPage(x>=511?6:(x-16)/99);
  else if(x>=579&&x<708)chooseFile(x<648?2:3);
  else if(x>=714&&x<809)setPage(5);
  else if(x>=820){
   dragBar=a.song||x>=960?-1:bar;dragged=true;
  }
 }
 void studioClick(int x,int y,bool right){
  if(y>=165&&y<197){
   if(x>=254&&x<530){
    PopupMenu menu;PopupMenu classic;
    for(int j=0;j<originals;j++)classic.addItem(j+1,String(library[j].style)+" / "+library[j].name,true,j==a.target);
    menu.addSubMenu(grooveUI::text("Originals"),classic);
    for(int k=originals;k<composed;k+=1200){
     PopupMenu genre;
     for(int f=k;f<k+1200;f+=100){
      PopupMenu family;
      for(int group=f;group<f+100;group+=10){
       PopupMenu sub;
       for(int j=group;j<group+10;j++)sub.addItem(j+1,String(library[j].name)+" / "+grooveUI::part(library[j].form),true,j==a.target);
       family.addSubMenu(String(group-f+1)+" - "+String(group-f+10),sub);
      }
      genre.addSubMenu(library[f].family,family);
     }
     menu.addSubMenu(library[k].style,genre);
    }
    menu.showMenuAsync(PopupMenu::Options().withMaximumNumColumns(3),[self=Component::SafePointer<Panel>(this)](int id){
     if(!self||!id)return;self->remember();auto& clip=self->a;clip.target=id-1;clip.other.select(id-1);
     if(!clip.morph)clip.morph=50;self->commit();
    });
   }else if(x>=586&&x<703)chooseWave(-1);
   else if(x>=709&&x<963)chooseFile(x>=827?1:0);
   else if(x>=969){remember();a.sourceBars=a.followAmount=0;status.clear();commit();}
  }else if(y>=211&&y<251){remember();adjust=x<558?0:1;setAmount(x);}
  else if(y>=411&&y<699&&x>=195&&x<701){
   int r=(y-411)/36,j=(x-195)/180,k=(x-195)%180;
   if(k>=146)return;
   remember();int diff=(k<34?-1:1)*(ModifierKeys::getCurrentModifiers().isShiftDown()?4:1);
   int& v=j==0?a.cycle[r]:j==1?a.pulses[r]:a.mapping[r];
   int next=jlimit(0,j==0?4*a.n():j==1?16:127,v+diff);
   if(right||k>=34&&k<112)next=j==2?notes[r]:0;
   if(j==2&&a.mapped(next)>=0)std::swap(a.mapping[a.mapped(next)],v);else v=next;
   commit();
  }else if(y>=704&&x>=930){remember();std::copy_n(notes,8,a.mapping);commit();}
 }
 void songClick(int x,int y,bool right){
  if(y>=123&&y<155&&x>=744){
   remember();
   if(x<915){a.arrange();selected=0;}
   else if(a.count<maxParts){selected=a.count;a.append(a.count?1:0);}
  }else if(!a.count)return;
  else if(y>=168&&y<=222&&x>=34&&x<1086){int b=(x-34)*a.bars()/1052;selected=a.locate(b);}
  else if(x<602){
   if(y>=265&&y<297&&x>=409)selected=x>=498&&a.count>8?8:0;
   else if(y>=316&&y<724)selected=std::min(a.count-1,selected/8*8+(y-316)/51);
  }else{
   remember();auto& s=a.parts[selected];
   if(y>=265&&y<297&&x>=842)s.label=(s.label+(right?9:1))%10;
   if(y>=325&&y<357&&x>=842)s.bars=jlimit(1,32,s.bars+(x<958?-1:1));
   if(y>=372&&y<=410){adjust=2;setAmount(x);}
   if(y>=431&&y<463&&x>=842)s.fill=!s.fill;
   if(y>=490&&y<522){
    if(x<785&&selected>0){std::swap(s,a.parts[selected-1]);--selected;}
    else if(x>=785&&x<935&&selected+1<a.count){std::swap(s,a.parts[selected+1]);++selected;}
    else if(x>=935&&a.count<maxParts){
     for(int i=a.count;i>selected+1;i--)a.parts[i]=a.parts[i-1];
     a.parts[selected+1]=s;++selected;++a.count;
    }
   }
   if(y>=547&&y<579){
    if(x<855){a.recall(selected);filter=0;refresh();top=std::min(a.id,total-6);setPage(0);return;}
    s.clip=static_cast<const Clip&>(a);
   }
   if(y>=684&&y<716&&x<845){
    for(int i=selected;i+1<a.count;i++)a.parts[i]=a.parts[i+1];
    --a.count;selected=std::max(0,std::min(a.count-1,selected));
   }
  }
  setPage(2);
 }

 void presetMenu(){
  PopupMenu menu;
  const char* group[]={"Sparse","Drive","Ride","Toms"};
  const char* time[]={"Original feel","Half","Double","Shuffle"};
  for(int j=0;j<16;j++)menu.addItem(j+1,grooveUI::text(group[j/4])+"   /   "+grooveUI::text(time[j%4]));
  menu.showMenuAsync(PopupMenu::Options(),[self=Component::SafePointer<Panel>(this)](int id){
   if(!self||!id)return;
   self->remember();self->a.preset(id-1);self->commit();
  });
 }
