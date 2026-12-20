"""Repack AVL Drumkits from avldrums.lv2-soundfont 0.7.3-1. See NOTICE.txt."""
import io, struct, sys
from pathlib import Path
import numpy as np
import soundfile as sf

kits=['Black_Pearl_4','Red_Zeppelin_4','Blonde_Bop','Blonde_Bop_HR','Buskmans_Holiday']
def bank(root):
    # Mono velocity layers in the order of the SF2 sample names.
    for k,name in enumerate(kits,4):
        d=(root/(name+'_LV2.sf2')).read_bytes()
        offset=d.index(b'smpl')+8
        header=d.index(b'shdr')
        samples={}
        for i in range(struct.unpack_from('<I',d,header+4)[0]//46-1):
            title,l,h,_,_,sr,*_=struct.unpack_from('<20sIIIIIBbHH',d,header+8+i*46)
            title=title.rstrip(b'\0').decode()
            if not title[-2:].isdigit():continue
            assert sr==44100
            samples[int(title[:2]),int(title[-2:])]=np.frombuffer(d,dtype='<i2',offset=offset+l*2,count=h-l)
        notes=[36,38,42,48,51,49,45,41,37,44,46,53,57,47,60,40]
        if k==8:notes=[36,38,42,44,50,49,45,41,37,52,46,51,39,47,48,40]
        for art,note in enumerate(notes):
            for i in range(5):
                a=samples[note,(2*i+2 if k==8 else i+1)].astype(float)/32768
                # Preserve the attack, damp only the end of long tails.
                peak=np.max(abs(a))
                start=max(0,np.argmax(abs(a)>.007*peak)-35)
                a=a[start:start+220500].copy()
                n=min(len(a)//6,5400)
                a[-n:]*=np.linspace(1,0,n)**2
                rms=np.sqrt(np.mean(a[:5000]**2))
                a*=min(.93/peak,.17/(rms+.055*peak))
                out=io.BytesIO()
                sf.write(out,a,44100,format='OGG',subtype='VORBIS',compression_level=.50)
                b=out.getvalue()
                yield struct.pack('<4BIII',k,art,i,5,44100,len(a),len(b))+b

if __name__=='__main__':
    records=list(bank(Path(sys.argv[1])))
    Path('Sessions.gpb').write_bytes(b'GPS4'+struct.pack('<I',len(records))+b''.join(records))
    print(len(records),sum(map(len,records)))
