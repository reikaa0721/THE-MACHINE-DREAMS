import numpy as np,subprocess as sp
p='public/dream.mp4'
def decode(args,dtype):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',p]+args.split()+['-']),dtype)
x=decode('-an -vf scale=128:72 -pix_fmt gray -f rawvideo','uint8').reshape(-1,72,128).astype('float32')
y=decode('-vn -ac 2 -f f32le','float32').reshape(-1,2)
print('frames / samples',len(x),len(y))
diff=np.abs(np.diff(x,axis=0)).mean((1,2))
print('static',np.where(diff[72:4368]==0)[0][:20])
print('largest edits',np.sort((diff.argsort()[-16:]+1)/24))
print('frame changes',np.percentile(diff,[25,50,95,99]))
rms=(y[:192*48000].reshape(-1,480,2)**2).mean((1,2))**.5
for s in [8.5,28.5,51,110,151,151.25,172.5,173.5,191.9]:
 i=round(s*100)
 print(s,'dB before / after',np.round(20*np.log10([rms[i-10:i].mean(),rms[i:i+10].mean()]),1))
print('stereo correlation',np.corrcoef(y.T)[0,1])
