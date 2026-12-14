"""El hilo de oro. Blender 4.5 camera session for 24 fps Metal retakes.
Aperture, lens, transform, scene clock, fog, bloom, exposure and fade are
evaluated from the active Blender camera. Geometry stays in the renderer.
Use F12 for Blender mesh and material changes.
"""
import math,os,tempfile
from pathlib import Path
import bpy
from bpy.props import BoolProperty,StringProperty
from bpy_extras.io_utils import ExportHelper
from mathutils import Vector
import numpy as np

CLOCK="Reloj   •   Choreography"
def sample_camera(scene,frame,start,keep_current=False):
    if not keep_current:scene.frame_set(frame)
    else:bpy.context.view_layer.update()
    cam=scene.camera
    if cam is None:raise ValueError("Select a camera")
    g=bpy.context.evaluated_depsgraph_get()
    view=cam.evaluated_get(g)
    m=view.matrix_world;opt=view.data
    if opt.type!="PERSP":raise ValueError("Use a perspective camera")
    if abs(opt.shift_x)+abs(opt.shift_y)>1.e-7:raise ValueError("Hilo uses centered lenses. Reset camera shift before exporting.")
    scale=scene.render.pixel_aspect_y/scene.render.pixel_aspect_x
    aspect=scale*scene.render.resolution_y/scene.render.resolution_x
    vertical=opt.sensor_fit=="VERTICAL" or (opt.sensor_fit=="AUTO" and aspect>1)
    width=(opt.sensor_height if opt.sensor_fit=="VERTICAL" else opt.sensor_width)/(aspect if vertical else 1)
    fov=math.degrees(2*math.atan(.5*width/opt.lens))
    if not 2<=fov<=150:raise ValueError("The angle of view must be between 2° and 150°")
    e=m.translation;rot=m.to_quaternion();direction=rot@Vector((0.,0.,-1.));right=rot@Vector((1.,0.,0.))
    if direction.xy.length<.00001:
        direction=Vector((right.y*.000011,-right.x*.000011,direction.z)).normalized()
    if e.length>6000:raise ValueError("Camera is outside the city bounds")
    fixed=direction.cross(Vector((0.,0.,1.))).normalized()
    bank=math.degrees(math.atan2(right.dot(fixed.cross(direction)),right.dot(fixed)))
    dof=opt.dof;focus=dof.focus_distance
    if dof.focus_object:
        target=dof.focus_object.evaluated_get(g).matrix_world.translation
        focus=abs((target-e).dot(direction))
    aperture=opt.lens/(max(.1,dof.aperture_fstop)*2000) if dof.use_dof else 0
    if dof.aperture_fstop>=127.999:aperture=0
    def clamp(x,a,b):return float(min(max(x,a),b))
    clock=scene.objects.get(CLOCK)
    world=clock.location.y if clock else (frame-start+.5)/24.
    world=clamp(view.get("World seconds",world),-172800,172800)
    return cam,[(frame-start+.5)/24.,world,0,*e,*direction,clamp(focus,.02,8000),clamp(aperture,0,1),fov,bank,
        clamp(view.get("Exposure",1),.00011,119.),clamp(view.get("Mist",1),0,12),clamp(view.get("Glow",1),0,90),clamp(view.get("Fade",1),0,1)]
import atexit,re,shutil,subprocess
from bpy.props import EnumProperty
def redraw():
    for window in bpy.context.window_manager.windows:
        for area in window.screen.areas:
            if area.type=="VIEW_3D":area.tag_redraw()
def publish(result,dest):
    if not result.is_file() or result.stat().st_size<128:raise OSError("The renderer did not produce an image or movie")
    try:os.link(result,dest)
    except FileExistsError:raise
    except OSError:
        with result.open("rb") as source,dest.open("xb") as target:
            try:shutil.copyfileobj(source,target,1024*1024);target.flush()
            except BaseException:
                dest.unlink(missing_ok=True)
                raise
def shot_range(scene):
    if not scene.use_preview_range:
        raise ValueError("Mark a preview range in the timeline or use Current shot")
    a,b=scene.frame_preview_start,scene.frame_preview_end
    if a>=b:raise ValueError("Mark at least two frames")
    return a,b
def ratio(scene):
    r=scene.render
    return (r.resolution_x*r.pixel_aspect_x)/(r.resolution_y*r.pixel_aspect_y)
