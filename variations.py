import mido,subprocess,pathlib
seen=set()
for line in subprocess.check_output(['/tmp/gpmidi'],text=True).split('end\n'):
 if not line.strip():continue
 head,*events=line.strip().splitlines()
 style,name,i=head.split('/');i=int(i)
 part=['Sparse','Drive','Ride','Toms'][i//4]
 feel=['Original feel','Half','Double','Shuffle'][i%4]
 f=pathlib.Path('Variations')/style/name/(part+' - '+feel+'.mid')
 f.parent.mkdir(parents=True,exist_ok=True)
 m=mido.MidiFile(type=0,ticks_per_beat=480);t=m.add_track()
 t.append(mido.MetaMessage('time_signature',numerator=4,denominator=4))
 t.append(mido.MetaMessage('set_tempo',tempo=500000))
 seq=[]
 for row in events:
  k,n,v=map(int,row.split());seq.extend([(k,n,v),(k+36,n,0)])
 last=0
 for k,n,v in sorted(seq):
  t.append(mido.Message('note_on' if v else 'note_off',channel=9,note=n,velocity=v,time=k-last));last=k
 t.append(mido.MetaMessage('end_of_track',time=7680-last));m.save(f)
 assert abs(mido.MidiFile(f).length-8)<.001
 seen.add(tuple(seq))
print(len(seen))
