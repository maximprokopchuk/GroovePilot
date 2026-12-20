#pragma once
static Pattern performance(int kit,int style){
 Pattern a;a.select(style==0?0:style==1?10:16);
 a.kit=kit;a.bpm=style==0?108:style==1?160:90;
 a.d[9]=style==1?14:38;
 std::memset(a.v,0,sizeof a.v);
 for(int bar=0;bar<4;bar++){
  auto put=[&](int row,int step,int vel){a.v[row][bar*a.n()+step]=(unsigned char)vel;};
  if(style==0){
   for(int i:{0,6,8,11})put(0,i,i==11?86:112);
   if(bar==1)put(0,14,92);
   for(int i:{4,12})put(1,i,i==4?112:120);
   for(int i:{3,7,10,15})put(1,i,32+(bar+i)%4*5);
   for(int i=0;i<16;i+=2)put(bar==2?4:2,i,i%4?72:100);
   if(bar==1){put(2,14,0);put(3,14,92);}
  }else if(style==1){
   for(int i=0;i<16;i++)if(bar==1||i%4!=1)put(0,i,i%4==0?119:101);
   for(int i:{4,12})put(1,i,121);
   for(int i=0;i<16;i+=2)put(4,i,i%4?82:108);
   if(bar==2){a.mix.channel[4].articulation=11;put(5,8,115);}
   a.mix.room=16;a.mix.glue=36;
  }else{
   for(int i:{0,5,6,11})put(0,i,i%3?70:93);
   for(int i:{3,9})put(1,i,102);
   for(int i:{2,4,8,10})put(1,i,i%3==1?33:51);
   for(int i=0;i<12;i++)if(i%3!=1)put(bar==2?4:2,i,i%3?70:96);
   a.mix.room=35;a.mix.overhead=53;
  }
  if(!bar)put(5,0,style==2?65:108);
  if(bar==3){
   int first=a.n()*3/4;
   for(int i=first;i<a.n();i++){
    for(int r=0;r<8;r++)put(r,i,0);
    put(i==first?1:i<first+2?6:7,i,93+7*(i-first));
   }
  }
 }
 return a;
}
static int v3suite(){
 Pilot p;auto dir=File::getCurrentWorkingDirectory();
 int count=0;
 for(int k=0;k<3;k++)for(auto& art:p.bank->hits[k])for(auto& t:art){
  auto s=t.view();CHECK_GP(s.len>30&&s.width==5);
  for(int m=0;m<5;m++){int pk=0;for(int i=0;i<s.len;i++)pk=std::max(pk,std::abs(int(s.data[5*i+m])));
   CHECK_GP(pk>100);
  }
  ++count;
 }
 CHECK_GP(count==376);
 Pattern old;old.kit=2;old.version=2;old.select(8);old.arrange();Snapshot verify;
 CHECK_GP(decodeProject(verify,&old,23280)&&verify.beat.kit==2&&verify.beat.version==6&&verify.beat.count==9);
 CHECK_GP(verify.beat.mix.direct==100&&verify.beat.mix.room==0);
 auto pattern=performance(3,0);
 p.prepareToPlay(48000,512);p.write(pattern);
 auto block=[&](){AudioBuffer<float> b(2,512);MidiBuffer m;p.processBlock(b,m);return b.getMagnitude(0,512);};
 block();
 for(int kit=3;kit<=5;kit++){
  p.p.kit=kit;
  for(int r=0;r<=7;r++){
   int different=0;const int16_t* last=nullptr;
   for(int i=0;i<12;i++){
    p.hit(r,99);auto& v=p.voices[(p.cursor+95)%96];
    different+=v.sound.data!=last;last=v.sound.data;
   }
   if(different!=12)std::cerr<<"Kit "<<kit<<" row "<<r<<" different "<<different<<std::endl;
   CHECK_GP(different==12);
  }
 }
 p.resetAudio();p.hit(3,100);p.hit(2,100);CHECK_GP(p.voices[0].fall<.999f);
 p.resetAudio();p.p.kit=4;
 for(int k=0;k<8;k++){p.hit(0,k%2?124:91);
  auto& v=p.voices[k];bool found=false;
  for(int j=k%2;j<18;j+=2)found|=v.sound.data==p.bank->hits[1][0][j].pcm.data();
  CHECK_GP(found);
 }
 p.resetAudio();pattern.mix.channel[1].solo=1;p.write(pattern);block();p.hit(0,113);CHECK_GP(block()==0);
 p.hit(1,113);CHECK_GP(block()>.04);
 auto wav=dir.getChildFile("Example-bass.wav");
 {
  wav.replaceWithData("",0);WavAudioFormat format;
  std::unique_ptr<AudioFormatWriter> writer(format.createWriterFor(new FileOutputStream(wav),48000,1,16,{},0));
  CHECK_GP(writer);AudioBuffer<float> bass(1,96000);bass.clear();
  for(int k:{0,3,7,10,12}){
   double hz=k==7?82.4:k==10?73.4:55.;
   for(int j=0;j<11000;j++){
    double t=j/48000.,phase=t*hz*6.28318530718;
    float x=float((.52*sin(phase)+.17*sin(phase*2)+.08*sin(phase*4))*exp(-t*18));
    bass.setSample(0,k*6000+j,x);
   }
  }
  CHECK_GP(writer->writeFromAudioSampleBuffer(bass,0,96000));
 }
 Pattern follow;follow.select(0);
 CHECK_GP(followAudio(follow,wav,120)&&follow.sourceBars==1);
 for(int i=0;i<16;i++)CHECK_GP(bool(follow.riff[i])==(i==0||i==3||i==7||i==10||i==12));
 Snapshot user{follow,{}};user.user[1]=importTake(wav);CHECK_GP(user.user[1]);user.beat.mix.channel[1].source=7;
 MemoryBlock bytes;encodeProject(user,bytes);
 CHECK_GP(!decodeProject(verify,bytes.getData(),int(bytes.getSize())-1));
 CHECK_GP(decodeProject(verify,bytes.getData(),int(bytes.getSize()))&&verify.user[1]->pcm==user.user[1]->pcm);
 p.restore(user);p.resetAudio();block();p.hit(1,127);CHECK_GP(block()>.1);
 CHECK_GP(dir.getChildFile("Audio-Follow.gpilot").replaceWithData(&follow,sizeof follow));
 std::cout<<"376 takes, 1880 channels, RR, opposite pedals, hats, solo, v2, WAV, state and Follow OK"<<std::endl;
 for(int j=0;j<5;j++){
  int style=j<3?0:j-2,kit=j<3?j+3:j+1;
  auto a=performance(kit,style);
  String name=String("Take-")+String(j+1);
  CHECK_GP(dir.getChildFile(name+".gpilot").replaceWithData(&a,sizeof a));
  CHECK_GP(exportMidi(a,dir.getChildFile(name+".mid")));
  p.restore({a,{}});p.prepareToPlay(48000,512);p.run=true;
  int duration=48000*(style==0?10:style==1?8:12);
  int end=int(48000.*960/a.bpm);
  std::ofstream out("/tmp/take"+std::to_string(j)+".raw",std::ios::binary);
  float peak=0;double sum=0;
  for(int i=0;i<duration;){
   int n=std::min(512,(i<end?end:duration)-i);
   if(i==end){Pattern silent=a;std::memset(silent.v,0,sizeof silent.v);p.write(silent);}
   AudioBuffer<float>b(2,n);MidiBuffer m;p.processBlock(b,m);
   for(int k=0;k<n;k++)for(int c=0;c<2;c++){
    float s=b.getSample(c,k)*std::min(1.f,(duration-i-k)/12000.f);
    CHECK_GP(std::isfinite(s));peak=std::max(peak,std::abs(s));sum+=s*s;out.write((char*)&s,4);
   }
   i+=n;
  }
  CHECK_GP(peak>.15&&peak<1);
  std::cout<<"Take "<<j<<" peak "<<peak<<" RMS "<<std::sqrt(sum/(duration*2))<<std::endl;
 }
 return 0;
}
