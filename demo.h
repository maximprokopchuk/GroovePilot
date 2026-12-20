struct Transport: AudioPlayHead{
 PositionInfo info;
 Optional<PositionInfo> getPosition() const override{return info;}
};
int renderDemo(){
 Transport h; Pilot p;p.setPlayHead(&h);
 std::ofstream out("/tmp/demo.raw",std::ios::binary);
 for(int i:{0,8,16}){
  p.prepareToPlay(48000,257);Pattern a;a.select(i);a.kit=i==0?0:i==8?2:1;
  int bpm=i==0?120:i==8?160:90;int len=int(16*60.*48000/bpm);
  h.info.setBpm(bpm);h.info.setIsPlaying(true);
  p.write(a);int count=0,target=0;
  for(auto& row:a.v)for(auto x:row)target+=x>0;
  for(int j=0;j<len;j+=257){
   int n=std::min(257,len-j);
   h.info.setPpqPosition(j*bpm/(60.*48000));
   AudioBuffer<float>b(2,n);MidiBuffer m;p.processBlock(b,m);
   for(auto e:m)count+=e.getMessage().isNoteOn();
   for(int k=0;k<n;k++)for(int c=0;c<2;c++){
    float s=b.getSample(c,k)*std::min(1.f,(len-j-k)/1400.f);
    out.write((char*)&s,4);
   }
  }
  std::cout<<"Sync test "<<bpm<<" "<<count<<"/"<<target<<std::endl;
  if(count!=target)return 4;
 }
 p.setPlayHead(nullptr);return 0;
}