# Send the evaluated Blender camera to the same Metal executable as the short.
# This is a session-only tool, with no changes to add-ons or preferences.
HERE=Path(__file__).resolve().parent
RENDER=HERE/'Project'
MIX=HERE.parent/'El hilo de oro — Mix.flac'
CREDITS=HERE/'Sound credit.txt'
SUFFIX={'STILL':'.png','MOVIE':'.mp4'}
LABELS={'STILL':'Frame','MOVIE':'Movie'}
_active=None
_last=None
_message=''
_failed=False
def sample_count(f):
    # Final sampling rates, indexed by the last Blender frame of each segment.
    for stop, samples in ((564, 68), (612, 89), (732, 62), (804, 57), (840, 61), (912, 57), (968, 104), (1076, 147), (1140, 176), (1177, 76), (1254, 133), (1302, 77), (1358, 68), (1431, 63), (1524, 57), (1584, 66), (1644, 174), (1776, 60), (1944, 60), (2160, 61)):
        if 1<=f<=stop:return samples
    raise ValueError("Expected a frame from 1 to 2160")
def program():
    for exe in (shutil.which('ffmpeg'),'/opt/homebrew/bin/ffmpeg','/usr/local/bin/ffmpeg'):
        if exe and os.access(exe,os.X_OK):return str(exe)
    raise ValueError('Movies need FFmpeg. Still frames and previews work without it.')
def take(scene,first,last,quality,file):
    old=scene.frame_current,scene.frame_subframe
    still=first==last
    rows=[]
    try:
        for f in range(first,last+1):
            cam,values=sample_camera(scene,f,first,still)
            # Time, position, forward, focus, aperture, field of view, roll and light controls.
            row=np.array([values[1],*values[3:17]],dtype='d')
            if not np.isfinite(row).all():raise ValueError('Invalid camera sample')
            rows.append((cam, min(1.,max(0.,cam.get('Shutter angle',174.)/360.)),row))
    finally:
        if not still:scene.frame_set(old[0],subframe=old[1])
    with file.open('w') as stream:
        for j,(cam,shutter,r) in enumerate(rows):
            f=first+j
            def delta(k,sign):
                if not 0<=k<len(rows) or rows[k][0]!=cam:return None
                b=rows[k][2]
                if abs(r[0]-b[0])>.54 or np.dot(r[4:7],b[4:7])<.48:return None
                step=(b-r)*sign
                step[10]=(step[10]+180)%360-180
                return step
            nearby=[q for q in (delta(j-1,-1),delta(j+1,1)) if q is not None]
            diff=np.mean(nearby,axis=0) if nearby else np.zeros_like(r)
            if not nearby:diff[0]=1./24.
            if abs(diff[0])<.0002:
                # Stationary world clock, including a still pulled from a frozen camera.
                diff[0]=max(.0002,abs(r[0])*4.e-7)
            if diff[0]<0:diff=-diff
            samples=[8,22,sample_count(f)][quality]
            stream.write(f'P{f:05d} 50 1 {samples} {shutter:.8g} 1\n')
            for offset in (-.5,.5):
                key=r+diff*offset
                t=key[0];e=key[1:4];target=e+16.*key[4:7]
                focus,radius,angle,roll,exp,fog,glow,fade=key[7:]
                vals=[t,offset+.5,1,1,1,*e,*target,np.clip(angle,2.,162.),roll,max(.101,focus),
                      max(0.,radius),max(0.,exp),max(0.,fog),max(0.,glow),np.clip(fade,0.,1.)]
                stream.write(' '.join('%.11g'%v for v in vals)+'\n')
            stream.write('0\n')
def encoder(w,h,first,count,output,audio):
    args=[program(),'-v','error','-nostdin','-xerror','-f','rawvideo','-pix_fmt','rgba64le' if w==5120 else 'bgra',
        '-video_size',f'{w}x{h}','-framerate','24','-i','pipe:0']
    if audio:
        if not MIX.is_file():raise ValueError('Keep the film mix in Studio, or uncheck Include sound')
        args+=['-ss','%.9f'%((first-1)/24.),'-t','%.9f'%(count/24.),'-i',str(MIX),
               '-map','0:v:0','-map','1:a:0','-c:a','aac','-b:a','320k','-ar','48000',
               '-metadata','comment='+CREDITS.read_text().strip()]
    else:args+=['-an']
    if w==5120:
        import runpy
        pipeline=runpy.run_path(str(HERE/'gate.py'))
        extra=pipeline['encode'](w,h,'medium',12.4)
        return args+['-map_metadata','-1']+extra[extra.index('-filter_threads'):]+[
            '-metadata','title=El hilo de oro','-movie_timescale','48000','-movflags','+faststart+write_colr',str(output)]
    return args+['-map_metadata','-1','-filter_threads','4',
        '-vf','scale=in_range=pc:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd,format=yuv420p,setsar=1',
        '-c:v','libx264','-threads','6','-preset','medium','-crf','14','-g','48','-profile:v','high',
        '-colorspace:v','bt709','-color_primaries:v','bt709','-color_trc:v','bt709','-color_range:v','tv',
        '-metadata','title=El hilo de oro','-video_track_timescale','12288','-movie_timescale','48000','-movflags','+faststart',str(output)]
