import numpy as np
from scipy import signal
from scipy.io import wavfile
rate=48000
music=np.fromfile("clip.raw",np.float32).reshape(-1,2).astype(np.float64)
F=len(music)
t=np.arange(F)/rate
sfx=np.zeros_like(music)
r=np.random.default_rng(791)
def step(a,b):
    k=np.clip((t-a)/(b-a),0,1)
    return k*k*(3-2*k)
def env(a,b,c):
    return step(a,b)*step(c,b)
def noise(lo,hi):
    s=signal.sosfilt(signal.butter(3,[lo,hi],fs=rate,btype='band',output='sos'),r.normal(size=F))
    return np.clip(s/s.std(),-3,3)
def tone(k):
    return np.sin(np.cumsum(k*np.ones(F)*(2*np.pi/rate)))
def pan(w,p=0):
    sfx[:,0]+=w*np.sqrt(1-p)
    sfx[:,1]+=w*np.sqrt(1+p)
def impact(start,g,pitch,tail):
    k=np.maximum(t-start,0)
    b=step(start-.002,start+.006)
    f=pitch+124*np.exp(-k/.026)+19*np.exp(-k/.107)
    pan(g*(.76*tone(f)+.238*tone(f*2.001)+noise(28,85)*.166)*np.exp(-k/tail)*b)
    pan(g*.44*noise(87,415)*np.exp(-k/.136)*b,.118)
def fly(a,b,c,g,side,deep=1):
    e=env(a,b,c)**2
    k=step((a+b)/2,(b+c)/2)
    for i in [-1,1]:
        x=noise(77*deep,331*deep)*.644+noise(372*deep,1068*deep)*.267+noise(2130*deep,7772*deep)*.177
        x=x+.289*tone((263-160*k)*deep)+.215*tone((831-582*k)*deep)
        pan(x*e*g,side*((2*k-1)*.634+i*.284))
def lock(a,l,p):
    k=np.maximum(0,t-a)
    p0=step(a-.001,a+.0008)
    pan(l*p0*(noise(930,11513)*.56*np.exp(-k/.008)+noise(291,878)*.74*np.exp(-k/.024)),p)
    for hz in [779,3051,5622]:
        pan(l*.31*p0*tone(hz*(1+.108*p))*np.exp(-k/.037),p)
for a in [.019,.069,.127,.209,.283,.343,.383,.402,.43]:
    lock(a,.048,.521*np.cos(a*10))
span=step(.0,.468)*446
pan((tone(491+span)+tone(990+span*2)*.36)*env(0,.421,.529)*.025)
lock(.476,.164,.08);impact(.464,.16,48,.203)
fly(.097,.53,1.049,.052,1,1.27)
fly(.885,1.504,2.182,.123,-1,.81)
for i,a in enumerate(np.linspace(1.56,2.391,13)):
    lock(a,.087+.035*r.uniform(),.68-i*.102)
fly(1.755,2.279,2.706,.084,1,1.4)
impact(2.49,.256,35,.229);lock(2.495,.145,-.23)
pan(noise(61,187)*env(2.36,2.652,3.19)*.036)
for i in range(16):
    a=r.uniform(2.618,3.284)
    pan(.009*noise(3623,12710)*env(a-.002,a,a+.026),r.uniform(-.83,.83))
sfx*=step(3.477,3.136)[:,None]
pan(noise(47,194)*env(3.499,3.865,4.03)*.041)
fly(3.789,4.17,4.71,.126,1,.866)
impact(4.092,.148,48,.244)
fly(4.14,4.655,5.201,.054,-1,1.16)
fly(4.934,5.352,5.787,.069,1,1.43)
fly(5.87,6.504,6.956,.113,1,1.027)
impact(6.5,.168,42,.273)
for s in [-1,1]:
    pan((noise(72,253)*.76+noise(2813,7820)*.328)*.024*env(4.26,5.883,7.994),s*.82)
    pan(tone((73+step(6.964,7.981)*224)*(1+s*.012))*env(6.733,7.783,8.003)*.047,s*.74)
fly(7.19,7.768,8.626,.103,-1,1.12)
impact(7.93,.234,43.65,.33)
impact(8.972,.126,42.9,.233)
# Stereo room decay for the last syllable.
last=music*step(8.339,8.674)[:,None]*step(9.061,8.938)[:,None]
room=np.zeros_like(music)
for ch in range(2):
    ir=noise(124,7640)[:rate]*np.exp(-np.arange(rate)/(rate*.193))
    ir[:967]=0
    ir/=np.linalg.norm(ir)
    room[:,ch]=signal.fftconvolve(last[:,ch],ir)[:F]
out=(music*.705*step(0,.054)[:,None]*step(9.192,8.981)[:,None]+sfx+room*.213)*step(9.25,9.092)[:,None]
out=np.tanh(out*1.05)*.96
print(out.shape, 10*np.log10((out*out).mean()),np.max(np.abs(out)))
wavfile.write("mix.wav",rate,np.round(out*32767).astype(np.int16))
