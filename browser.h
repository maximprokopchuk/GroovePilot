 // Shared fractional scroll positions for the compact and full lists.
 double quickFraction=0,firstMatch=0;
 bool liveOnly=false;
 StringArray playedStyles;
 String liveGenre(int i)const{return i==0?"Rock":i==1?"Funk":"Blues";}
 bool scrollGrab=false,scrollFull=false,onlyStars=false,useKit=false,useBpm=false;
 double grabOffset=0;
 int genre=-1,family=-1,timeFilter=-1,feelFilter=-1,partFilter=-1;
 std::vector<int> matches;
 std::array<bool,total> stars{};
 static constexpr const char* forms[]={"Verse","Lift","Chorus","Ride","Drive","Break","Build","Toms","Fill","Stop"};
 File starFile()const{
  return File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Groove Pilot").getChildFile("favorites.txt");
 }
 void initFavourites(){
  StringArray lines;starFile().readLines(lines);
  for(auto& line:lines){int id=line.getIntValue();if(id>=0&&id<total&&line==String(id))stars[id]=true;}
 }
 void toggleStar(int id){
  stars[id]=!stars[id];String text;
  for(int i=0;i<total;i++)if(stars[i])text<<String(i)<<"\n";
  auto file=starFile();
  if(file.getParentDirectory().createDirectory().failed()||!file.replaceWithText(text))
   AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,grooveUI::text("Library"),grooveUI::text("Could not save favourites on this computer."));
  if(onlyStars){double old=firstMatch;filterLibrary();moveScroll(true,old);}
  repaint();
 }
 void filterLibrary(){
  matches.clear();firstMatch=0;
  auto term=query.getText().trim();
  for(int j=0;j<total;j++){
   int i=(j+originals)%total;
   const auto& g=library[i];
   if(onlyStars&&!stars[i])continue;
   if(liveOnly&&i<composed)continue;
   if(liveOnly){
    if(genre>=0&&liveGenre(genre)!=g.style)continue;
    if(family>=0&&playedStyles[family]!=g.style)continue;
    if(partFilter>=0&&String(g.form)!="Player "+String(partFilter+1))continue;
   }else{
    if(genre>=0&&(i<originals||String(g.style)!=library[originals+genre*1200].style))continue;
    if(family>=0&&(i<originals||(i-originals)/100!=family))continue;
    if(partFilter>=0&&String(g.form)!=forms[partFilter])continue;
   }
   if(timeFilter>=0&&timeFilter!=g.pulse)continue;
   if(feelFilter>=0&&feelFilter!=g.feel)continue;
   if(term.isNotEmpty()&&!(String(g.style)+" "+g.name+" "+g.form+" "+grooveUI::part(g.form)+" "+grooveUI::text(g.style)+" "+kits[g.kit]).containsIgnoreCase(term))continue;
   matches.push_back(i);
  }
  repaint();
 }
 struct Track{int x,y,h,rows,last,thumb;double pos;};
 Track track(bool full){
  int h=full?528:228,n=full?12:6,size=full?int(matches.size()):int(list.size());
  return {full?1080:412,full?199:163,h,n,std::max(0,size-n),std::max(31,h*n/std::max(n,size)),full?firstMatch:top+quickFraction};
 }
 void drawScroll(Graphics& g,bool full){
  auto t=track(full);
  rect(g,t.x,t.y-(full?0:48),7,t.h,ink,3);
  int y=t.y+roundToInt((t.h-t.thumb)*t.pos/std::max(1,t.last));
  rect(g,t.x-1,y-(full?0:48),9,t.thumb,scrollGrab?mint:faint,4);
 }
 void moveScroll(bool full,double by){
  auto t=track(full);
  double v=jlimit(0.,double(t.last),t.pos+by);
  if(full)firstMatch=v;else{top=int(v);quickFraction=v-top;}
  repaint();
 }
 void grabScroll(bool full,int y){
  auto t=track(full);if(!t.last)return;
  scrollFull=full;scrollGrab=true;
  double delta=y-t.y-(t.h-t.thumb)*t.pos/t.last;
  grabOffset=delta>=0&&delta<t.thumb?delta:t.thumb*.5;
  dragScroll(y);
 }
 void dragScroll(int y){
  auto t=track(scrollFull);
  moveScroll(scrollFull,(y-t.y-grabOffset)*t.last/std::max(1,t.h-t.thumb)-t.pos);
 }
 void pickMatch(int id,bool play){
  remember();a.select(id);bar=0;velRow=-1;
  if(useBpm&&!proc.host)a.bpm=library[id].tempo;
  if(useKit)a.kit=library[id].kit;
  filter=0;refresh();top=std::min(total-6,id);
  if(play&&!proc.host){proc.paused=false;proc.run=true;}
  commit();
 }
 void nextMatch(int direction){
  if(matches.empty())return;
  auto iter=std::find(matches.begin(),matches.end(),a.id);
  int pos=iter==matches.end()?int(firstMatch):jlimit(0,int(matches.size())-1,int(iter-matches.begin())+direction);
  if(pos<firstMatch)firstMatch=pos;
  if(pos>=firstMatch+11)firstMatch=std::max(0,pos-11);
  pickMatch(matches[pos],false);
 }
 void browse(Graphics& g){
  rect(g,16,115,266,677,bg,12);
  title(g,"Groove library",35,129,195);
  text(g,String((int)matches.size()),200,130,65,26,mint,16,true);
  left(g,"Genre",36,218,162);
  button(g,"All",204,214,58,white,genre<0);
  for(int i=0;i<3;i++)button(g,liveOnly?liveGenre(i):String(library[originals+1200*i].style),36+77*i,254,72,mint,i==genre);
  left(g,"Style",36,296,197);
  button(g,family<0?"All styles    v":(liveOnly?playedStyles[family]:String(library[originals+family*100].family))+"    v",36,325,226,white);
  left(g,"Pulse",36,368,208);
  for(int i=0;i<4;i++)button(g,pulse[i],36+i*57,396,54,mint,i==timeFilter);
  left(g,"Feel",36,440,208);
  for(int i=0;i<3;i++)button(g,feels[i],36+i*77,467,72,lilac,i==feelFilter);
  left(g,liveOnly?"Drummer":"Song part",36,512,215);
  if(liveOnly)button(g,partFilter<0?"All players    v":grooveUI::text("Player ")+String(partFilter+1)+"    v",36,540,226,white);
  else button(g,partFilter<0?"All parts    v":grooveUI::text(forms[partFilter])+"    v",36,540,226,white);
  button(g,"Favourites",36,593,145,gold,onlyStars);
  button(g,"Reset",187,593,75,white);
  rect(g,36,646,226,2,ink);
  left(g,"When loading a groove",36,658,220);
  button(g,"Use kit",36,690,110,mint,useKit);
  button(g,"Use BPM",152,690,110,mint,useBpm);
  left(g,"Off keeps your current settings",36,743,225);
  rect(g,296,115,808,677,bg,12);
  text(g,"Play or select a groove",317,127,231,32,white,18,true,Justification::centredLeft);
  text(g,String(matches.empty()?0:int(firstMatch)+1)+" - "+String(std::min(int(matches.size()),int(firstMatch)+12))+"  /  "+String((int)matches.size()),572,127,245,32,faint,15,true);
  button(g,"Live MIDI",831,127,132,lilac,liveOnly);
  button(g,"<",978,127,43,white);button(g,">",1028,127,43,white);
  for(auto item:{std::pair<int,const char*>{362,"Groove"},{574,liveOnly?"Player":"Part"},{674,"BPM"},{734,"Feel"},{826,"4 bars"}})
   left(g,item.second,item.first,168,158);
  drawScroll(g,true);
  g.saveState();g.reduceClipRegion(303,199,771,528);
  for(int j=int(firstMatch);j<int(matches.size())&&j<int(firstMatch)+13;j++){
   int i=matches[j],y=199+roundToInt((j-firstMatch)*44);
   auto& m=library[i];bool active=a.id==i;
   auto fg=active?ink:white;auto small=active?ink:faint;
   rect(g,308,y+1,764,40,active?mint:Colour(j%2?0xff222c34:0xff27323b),6);
   g.setColour(active?ink:mint);g.fillPath(triangle(325,y+15));
   text(g,m.name,362,y,205,42,fg,16,true,Justification::centredLeft);
   text(g,grooveUI::part(m.form),574,y,98,42,small,15,false,Justification::centredLeft);
   text(g,String(m.tempo),674,y,54,42,fg,15,true,Justification::centredLeft);
   text(g,feels[m.feel],734,y,91,42,small,14,true,Justification::centredLeft);
   BaseBeat beat;beat.select(i);
   for(int step=0;step<4*beat.n();step++){
    int x=826+int(198.*step/(beat.n()*4));
    if(step%beat.n()==0)rect(g,x-1,y+7,1,29,small.withAlpha(.36f),0);
    for(int r=0;r<3;r++)if(beat.v[r][step]||(r==2&&(beat.v[3][step]||beat.v[4][step]||beat.v[5][step])))
     rect(g,x,y+11+(2-r)*8,2,5,active?ink:accent(r),1);
   }
   Path star;star.addStar({1049.f,y+21.f},5,5.f,11.f);
   g.setColour(active?ink:stars[i]?gold:faint);
   if(stars[i])g.fillPath(star);else g.strokePath(star,PathStrokeType(1.3f));
  }
  if(matches.empty())text(g,"No matches. Try Reset or change the search.",320,388,740,42,white,19,true);
  g.restoreState();
  text(g,String(library[a.id].style)+"   /   "+library[a.id].name,318,741,330,32,white,16,true,Justification::centredLeft);
  button(g,"+ Add to song",668,741,168,gold);
  button(g,"Edit in Groove",850,741,222,mint,true);
 }
 void browserClick(int x,int y){
  if(x>=296){
   if(y>=199&&y<727){
    if(x>=1075){grabScroll(true,y);return;}
    int j=int(firstMatch+(y-199)/44.);
    if(j<(int)matches.size()){
     if(x>=1027)toggleStar(matches[j]);else pickMatch(matches[j],x<352);
    }
   }else if(y>=127&&y<159&&x>=831&&x<963){
    liveOnly=!liveOnly;genre=family=partFilter=feelFilter=timeFilter=-1;onlyStars=false;query.clear();filterLibrary();
   }else if(y>=127&&y<159&&x>=978)moveScroll(true,x<1024?-12:12);
   else if(y>=741&&y<773){
    if(x>=850)setPage(0);
    else if(x>=668&&a.count<maxParts){remember();a.append(a.count?1:0);selected=a.count-1;setPage(2);}
   }
   return;
  }
  if(x<36||x>=263)return;
  auto toggle=[](int& v,int index){v=v==index?-1:index;};
  if(y>=214&&y<246&&x>=204){genre=family=-1;}
  else if(y>=254&&y<286){toggle(genre,(x-36)/77);family=-1;}
  else if((y>=325&&y<357)||(y>=540&&y<572)){
   bool isPart=y>=540;PopupMenu menu;menu.addItem(1,grooveUI::text(isPart?(liveOnly?"All players":"All parts"):"All styles"));
   if(isPart){for(int i=0;i<10;i++)menu.addItem(i+2,liveOnly?grooveUI::text("Player ")+String(i+1):grooveUI::text(forms[i]),true,partFilter==i);}
   else if(liveOnly){for(int i=0;i<playedStyles.size();i++)menu.addItem(i+2,playedStyles[i],true,family==i);}
   else for(int i=0;i<36;i++)if(genre<0||genre==i/12){
    auto& p=library[originals+i*100];
    menu.addItem(i+2,String(p.style)+"  /  "+p.family,true,family==i);
   }
   menu.showMenuAsync(PopupMenu::Options().withMaximumNumColumns(3),[self=Component::SafePointer<Panel>(this),isPart](int result){
    if(!self||!result)return;
    if(isPart)self->partFilter=result-2;else {self->family=result-2;if(self->liveOnly)self->genre=-1;}
    self->filterLibrary();
   });return;
  }else if(y>=396&&y<428)toggle(timeFilter,(x-36)/57);
  else if(y>=467&&y<499)toggle(feelFilter,(x-36)/77);
  else if(y>=593&&y<625){
   if(x<182)onlyStars=!onlyStars;
   else {onlyStars=liveOnly=false;genre=family=timeFilter=feelFilter=partFilter=-1;query.clear();}
  }else if(y>=690&&y<722){if(x<150)useKit=!useKit;else useBpm=!useBpm;repaint();return;}
  else return;
  filterLibrary();
 }