class Print:
    def __init__(self,scene,dest,form,quality,audio):
        if not os.access(RENDER,os.X_OK):raise ValueError('Place the Project executable in Studio/Metal')
        if dest is not None:
            if dest.suffix.lower()!=SUFFIX[form]:raise ValueError('Choose a '+SUFFIX[form]+' file')
            if dest.exists() or dest.is_symlink():raise FileExistsError('Choose an unused file name')
            if not dest.parent.is_dir():raise ValueError('Choose an existing output folder')
        if scene.render.fps!=24 or abs(scene.render.fps_base-1.)>1.e-5:raise ValueError('Set the frame rate to 24 fps')
        if abs(ratio(scene)-5120/2144)>.002:raise ValueError('Set the film gate to 5120 × 2144 with square pixels')
        movie=form=='MOVIE'
        a,b=shot_range(scene) if movie else (scene.frame_current,scene.frame_current)
        if a<1 or b>2160:raise ValueError('Use frames 1 through 2160')
        q=int(quality)
        w,h=[(1280,536),(1920,804),(5120,2144)][q]
        self.file=dest;self.frames=b-a+1;self.name=LABELS[form]
        self.first=a;self.proof=None;self.cancelled=False
        self.temp=tempfile.TemporaryDirectory(dir=str(dest.parent) if dest else bpy.app.tempdir,prefix='.Hilo-')
        self.gpu=self.p=None
        try:
            folder=Path(self.temp.name)
            self.log=folder/'metal.log'
            self.result=folder/('Hilo.mp4' if movie else f'P{a:05d}_0.png')
            key=folder/'Camera.txt'
            sound=bool(audio and movie)
            args=encoder(w,h,a,self.frames,self.result,sound) if movie else None
            take(scene,a,b,q,key)
            # The two additional sets are local to this short film.
            engine=[str(RENDER),str(key),str(w),str(h),'1' if not q else '2',str([1.08,1.48,2.01][q]),
                  str(HERE/'Hilo.metal'),'1','-' if movie else str(folder),'3']
            with self.log.open('wb') as log:
                self.gpu=subprocess.Popen(engine,cwd=str(folder),
                                            env={**os.environ,'LUZ_DEPTH':'16' if movie and q==2 else '8'},stdin=subprocess.DEVNULL,stderr=log,
                                            stdout=subprocess.PIPE if movie else log)
                if movie:
                    try:self.p=subprocess.Popen(args,cwd=str(folder),stdin=self.gpu.stdout,stderr=log,stdout=log)
                    finally:self.gpu.stdout.close()
                else:self.p=self.gpu
        except BaseException:
            self.cancel();self.temp.cleanup()
            raise
    def lines(self):
        with self.log.open('rb') as f:
            f.seek(max(0,f.seek(0,2)-8192))
            return f.read().decode('utf8','replace')
    def status(self):
        positions=re.findall(r'P(\d+) 1/1',self.lines())
        if not positions:return 'Tracing camera'
        return f'{self.name}     {int(positions[-1])-self.first+1} / {self.frames}'
    def cancel(self):
        self.cancelled=True
        for proc in (self.gpu,self.p):
            if proc and proc.poll() is None:
                proc.terminate()
                try:proc.wait(timeout=2)
                except subprocess.TimeoutExpired:proc.kill();proc.wait()
    def finish(self):
        try:
            if self.cancelled:return 'Render cancelled'
            code=self.p.wait()
            if code and self.gpu.poll() is None:self.gpu.terminate()
            if self.gpu.wait() or code:
                lines=self.lines().strip().splitlines()
                raise RuntimeError(lines[-1][:155] if lines else 'Could not render this view')
            if self.proof is not None:
                read_pixels(self.result,self.proof)
                return ''
            publish(self.result,self.file)
            return 'Saved '+self.file.name
        finally:self.temp.cleanup()

