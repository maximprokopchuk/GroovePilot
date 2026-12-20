#pragma once
// Appended to the v4 state. No changes to the draft or frozen clips.
struct Performance {
 enum { snare, cymbals, time, touch, ghosts, rebound, room, length, knobs };
 inline static constexpr int lo[knobs]={-24,-24,0,0,0,0,0,15};
 inline static constexpr int hi[knobs]={ 24, 24,15,100,100,100,100,160};
 inline static constexpr int values[4][knobs]={
  { 9,-3,6,56,28,49,21,65}, // Rock
  { 2,-2,3,33, 0,26,10,37}, // Metal
  {16, 5,9,73,54,67,30,87}, // Shuffle
  { 0, 0,4,42, 0,40, 0,52}  // Session
 };
 int enabled=0,style=0,seed=1,variations=1,articulate=1;
 int amount[knobs]={};
 Performance(){set(0);enabled=0;}
 void set(int i){
  enabled=1;style=i;variations=1;articulate=i<2;
  std::copy_n(values[i],knobs,amount);
 }
 bool valid()const{
  if(unsigned(style)>=4||unsigned(enabled)>1||unsigned(seed-1u)>=999||
     unsigned(variations)>1||unsigned(articulate)>1)return false;
  for(int j=0;j<knobs;j++)if(amount[j]<lo[j]||amount[j]>hi[j])return false;
  return true;
 }
};
