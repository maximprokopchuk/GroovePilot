#pragma once
struct Strip {
 // Kit override 0 follows global, 1..6 picks a factory kit, 7 selects the imported WAV.
 int source=0, articulation=0, mute=0, solo=0, level=100, pan=0, tune=0, decay=100;
 bool valid()const{
  return unsigned(source)<=7&&unsigned(articulation)<=15&&unsigned(mute)<=1&&unsigned(solo)<=1&&unsigned(level)<=150&&
         pan>=-100&&pan<=100&&tune>=-12&&tune<=12&&unsigned(decay)<=100;
 }
};
struct Mix {
 Strip channel[8];
 int direct=88, overhead=46, room=28, glue=22, drive=8, master=92;
 Mix(){
  int pan[]={0,-5,-26,-26,28,-33,-17,27};
  for(int r=0;r<8;r++)channel[r].pan=pan[r];
 }
 void legacy(){
  for(auto& c:channel)c.pan=0;
  direct=master=100;overhead=room=glue=drive=0;
 }
 bool valid()const{
  for(const auto& c:channel)if(!c.valid())return false;
  for(int v:{direct,overhead,room,glue,drive})if(unsigned(v)>100)return false;
  return unsigned(master)<=150;
 }
};
