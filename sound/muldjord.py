from pathlib import Path
import xml.etree.ElementTree as ET

def takes():
    # Keep left and right kicks interleaved at every velocity. Avoid the
    # documented empty first open hat and double strike in RideL.
    root=Path('muldjordkit_data')
    drums=['KdrumR','Snare','HihatClosed','HihatOpen','RideR','CrashL','Tom1','Tom4','SnareRest',None,None,'RideRBell','CrashR','Tom2','China',None]
    counts=[18,24,12,6,6,4,6,6,4,0,0,4,4,6,4,0]
    for art,name in enumerate(drums):
        n=counts[art]
        for i in range(n):
            instrument='KdrumL' if art==0 and i%2 else name
            f=next(root.glob('*/'+instrument+'/*.xml'))
            s=ET.parse(f).findall('.//sample')
            t=i/(n-1)
            j=round((.10+.89*t)*(len(s)-1))
            if art==0:
                t=(i//2)/8
                j=round(((.21 if i%2 else .06)+(.78 if i%2 else .93)*t)*(len(s)-1))
            sample=s[j]
            yield 3,art,i,n,'muldjordkit',f.parent/sample[0].get('file'),{x.get('channel'):int(x.get('filechannel'))-1 for x in sample}
