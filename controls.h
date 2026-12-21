 int dragBar=-1,velRow=-1,velStep=0,velStart=0;
 bool velocityDrag=false,velocityDelete=false,spaceHeld=false;
 TextEditor number,query;
 void dragButton(Graphics& g,String title,int x,int width){
  rect(g,x,65,width,32,mint,6);
  for(int dx:{0,5})for(int dy:{-5,0,5})rect(g,x+10+dx,80+dy,3,3,ink,1);
  text(g,title,x+19,65,width-23,32,ink,13,true);
 }
 String midiName()const{
  if(a.song)return "Groove Pilot Song";
  return String(library[a.id].name)+(dragBar>=0?" - bar "+String(dragBar+1):" - 4 bars");
 }
 void playPause(){
  if(proc.host)return;
  bool running=proc.run.load();proc.paused=running;proc.run=!running;repaint();
 }
 bool keyPressed(const KeyPress& k)override{
  if(k.getKeyCode()==KeyPress::spaceKey&&!proc.host&&!query.hasKeyboardFocus(false)&&!number.hasKeyboardFocus(false)){
   if(!spaceHeld)playPause();spaceHeld=true;return true;
  }
  if(page==4&&(k.getKeyCode()==KeyPress::upKey||k.getKeyCode()==KeyPress::downKey)){
   nextMatch(k.getKeyCode()==KeyPress::upKey?-1:1);return true;
  }
  if(page==4&&k.getKeyCode()==KeyPress::returnKey){setPage(0);return true;}
  return false;
 }
 bool keyStateChanged(bool)override{
  if(!KeyPress::isKeyCurrentlyDown(KeyPress::spaceKey))spaceHeld=false;
  return false;
 }
 void focusLost(FocusChangeType)override{spaceHeld=false;}
 void initFields(){
  setWantsKeyboardFocus(true);
  for(auto* field:{&number,&query}){
   addChildComponent(*field);field->setColour(TextEditor::backgroundColourId,bg);
   field->setColour(TextEditor::textColourId,white);
   field->setColour(TextEditor::outlineColourId,Colour(0xff42515b));
   field->setColour(TextEditor::focusedOutlineColourId,mint);
   field->setSelectAllWhenFocused(true);
   field->onEscapeKey=[this]{grabKeyboardFocus();};
  }
  number.setInputRestrictions(3,"0123456789");
  number.setJustification(Justification::centred);
  number.onReturnKey=[this]{grabKeyboardFocus();};
  number.onFocusLost=[this]{
   if(page==0&&velRow>=0&&number.getText().isNotEmpty()){
    int v=jlimit(1,127,number.getText().getIntValue());
    if(v!=a.v[velRow][velStep]){remember();setVelocity(v);}
   }
   syncFields();
  };
  query.onTextChange=[this]{filterLibrary();repaint();};
  query.onReturnKey=[this]{grabKeyboardFocus();if(!matches.empty())pickMatch(matches.front(),false);};
  initFavourites();
 }
 void syncFields(){
  query.setVisible(page==4);
  bool show=page==0&&velRow>=0&&a.v[velRow][velStep]!=0;
  number.setVisible(show);
  if(show&&!number.hasKeyboardFocus(false))number.setText(String(int(a.v[velRow][velStep])),false);
 }
 void resized()override{
  auto scale=getWidth()/1120.f;
  auto place=[&](TextEditor& field,int x,int y,int w,int h){
   field.setBounds(roundToInt(x*scale),roundToInt(y*scale),roundToInt(w*scale),roundToInt(h*scale));
   field.setFont(Font(FontOptions(15*scale,Font::bold)));
  };
  language.setBounds(roundToInt(231*scale),roundToInt(16*scale),roundToInt(44*scale),roundToInt(32*scale));
  place(number,988,511,60,30);place(query,36,173,226,32);
 }
 void setVelocity(int val){
  if(velRow<0)return;
  int v=jlimit(1,127,val);a.v[velRow][velStep]=(unsigned char)v;
  proc.preview=velRow+v*8;commit();
 }
 void pickVelocity(int r,int s){
  follow=false;velRow=r;velStep=a.cycle[r]?s%std::min(a.cycle[r],4*a.n()):s;
 }
 void velocityStrip(Graphics& g){
  if(velRow<0||!a.v[velRow][velStep]){
   text(g,"Drag a note up or down for velocity    /    Right-click to type a value",588,510,514,32,faint,14);
   return;
  }
  int v=a.v[velRow][velStep];
  text(g,grooveUI::text("Velocity   /   ")+grooveUI::text(names[velRow]),580,510,173,32,white,15,true);
  rect(g,760,524,172,5,bg,2);rect(g,760,524,172*v/127,5,accent(velRow),2);
  g.setColour(white);g.fillEllipse(754.f+172.f*v/127,520.f,12.f,12.f);
  button(g,"-",945,510,36,white);button(g,"+",1055,510,36,white);
 }
 bool velRail=false;
 void clickNote(int row,int s,bool right){
  pickVelocity(row,s);
  auto& v=a.v[row][velStep];
  velocityDelete=v&&!right;
  remember();if(!v)v=100;
  velStart=v;velocityDrag=!right;
  setVelocity(v);
  if(right&&isShowing()){number.grabKeyboardFocus();number.selectAll();}
 }
 void releaseNote(){
  if(velocityDelete&&velRow>=0){a.v[velRow][velStep]=0;velRow=-1;commit();}
  velocityDrag=velocityDelete=velRail=false;
 }
