"""Generate the v6 file manifest from DRSKit 2.1 / CrocellKit 1.1.
Use the same extracted directory layout as render.py. The app reads
only the listed WAVs. Missing files abort the bank load.
"""
from pathlib import Path
import xml.etree.ElementTree as ET
from collections import defaultdict,Counter
from selection import selection
groups=defaultdict(list)
for kit,art,i,n,k,f,ch in selection():
    if kit!=1 or art!=0:groups[kit,art].append(f)
extras=[
    ['Kdrum_with_contact','Snare','Hihat_closed','Hihat_open',None,None,None,None,None,'Hihat_foot','Hihat_semi_open',None,None,None,None,'Snare_rim','Hihat_closed_shank','Hihat_open_tip'],
    ['KDrumR','Snare','HihatClosed','HihatOpen',None,None,None,None,None,None,'HihatSemiOpen','RideRBell',None,None,None,'SnareRimShot','HihatClosedNoPedal',None,'KDrumL'],
    ['Kdrum_without_contact','Snare_whisker','Hihat_closed_whisker','Hihat_open_whisker','Ride_whisker']]
for kit,instr in enumerate(extras):
    root=Path('crocellkit_data' if kit==1 else 'drskit_data')
    for art,folder in enumerate(instr):
        if not folder:continue
        xml=next(root.glob('*/'+folder+'/*.xml'))
        entries=ET.parse(xml).findall('.//sample')
        n=({3:27,10:28,11:15,16:28}.get(art,len(entries)) if kit==1 else len(entries))
        groups[kit,art]=[xml.parent/entries[round((len(entries)-1)*i/(n-1))][0].get('file') for i in range(n)]
counts=Counter()
with open(Path(__file__).with_name('layers.inc'),'w') as out:
    for (kit,art),files in sorted(groups.items()):
        for f in files:
            assert f.suffix=='.wav' and '"' not in str(f)
            out.write('{%d,%d,"%s"},\n'%(kit,art,'/'.join(f.parts[2:])))
            counts[kit]+=1
            if not f.exists():print(f)
print(counts)