def check_print():
    global _active,_message,_failed,_last
    if _active is None:return None
    done=_active.p.poll() is not None
    try:
        _message=_active.finish() if done else _active.status()
        if done and not _active.cancelled and _active.file is not None:_last=_active.file
    except (OSError,RuntimeError,ValueError) as exc:
        _failed=True;_message=str(exc)
    if done:_active=None
    if not bpy.app.background:redraw()
    return None if done else .4
def shutdown():
    global _active
    if _active is not None:
        _active.cancel();_active.temp.cleanup();_active=None
class HILO_OT_cancel(bpy.types.Operator):
    bl_idname="hilo.cancel"
    bl_label="Cancel render"
    bl_description="Discard this render and keep working in Blender"
    def execute(self,context):
        if _active is None:return {"CANCELLED"}
        _active.cancel()
        if bpy.app.timers.is_registered(check_print):bpy.app.timers.unregister(check_print)
        check_print()
        return {"FINISHED"}
class HILO_OT_expose(bpy.types.Operator,ExportHelper):
    bl_idname="hilo.expose"
    bl_label="Render with Hilo"
    bl_description="Send the active camera, lens, light settings and time to the original city renderer"
    form:EnumProperty(items=[("STILL","Frame",""),("MOVIE","Movie","")],default="STILL",options={"HIDDEN","SKIP_SAVE"})
    quality:EnumProperty(name="Quality",items=[("0","Draft","1280 × 536, 8 samples"),("1","Fine","1920 × 804, 22 samples"),("2","Cinema","5120 × 2144, shot-specific samples")],default="1")
    sound:BoolProperty(name="Include sound",default=True)
    filter_glob:StringProperty(options={"HIDDEN","SKIP_SAVE"})
    @property
    def filename_ext(self):return SUFFIX[self.form]
    def invoke(self,context,event):
        scene=context.scene
        if self.form=="MOVIE":
            try:a,b=shot_range(scene)
            except ValueError as error:
                self.report({"ERROR"},str(error));return {"CANCELLED"}
            k="%05d–%05d"%(a,b)
        else:k="%05d"%scene.frame_current
        folder=Path(bpy.data.filepath).parent if bpy.data.filepath else Path.home()/"Pictures"
        if not folder.is_dir():folder=Path.home()
        stem="Hilo "+LABELS[self.form]+" "+k
        dst=folder/(stem+self.filename_ext)
        n=2
        while dst.exists():
            dst=folder/(stem+" "+str(n)+self.filename_ext);n+=1
        self.filepath=str(dst)
        self.filter_glob="*"+self.filename_ext
        context.window_manager.fileselect_add(self)
        return {"RUNNING_MODAL"}
    def draw(self,context):
        row=self.layout;row.prop(self,"quality")
        size=["1280 × 536","1920 × 804","5120 × 2144"][int(self.quality)]
        row.label(text=LABELS[self.form]+"   ·   "+size)
        if self.form=="MOVIE":
            row.prop(self,"sound")
            s=context.scene
            if s.use_preview_range:row.label(text="%.2f seconds"%(max(0,s.frame_preview_end+1-s.frame_preview_start)/24))
    def execute(self,context):
        global _active,_message,_failed,_last
        if _active is not None:
            self.report({"WARNING"},"One render at a time");return {"CANCELLED"}
        try:
            dst=Path(bpy.path.abspath(self.filepath)).absolute()
            _active=Print(context.scene,dst,self.form,self.quality,self.sound)
        except (OSError,ValueError,TypeError,RuntimeError) as error:
            self.report({"ERROR"},str(error));return {"CANCELLED"}
        _message="Starting "+_active.name.lower();_failed=False;_last=None
        if bpy.app.background:
            _active.p.wait();check_print()
            if _failed:
                self.report({"ERROR"},_message);return {"CANCELLED"}
            self.report({"INFO"},_message)
        else:
            bpy.app.timers.register(check_print,first_interval=.12,persistent=True)
            redraw()
        return {"FINISHED"}
class HILO_OT_shot(bpy.types.Operator):
    bl_idname="hilo.shot"
    bl_label="Current shot"
    bl_description="Use the camera markers around the playhead as the preview range"
    bl_options={"UNDO"}
    def execute(self,context):
        s=context.scene
        markers=sorted({m.frame for m in s.timeline_markers if m.camera})
        a=max([s.frame_start,*(x for x in markers if x<=s.frame_current)])
        b=min([s.frame_end,*(x-1 for x in markers if x>s.frame_current)])
        if b<=a:return {"CANCELLED"}
        s.use_preview_range=True
        s.frame_preview_start=s.frame_start;s.frame_preview_end=b;s.frame_preview_start=a
        return {"FINISHED"}

