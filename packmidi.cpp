#include "rhythm.h"
#include <cstdio>
int main(){
 for(int i=0;i<originals;i++)for(int j=0;j<16;j++){
  Pattern a;a.select(i);a.preset(j);
  printf("%s/%s/%d\n",library[i].style,library[i].name,j);
  for(int s=0;s<4*a.n();s++)for(int r=0;r<8;r++)if(a.v[r][s])
   printf("%d %d %d\n",a.tick(s),notes[r],a.v[r][s]);
  puts("end");
 }
}
