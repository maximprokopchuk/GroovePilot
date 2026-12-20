import glob,subprocess as sp, numpy as np, struct,shutil,pathlib
root='/tmp/dev/usr/share/hydrogen/data/drumkits/'
with open("bank.bin","wb") as out:
 for kit,sets in [('ColomboAcousticDrumkit',['bassdrum*','snare*normal*shot*','hihat-closed*','hihat-open*','crash20i__ride4*','crash16i__crash1*','tom-hi*','tom-low*']),('BJA_Pacific',['BD_*','SN_*','HH_*','HH2_*','RD_*','CB_*','TM_*','TM2_*'])]:
  for s in sets:
   fs=sorted(glob.glob(root+kit+'/'+s))
   if kit.startswith('Colombo') and s.startswith('bass'):fs=fs[1:]+fs[:1]
   assert fs
   for i in [0,len(fs)//2,len(fs)-1]:
    f=fs[i];shutil.copy(f,'samples/')
    a=np.frombuffer(sp.check_output(['ffmpeg','-loglevel','error','-i',f,'-ar','44100','-ac','2','-f','f32le','-']),dtype='<f4').reshape(-1,2).copy()
    a/=max(.001,np.max(abs(a)))
    a=a[max(0,np.where(abs(a)>.007)[0][0]-60):][:44100*4]
    a[-min(len(a),2048):]*=np.linspace(1,0,min(len(a),2048))[:,None]
    out.write(struct.pack('<I',len(a)));out.write((a*32000).astype('<i2').tobytes())