# Optional viewport proof. This is a newly traced, temporary picture of
# this exact view. It is never part of the document or the Cycles output.
_proof=None
_handler=None
def identity(context):
    s=context.scene;cam=s.camera
    if not cam:return None
    opt=cam.data
    if cam.type!="CAMERA":return None
    target=opt.dof.focus_object
    clock=s.objects.get(CLOCK)
    return (context.window.as_pointer(),context.area.as_pointer(),s.as_pointer(),cam.as_pointer(),
        s.frame_current,s.frame_subframe,ratio(s),*cam.matrix_world.to_quaternion(),*cam.matrix_world.translation,
        opt.lens,opt.sensor_fit,opt.sensor_width,opt.sensor_height,opt.shift_x,opt.shift_y,opt.dof.use_dof,
        opt.dof.aperture_fstop,opt.dof.focus_distance,*(target.matrix_world.translation if target else ()),
        clock.location.y if clock else None,*(cam.get(k) for k in ("World seconds","Mist","Glow","Exposure","Fade","Shutter angle")))
@bpy.app.handlers.persistent
def forget(*args):
    global _proof
    _proof=None
def read_pixels(file,signature):
    global _proof
    img=bpy.data.images.load(str(file),check_existing=False)
    try:
        img.colorspace_settings.name="Non-Color"
        width,height=img.size
        if width==0 or height==0:raise ValueError("Empty proof")
        data=np.empty(height*width*4,dtype=np.float32)
        img.pixels.foreach_get(data)
        # Blender returns normalized file bytes for this 8-bit PNG.
        # The viewport framebuffer applies the sRGB curve on display.
        rgb=data.reshape(-1,4)[:,:3]
        rgb[:]=np.where(rgb<=.04045,rgb/12.92,((rgb+.055)/1.055)**2.4)
        _proof=dict(signature=signature,width=width,height=height,buffer=data)
    finally:bpy.data.images.remove(img)
def matches(context):
    if not _proof or context.area is None or context.area.type!="VIEW_3D":return False
    space=context.space_data
    if not space or not space.region_3d or space.region_3d.view_perspective!="CAMERA":return False
    if space.use_local_camera and space.camera!=context.scene.camera:return False
    return identity(context)==_proof["signature"]
def draw_proof():
    global _message
    if not _proof:return
    c=bpy.context
    if not matches(c) or not c.region_data or c.region_data.view_perspective!="CAMERA":return
    import gpu,blf
    from gpu_extras.presets import draw_texture_2d
    from bpy_extras.view3d_utils import location_3d_to_region_2d
    camera=c.scene.camera
    try:
        projected=[location_3d_to_region_2d(c.region,c.region_data,camera.matrix_world.normalized()@v) for v in camera.data.view_frame(scene=c.scene)]
        if any(p is None for p in projected):return
        x0=min(p.x for p in projected);x1=max(p.x for p in projected)
        y0=min(p.y for p in projected);y1=max(p.y for p in projected)
        if "texture" not in _proof:
            buf=gpu.types.Buffer('FLOAT',len(_proof["buffer"]),_proof["buffer"])
            _proof["texture"]=gpu.types.GPUTexture((_proof["width"],_proof["height"]),format='RGBA16F',data=buf)
            del _proof["buffer"]
        draw_texture_2d(_proof["texture"],(x0,y0),x1-x0,y1-y0)
        factor=c.preferences.system.ui_scale
        blf.size(0,11.5*factor)
        blf.position(0,max(x0,0)+9*factor,min(y1+9*factor,c.region.height-18*factor),0)
        blf.color(0,1.,.81,.55,1.)
        blf.draw(0,"Hilo   •   Camera proof    /    %d"%c.scene.frame_current)
    except Exception as err:
        forget()
        _message="Proof unavailable"
        print(_message,err)
