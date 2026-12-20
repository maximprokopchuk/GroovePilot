"""Render short microphone layers from DRSKit for use without an expansion."""
from pathlib import Path
import numpy as np
from scipy.signal import butter,sosfilt,resample_poly
import soundfile as sf
from selection import selection
with open(Path(__file__).with_name('spill.inc'),'w') as dest:
    for kit,art,i,n,k,f,ch in selection():
        if kit or art>=8 or i!=round((n-1)*.76):continue
        x,rate=sf.read(f)
        assert rate==44100
        spot=['Kdrum_back','Snare_top','Hihat','Hihat','Ride','OHL','Tom1','Tom3'][art]
        spill=x[:,[ch[m] for m in ['Kdrum_back','Hihat','Ride','Tom1','Tom3'] if m!=spot]].mean(axis=1)
        wires=x[:,ch['Snare_bottom']] if art!=1 else spill*0
        y=np.column_stack([spill,wires])
        z=resample_poly(sosfilt(butter(2,120,'highpass',fs=rate,output='sos'),y,axis=0),1,2,axis=0)
        z=z[:11025]
        z*=0.69/np.maximum(np.max(abs(z),axis=0),.00001)
        z*=np.minimum(1,np.linspace(3,0,len(z))[:,None])**2
        a=np.int16(z*32767).reshape(-1)
        dest.write('{\n')
        for j in range(0,len(a),36):dest.write(','.join(map(str,a[j:j+36]))+',\n')
        dest.write('},\n')
