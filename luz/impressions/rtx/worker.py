from pathlib import Path
import sys,os,time,hashlib,json,subprocess as sp,concurrent.futures as cf,threading
os.chdir(Path(__file__).parent)
spec=json.load(open("jobs.json"))
jobs=spec['jobs']
work=Path('finished');work.mkdir(exist_ok=True)
def sha(p):
 h=hashlib.sha256()
 with open(p,'rb') as f:
  for chunk in iter(lambda:f.read(1048576),b''):h.update(chunk)
 return h.hexdigest()
def expose(g,name):
    j=jobs[name]
    p=work/(name+'.mp4')
    dst=work/(name+'.tmp.mp4')
    report=work/(name+'.json')
    if p.is_file() and report.is_file() and sha(p)==json.loads(report.read_text())['digest']:return
    marks=Path('marks')/(name+'.txt')
    assert j['timing']==sha(marks)
    print('GPU',g,'start',name,j['frames'],time.strftime('%H:%M:%S'),flush=True)
    start=time.monotonic()
    flags=spec['encode']
    with (work/(name+'.log')).open('wb') as w:
        with sp.Popen(['./listo',marks,'5120','2144','2','2.01',j['shader'],'1','-','3'],stderr=w,stdout=sp.PIPE,env={**os.environ,'LUZ_ID':str(g)}) as proc:
            args=['ffmpeg','-y','-nostdin','-hide_banner','-loglevel','error',*flags,dst]
            with sp.Popen(args,stdin=proc.stdout,stderr=w) as enc:
                proc.stdout.close();rc=enc.wait()
            if proc.wait() or rc:raise RuntimeError((name,rc,proc.returncode))
    stream=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_streams','-of','json',dst]))['streams'][0]
    assert stream['codec_name']=='hevc' and stream['pix_fmt']=='yuv420p10le' and stream['codec_tag_string']=='hvc1'
    assert stream['color_space']==stream['color_transfer']==stream['color_primaries']=='bt709' and stream['avg_frame_rate']=='24/1'
    assert int(stream['nb_frames'])==j['frames'] and (stream['width'],stream['height'])==(5120,2144)
    elapsed=time.monotonic()-start
    dst.replace(p)
    d=dict(job=j,seconds=elapsed,gpu=g,digest=sha(p),size=p.stat().st_size,renderer=sha("listo"),stamp=time.time())
    tmp=report.with_suffix('.new');tmp.write_text(json.dumps(d));tmp.replace(report)
    print('GPU',g,'finish',name,round(elapsed,2),'seconds',round(elapsed/j['frames'],3),'s/f',flush=True)
queue=sys.argv[2:]
assert len(set(queue))==len(queue) and all(i in jobs for i in queue)
lock=threading.Lock()
def run(g):
    while True:
        with lock:
            if not queue or Path('HALT').exists():return
            name=queue.pop(0)
        expose(g,name)
with cf.ThreadPoolExecutor(int(sys.argv[1])) as pool:list(pool.map(run,range(int(sys.argv[1]))))
print('Complete',flush=True)
