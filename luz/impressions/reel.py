"""The 90-second cut. All keys are boundaries at exactly 24 fps.
Columns 4 and 5 use the original fractional clock, or a custom clock for camera ids of 50 and over.
Each pixel is rendered in 3D at the retimed shutter positions."""
import argparse,csv,subprocess as sp
from pathlib import Path
import taller,material,dolly
from cera import workbench
from dataclasses import dataclass
D=Path('cut.nosync')
BASE=Path('impressions')
SRC={int(q['id']):q for q in csv.DictReader(open(BASE/'original.tsv',encoding='utf-8'),delimiter='\t')}
from itinerario import moment,exchange
TRIM=[
 ('vuelo',564,50,-.126,23.374),
 ('doble',612,50,23.374,25.374),
 ('train',732,50,-.72,4.28),
 ('crown',804,22,.276,.72),
 ('party',840,24,.295,.793),
 ('pool',912,25,.235,1),
 ('guitar',968,51,0,1),
 ('photo',1076,51,0,1),
 ('window',1140,51,0,1),
 ('reunion',1177,56,moment(-.482),moment(.497)),
 ('gift',1254,56,moment(.497),moment(2.902)),
 ('moon',1302,56,moment(2.902),moment(4.902)),
 ('wings',1358,58,-24.0986,-22.007),
 ('dive',1431,58,-22.007,-18.874),
 ('arena',1524,18,.216,.858),
 ('singer',1584,54,55.491,58.381),
 ('answer',1644,57,8.123,10.623),
 ('stars',1776,19,.0,1),
 ('skull',1944,20,0,1),
 ('home',2160,33,0,1),
]
def step(u,a,b):return a+u*(b-a)

@dataclass(frozen=True)
class Shot:
 name:str
 first:int
 stop:int
 id:int
 a:float
 b:float
 @property
 def n(self):return self.stop-self.first
 @property
 def table(self):return self.id==51
 def at(self,u):
  x=moment(float(exchange(u*self.n))) if self.name=='gift' else step(u,self.a,self.b)
  gain=haze=bloom=1.
  if self.name in dolly.DIRECT:
   return [x,u,gain,haze,bloom,*dolly.mark(self.name,x,u)]
  if not self.table:
   z=SRC[self.id]
   t=float(z['start'])+x*int(z['frames'])*float(z['rate'])/24
   return [t,x,gain,haze,bloom]
  t=(self.first+self.n*u-912)/24-2.64
  return [t,x,gain,haze,bloom,*taller.path(t+2.64,window=self.name=='window')]
 def source(self,u):
  if self.name in dolly.DIRECT:
   where={'vuelo':(4.68,28.18),'doble':(28.18,30.18),'train':(91.873,96.873),
        'singer':(205.241,208.131),'answer':(70.,72.5),
        'reunion':(159.544,161.333),'gift':(161.333,165.537),'moon':(165.537,168.502),
        'wings':(173.168,175.94),'dive':(175.94,179.52)}
   return step(u,*where[self.name])
  if self.table:return 65.5+(self.first+self.n*u-912)/24
  s=SRC[self.id]
  return (int(s['first'])-1+self.at(u)[1]*int(s['frames']))/24.
 @property
 def shutter(self):
  return {'vuelo':.146,'doble':.265,'train':.181,'crown':.221,'party':.238,'pool':.208,
    'guitar':.304,'photo':.284,'window':.258,'reunion':.249,'gift':.177,'moon':.133,
    'wings':.16,'dive':.17,'arena':.242,'singer':.29,'answer':.25,'stars':.263,'skull':.244,'home':.287}[self.name]
 @property
 def samples(self):
  return {'vuelo':68,'doble':89,'train':62,'crown':57,'party':61,'pool':57,
    'guitar':104,'photo':147,'window':176,'reunion':76,'gift':133,'moon':77,
    'wings':68,'dive':63,'arena':57,'singer':66,'answer':174,'stars':60,'skull':60,'home':61}[self.name]
 def write(self,spp=0,frames=None):
  if frames is None:frames=list(range(self.n))
  t=f'{self.name} {self.id} {self.n} {spp or self.samples} {self.shutter:.7f} {len(frames)}\n'
  for i in range(self.n+1):
   t+=' '.join('%.9g'%x for x in self.at(i/self.n))+'\n'
  t+=' '.join(map(str,frames))+'\n'
  return t
SHOTS=[Shot(n,0 if i==0 else TRIM[i-1][1],e,k,a,b) for i,(n,e,k,a,b) in enumerate(TRIM)]
assert sum(q.n for q in SHOTS)==2160 and all(q.n>=12 for q in SHOTS)
def cmd(marks,w,rt,lod,lock,dst,table,studio=False,cenote=True):
 shader={0:"src/luz.metal",1:"laud",2:"bridge",3:"rushes"}[int(table)]
 source=material.prepare(D/(shader+'.metal')) if table else 'src/luz.metal'
 if studio and table==3:source=workbench(D)
 if table==3 and cenote:source=material.cenote(source)
 return [D/'project',marks,str(w),str(round(w*201/960)*2),str(rt),str(lod),source,str(int(lock)),str(dst),str(int(table))]
def scout(shots,dest,w=1152,rt=1,lod=1.03,spp=7,where=(.0,.5,.999),lock=False):
 dest.mkdir(exist_ok=True,parents=True)
 marks=dest/'shots.txt'
 marks.write_text(''.join(x.write(spp,sorted(set(min(x.n-1,int(u*x.n)) for u in where))) for x in shots))
 sp.run(cmd(marks,w,rt,lod,lock,dest,3,studio=any(s.id in (51,57) for s in shots)),check=True)
def edl():
 return '\n'.join(f'{s.name:>10} {s.first:4d}  {s.first/24:7.3f}  {s.n/24:6.3f}  {s.source(0):7.2f}:+{s.source(1)-s.source(0):5.2f}  {(s.source(1)-s.source(0))*24/s.n:.3f}' for s in SHOTS)
def shots(names):
 return [next(s for s in SHOTS if s.name==k) for k in names] if names else SHOTS
if __name__=='__main__':
 parser=argparse.ArgumentParser()
 parser.add_argument('names',nargs='*')
 parser.add_argument('-d',default='scout')
 parser.add_argument('-w',type=int,default=1152)
 parser.add_argument('-r',type=int,default=1)
 parser.add_argument('-s',type=int,default=7)
 parser.add_argument('-u',default='0,.5,.999')
 parser.add_argument('--lock',action='store_true')
 parser.add_argument('--list',action='store_true')
 opts=parser.parse_args()
 if opts.list:print(edl())
 else:scout(shots(opts.names),D/opts.d,opts.w,opts.r,1.03,opts.s,[float(u) for u in opts.u.split(',')],opts.lock)
