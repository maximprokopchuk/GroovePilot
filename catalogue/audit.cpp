// c++ -std=c++20 -O2 catalogue/audit.cpp -o audit
#include "../rhythm.h"
#include <iostream>
#include <set>
#include <string>
int main(){
 std::set<std::string> beats,kicks,phrases;
 int genre[3]{};
 for(int i=originals;i<composed;i++){
  const auto& g=library[i];Pattern a;a.select(i);a.bpm=g.tempo;
  std::string grid(8*192,0),core(192,0),kick(96,0);
  for(int s=0;s<4*a.n();s++){
   int t=s*48/a.n();
   for(int r=0;r<8;r++){
    bool hit=a.v[r][s]>0;
    if(hit!=bool((g.row[r]>>s)&1)){std::cerr<<"Mismatch "<<i<<" "<<r<<" "<<s<<"\n";return 1;}
    if(hit)grid[t*8+r]=1;
    if(hit&&r<2)core[t]|=1<<r;
    if(hit&&r==0&&t<96)kick[t]=1;
   }
  }
  if(!validClip(a))return 2;
  for(int b=0;b<4;b++){
   BarPlan plan;plan.build(a,b,a.bpm);
   for(int k=0;k<plan.size;k++)if(plan.hits[k].tick<0||plan.hits[k].tick>=1920)return 3;
  }
  beats.insert(grid);kicks.insert(kick);phrases.insert(core);genre[(i-originals)/1200]++;
 }
 std::cout<<"Without velocity, tempo or microtiming: "<<beats.size()<<" complete patterns, "
  <<phrases.size()<<" kick/snare phrases, "<<kicks.size()<<" two-bar kick motifs. Rock "
  <<genre[0]<<" | Metal "<<genre[1]<<" | Blues "<<genre[2]<<std::endl;
 return beats.size()!=3600||kicks.size()!=3600||phrases.size()!=3600;
}