class HILO_OT_proof(bpy.types.Operator):
    bl_idname="hilo.proof"
    bl_label="Preview lighting"
    bl_description="Render a temporary 1280 px proof with the original city geometry and atmosphere. Change frames or leave the camera to reveal the meshes"
    def execute(self,context):
        global _active,_message,_failed
        if bpy.app.background or not context.area or context.area.type!="VIEW_3D":return {"CANCELLED"}
        if matches(context):
            forget();_message="";redraw()
            return {"FINISHED"}
        if _active is not None:return {"CANCELLED"}
        space=context.space_data
        if space.use_local_camera and space.camera!=context.scene.camera:
            self.report({"WARNING"},"Switch this view to the scene camera first");return {"CANCELLED"}
        space.region_3d.view_perspective="CAMERA"
        context.view_layer.update()
        forget()
        try:
            _active=Print(context.scene,None,"STILL","0",False)
            _active.proof=identity(context)
        except (OSError,ValueError,TypeError,RuntimeError) as error:
            self.report({"ERROR"},str(error));return {"CANCELLED"}
        _message="Tracing camera";_failed=False
        bpy.app.timers.register(check_print,first_interval=.12,persistent=True)
        redraw()
        return {"FINISHED"}
_attempts=0
def show_tab():
    """Only open the tab on explicit launch through Open in Blender."""
    global _attempts
    _attempts+=1
    if _attempts>12:return None
    for window in bpy.context.window_manager.windows:
        if CLOCK not in window.scene.objects:continue
        areas=[a for a in window.screen.areas if a.type=="VIEW_3D"]
        if not areas:continue
        area=max(areas,key=lambda a:a.width*a.height)
        if not area.spaces.active.show_region_ui:
            area.spaces.active.show_region_ui=True
            area.tag_redraw()
            return .5
        region=next((r for r in area.regions if r.type=="UI"),None)
        if not region:continue
        if region.width<=1:return .2
        win=next((r for r in area.regions if r.type=="WINDOW"),None)
        try:
            with bpy.context.temp_override(window=window,area=area,region=win):
                region.active_panel_category="Hilo"
        except (TypeError,RuntimeError,AttributeError):return .3
        # Leave room for the sidebar without changing the actual camera.
        view=area.spaces.active.region_3d
        if win and view and view.view_perspective=="CAMERA" and win.width>region.width+320:
            tool=next((q.width for q in area.regions if q.type=="TOOLS"),0)
            factor=max(.29,min(.88,(win.width-region.width-tool-36*bpy.context.preferences.system.ui_scale)/max(win.height,win.width)))
            view.view_camera_zoom=50*(2*math.sqrt(factor)-math.sqrt(2))
            view.view_camera_offset=((region.width-tool)/(4*win.width*factor),0.)
        area.tag_redraw()
    return None



# Matching the paired gallery and the movable camera of Mirador.
from bpy.props import IntProperty
from bpy_extras.io_utils import ImportHelper
from mathutils import Matrix
import json
PLATES=((52, 'The marigold bridge'), (161, 'City of light'), (532, 'El Mirador'), (596, 'La fotografía'), (652, 'El tranvía'), (912, 'La alberca'), (913, 'La guitarra'), (1036, 'Portrait by candlelight'), (1138, 'The window'), (1242, 'Una flor'), (1291, 'El cenote'), (1333, 'La guardiana'), (1427, 'The coliseum'), (1529, 'Una voz'), (1628, 'El regreso'), (1844, 'Fuegos'))
def film_camera(context,frame):
    global _last,_message,_failed
    s=context.scene
    candidates=[m for m in s.timeline_markers if m.camera and m.frame<=frame]
    if not candidates:raise ValueError('No camera marker at this frame')
    marker=max(candidates,key=lambda m:m.frame)
    if context.screen and context.screen.is_animation_playing:
        bpy.ops.screen.animation_cancel(restore_frame=False)
    if s.use_preview_range and not s.frame_preview_start<=frame<=s.frame_preview_end:
        s.use_preview_range=False
    s.frame_set(frame)
    s.camera=marker.camera
    if context.area and context.area.type=='VIEW_3D':
        space=context.space_data
        if space.use_local_camera:space.use_local_camera=False
        space.region_3d.view_perspective='CAMERA'
    forget();_last=None;_message='';_failed=False
    context.view_layer.update()
    return marker.camera

class HILO_OT_land(bpy.types.Operator):
    bl_idname="hilo.land"
    bl_label="Go to photograph"
    bl_description="Move the playhead to this photograph and return to the camera at its marker"
    frame:IntProperty(name="Frame",default=0,min=0,max=2160)
    @classmethod
    def poll(cls,context):
        return _active is None and CLOCK in context.scene.objects
    def execute(self,context):
        try:film_camera(context,self.frame or context.scene.frame_current)
        except ValueError as e:
            self.report({"WARNING"},str(e));return {"CANCELLED"}
        redraw()
        return {"FINISHED"}

