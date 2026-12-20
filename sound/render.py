"""Pack extracted DRSKit 2.1 / CrocellKit 1.1 XML and WAV sources. See NOTICE.txt."""
import io, struct, sys
from pathlib import Path
import numpy as np
from scipy.signal import butter, sosfilt, lfilter
import soundfile as sf
from selection import selection

def render(kit, art, i, n, k, f, ch):
    x, rate = sf.read(f)
    metal = kit == 1
    row = [0,1,2,3,4,5,6,7,1,2,3,4,5,6,5,1][art]
    def mic(names):
        return x[:, [ch[name] for name in names.split()]]
    oh = mic('OHLeft OHRight' if metal else 'OHL OHR')
    room = mic('AmbLeft AmbRight' if metal else 'AmbL AmbR')
    if kit==3 and row==0:
        close=mic(f.parent.parent.name)[:,0]
    elif row == 0:
        a, b = mic('KDrumInside KDrumOutside' if metal else 'Kdrum_back Kdrum_front').T
        close = a + b * (.50 if metal else .40) * (1 if np.sum(a*b)>0 else -1)
    elif row == 1:
        a, b = mic('SnareTop SnareBottom' if metal else 'Snare_top Snare_bottom').T
        close = a - .29*b
    elif row == 5:
        # Crashes have no spot mic. Use the nearest overhead as the direct channel.
        close = oh[:, 0 if art == 5 else 1]
    elif row in [2,3,4]:
        close = mic(('RideR' if kit==3 else 'Ride') if row == 4 else 'Hihat')[:,0]
    else:
        close = mic(f.parent.parent.name.split('_')[0])[:,0]
    def shape(a, hp, bands):
        a = sosfilt(butter(2, hp, 'highpass', fs=rate, output='sos'), a, axis=0)
        for hz, db, q in bands:
            w = 2*np.pi*hz/rate
            g, alpha, t = 10**(db/40), np.sin(w)/(2*q), -2*np.cos(w)
            a = lfilter([1+alpha*g,t,1-alpha*g],[1+alpha/g,t,1-alpha/g],a,axis=0)
        return a
    eq = {0:[(70,3,.8),(330,-5,1),(3900,5 if metal else 2,.8)],
          1:[(196,2,.9),(700,-2,1.1),(5500,2,.8)],
          6:[(420,-3,1)],7:[(350,-3,1)]}
    close = shape(close, [30,76,290,290,160,170,60,44][row], eq.get(row, [(4500,-1,.7)]))
    oh = shape(oh,85,[])
    room = shape(room,55,[])
    # Preserve arrival times across mics. Short fade to zero at the end of each take.
    stop = min(len(x), int(rate*[1.65,2.1,.95,3.8,4.8,6.2,2.6,3.2][row]))
    if kit==3:stop = min(stop,int(rate*[1.4,1.8,.85,2.2,3.8,4.6,2.0,2.3][row]))
    streams = []
    for a in [close, oh, room]:
        a = a[:stop].copy()
        fade = min(stop//4,rate//5)
        a[-fade:] *= np.linspace(1,0,fade).reshape((-1,)+(1,)*(a.ndim-1))**2
        # Keep natural fluctuations in the attack while balancing different microphones.
        rms = np.sqrt(np.mean(a[:rate//9]**2))
        peak = np.max(np.abs(a))
        a *= min(.87/peak, .145/(rms+.063*peak))
        out = io.BytesIO()
        sf.write(out,a,rate,format='OGG',subtype='VORBIS',compression_level=.51 if kit==3 else .32)
        streams.append(out.getvalue())
    return struct.pack('<4BII',kit,art,i,n,rate,stop)+b''.join(struct.pack('<I',len(b))+b for b in streams)

if __name__ == '__main__':
    cache=Path('encoded')
    cache.mkdir(exist_ok=True)
    records=[]
    from muldjord import takes
    extra="--metal" in sys.argv
    for args in (takes() if extra else selection()):
        kit,art,i,n,k,f,ch=args
        if not f.exists():
            if '--partial' in sys.argv:continue
            raise FileNotFoundError(f)
        path=cache/f'{kit}-{art}-{i}'
        if not path.exists() or path.stat().st_mtime < Path(__file__).stat().st_mtime:
            path.write_bytes(render(*args))
        records.append(path.read_bytes())
    print(len(records),sum(map(len,records)))
    if '--partial' not in sys.argv:
        Path('Tama.gpb' if extra else 'Live.gpb').write_bytes((b'GPT4' if extra else b'GPL3')+struct.pack('<I',len(records))+b''.join(records))
