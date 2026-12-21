// Included by Panel. The monitor draws exactly the plan used by the transport.
 int playerKnob=-1;
 Rail playerRail(int j)const{
  return {203+550*(j/4),524+48*(j%4),252,Performance::lo[j],Performance::hi[j]};
 }
 void drummer(Graphics& g){
  const auto& d=a.player;
  const char* styles[]={"Rock","Metal","Blues","Session"};
  rect(g,16,112,1088,82,bg,12);
  title(g,"Drummer",36,125,155);
  left(g,d.enabled?"Live performance":"Original timing",36,155,175);
  button(g,"A   Original",204,137,111,white,!d.enabled);
  button(g,"B   Live",321,137,95,mint,d.enabled);
  for(int j=0;j<4;j++)button(g,styles[j],444+110*j,137,104,gold,d.style==j);
  button(g,"New take",910,137,102,lilac);
  text(g,"#"+String(d.seed),1018,136,68,34,lilac,16,true);
  int index=a.song?jlimit(0,a.bars()-1,proc.currentBar.load()):bar;
  int speed=proc.host?proc.tempo.load():a.bpm;
  BarPlan plan;plan.build(a,index,std::max(1,speed));
  int soft=0,alt=0;
  for(int i=0;i<plan.size;i++){
   auto h=plan.hits[i];soft+=int(h.ghost);alt+=int(h.note!=a.mapping[h.row]);
  }
  rect(g,16,205,1088,248,bg,12);
  title(g,"Performance",36,217,155);
  text(g,grooveUI::text("BAR   ")+String(index+1)+" / "+String(a.bars()),195,218,122,28,mint,15,true);
  left(g,String(plan.size)+grooveUI::text(" hits     /     ")+String(soft)+grooveUI::text(" added ghosts     /     ")+String(alt)+grooveUI::text(" alternate hits"),351,220,485);
  if(a.id>=composed)button(g,a.capture.natural?"As played":"On grid",907,214,172,mint,a.capture.natural);
  else text(g,"Height = velocity",875,218,203,26,faint,15,false,Justification::centredRight);
  for(int r=0;r<8;r++){
   int y=255+23*r;
   text(g,names[r],37,y,98,21,accent(r),14,true,Justification::centredLeft);
   rect(g,144,y,936,21,ink,3);
  }
  for(int k=0;k<plan.steps;k++){
   int x=150+k*924/plan.steps;
   g.setColour(faint.withAlpha(k%(plan.steps/4)?.15f:.45f));
   g.drawVerticalLine(x,255,437);
  }
  for(int i=0;i<plan.size;i++){
   auto h=plan.hits[i];
   int x=150+h.tick*924/1920,y=255+23*h.row;
   int height=3+h.velocity*15/127;
   if(h.offset){
    g.setColour(white.withAlpha(.55f));
    g.drawVerticalLine(150+(h.tick-h.offset)*924/1920,float(y+3),float(y+18));
   }
   rect(g,x-3,y+19-height,8,height,h.ghost?white:accent(h.row),2);
   if(h.note!=a.mapping[h.row])rect(g,x-3,y+1,8,3,white,1);
  }
  const char* labels[]={"Snare offset","Hats & cymbals","Timing spread","Accents","Ghost notes","Rebound","Ambience","Decay"};
  for(int k=0;k<2;k++){
   rect(g,16+550*k,465,538,228,bg,12);
   text(g,k?"DYNAMICS & ROOM":"TIMING & FEEL",37+k*550,473,295,26,k?gold:mint,14,true,Justification::centredLeft);
  }
  for(int j=0;j<8;j++){
   auto [x,y,w,low,high]=playerRail(j);
   int n=d.amount[j],pos=x+(n-low)*w/(high-low);
   text(g,labels[j],x-165,y-15,159,30,white,16,true,Justification::centredLeft);
   int zero=low<0?x+w/2:x;
   auto color=j<2?lilac:j<4?mint:gold;
   rect(g,x,y-2,w,5,ink,2);
   if(pos!=zero)rect(g,std::min(pos,zero),y-2,std::abs(pos-zero),5,color,2);
   if(low<0){g.setColour(faint);g.drawVerticalLine(zero,float(y-6),float(y+7));}
   g.setColour(white);g.fillEllipse(float(pos-6),float(y-6),12,12);
   String value=j==7?String(n*.01,2)+grooveUI::text(" s"):String(n)+grooveUI::text(j<3?" ms":"%");
   if(j<2&&n>0)value="+"+value;
   text(g,value,x+w+8,y-15,82,30,color,16,true);
  }
  rect(g,16,706,1088,85,bg,12);
  button(g,"Vary takes",36,719,150,mint,d.variations);
  button(g,"Auto accents",194,719,159,gold,d.articulate);
  button(g,"Limb limits",361,719,146,lilac,a.human);
  left(g,d.enabled?"Negative offsets play earlier. Right-click a slider to reset.":"Switch to B to hear these settings.",543,724,535);
  left(g,"Auto accents use available bells, rimshots and right crashes. Limb limits apply to both A and B.",36,758,1036);
 }
 void changePlayer(int x){
  auto [leftEdge,y,w,low,high]=playerRail(playerKnob);
  a.player.amount[playerKnob]=jlimit(low,high,roundToInt(low+(x-leftEdge)*double(high-low)/w));commit();
 }
 void playerClick(int x,int y,bool right){
  auto& d=a.player;
  if(y>=214&&y<246&&a.id>=composed&&x>=907&&x<1079){remember();a.capture.natural^=1;commit();return;}
  if(y>=137&&y<169){
   if(x>=204&&x<416){remember();d.enabled=x>=321;}
   else if(x>=444&&x<884){remember();d.set((x-444)/110);}
   else if(x>=910&&x<1012){remember();d.seed=d.seed%999+1;d.enabled=1;}
   else return;
   commit();return;
  }
  for(int j=0;j<8;j++){
   auto [l,cy,w,low,high]=playerRail(j);
   if(x<l-9||x>l+w+9||std::abs(y-cy)>18)continue;
   remember();
   if(right){d.amount[j]=Performance::values[d.style][j];commit();}
   else {playerKnob=j;changePlayer(x);}
   return;
  }
  if(y<719||y>=751||x<36||x>=507)return;
  remember();
  if(x<190)d.variations^=1;
  else if(x<357)d.articulate^=1;
  else {
   a.human^=1;
   for(int j=0;j<a.count;j++)a.parts[j].clip.human=a.human;
  }
  commit();
 }
