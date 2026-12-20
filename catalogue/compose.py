"""Compose the 4-bar Groove Pilot 4 library. No imported MIDI or RNG."""
from pathlib import Path
from itertools import combinations
# Substyle, suggested bpm, pulse, backbeat, kit, main kick and answer.
# One hex digit per onset, zero-based within a 16-step or 12-step bar.
profiles=[
('Classic Rock',112,1,1,7,'068','0278a'),
('Hard Rock',132,1,1,6,'0238a','068be'),
('Arena Rock',88,0,0,3,'06a','038a'),
('Garage Rock',156,1,1,7,'048c','0268e'),
('Southern Rock',104,3,1,8,'056','0268'),
('Grunge',99,1,0,3,'037a','0258b'),
('Punk Rock',182,1,2,7,'0368b','0258ae'),
('Indie Rock',120,2,1,7,'048a','0368ce'),
('Post Rock',84,0,0,3,'08','038b'),
('Boogie Rock',136,3,1,8,'0369','023689'),
('Progressive',125,2,1,6,'0369c','0258be'),
('Stoner Rock',78,1,0,8,'038b','027abc'),
('Heavy Metal',144,1,1,6,'02368a','02689ae'),
('Thrash',186,1,2,4,'01245689acde','0134589bcde'),
('Power Metal',164,1,1,6,'0123456789abcdef','0123456789abcdef'),
('Doom',72,0,0,4,'07a','026ab'),
('Metalcore',153,1,0,6,'01367ab','023678bce'),
('Death Metal',188,1,2,4,'0123456789abce','012356789abcde'),
('Black Metal',196,1,2,6,'02468ace','01245689acde'),
('Groove Metal',102,2,0,4,'03678abcd','03689be'),
('Prog Metal',134,2,1,6,'013469acd','013679bcf'),
('Nu Metal',94,1,0,4,'0378b','02679ae'),
('Triplet Gallop',158,3,1,6,'0235689b','012356789b'),
('Breakdown',112,0,0,4,'015ab','03568bc'),
('Chicago Shuffle',108,3,1,9,'056','0268b'),
('Texas Shuffle',130,3,1,7,'0369','035689'),
('Slow Blues',66,3,1,10,'06','056b'),
('Jump Blues',162,3,1,9,'0369','023569'),
('Delta Stomp',92,0,1,11,'048c','0468c'),
('Blues Rock',116,1,1,8,'028a','0678e'),
('Swamp Blues',85,2,0,10,'036a','0368b'),
('West Coast',122,3,1,9,'068','02569'),
('Boogie Woogie',148,3,1,7,'0369','03569b'),
('Rumba Blues',104,1,1,11,'036a','0368ac'),
('Soul Blues',80,2,1,10,'068b','0238a'),
('Brush Ballad',63,3,0,5,'06','0356')]
styles=['Rock','Metal','Blues']
forms=['Verse','Lift','Chorus','Ride','Drive','Break','Build','Toms','Fill','Stop']
def bits(pos):
    return sum(1<<j for j in set(pos))
def read(s):
    return {int(c,16) for c in s}
def changes(base,n,phase):
    # Substitutions and pickups around the recurring downbeat. Try the
    # smallest edits before adding a second syncopation to a bar.
    order=([6,10,14,2,3,11,7,9,13,5,15,4,12,8,1] if n==16
           else [5,8,11,2,9,3,6,4,7,10,1])
    order=order[phase%len(order):]+order[:phase%len(order)]
    return [base]+[base^set(x) for count in (1,2) for x in combinations(order,count)
                   if len(base^set(x))>=max(2,len(base)-2)]
def compose(number,variation,form,used):
    sub,bpm,pulse,feel,kit,main,answer=profiles[number]
    style=number//12
    n=12 if pulse==3 else 16
    q=n//4
    if variation in (4,8):feel=0
    if variation==9:feel=2
    if variation==6:feel=1
    if n==16:
        if form==5:pulse=0
        elif form in (1,4) and bpm<=142:pulse=2
        elif form==3:pulse=1
    A=changes(read(main),n,number*2)
    B=changes(read(answer),n,number*3+1)
    # Use a distinct two-bar question/answer for each phrase, even before
    # fills, ghost notes, hand orchestration and velocity are considered.
    for attempt in range(500):
        k1=A[(variation+attempt//12)%len(A)]
        k2=B[(form+attempt)%len(B)]
        pair=bits(j*48//n for j in k1),bits(j*48//n for j in k2)
        if pair not in used:break
    else:raise ValueError(sub)
    used.add(pair)
    kicks=[k1,k2,read(main) if form%2 else k1,B[(variation*7+form*3)%len(B)]]
    masks=[0]*8
    ghost=0
    for bar,kick in enumerate(kicks):
        for j in range(n):
            pos=bar*n+j
            bit=1<<pos
            beat,off=divmod(j,q)
            if form==9 and bar==3 and j>=2*q:continue
            if j in kick:masks[0]|=bit
            back=(j==2*q,off==0 and beat%2,off==q-1 if q==3 else off==2)[feel]
            if sub=='Black Metal' and feel==2:back=off%2==1
            if sub=='Rumba Blues' and feel==1:back=j in (3,6,10,12)
            if form==5 and bar in (1,3) and beat==3:continue
            # Pickup strokes on the snare and floor tom. Reserve both hands for fills.
            fill=(form in (6,7,8) and bar==3 and j>=n-(2*q if form!=7 else q))
            if fill:
                target=1 if form==6 else [1,6,6,7,1,1,7,7][(j-(n-2*q))%8]
                masks[target]|=bit
                continue
            soft=(not back and ((variation in (1,3,7) and j in (q-1,3*q-1)) or
                 (style==2 and variation%3==2 and off==q-1 and beat%2) or
                 (bar%2 and form==1 and j==n-1)))
            if back or soft:masks[1]|=bit
            if soft:ghost|=bit
            cym=(off==0,j%2==0,True,off!=1)[pulse]
            if style==2 and pulse==3 and form==4:cym=True
            if sub=='Black Metal' and feel==2:cym=off%2==0
            if form==5 and bar==2:cym=off==0 and beat%2==0
            if j==0 and ((bar==0 and form in (1,2,4,6,8,9)) or (bar==2 and form==2)):
                masks[5]|=bit
            elif cym:
                if form==7:r=6 if beat in (1,2) else 7
                elif form in (2,3) or (style==2 and form in (0,6)) or (style==1 and form==4):r=4
                elif (form in (1,4) and beat%2 and off==0) or (bar%2 and j==n-(1 if q==3 else 2)):r=3
                else:r=2
                masks[r]|=bit
    assert max(sum((m>>j)&1 for m in masks[1:]) for j in range(4*n))<=2
    suffix=variation*10+form+1
    prefix=f'{sub} {suffix:02}'
    tempo=bpm+[-4,0,4,8,-8,2,-2,6,-6,0][variation]
    lead=[0,1,2,2,0,0,0,3,0,0][form]
    data=','.join(f'0x{x:x}ULL' for x in masks)
    return ('{"%s","%s",%d,%d,%d,%d,"%s","%s",%d,%d,{%s},0x%xULL},' %
            (styles[style],prefix,bits(k1),pulse,feel,lead,sub,forms[form],tempo,kit,data,ghost))
if __name__=='__main__':
    used=set()
    lines=[compose(g,v,f,used) for g in range(len(profiles)) for v in range(10) for f in range(10)]
    assert len(used)==len(lines)==3600
    Path(__file__).with_name('phrases.inc').write_text('\n'.join(lines)+'\n')
