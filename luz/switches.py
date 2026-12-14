"""Controlled lighting tests for El hilo de oro. Run inside luz/.
./make-film tests
Outputs are isolated under cut.nosync/fieldbook. First run ./make-film build
on Apple silicon with hardware ray tracing. ImageMagick is optional for JPEG copies.
Run with no arguments to make all variants. Pass case names to limit the work.
For instance, add 'reference clear' to make the main flight comparison.
Cases are independent renders, never a stack. Use bridge as the control for deck.
Use wax and cool as the positive sides of the two portrait comparisons. For these
frames reference carries the base shader. All other tests use reference as positive.
It never edits the production shader sources, camera paths, films or timeline."""
from pathlib import Path
import shutil
import os,sys,json,hashlib,subprocess as sp,time
from reel import SHOTS,D
from material import prepare,cenote
from cera import workbench
B=D/'fieldbook'
for d in ['src','slides','assets']: (B/d).mkdir(parents=True,exist_ok=True)
W,H=2560,1072
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
base=prepare(B/'src/rushes.metal')
studio=workbench(B/'src')
azul=cenote(base)
def get_shader(name, src=None):
    if src is None:
        src=(studio if name in ('wax',) else azul if name=='cool' else base).read_text()
    def sub(a,b,n=1):
        nonlocal src
        assert src.count(a)==n,(name,a,src.count(a))
        src=src.replace(a,b)
    if name=='clear':
        sub('output.write(half4(half3(acc),half(trans)),uint3(p,i));','output.write(half4(0.h,0.h,0.h,1.h),uint3(p,i));')
    if name=='deck':
        sub('c*float3(.62,.153,.035)*layer*(.47-.44*n.z)','float3(0.)')
    if name=='mixing':
        sub('a.xyz*.495h+s.xyz*transmit*.505h','a.xyz')
    if name=='field':
        sub('half3(min(result,float3(25.)))','half3(0.h)')
    if name=='points':
        sub('in.c.xyz*half(power*trans)','half3(0.h)')
    if name=='bloom':
        sub('g*(.157*v.film.y)','float3(0.)')
    if name=='flashes':
        sub('for(int j=0;j<int(v.wind.x);j++){','for(int j=0;j<0;j++){',2)
    if name=='direct':
        sub('uint hiLight=span.y+uint(v.extra.w);','uint hiLight=span.x;')
    if name=='scatter':
        sub('acc+=trans*((1.-ext)*tint+illuminated*(ds*.0049*v.air.x)*(.44+f*.72));','acc+=trans*((1.-ext)*tint);')
    if name=='tracing':
        sub('float rayRange=1.-smoothstep(104.,220.,z);','float rayRange=0.;')
    return src
def batch(variant,nums,shutter=None, *, shader=None, jpeg=True):
    sh=B/'src'/(variant+'.metal')
    out=B/'slides'/variant;out.mkdir(exist_ok=True)
    src=shader if shader is not None else get_shader(variant)
    if not sh.is_file() or sh.read_text()!=src:sh.write_text(src)
    ids={};marks='';listed=[]
    for shot in SHOTS:
        seq=sorted(n for n in nums if shot.first<n<=shot.stop)
        if not seq:continue
        original=D/'masters'/(shot.name+'.json')
        source=studio if shot.id in (51,57) else azul if shot.id==56 else base
        if original.is_file():
            m=json.loads(original.read_text())['mark']
            assert digest(source)==m['shader'],shot.name
            assert hashlib.sha256(shot.write().encode()).hexdigest()==m['timing'],shot.name
            assert shot.samples==m['spp'][0]
        idx=[n-1-shot.first for n in seq]
        written=shot.write(0,idx)
        if shutter!=None:
            header,rest=written.split('\n',1)
            fields=header.split();fields[4]=str(shutter)
            written=' '.join(fields)+'\n'+rest
        marks+=written
        for n,k in zip(seq,idx):
            ids[n]=out/(shot.name+'_'+str(k)+'.png')
            listed.append(dict(frame=n,samples=shot.samples,shot=shot.name,shutter=shutter or shot.shutter))
    assert len(ids)==len(nums)
    path=B/'src'/(variant+'.txt')
    path.write_text(marks)
    params=[str(D/'project'),str(path),str(W),str(H),'2','2.01',str(sh),'1',str(out),'3']
    track=B/'src'/(variant+'.json')
    config={'frames':listed,'marks':digest(path),'source':digest(sh),'binary':digest(D/'project'),'argv':params}
    if track.is_file() and all(p.is_file() for p in ids.values()) and json.loads(track.read_text())==config:
        if not jpeg or not shutil.which('magick') or all((B/'assets'/(variant+'-'+str(n)+'.jpg')).exists() for n in nums):return
    print(time.strftime('%H:%M:%S'),'Rendering',variant,nums,flush=True)
    with (B/'src'/(variant+'.log')).open('w') as f:sp.run(params,stdout=f,stderr=sp.STDOUT,check=True)
    for n,p in ids.items():
        assert p.stat().st_size>32768
        output=B/'assets'/(variant+'-'+str(n)+'.jpg')
        if jpeg and shutil.which('magick'):sp.run(['magick',p,'-strip','-sampling-factor','4:4:4','-quality','94',output],check=True)
    track.write_text(json.dumps(config,ensure_ascii=False,indent=2))
    print(time.strftime('%H:%M:%S'),'Ready',variant,flush=True)
if __name__=='__main__':
    cases={'reference':([161,221,439,532,712,1036,1242,1844],None),'clear':([161,221,439,532],None),
           'field':([161,221,439,532],None),'points':([161,221,439,532],None),
           'bloom':([161,221,439,532,1844],None),'direct':([221,439,532],None),
           'cool':([1242],None),'flashes':([1844],None),'wax':([1036],None),
           'long':([221,712],.5),'scatter':([221,439,532],None),'tracing':([532,1242],None),
           'bridge':([52,78],None),'deck':([52,78],None),'mixing':([221,532],None)}
    for key in (sys.argv[1:] or cases):batch(key,*cases[key])
