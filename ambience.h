#pragma once
// Four delay lines with orthogonal feedback. This auxiliary return is
// independent of the recorded Room and OH stems. Allocate only in prepare.
struct Ambience {
 struct Line {
  std::vector<float> data;
  int write=0,available=0;
  float low=0,gain=0;
  float read()const{return available==int(data.size())?data[write]:0.f;}
  void push(float sample){
   data[write]=sample;
   if(++write==int(data.size()))write=0;
   if(available<int(data.size()))++available;
  }
 } line[4];
 float hp[2]{},highpass=0,absorb=0,wet=0,target=0,slew=0;
 void clear(){
  for(auto& d:line){d.available=d.write=0;d.low=0;}
  hp[0]=hp[1]=wet=0;
 }
 void prepare(double rate){
  constexpr double delays[]={.01137,.01693,.02179,.02971};
  for(int j=0;j<4;j++)line[j].data.resize(std::max(3,int(rate*delays[j])|1));
  highpass=float(1-std::exp(-6.283185*160/rate));
  absorb=float(1-std::exp(-6.283185*5400/rate));
  slew=float(1-std::exp(-1/(.008*rate)));
  clear();
 }
 void update(const Performance& settings,double rate){
  target=settings.enabled?settings.amount[Performance::room]*.006f:0;
  double seconds=settings.amount[Performance::length]*.01;
  for(auto& d:line)d.gain=float(std::pow(.001,double(d.data.size())/(rate*seconds)));
 }
 void add(float* mix){
  if(!target&&wet<.00001f){if(wet)clear();return;}
  wet+=slew*(target-wet);
  for(int j=0;j<2;j++)hp[j]+=highpass*(mix[j]-hp[j]);
  const float l=mix[0]-hp[0],r=mix[1]-hp[1];
  float y[4],sum=0;
  for(int j=0;j<4;j++){
   auto& d=line[j];
   d.low+=absorb*(d.read()-d.low);
   y[j]=d.low;sum+=y[j]*.5f;
  }
  const float feed[]={l,r,.7071f*(l+r),.7071f*(l-r)};
  for(int j=0;j<4;j++)line[j].push(.5f*feed[j]+(y[j]-sum)*line[j].gain);
  mix[0]+=wet*(y[0]+y[2]-y[3]);
  mix[1]+=wet*(y[1]+y[2]+y[3]);
 }
};
