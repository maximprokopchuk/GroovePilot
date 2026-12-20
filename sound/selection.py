from pathlib import Path
import xml.etree.ElementTree as ET
# row order 0-7 plus stick/rim, pedal, semi-open, ride bell, crash R, mid tom, china, rimshot
drs=['Kdrum_with_contact','Snare','Hihat_closed','Hihat_open','Ride_tip','Crash_left_shank','Tom1','Tom3','Snare_rest','Hihat_foot','Hihat_semi_open','Ride_tip_bell','Crash_right_shank','Tom2','Crash_right_tip','Snare_rim']
metal=['KDrumR','Snare','HihatClosed','HihatOpen','RideR','CrashL','Tom1','FTom2','SnareRim','HihatPedalHit','HihatSemiOpen','RideRBell','CrashR','FTom1','ChinaR','SnareRimShot']
brush=['Kdrum_without_contact','Snare_whisker','Hihat_closed_whisker','Hihat_open_whisker','Ride_whisker','Crash_left_whisker','Tom1_whisker','Tom3_whisker',None,None,None,None,'Crash_right_whisker','Tom2_whisker',None,None]
def selection():
 for kit,sets in enumerate([drs,metal,brush]):
  k='crocellkit' if kit==1 else 'drskit'
  root=Path(k+'_data')
  for art,name in enumerate(sets):
   if name is None:continue
   n=[18,24,15,8,10,6,9,9,6,4,6,6,6,9,4,6][art]
   if kit==2:n=[12,18,12,8,8,4,6,6,0,0,0,0,4,6][art]
   for i in range(n):
    instr='KDrumL' if kit==1 and art==0 and i%2 else name
    f=next(root.glob('*/'+instr+'/*.xml'))
    entries=ET.parse(f).findall('.//sample')
    j=round((.08+.91*i/(n-1))*(len(entries)-1))
    j=min(len(entries)-n+i,max(i,j))
    sample=entries[j]
    yield kit,art,i,n,k,f.parent/sample[0].get('file'),{x.get('channel'):int(x.get('filechannel'))-1 for x in sample}