class HILO_MT_angles(bpy.types.Menu):
    bl_idname="HILO_MT_angles"
    bl_label="Photographs"
    def draw(self,context):
        for frame,title in PLATES:
            t=self.layout.operator("hilo.land",text=f"{frame:04d}    {title}",icon="CHECKMARK" if context.scene.frame_current==frame else "CAMERA_DATA")
            t.frame=frame

def read_view(path):
    if path.stat().st_size>64000:raise ValueError("Choose a Mirador camera JSON file")
    data=json.loads(path.read_text(encoding='utf-8'))
    if not isinstance(data,dict) or data.get("format")!="El hilo de oro · Mirador 1":
        raise ValueError("Choose a camera exported from Mirador")
    f=data.get('frame')
    if type(f) is not int or not 1<=f<=2160:raise ValueError("Invalid frame number")
    for name,a,b in (('lens',4.7,1000),('focus',.02,8100),('aperture',0,1),('Exposure',.0001,120),
                      ('Mist',0,12),('Glow',0,90),('Fade',0,1),('worldSeconds',-1800,1800)):
        if type(data.get(name)) not in (float,int) or not a<=data[name]<=b:raise ValueError("Invalid "+name)
    keys=('right','up','back','eye')
    for key in keys:
        q=data.get(key)
        if type(q) is not list or len(q)!=3 or not all(type(x) in (int,float) and abs(x)<=6000 for x in q):
            raise ValueError("Invalid view vector")
    axes=np.asarray([data[k] for k in keys[:3]],dtype='d').T
    if np.max(abs(axes@axes.T-np.eye(3)))>1.e-5 or np.linalg.det(axes)<.99999 or np.linalg.norm(data['eye'])>=6000:raise ValueError("Invalid camera basis")
    return data

def place_view(context,data):
    s=context.scene;f=data['frame']
    ref=film_camera(context,f)
    cam_data=bpy.data.cameras.new(f'Mirador   •   {f:04d}')
    cam_data.sensor_fit='HORIZONTAL';cam_data.sensor_width=36
    cam_data.lens=data['lens'];cam_data.display_size=.28
    cam_data.clip_start=.008 if ref.get('Edit number')==10 else .085
    cam_data.clip_end=4800.
    iris=data['aperture']
    cam_data.dof.use_dof=iris>0
    cam_data.dof.focus_distance=data['focus']
    if iris>0:cam_data.dof.aperture_fstop=data['lens']/(iris*2000.)
    cam=bpy.data.objects.new(cam_data.name,cam_data)
    cam.rotation_mode='QUATERNION'
    mat=Matrix((data['right'],data['up'],data['back'])).transposed().to_4x4()
    mat.translation=Vector(data['eye'])
    cam.matrix_world=mat
    for p in ('Exposure','Mist','Glow','Fade'):cam[p]=float(data[p])
    cam["Shutter angle"]=0.
    cam["Frame in Mirador"]=f
    cam["Original camera"]=ref.name
    cam["Time in Mirador"]=float(data["worldSeconds"])
    s.collection.objects.link(cam);s.camera=cam
    context.view_layer.update()
    return cam

class HILO_OT_import_view(bpy.types.Operator,ImportHelper):
    bl_idname="hilo.import_view"
    bl_label="Import view"
    bl_description="Create a new camera from a Mirador JSON file without binding it to the original edit"
    bl_options={"UNDO"}
    filename_ext=".json"
    filter_glob:StringProperty(default="*.json",options={'HIDDEN'})
    @classmethod
    def poll(cls,context):
        return _active is None and CLOCK in context.scene.objects
    def execute(self,context):
        try:
            p=Path(bpy.path.abspath(self.filepath))
            data=read_view(p)
            cam=place_view(context,data)
        except (OSError,ValueError,OverflowError,TypeError,RuntimeError,RecursionError) as error:
            self.report({"ERROR"},str(error));return {"CANCELLED"}
        self.report({"INFO"},"New camera at frame %d. The edit markers are intact."%data['frame'])
        redraw()
        return {"FINISHED"}

