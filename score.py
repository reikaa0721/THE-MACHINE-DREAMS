import numpy as np
from scipy import signal
from scipy.io.wavfile import write
rng=np.random.default_rng(716)
sr=48000
n=192*sr
a=np.zeros((2,n),np.float32)
tau=np.pi*2
def time(d):return np.arange(int(d*sr))/sr
def put(s,x,p):
 i=round(s*sr)
 for k,w in enumerate([1-p,p]):
  a[k,i:i+len(x)]+=np.sqrt(w)*x[:n-i]
def bell(s,f,v,p,d):
 t=time(d*6)
 x=0
 for ratio,amp in [(1,1),(2.004,.42),(2.76,.27),(4.14,.18),(6.81,.09)]:
  x+=amp*np.sin(tau*t*f*ratio)*np.exp(-t*ratio**.69/d)
 put(s,v*x*(1-np.exp(-t*430)),p)
def wind(d,lo,hi):
 x=signal.sosfilt(signal.butter(2,[lo,hi],fs=sr,btype='bandpass',output='sos'),rng.normal(size=int(sr*d)))
 return x/x.std()
for i in list(range(2,54))+list(range(160,185)):
 if i in (31,38,42,44,45,47,48,49,51,52,53,172):continue
 v=.24*min(1,(i-1)/6,(185-i)/6)
 bell(i+.5,440 if i%2 else 294,v,.26+.48*(i%2),.19 if i<29 or i>158 else .8)
 t=time(.12)
 put(i+.5,v*(wind(.12,900,6800)*np.exp(-t*170)+np.sin(tau*(95*t+.52*(1-np.exp(-t*66))))*np.exp(-t*35)),.5)
for i,s in enumerate([29,33.16,36.35,39.1,41,42.45,43.57,44.41,45,45.41,45.69,46]):
 bell(s,659*.968**i,.21,.5+.38*np.sin(.8*i),.74)
for s,f in [(3,36.71),(15,55),(29,36.71),(43,49),(55,73.42),(70,55),(83,65.41),(98,49),(110,36.71),(122,34.65),(132,32.7),(140,36.71),(151,49),(161,36.71)]:
 d=16 if s<110 else 12
 t=time(d)
 for k,r in enumerate([1,2,3,4.01,6,9,10.02]):
  if s<43 and k>2:break
  x=np.sin(tau*f*r*t+.36*np.sin(t*(1.3+k*.13)))
  put(s,x*np.sin(np.pi*t/d)**1.7*(.23 if s<110 else .31)/(1+k*.46),rng.uniform(.12,.88))
for s,root in [(52,146.83),(67,110),(81,130.81),(96,98),(109,73.42),(121,69.30),(131,65.41),(139,73.42),(151,98),(173,146.83)]:
 for i,(dt,r) in enumerate(zip([0,2.5,3.35,6,8,9.5],[2,3,4.5,4,1.5,2.25])):
  if s==173 and i>2:break
  bell(s+dt*(.63 if 120<s<151 else 1),root*r,.16+.06*(i==0),.5+.32*np.cos(i*4+s),2.8)
for s in [15,43,70,98,110,122,132,140,146,151,158]:
 t=time(6)
 put(s,.44*np.sin(tau*(36.71*t+1.6*(1-np.exp(-t*9))))*np.exp(-t*.87),.5)
for s in np.arange(56,151,.41):
 t=time(.43)
 put(s,wind(.43,350,2350)*np.sin(np.pi*t/.43)**6*rng.uniform(.005,.055),.5+.42*np.sin(s*.54))
for k in range(2):
 t=time(192)
 for lo,hi,v in [(40,135,.041),(340,780,.018),(2900,8700,.009)]:
  a[k]+=wind(192,lo,hi)*v*(1+.54*np.sin(t*.86+k*.44)+2*np.exp(-((t-140)/13)**2))
for j in range(7):
 i=int(sr*(.209+j*.083))
 a[:,i:]+=a[::-1,:-i].copy()*(.21-j*.018)
a*=np.interp(t,[0,4,48,51,56,120,149,151,151.17,157,162,180,186,192],[0,1,1,.15,1,1,1,1,.055,.32,1,1,.22,0])
a=.87*np.tanh(a*1.35)
write('mix.wav',sr,(a.T*32767).astype('int16'))
