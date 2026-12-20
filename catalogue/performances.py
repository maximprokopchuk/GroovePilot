"""Generate the live library from an extracted Groove MIDI Dataset 1.0.
Run with the path to the groove directory, Python 3 and mido.
"""
import csv, collections, sys
from pathlib import Path
import mido
from bisect import bisect_left
root=Path(sys.argv[1])
out=Path(__file__).parent
# TD-11 MIDI pitches to GP rows and GM articulation pitches.
voices=[(36,35),(38,37,40),(42,44,22),(46,26),(51,53,59),(49,57,55,52),(48,50,47),(41,43,45,58)]
notes=[36,38,42,46,51,49,48,41]
keys={key:(r,key if key in (37,40,44,53,57,52,45) else notes[r]) for r,keys in enumerate(voices) for key in keys}
counts=collections.Counter()
used=set()
missing=collections.Counter()
def performance(line):
    midi=mido.MidiFile(root/line['midi_filename'])
    tempo=round(float(line['bpm']))
    if not 30<=tempo<=300:return
    assert midi.ticks_per_beat==480
    ticks=0
    source=[]
    for msg in mido.merge_tracks(midi.tracks):
        ticks+=msg.time
        if msg.type!='note_on' or not msg.velocity:continue
        if msg.note not in keys:
            missing[msg.note]+=1
            continue
        row,note=keys[msg.note]
        source.append((ticks,row,note,msg.velocity))
    for bar in range(0,(ticks+240)//1920-3):
        start=bar*1920
        near=bisect_left(source,(start-50,))
        if near==len(source):continue
        origin=source[near][0]
        if origin>start+50:continue
        stop=bisect_left(source,(start+7680-50,))
        events=[(t-origin,r,n,v) for t,r,n,v in source[near:stop]]
        if len(events)<28 or events[0][0]>115 or events[-1][0]<7030:continue
        if events[-1][0]>7656:continue
        prev=[-100]*8
        good=True
        for t,r,n,v in events:
            if t-prev[r]<26:good=False
            prev[r]=t
        if not good:continue
        if any(sum(1 for t,r,n,v in events if t//1920==b and r==j)>16 for b in range(4) for j in range(8)):continue
        if not all(sum(1 for t,r,n,v in events if t//1920==b and r in (0,1))>=3 for b in range(4)):continue
        if tuple(events) in used:continue
        used.add(tuple(events))
        return start,events,tempo,origin-start
rows=[]
for line in csv.DictReader(open(root/'info.csv')):
    if line['beat_type']!='beat' or line['time_signature']!='4-4':continue
    data=performance(line)
    if data:rows.append((line,*data))
rows.sort(key=lambda i:({'rock':0,'blues':1}.get(i[0]['style'].split('/')[0],2),i[0]['style'],i[3],i[0]['id']))
with open(out/'played.inc','w') as hits, open(out/'players.inc','w') as titles, open(out/'ranges.inc','w') as ranges,open(out/'performances.csv','w') as credits:
    credits.write('title,style,drummer,source,first_bar,bpm,hits,offset_ticks\n')
    offset=0
    for line,start,events,bpm,shift in rows:
        kind=line['style'].split('/')[0]
        counts[kind]+=1
        name=kind.title()+' Live %02d'%counts[kind]
        kit=5 if kind in ('blues','jazz') else 6 if kind=='punk' else 3
        pulse=3 if 'shuffle' in line['style'] else 2 if sum(1 for t,r,*_ in events if r==2)>40 else 1
        size=12 if pulse==3 else 16
        patterns=[0]*8
        data=[]
        for t,r,n,v in events:
            k=min(size-1,round((t%1920)*size/1920))+size*(t//1920)
            patterns[r]|=1<<k
            data.append((t,k,r,n,v))
        hits.write(','.join('{%d,%d,%d,%d,%d}'%event for event in data)+',\n')
        ranges.write('{%d,%d},\n'%(offset,len(data)))
        offset+=len(data)
        titles.write('{"%s","%s",0,%d,1,0,"Live","Player %s",%d,%d,{%s}},\n'%(kind.title(),name,pulse,line['drummer'][7:],bpm,kit,','.join(hex(row)+'ULL' for row in patterns)))
        credits.write(f"{name},{line['style']},{line['drummer']},{line['midi_filename']},{start//1920+1},{bpm},{len(events)},{shift}\n")
    print(len(rows),counts,offset,missing)