class VIEW3D_PT_hilo_camera(bpy.types.Panel):
    bl_space_type="VIEW_3D"
    bl_region_type="UI"
    bl_category="Hilo"
    bl_label="El hilo de oro"
    def draw(self,context):
        s=context.scene
        layout=self.layout
        if CLOCK in s.objects:
            poses=layout.column(align=True);poses.enabled=_active is None
            row=poses.row(align=True)
            f=s.frame_current
            prev=next((i for i,title in reversed(PLATES) if i<f),PLATES[-1][0])
            nxt=next((i for i,title in PLATES if i>f),PLATES[0][0])
            row.operator("hilo.land",text="",icon="TRIA_LEFT").frame=prev
            row.menu("HILO_MT_angles",text=dict(PLATES).get(f,"Photographs"))
            row.operator("hilo.land",text="",icon="TRIA_RIGHT").frame=nxt
            row=poses.row(align=True)
            row.operator("hilo.import_view",text="Import view",icon="IMPORT")
            row.operator("hilo.land",text="Film camera",icon="VIEW_CAMERA").frame=0
            layout.separator()
        cam=s.camera
        if cam and cam.type=="CAMERA":
            layout.prop(s,"camera",text="")
            row=layout.row(align=True)
            row.prop(s,"frame_current",text="Frame")
            row.operator("view3d.view_camera",text="",icon="VIEW_CAMERA")
            group=layout.column(align=True)
            group.use_property_split=True
            group.prop(cam.data,"lens",text="Lens")
            if cam.data.dof.use_dof and not cam.data.dof.focus_object:group.prop(cam.data.dof,"focus_distance",text="Focus")
            for prop in ("Exposure","Mist","Glow","Fade"):
                if prop in cam:group.prop(cam,'["'+prop+'"]',text=prop)
        else:layout.label(text="Select a camera",icon="CAMERA_DATA")
        layout.separator()
        row=layout.row(align=True)
        row.operator("hilo.shot",icon="MARKER")
        if s.use_preview_range:row.prop(s,"use_preview_range",text="",icon="X",toggle=True)
        if s.use_preview_range:
            row=layout.row(align=True)
            row.prop(s,"frame_preview_start",text="In");row.prop(s,"frame_preview_end",text="Out")
        layout.separator()
        box=layout.box()
        row=box.row()
        row.label(text="Film lighting",icon="RENDER_STILL")
        if RENDER.is_file():
            if _active is None:
                actions=box.column(align=True)
                actions.enabled=cam is not None
                row=actions.row();row.scale_y=1.25
                showing=matches(context)
                row.operator("hilo.proof",text="Show meshes" if showing else "Preview lighting",icon="SHADING_SOLID" if showing else "LIGHT_SUN",depress=showing)
                row=actions.row(align=True);row.scale_y=1.28
                row.operator("hilo.expose",text="Frame",icon="IMAGE_DATA").form="STILL"
                row=actions.row();row.scale_y=1.25;row.enabled=s.use_preview_range
                row.operator("hilo.expose",text="Movie from range",icon="RENDER_ANIMATION").form="MOVIE"
            else:box.operator("hilo.cancel",icon="CANCEL")
            if _message:box.label(text=_message,icon="ERROR" if _failed else "TIME" if _active else "INFO")
            if _last is not None:
                button=box.operator("wm.path_open",text="Open output folder",icon="FILE_FOLDER")
                button.filepath=str(_last.parent)
            box.label(text="Uses the film’s 3D sets.")
            box.label(text="F12 includes mesh edits.")
        else:box.label(text="Studio/Metal is missing.",icon="ERROR")


CLASSES=(HILO_OT_cancel,HILO_OT_expose,HILO_OT_shot,HILO_OT_proof,HILO_OT_land,HILO_MT_angles,HILO_OT_import_view,VIEW3D_PT_hilo_camera)

def register():
    global _handler
    for c in CLASSES:bpy.utils.register_class(c)
    if not bpy.app.background:
        _handler=bpy.types.SpaceView3D.draw_handler_add(draw_proof,(),"WINDOW","POST_PIXEL")
        bpy.app.handlers.load_pre.append(forget)
    atexit.register(shutdown)
def unregister():
    global _handler
    if _handler:
        bpy.types.SpaceView3D.draw_handler_remove(_handler,"WINDOW")
        _handler=None
    if forget in bpy.app.handlers.load_pre:bpy.app.handlers.load_pre.remove(forget)
    forget()
    if bpy.app.timers.is_registered(check_print):bpy.app.timers.unregister(check_print)
    shutdown()
    atexit.unregister(shutdown)
    for c in reversed(CLASSES):bpy.utils.unregister_class(c)

if __name__=="__main__":
    if not hasattr(bpy.types,"VIEW3D_PT_hilo_camera"):
        register()
    if not bpy.app.background:
        bpy.app.timers.register(show_tab,first_interval=.5)
