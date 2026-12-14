"""Apply the macro lens and material variations to a copy of the master shader."""
from pathlib import Path
def prepare(dest):
 s=Path('src/luz.metal').read_text()
 def insert(a,b):
  nonlocal s
  if s.count(a)!=1:raise ValueError((a,s.count(a)))
  s=s.replace(a,b,1)
 insert('float3 p=s.w;\n    if(k==12u)',"""float3 p=s.w;
    if(k==74u||k==75u||k==78u||k==79u) {
        // A micronormal dye grain, sampled in object space. It travels with the
        // rig, even for the separate eye, hat and knuckle meshes.
        float3 point=s.local*float3(907.,1011.,883.);
        float w=1.-smoothstep(.69,5.64,length(fwidth(point)));
        float g=(hash3i(int3(floor(point)))-.5)*w;
        c.rgb*=half(1.+g*(k==78u?.224:k==79u?.513:k==75u?.36:.096));
        if(k==75u){
            float s1=sin(point.x*1.913+point.z*.174+point.y*1.12);
            c.rgb*=half(1.+w*s1*.157);
        }
    }
    if(k==68u) {
        // Book-matched spruce, radial cut. Long fibres bend almost imperceptibly.
        float2 xy=s.local.xy;
        float w=abs(xy.y)+.00021*sin(36.*xy.x+17.*xy.y)+.00026*sin(78.*xy.y+6.*xy.x);
        float v=612.*w+.22*sin(47.*w)+.165*sin(373.*w);
        float late=pow(saturate(.5+.5*cos(v*TAU)),6.);
        float a=1.-smoothstep(.16,.97,fwidth(v));
        float grain=.74*rand2(floor(float2(9.*xy.x,v*1.64)))+.26*rand2(floor(float2(84.*xy.x,v*3.)));
        float fibre=saturate(.3+.37*cos(v*3.2)+.37*sin(v*1.71));
        c.rgb*=half(1.014+.046*cos(w*114.8)+.021*sin(xy.x*39.+w*88.)+a*(.27*(grain-.49)-.167*late+.098*(fibre-.4)));
        c.rgb*=half3(float3(1.,.964,.903));
        float edge=1.-smoothstep(.018,.132,length(xy-float2(.113,-.043)));
        float nick=rand2(floor(float2(length(xy-float2(-.182,.061))*4161.,atan2(xy.x+.181,xy.y-.06)*134.)));
        c.rgb+=half3(.061h,.049h,.037h)*half(a*edge*smoothstep(.918,1.,nick));
    }
    if(k==70u) {
        float q=saturate(s.local.z*21.);
        c.rgb=half3(mix(mix(float3(.128,.071,.72),float3(1.,.537,.092),smoothstep(.0,.146,q)),
                         float3(1.,.085,.0067),smoothstep(.281,1.,q)));
        c.a=half(.853+12.79*smoothstep(.031,.315,q)*(1.-.891*smoothstep(.407,.981,q)));
    }
    if(k==12u)""")
 insert('if(k==63u){\n        float scale=',"""float3 instrument=p-float3(-352.44934,-216.43905,153.939);
    float3 localG=float3(dot(instrument.xy,float2(.884852,-.465872)),dot(instrument.xy,float2(.465872,.884852)),instrument.z);
    bool smallScale=dot(instrument,instrument)<1.557;
    if(k==68u){
        spec=.615;expn=76.;
        glossTint=float3(1.,.855,.729);
        float hole=length(localG.xy-float2(.1114,0.));
        float edge=smoothstep(.157,.284,length((localG.xy-float2(.216,.0))*float2(.77,1.37)));
        c*=mix(float3(1.),float3(.82,.56,.438),edge);
        c*=.811+.189*smoothstep(.049,.092,hole);
        // Narrow contact below the saddle and under the fretboard.
        float2 uv=abs(localG.xy-float2(.312,0.));
        c*=1.-.642*exp(-236.*length(max(float2(0.),uv-float2(.014,.08))));
        c*=1.-.54*exp(-349.*length(max(float2(0.),abs(localG.xy-float2(-.142,0.))-float2(.19,.029))));
    }else if(k==80u){
        spec=.026;expn=57.;
        glossTint=float3(1.,.619,.344);
        // A little fill from the candle at the left of the frame.
        c*=float3(1.191,1.336,1.431);
        lampColor+=c*float3(.21,.1,.04)*(1.-smoothstep(-.222,-.09,localG.x));
        lampColor+=float3(.014,.008,.005)*fres;
    }else if(k==69u){
        spec=.18;expn=52.;
        float rough=.862+.19*getNoise(noise,p*1.23);
        c*=rough*float3(.716,.61,.52);
        float narrow=pow(1.-saturate(dot(n,-dir)),3.);
        lampColor+=float3(.093,.044,.017)*narrow;
    }else if(k==70u){
        spec=.0;c*=float3(1.043,.947,.839);
    }else if(k==63u){
        float scale=""")
 insert('    float3 glints=0.;\n#if TRACE',"""    if(smallScale) {
        // Separate cool skylight from the much warmer reflected candlelight.
        irradiance*=float3(.23,.298,.446);
        lampColor*=.626;
    }
    float3 glints=0.;
#if TRACE""")
 insert('float radius=min(.18,.017+metres*.43);','float radius=smallScale?.00036+metres*.33:min(.18,.017+metres*.43);')
 insert('float d=distance(start,end);\n    if(d<margin+.024)','float d=distance(start,end);\n    if(d<margin+.0012)')
 insert('ray(start,(end-start)/d,.013,d-margin)','ray(start,(end-start)/d,margin<.047?.00048:.013,d-margin)')
 insert('ray(o,d,.014,far)','ray(o,d,(abs(o.x+352.45)<1.8&&abs(o.y+216.44)<1.8)?.00061:.014,far)')
 insert('bool litStone=k==63','bool litStone=k==68||k==63')
 insert('float3 energy=falloff(l,r2);\n        if(l.c.z>201.',"""float3 energy=falloff(l,r2);
        if(smallScale) {
            if(l.c.w>2.1) energy*=.238;
            if(k==69u&&abs(l.c.w-1.79)<.002) {
                lampColor+=float3(2.51,.602,.11)*exp(-32.*max(0.,sqrt(r2)-.028))*(1.+.081*sin(11.73*t+l.c.x*27.1));
            }
            if(k==70u)energy*=.062;
        }
        if(l.c.z>201.""")
 insert('float fall=clamp(l.c.w*.022,.071,.54);','float fall=smallScale?(abs(l.c.w-1.79)<.01?.0097:.0271):clamp(l.c.w*.022,.071,.54);')
 insert('float rough=k==49?.011','float rough=k==68?.076:k==49?.011')
 insert('float sheen=k==49?.046','float sheen=k==68?.043+.32*fres:k==49?.046')
 insert('float3 color=c*irradiance*occ+(glints*glossTint+lampColor)*sqrt(occ);',"""if(smallScale){
        float2 q=(localG.xy-float2(.078,-.015))*float2(1.46,1.72);
        float spot=1.-.466*smoothstep(.162,.841,length(q));
        float zone=1.-smoothstep(.0018,.0055,abs(localG.z));
        float pad=1.-smoothstep(.17,.308,length((localG.xy-float2(.22,.0))*float2(.715,1.363)));
        pad=max(pad,1.-smoothstep(.028,.083,length(max(float2(0.),abs(localG.xy-float2(-.195,0.))-float2(.254,.011)))));
        float shadow=1.-.552*zone*pad;
        irradiance*=shadow*mix(spot,1.,smoothstep(.142,.356,localG.z));
        if(k==68u){
            // Occlusion of the linear highlights from all six strings.
            float u=saturate((localG.x+.32915)/.63736);
            float stepY=mix(.0088,.0114,u);
            float d=abs(fract((localG.y+.0059)/stepY)-.5)*stepY;
            float mask=smoothstep(.047,.088,localG.x)*(1.-smoothstep(.308,.325,localG.x))*(1.-smoothstep(2.55,2.96,abs((localG.y+.0059)/stepY)));
            irradiance*=1.-.176*mask*(1.-smoothstep(.00053,.00272,d));
        }
        if(k==31)irradiance*=.703;
        if(k==62u)emission*=.73;
        if(k==70u)irradiance*=.01;
    }
    float3 color=c*irradiance*occ+(glints*glossTint+lampColor)*sqrt(occ);""")
 insert('    if(kind==2.)intensity*=smoothstep(.74,3.8,clip.w);',"""    if(kind==2.)intensity*=smoothstep(.74,3.8,clip.w);
    // Resolve tiny bulbs in front of the aperture by widening the splat
    // while holding integrated energy. Only active during the macro pass.
    float3 qMacro=v.eye.xyz-float3(-352.44934,-216.43905,153.939);
    float nearTable=1.-smoothstep(.46,.807,length(qMacro));
    float rise=smoothstep(3.71,5.8,v.eye.w)*(1.-smoothstep(6.879,7.6,v.eye.w));
    if(rise>.001&&abs(qMacro.x)<3.36&&abs(qMacro.y)<3.42&&abs(qMacro.z)<1.648&&clip.w>6.1){
        // Hold the integrated light while spreading fountains of point
        // highlights across the physical aperture at the studio window.
        float sigma=rise*v.screen.x*.00293*smoothstep(6.1,39.,clip.w);
        float enlarged=sqrt(size*size+sigma*sigma);
        intensity*=pow2(size/enlarged);
        size=enlarged;
    }
    if(nearTable>.0&&clip.w>3.1) {
        float bokeh=nearTable*v.screen.x*.0061*smoothstep(3.1,6.32,clip.w);
        float radius=sqrt(size*size+bokeh*bokeh);
        intensity*=pow2(size/radius);
        size=radius;
    }""")
 if dest.stem in ('bridge','rushes'):
  insert('    if(a.type>=256u){\n        uint bone=a.type>>8;',"""    if(a.type==72u||a.type==73u){
        float blink=smoothstep(2.117,2.202,t)*(1.-smoothstep(2.209,2.327,t));
        // Rotate the gaze back towards the high windows as the ears turn.
        loc.z=.748+(.836-blink*.807)*(loc.z-.748)*1.196;
        if(a.type==72u)loc.y+=.0023*smoothstep(2.537,2.893,t);
    }
    if(a.type>=256u){
        uint bone=a.type>>8;""")
  insert('    }else if(k==61u){\n        spec=.033;',"""    }else if(k>=74u&&k<80u){
        // Separate responses for ochre skin, hair, the two dielectric surfaces
        // of each eye, bone and dry straw. Warm scatter softens shadow edges.
        float rim=pow(1.-saturate(dot(n,-dir)),2.41);
        float west=dot(n,normalize(float3(-.31,.87,.29)));
        float side=smoothstep(-.41,.92,west);
        float3 fringe=mix(float3(.927,.164,.051),float3(.093,.563,1.),side);
        if(k==74u){
            spec=.087;expn=36.;
            glossTint=float3(1.,.752,.681);
            lampColor+=rim*(c*float3(.322,.072,.031)+fringe*.168);
            lampColor+=float3(.063,.018,.011)*saturate(c.r*1.55)*(.431+.581*(1.-horizon));
            ambient+=float3(.048,.023,.016);
        }else if(k==75u){
            spec=.093;expn=31.;
            glossTint=float3(.776,.56,.811);
            lampColor+=rim*fringe*.134;
            lampColor+=float3(.013,.003,.009)*max(0.,n.z);
        }else if(k==76u||k==77u){
            spec=k==76u?.476:.194;expn=155.;
            lampColor+=(.026+rim*.121)*mix(fringe,float3(.319,.392,.743),.781);
            ambient+=float3(.053,.064,.078);
        }else if(k==78u){
            spec=.082;expn=41.;
            c*=float3(1.04,.965,.872);
            lampColor+=rim*.21*fringe;
            glossTint=float3(1.,.841,.682);
        }else{
            spec=.079;expn=12.;
            ambient+=float3(.159,.151,.088);
            lampColor+=rim*.253*fringe;
            glossTint=float3(.926,.695,.492);
        }
    }else if(k==71u||k==72u||k==73u){
        spec=k==73u?.32:.843;expn=97.;
        glossTint=float3(.91,.818,1.);
        lampColor+=fres*float3(.127,.161,.214);
    }else if(k==61u){
        spec=.033;
        if(p.x>144.&&p.z>172.){
            float rim=pow(1.-saturate(dot(n,-dir)),2.91);
            float3 hue=mix(float3(.413,.078,.017),float3(.024,.299,.581),smoothstep(.03,.67,n.y));
            lampColor+=rim*hue*.373;
            lampColor+=.784*c*mix(float3(.36,.12,.26),float3(.052,.113,.39),horizon);
            c*=1.46;
            spec=.074;
            expn=44.;
        }
        if(abs(p.x)<2.31&&p.y<-421.1){
            float rim=pow(1.-saturate(dot(n,-dir)),3.1);
            float3 softFill=mix(float3(.347,.076,.017),float3(.052,.193,.469),smoothstep(-.31,.81,n.z));
            lampColor+=rim*softFill*.759;
            float peach=hash3i(int3(floor(p*float3(1644.,1092.,763.))));
            c*=.911+peach*.195;
            spec=.062+.224*rim;
            expn=38.;
        }""")
  insert('    }else if(k==45u){\n        float rimcloth=',"""    }else if(k==45u){
        if(abs(p.x)<2.31&&p.y<-421.1){
            float2 st=float2(92.*p.x+64.*p.y,177.*p.z);
            float weave=sin(st.y*TAU)*cos(st.x*TAU);
            float wool=hash3i(int3(floor(p*1548.)));
            c*=1.+(.069*weave+.266*(wool-.5))*(1.-smoothstep(.0011,.0036,metres));
            lampColor+=float3(.046,.037,.09)*fres;
        }
        float rimcloth=""")
  insert('    if(nearTable>.0&&clip.w>3.1)',"""    if (abs(v.eye.x)<2.&&v.eye.y < -424.48&&v.eye.y> -426.3) {
        float f=1.-smoothstep(1.42,1.94,abs(v.eye.y+424.418));
        float b=f*v.screen.x*.00271*smoothstep(3.1,33.,clip.w);
        float r=sqrt(size*size+b*b);
        intensity*=pow2(size/r);
        size=r;
    }
    if(nearTable>.0&&clip.w>3.1)""")
 if not dest.exists() or dest.read_text()!=s:
  dest.write_text(s)
 return dest
if __name__=='__main__':prepare(Path('cut.nosync/laud.metal'))


def cenote(source):
    """A soft blue bounce just inside the spring, confined to the face."""
    source=Path(source)
    code=source.read_text()
    anchor='    color=color*foggy.w+foggy.xyz;'
    assert code.count(anchor)==1
    code=code.replace(anchor,Path(__file__).with_name('azul.inc').read_text()+'\n'+anchor)
    dest=source.with_name(source.stem+'-azul.metal')
    if not dest.is_file() or code!=dest.read_text():
        dest.write_text(code)
    return dest
