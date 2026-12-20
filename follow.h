#pragma once
// Offline onset extraction, at most four 4/4 bars. Measure both pick attacks
// and changes of low-frequency energy so sustained bass notes do not retrigger.
static bool followAudio(Pattern& a,File f,int bpm){
 auto r=waveReader(f);if(!r||bpm<1||bpm>999)return false;
 double bar=r->sampleRate*240./bpm;
 int limit=int(std::min({bar*4,double(r->lengthInSamples),r->sampleRate*32}));
 int hop=int(r->sampleRate*.005),n=a.n();
 if(limit<hop)return false;
 AudioBuffer<float> b(2,limit);
 if(!r->read(&b,0,limit,0,true,true))return false;
 std::vector<float> e;
 float maxE=0,prev[2]={};
 for(int i=0;i<limit;i+=hop){
  double power=0;
  for(int j=i;j<std::min(i+hop,limit);j++)for(int c=0;c<int(r->numChannels);c++){
   float x=b.getSample(c,j);if(!std::isfinite(x))return false;
   double d=x-prev[c];prev[c]=x;power+=x*x+36*d*d;
  }
  float val=float(std::sqrt(power/hop));e.push_back(val);maxE=std::max(val,maxE);
 }
 if(!(maxE>.00001f)||!std::isfinite(maxE))return false;
 std::array<unsigned char,64> riff{};
 int bars=std::clamp(int(std::ceil(limit/bar-.02)),1,4),last=-100;
 for(int i=0;i<int(e.size());i++){
  float floor=0,now=e[i];
  for(int j=2;j<=8;j++)if(i>=j)floor+=e[i-j]/7;
  if(now<maxE*.075f||now<floor*1.65f||i-last<8)continue;
  int k=int(std::round(i*hop*n/bar));
  if(k>=bars*n)break;
  for(int j=1;j<=4&&i+j<e.size();j++)now=std::max(now,e[i+j]);
  riff[k]=std::max(riff[k],(unsigned char)std::clamp(int(38+86*std::sqrt(now/maxE)),1,127));last=i;
 }
 if(last<0)return false;
 std::copy(riff.begin(),riff.end(),a.riff);
 a.sourceBars=bars;a.sourceSteps=n;a.followAmount=100;a.locks&=~1;a.cycle[0]=a.pulses[0]=0;
 return true;
}
