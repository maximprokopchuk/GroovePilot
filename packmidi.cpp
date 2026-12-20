#include "rhythm.h"
#include <cstdio>
int main(){
 for(int i=0;i<total;i++)for(int j=0;j<16;j++){
  Pattern a;a.select(i);a.seed=10+j+i*16;
  if(j%4==1)a.feel=0;
  if(j%4==2)a.feel=2;
  if(j%4==3)a.pulse=3;
  switch(j/4){
  case 0:a.d[0]=42;a.d[8]=0;a.d[9]=12;break;
  case 1:a.d[0]=60;a.d[3]=30;a.d[5]=40;a.d[8]=30;break;
  case 2:a.d[0]=65;a.d[2]=0;a.d[3]=0;a.d[4]=50;a.d[5]=50;a.d[8]=50;break;
  case 3:a.d[0]=70;a.d[6]=35;a.d[7]=30;a.d[8]=80;a.d[9]=35;break;
  }
  a.generate();
  printf("%s/%s/%d\n",library[i].style,library[i].name,j);
  for(int s=0;s<4*a.n();s++)for(int r=0;r<8;r++)if(a.v[r][s])
   printf("%d %d %d\n",a.tick(s),notes[r],a.v[r][s]);
  puts("end");
 }
}
