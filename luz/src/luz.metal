#include <metal_stdlib>
#ifndef TRACE
#define TRACE 0
#endif
#if TRACE
#include <metal_raytracing>
#endif
using namespace metal;
constant float PI=3.14159265358979323846;
constant float TAU=6.28318530718;
constant float3 giLo=float3(-576,-360,-102),giExtent=float3(1152,1248,672);
constant float3 cloudLo=float3(-1792,-1024,-240),cloudExtent=float3(3584,3584,1664);
constant uint3 cellCount=uint3(288,256,88);
constant float3 lightLo=float3(-2016,-1120,-196);
constexpr sampler linearClamp(filter::linear,address::clamp_to_edge);
constexpr sampler cubeEdge(filter::linear,mip_filter::linear,address::clamp_to_zero);
constexpr sampler wrp(filter::linear,mip_filter::linear,address::repeat);
struct Light {float4 c,f;};
struct View {float4 eye,fwd,right,up,screen,film,air,extra,wind;Light flashes[28];};
struct Vertex {packed_float3 p;uint n;half4 col;uint type;half2 uv;};
struct Transform {float4 x,y,z,p,tint;};
struct Dot {packed_float3 p;float r;half4 c;};
struct Vary {
    float4 pos [[position]];
    half4 col;
    float3 norm;
    uint type [[flat]];
    half2 uv;
    float3 w;
    float3 local;
};
struct GBuffer {half4 c [[color(0)]];half4 n [[color(1)]];};
struct LightPoint {float4 pos [[position]];float size [[point_size]];half4 c;half3 brush;};
float pow2(float a){return a*a;}
float max3(float3 a){return max(a.x,max(a.y,a.z));}
float luma(float3 a){return dot(a,float3(.226,.7,.074));}
uint hash(uint x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
float random(uint x){return float(hash(x)>>8)*5.9604644775e-8;}
float rand2(float2 p){
    float3 x=fract(float3(p.xyx)*.1031);x+=dot(x,x.yzx+33.33);return fract((x.x+x.y)*x.z);
}
float hash3i(int3 q){return random(uint(q.x)*73856093u ^ uint(q.y)*19349663u ^ uint(q.z)*83492791u);}
float3 pointW(Transform m,float3 p){return m.p.xyz+p.x*m.x.xyz+p.y*m.y.xyz+p.z*m.z.xyz;}
float3 normalW(Transform m,uint enc){
    float3 n=float3(int(enc<<22)>>22,int(enc<<12)>>22,int(enc<<2)>>22);
    return normalize(n.x*m.x.xyz*m.x.w+n.y*m.y.xyz*m.y.w+n.z*m.z.xyz*m.z.w+1.e-10);
}
float4 project(float3 p,constant View& v){
    float3 d=p-v.eye.xyz;float z=dot(d,v.fwd.xyz);
    float2 st=float2(dot(d,v.right.xyz)/v.right.w,dot(d,v.up.xyz)/v.up.w);
    return float4(st+v.screen.zw*z,v.fwd.w,z);
}
float3 ray(float2 st,constant View& v){
    float2 nd=(st*2.-1.)*float2(1,-1)-v.screen.zw;
    return v.fwd.xyz+v.right.xyz*(nd.x*v.right.w)+v.up.xyz*(nd.y*v.up.w);
}
uint2 listRange(float3 wp,device const uint* starts){
    float3 g=(wp-lightLo)/14;
    if(any(g<0)||any(g>=float3(cellCount)))return uint2(0);
    uint3 q=uint3(g);
    uint k=q.x+cellCount.x*(q.y+cellCount.y*q.z);return uint2(starts[k],starts[k+1]);
}
float3 falloff(Light L, float d2){
    float t=saturate(1.-d2/(L.c.w*L.c.w));
    return L.f.xyz*(t*t/(1.+L.f.w*d2));
}
kernel void randomField(texture3d<half,access::write> dst [[texture(0)]],uint3 p [[thread_position_in_grid]]){
    if(any(p>=128u))return;
    float3 f=float3(p)/128.;
    float sum=0.,amp=.525;
    for(int j=0;j<5;j++){
        int n=8<<j;
        float3 u=f*float(n);int3 ip=int3(u);float3 a=fract(u);a=a*a*(3.-2.*a);
        float value=0.;
        for(int z=0;z<=1;z++)for(int y=0;y<=1;y++)for(int x=0;x<=1;x++){
            int3 b=int3(x,y,z);float3 weight=mix(1.-a,a,float3(b));
            value+=hash3i((ip+b)&(n-1))*weight.x*weight.y*weight.z;
        }
        sum+=amp*value;amp*=.51;
    }
    dst.write(half4(sum,hash3i(int3(p)),0.,0.),p);
}
// Project analytic lights into a 3 m irradiance field once at load time.
kernel void inject(device const uint* starts [[buffer(1)]],device const uint* ids [[buffer(2)]],device const Light* lights [[buffer(3)]],
    texture3d<half,access::read> solid [[texture(0)]],texture3d<half,access::write> dest [[texture(1)]],uint3 p [[thread_position_in_grid]]){
    if(any(p>=uint3(384,416,224)))return;
    float3 w=giLo+(float3(p)+.5)*3.;
    float4 wall=float4(solid.read(p));
    uint2 ends=listRange(w,starts);float3 irradiance=0.;
    for(uint j=ends.x;j<ends.y;j++){
        Light l=lights[ids[j]];float3 d=l.c.xyz-w;
        irradiance+=falloff(l,max(0.,dot(d,d)-.75));
    }
    float3 result=irradiance*mix(float3(1),wall.xyz*.62+.045,wall.w);
    dest.write(half4(half3(min(result,float3(25.))),half(wall.w)),p);
}
kernel void diffuseGI(texture3d<half,access::read> solid [[texture(0)]],texture3d<half,access::read> src [[texture(1)]],texture3d<half,access::write> out [[texture(2)]],uint3 p [[thread_position_in_grid]]){
    if(any(p>=uint3(384,416,224)))return;
    uint3 x=uint3(1,0,0),y=x.zxy,z=x.yzx;
    half4 a=src.read(p);
    half4 s=(src.read(p-x)+src.read(p+x)+src.read(p-y)+src.read(p+y)+src.read(p-z)+src.read(p+z))*(1.h/6.h);
    half4 wall=solid.read(p);
    // Some transport is reflected with the receiving material's spectrum.
    half3 transmit=mix(half3(1.h),wall.xyz*.72h+.07h,wall.w);
    out.write(half4(a.xyz*.495h+s.xyz*transmit*.505h,mix(mix(a.w,s.w,.56h),wall.w,.12h)),p);
}
// A stride is defined in space, not time. During stance the foot moves backwards
// at the same speed as its root. The other foot follows a smooth recovery arc.
float3 rig(float3 v,uint bone,float seed,float t,float3 root) {
    float u=fract(seed);
    float stride=1.189;
    float phase=u*TAU;
    bool walk=seed<1.1;
    bool warm=seed>=6.&&seed<7.;
    bool solo=seed>=4.&&seed<6.;
    bool flowers=seed<5.;
    float base=solo?u*3.7:dot(root,float3(.47,.173,.339));
    float breath=t*1.83+u*TAU;
    float shift=walk?.022*sin(phase):.007*cos(breath);
    float up=walk?-.022*cos(phase*2.):.007*sin(breath+.21);
    float sway=walk?cos(phase)*.076:.035*cos(breath*.72);
    bool listener=seed>=8.&&seed<9.;
    bool player=seed>=9.&&seed<13.;
    if(seed>=13.&&seed<15.){
        float beat=t*TAU*1.5;
        float twirl=sin(beat*.25+u*TAU);
        up=.026*pow2(sin(beat*.5+u*1.33));
        sway=.157*twirl;
        shift=.065*cos(beat*.49+u*TAU);
    }
    if(listener){
        float hit=t*TAU*1.5+u*1.08;
        float factor=smoothstep(-.375,.646,cos(.86*t+6.18*u));
        up=.038*pow2(sin(hit*.5))*(.63+factor);
        sway=.085*cos(.5*hit+u*3.)+.065*cos(.4*t+base);
        shift=.038*sin(hit*.5+u*3.);
        if(u>.736)up+=factor*.144*max(0.,sin(hit*.5+TAU*u));
    }
    if(player){
        float beat=t*TAU*1.50;
        float pulse=sin(.25*beat+u*6.21);
        up=.017*sin(beat+u*1.31);
        sway=.076*pulse+.039*cos(.502*beat+u*4.32);
        shift=.044*pulse;
        if(bone==16||bone==17||bone==18){
            float phase=beat+.17*sin(beat*.5);
            float stroke=.19*sin(phase)+.027*cos(phase*3.2);
            float3 tip=normalize(float3(.514,.694,.561))*stroke;
            float blend=bone==16?1.:bone==17?smoothstep(.0,.245,-v.y)*.47:.47+.53*smoothstep(.267,.49,-v.y);
            v+=tip*blend;
        }
        if(bone==11||bone==15){
            float tilt=(.077*sin(beat*.5)+.051)*smoothstep(1.36,1.51,v.z);
            if(seed<10.)tilt+=.184;
            if(seed>=10.&&seed<11.)tilt*=.123;
            v.xz=float2(v.x*cos(tilt)-(v.z-1.441)*sin(tilt),1.441+v.x*sin(tilt)+(v.z-1.441)*cos(tilt));
        }
    }
    if(seed>=16.&&seed<17.){
        float song=t*TAU*1.5;
        float opening=smoothstep(4.92,7.93,t);
        float lift=.21*sin(song*.125)-.32*opening-.161;
        float tilt=.143*sin(.41*t+.87);
        sway=tilt;
        shift=.032*sin(1.17*t);
        if(bone==19u){
            float stretch=smoothstep(.19,.56,-v.x*.747+(-v.y+.01)*.44);
            float2 delta=v.xz-float2(-.169,1.314);
            float a=lift*(.192+.861*stretch);
            v.xz=float2(delta.x*cos(a)-delta.y*sin(a),delta.x*sin(a)+delta.y*cos(a))+float2(-.169,1.314);
            v.y+=.048*stretch*cos(song*.25);
        }
    }
    if(bone>=1&&bone<=6){
        if(!walk)return v;
        uint side=(bone-1u)&1u;
        float a=fract(u+float(side)*.5);
        float s=float(side)*2.-1.;
        float f=saturate(2.*a-1.);
        float3 hip=float3(.081*s,0,.892);
        float3 knee=float3(.095*s,-.069,.496);
        float3 ankle=float3(.096*s,0,.122);
        float3 goal=ankle;
        goal.y+=a<=.5?(a-.25)*stride:(.25+.5*f-f*f*(3.-2.*f))*stride;
        goal.z+=.147*pow2(sin(PI*f));
        float3 newHip=hip+float3(shift,0,up);
        float3 mid=(newHip+goal)*.5;
        float3 vary=goal-newHip;
        float reach=length(vary);
        float3 joint=mid+normalize(cross(vary,float3(1,0,0)))*sqrt(max(.0001,.426*.426-.25*reach*reach));
        if(bone>=5u){
            float pitch=-.28*sin(TAU*f);
            float3 off=v-ankle;
            off.yz=float2(cos(pitch)*off.y-sin(pitch)*off.z,sin(pitch)*off.y+cos(pitch)*off.z);
            return goal+off;
        }
        float3 A=bone<=2?hip:knee,B=bone<=2?knee:ankle;
        float3 O=bone<=2?newHip:joint,D=bone<=2?joint:goal;
        float q=dot(v-A,B-A)/dot(B-A,B-A);
        return mix(O,D,q)+v-mix(A,B,q);
    }
    if(bone==12){
        float edge=1.-smoothstep(.11,1.,v.z);
        v.x+=edge*(.024*cos(phase+.94)+.023*sin(breath+v.y*6.21));
        v.y+=edge*(.045*sin(breath+v.x*7.)+(walk?.091*sin(phase+v.x*3.+1.):0.));
        v.z+=edge*(.014*sin(v.x*4.2+breath));
    }
    if(bone==11||bone==15){
        float yaw=.193*sin(.811*t+u*2.81+base)+.074*cos(1.267*t+base*.771);
        float nod=.075*sin(t*1.92+base*1.192)+.017*cos(breath*2.);
        if(warm){
            float glance=smoothstep(-.21,.82,cos(t*1.016+u*TAU));
            yaw+=.413*glance*(u>.319?-1.:1.);
            nod+=.176-.204*glance;
            if(bone==15){
                float blink=1.-smoothstep(.001,.029,abs(fract(t*.437+u*1.4)-.5));
                v.z=1.607+(v.z-1.607)*(.87-.858*blink);
            }
        }
        if(solo){
            // The two riders turn towards one another. Eyelids close on their
            // own beats and the guitarist dips his head towards his left hand.
            float phrase=cos(t*1.48+.961);
            float listen=smoothstep(-.811,.537,phrase);
            float nodTime=sin(t*TAU*1.5+1.04);
            yaw=flowers?.148+.732*listen+.056*sin(t*2.54):.314-1.072*listen+.053*sin(t*2.11);
            nod=flowers?-.103*listen+.071+.031*cos(t*2.18):.18-.193*listen+.052*nodTime;
            if(bone==15u){
                float blink=1.-smoothstep(.001,.027,abs(fract(t*.267+u*1.096)-.5));
                v.z=1.607+(v.z-1.607)*(.854-.843*blink);
                v.y+=blink*.016;
                if(v.y<-.166)v.x+=.0047*listen*(flowers?1.:-1.);
            }
        }
        if(seed>=16.&&seed<17.){
            yaw=.138*sin(t*.856+.32);
            nod=-.218-.082*cos(1.473*t)-.064*sin(t*2.951);
            if(bone==15u)v.z=1.607+(v.z-1.607)*(.867-.82*smoothstep(5.32,6.8,t));
        }
        if(seed>=15.&&seed<16.){
            nod=.141+.104*sin(t*1.73)-.713*smoothstep(1.253,2.941,t);
            yaw=.076+.173*sin(t*1.091);
        }
        v.xy=float2(v.x*cos(yaw)-v.y*sin(yaw),v.x*sin(yaw)+v.y*cos(yaw));
        v.z-=1.455;
        v.yz=float2(v.y*cos(nod)-v.z*sin(nod),v.y*sin(nod)+v.z*cos(nod));
        v.z+=1.455;
    }
    if(bone==14) {
        // Brush five strings from the elbow with an accented downbeat.
        float s=t*TAU*3.;
        float a=.189*sin(s)+.044*sin(s*2.+1.2)+.021*sin(.5*s);
        float2 rel=v.xz-float2(-.304,1.167);
        v.xz=float2(-.304,1.167)+float2(rel.x*cos(a)-rel.y*sin(a),rel.x*sin(a)+rel.y*cos(a));
        v.y+=.006*smoothstep(.0,.23,rel.x)*sin(s+.57);
    }
    if(bone==7||bone==8){
        float sign=bone==7?1.:-1.;
        float swing=walk?cos(phase)*.435*sign:.048*sin(breath*1.37)*sign-.054;
        if(seed>=13.&&seed<15.){
            float beat=t*TAU*1.5;
            swing=seed>=14.?-.752-.517*sign+.141*cos(beat*.25+u*TAU):-.304-.216*cos(beat*.25+u*TAU);
            v.x-=sign*(seed>=14.?.128:.236)*(1.-smoothstep(.74,1.317,v.z));
        }
        if(listener){
            float hit=t*TAU*1.5+u*2.32;
            float raise=smoothstep(-.361,.602,cos(.861*t+6.21*u));
            if(u>.296&&u<.726){
                float lift=(.5+.5*sin(hit))*.18;
                float bend=-1.563-lift;
                float2 elbow=float2(0.,1.012);
                float2 q=v.yz-elbow;
                float amount=1.-smoothstep(.813,1.132,v.z);float a=bend*(1.-smoothstep(.932,1.05,v.z));
                v.yz=elbow+float2(q.x*cos(a)-q.y*sin(a),q.x*sin(a)+q.y*cos(a));

                v.x+=sign*.193*(.5+.5*cos(hit))*amount;
                swing=-.77-.193*cos(hit*1.03);
            }else if(u>.726||(u>.091&&bone==8)){
                swing=-.12-raise*(2.47+.332*cos(hit*.67));
                v.x-=sign*.096*(1.-smoothstep(.679,1.311,v.z))*raise;
            }
        }
        if(((seed>=2.&&seed<3.)||(seed>=15.&&seed<16.))&&bone==7&&u>.32){
            float localTime=t*2.31+base*7.71;
            float wave=smoothstep(-.81,.832,cos(.77*localTime));
            float upper=(-.203+.21*cos(localTime+.42))*wave;
            float lower=-(1.031+.697*cos(1.21*localTime))*wave;
            float2 p=v.yz-float2(0.,1.012);
            float bend=smoothstep(-.04,.04,-p.y-.21*p.x);
            float x=lower*bend;
            v.yz=float2(0.,1.012)+float2(p.x*cos(x)-p.y*sin(x),p.x*sin(x)+p.y*cos(x));
            swing+=upper;
        }
        if(warm){
            float localTime=t*1.32+u*8.71+2.61*sign;
            float f=.093*cos(localTime*1.43)+.061*sin(localTime*2.4);
            float upper=-.52+f,lower=-.901+.076*sin(localTime);
            if(u>.15&&u<.25){upper=-.21;lower=-1.86+.153*sin(localTime);}
            if(u>.47){upper=-.12+f*.42;lower=-.52;}
            float2 p=v.yz-float2(0.,1.012);
            float bend=smoothstep(-.04,.04,-p.y-.21*p.x);
            float x=lower*bend;
            v.yz=float2(0.,1.012)+float2(p.x*cos(x)-p.y*sin(x),p.x*sin(x)+p.y*cos(x));
            swing=upper;
        }
        v.z-=1.314;
        v.yz=float2(v.y*cos(swing)-v.z*sin(swing),v.y*sin(swing)+v.z*cos(swing));
        v.z+=1.314;
    }
    if(solo){
        sway=.054*sin(t*2.136+u*2.1)+.023*sin(t*1.12);
        float lean=smoothstep(.72,1.67,v.z);
        v.x+=lean*(flowers?.053:-.043)*(.64+.36*cos(t*1.48+.96));
        v.y-=lean*(.018+.037*cos(t*2.1));
    }
    if(warm){
        float a=(.156+.037*cos(t*2.324+phase))*smoothstep(.77,1.26,v.z);
        if(u>.17&&u<.25)a*=.204;
        float2 q=v.yz-float2(0.,.917);
        v.yz=float2(0.,.917)+float2(q.x*cos(a)-q.y*sin(a),q.x*sin(a)+q.y*cos(a));
    }
    float a=sway*smoothstep(.82,1.38,v.z);
    v.xy=float2(v.x*cos(a)-v.y*sin(a),v.x*sin(a)+v.y*cos(a));
    return v+float3(shift,0,up);
}

// The leading edge has a shoulder, an elbow and a wrist. The lag
// increases at each joint and again towards the trailing vane.
float2 wing2(float2 p,float a){float x=sin(a),y=cos(a);return float2(y*p.x-x*p.y,x*p.x+y*p.y);}
float3 spirit(float3 p,uint bone,float time,float seed){
    float t=time+20.9125;
    float b=2.828*t+.27*sin(1.461*t)+.371;
    // The cat tracks the bend independently of the fast wing cadence.
    // The long tail carries the same weight shift with a travelling delay.
    float slow=1.216*t+.061*sin(1.71*t);
    if(bone==20u){
        float3 o=float3(0.,1.482,.146);
        float c=smoothstep(1.21,1.772,p.y);
        // First watch the route. Pick up the passing lens for the last
        // half second, then look down the flight path again on the glide.
        // These bearings include the climb and bank of the moving body.
        float watch=smoothstep(-2.02,-1.593,t)*(1.-smoothstep(-1.073,-.328,t));
        float u=clamp(t+1.56,-.47,.50);
        float pitch=mix(-.05+.022*sin(slow+.375),-.08464+u*(.18610+.27121*u),watch);
        float roll=mix(.068*sin(slow+.17),-.031+.043*u,watch);
        float yaw=mix(-.057*cos(slow+1.619),-.29387+u*(-.46479+.00766*u),watch);
        p-=o;
        p.yz=wing2(p.yz,c*pitch);
        p.xz=wing2(p.xz,c*roll);
        p.xy=wing2(p.xy,c*yaw);
        return p+o;
    }
    if(bone<=24u){
        bool front=bone<23u;
        float side=bone%2u==0u?1.:-1.;
        float2 pivot=front?float2(1.087,.201):float2(-1.886,.059);
        float c=front?1.-smoothstep(-.591,.21,p.z):1.-smoothstep(-2.544,-1.627,p.y);
        float lead=slow+side*1.295+(front?.384:-.843);
        float d=(.175+.825*c)*(.173*cos(lead)+(front?.049:-.035));
        float2 x=p.yz;
        float2 joint=front?float2(.821,-.793):float2(-3.252,-.472);
        float f=front?1.-smoothstep(-1.121,-.637,p.z):1.-smoothstep(-3.591,-3.202,p.y);
        x=joint+wing2(x-joint,f*(.122*sin(lead-.671)-.024));
        p.yz=pivot+wing2(x-pivot,d);
        p.x+=side*c*(.042+.097*sin(lead+.226));
        return p;
    }
    if(bone==25u){
        // The length of this travelling curve is independent of the phase.
        // Transport the cross section by the shortest rotation from -Y to
        // the tangent, so the eyespots roll with the tail and keep their size.
        p-=float3(0.,-2.093,.213);
        float u=-p.y/5.21525;
        float phase=slow+.530-4.527*u;
        float2 drift=float2(sin(phase),-cos(phase));
        float2 rate=.92*u*(2.*drift+4.527*u*float2(drift.y,-drift.x));
        float3 tangent=normalize(float3(rate.x,-5.21525,rate.y));
        float follow=dot(tangent.xz,p.xz);
        p.xz+=.92*u*u*drift-tangent.xz*(follow/(1.-tangent.y));
        p.y+=follow;
        p.yz=wing2(p.yz,.123+.118*sin(slow-.475));
        p.xy=wing2(p.xy,.072*cos(slow-.237));
        return p+float3(0.,-2.093,.213);
    }
    if(bone==26u){
        // The elbow takes the load first. The wrist then fans open as
        // the primary feathers straighten. Their edges lag the leading spar.
        float h=sign(p.x);
        float2 x=float2(abs(p.x),p.z);
        float c=smoothstep(.236,.876,x.x);
        float k=smoothstep(1.972,3.34,x.x);
        float r=smoothstep(4.182,5.776,x.x);
        float lag=saturate((.917-p.y)*.348);
        float bend=smoothstep(5.473,8.832,x.x);
        float ph=b+.036*h;
        float recover=.5+.5*cos(ph-.294);
        float a=c*(.134+.42*sin(ph-.287)+.072*cos(2.*ph+.069));
        float arm=.361*sin(ph-.967)-.067-.156*recover;
        float hand=.364*sin(ph-1.487)-.181*sin(ph-.634)+.072*cos(2.*ph-.057);
        float edge=c*(.448*lag*sin(ph-1.14-.154*x.x)+.137*bend*sin(ph-1.91));
        float2 wrist=float2(5.023,.771),elbow=float2(2.677,.959),shoulder=float2(.621,.598);
        float2 fan=wing2(float2(x.x-wrist.x,p.y-.642),-.168*recover*r);
        float2 beat=float2(wrist.x+fan.x,x.y+edge);
        beat=wrist+wing2(beat-wrist,r*hand);
        beat=elbow+wing2(beat-elbow,k*arm);
        beat=shoulder+wing2(beat-shoulder,a);
        float sweep=.642+fan.y-r*(.089+.342*recover)-.128*k*sin(ph);
        // Hold a dihedral glide with the outer fingers raised as the camera
        // comes around the back. Interpolate a fully articulated rest pose.
        float2 sail=wrist+wing2(x-wrist,r*.238);
        sail=elbow+wing2(sail-elbow,-.131*k);
        sail=shoulder+wing2(sail-shoulder,.111*c);
        float glide=.969*smoothstep(.263,.891,sin(.876*t+.249));
        float3 fly=float3(h*beat.x,sweep,beat.y);
        return mix(fly,float3(h*sail.x,p.y-.13*r,sail.y+.111*bend),glide);
    }
    float h=sign(p.x);
    float2 x=float2(abs(p.x),p.z);
    float c=smoothstep(0.,.521,x.x);
    float lift=1.-.669*smoothstep(.741,.99,sin(.822*t));
    if(bone==27u){
        b=t*(10.977+.492*seed)+3.14*seed;lift=.877;
    }
    float w=c*lift;
    float amp=bone==27u?1.392:1.;
    float fold=sin(b-.327);
    float feather=.036*sin(2.28*x.x+b*1.46)+.17*(p.y-.5)*sin(b-.742-.274*x.x);
    float a=w*amp*(.107+.478*fold+.091*cos(b*2.))+.043;
    float arm=.538*amp*w*(sin(b-.85)+.47)-.299;
    float hand=w*amp*(.273*sin(b-1.46)+.271*cos(b*.991)-.047);
    float r=smoothstep(4.43,5.79,x.x);
    float k=smoothstep(2.162,3.57,x.x);
    float2 wrist=float2(4.997,.507),elbow=float2(2.792,.934),shoulder=float2(.621,.568);
    x=wrist+wing2(x-wrist,r*hand);
    x=elbow+wing2(x-elbow,k*arm);
    x=shoulder+wing2(x-shoulder,a);
    p.z=x.y+feather*r*.793;
    p.y-=r*(.23+.31*sin(b-1.98))+.17*k*sin(b);
    p.x=x.x*h;
    return p;
}


// The two exposures live on the same slightly curved cotton surface.
// Noise stays on the emulsion. Individual grains that leave it travel in world space.
float paperFront(float2 uv){
    float a=uv.y+sin(26.6*uv.x+8.44*uv.y)*.069;
    float b=sin(74.*uv.x+42.*uv.y+.14)*cos(119.*uv.y+43.8*uv.x);
    float q=hash3i(int3(int2(floor(uv*float2(438.,321.))),3));
    return .78*(.977-uv.x)+.52*uv.y+.065*sin(11.*a-5.3*uv.x)+.053*b+.116*(q-.5);
}
float paperTime(float t){
    return smoothstep(1.13,3.53,t)*1.164-1.164*smoothstep(8.406,10.159,t)-.133;
}
vertex Vary shape(uint vid [[vertex_id]],uint iid [[instance_id]],constant View& v [[buffer(0)]],
    device const Vertex* verts [[buffer(1)]],device const Transform* poses [[buffer(2)]]){
    Vertex a=verts[vid];Transform m=poses[iid];float3 loc=float3(a.p);
    float3 n=normalW(m,a.n);
    float t=v.eye.w;
    bool shadowCat=m.p.w< -22.14 && m.p.w> -27.41 && length(m.p.xyz-float3(-100.,244.,4.4))<9.;
    if(a.type>=256u){
        uint bone=a.type>>8;
        if(bone>=20u){
            float3 u=float3(int(a.n<<22)>>22,int(a.n<<12)>>22,int(a.n<<2)>>22);
            float3 tangent=normalize(cross(u,abs(u.z)>426.?float3(0.,1.,0.):float3(0.,0.,1.))+1.e-8);
            float3 crossT=cross(normalize(u+1.e-8),tangent);
            float clockTime=shadowCat?m.p.w:t;
            float3 A=spirit(loc+tangent*.006,bone,clockTime,shadowCat?0.:m.p.w);
            float3 B=spirit(loc+crossT*.006,bone,clockTime,shadowCat?0.:m.p.w);
            loc=spirit(loc,bone,clockTime,shadowCat?0.:m.p.w);
            float3 norm=cross(A-loc,B-loc);
            n=normalize(norm.x*m.x.xyz*m.x.w+norm.y*m.y.xyz*m.y.w+norm.z*m.z.xyz*m.z.w+1.e-11);
        }else loc=rig(loc,bone,m.p.w,t,m.p.xyz);
        a.type=a.type&255u;
    }
    float3 p=pointW(m,loc);
    if(a.type==8u||a.type==12u||a.type==16u){
        float edge=pow2(1.-float(a.uv.y));
        p+=n*(edge*(.060*sin(3.*p.x+4.*p.y+t*2.1)+.039*cos(7.*p.z+1.62*t+p.y)));
    }
    if(a.type==10u||a.type==23u){
        float angle=t*2.3+p.y*.44+sin(p.x*3.+p.y*.11);
        p.z+=.026*sin(angle)+.021*sin(p.x*2.46+p.y*2.21+t*1.65);
    }
    if(a.type==62u&&abs(m.p.x+.084)<.007&&abs(m.p.y+429.041)<.04){
        float h=(.00033+.00138*float(a.uv.y))*smoothstep(.012,.064,length(loc));
        float wind=sin(8.*loc.x+11.*loc.y+1.893*t)+.446*sin(41.*loc.z+t*2.61);
        p+=h*float3(wind,-.314*wind,.293*sin(26.*loc.x+2.4*t));
    }
    if(a.type==29u){
        float phase=dot(m.p.xyz+float3(a.p.xy,0),float3(7.16,17.72,1.7));
        float h=float(a.uv.y);
        p+=h*float3(.024*sin(phase+t*9.),.027*cos(phase+t*7.),.067*sin(phase*5.+t*11.));
    }
    if(a.type==33u){
        float h=saturate((p.z+8.59)*3.);
        float si=dot(m.p.xyz,float3(1.91,3.14,.965));
        p.x+=.0045*h*sin(16.*t+si);
        p.z+=.008*cos(12.77*t+.64*si)*min(.83,h);
    }
    if(a.type==30u){
        float f=dot(floor(p*4.),float3(.472,.48,.817));
        p.xy+=.11*float2(cos(t+f),sin(.92*t+f));
        p.z+=.007*sin(f+t*3.44);
    }
    if(a.type==24u){
        float seed=dot(m.p.xyz+p,float3(4.73,2.91,1.21));
        float reach=float(a.uv.y);
        p+=reach*float3(.089*sin(seed+t*7.),.073*cos(seed*1.4+t*5.),.116*sin(t*4.3+seed*4.));
    }
    if(a.type==11u&&abs(m.p.x)<4.31&&m.p.y< -419.&&m.p.y>-433.){
        p.x+=4.477*sign(m.p.x+.01);
    }
    if(a.type==11u){
        float phase=dot(m.p.xyz,float3(1.34,2.136,1.27))+m.p.w*6.2+dot(float3(a.p),float3(.9,1.37,1.29));
        p.x+=.19*cos(phase*1.84+t*1.3);
        p.z+=.064*sin(t*1.78+phase*2.4);
        p+=float3(.22*sin(phase+t*1.87),.26*cos(phase+1.27*t),.19*sin(phase+2.15*t));
    }
    half4 col=a.col;col.xyz*=half3(mix(m.tint.xyz,float3(1),min(float(col.w)*1.2,1.)));
    col.w*=half(m.tint.w);
    if(a.type==80u && t>.998 && t<10.31){
        float2 uv=float2(a.uv.x,(loc.z-.1831)/.22356+.5);
        float empty=float(a.uv.y);
        float l=pow(saturate((empty-.027)*1.104),1.392);
        float3 clean=mix(float3(.019,.009,.018),float3(.958,.781,.559),l);
        clean=mix(clean,empty*empty*float3(1.09,.91,.87),.29)+float3(.011,.008,.006);
        float m=paperTime(t)-paperFront(uv);
        float weight=smoothstep(.332,.442,uv.x)*(1.-smoothstep(.483,.498,max(abs(uv.x-.5),abs(uv.y-.5))));
        float diff=smoothstep(.049,.288,length(float3(col.xyz)-clean))*weight;
        float dust=1.-smoothstep(.009,.038,abs(m));
        dust*=diff*(.234+1.242*hash3i(int3(int2(floor(uv*float2(142.,116.))),20)));
        float3 tint=mix(float3(col.xyz),clean,weight*smoothstep(-.029,.019,m));
        col.xyz=half3(mix(tint,float3(1.,.284,.031),saturate(1.54*dust)));
        col.w+=half(dust*4.34);
    }
    bool airCat=t>=-24.1 && t< -23.33 && v.eye.z>250. && length(m.x.xyz)>.79 && a.type>=58u && a.type<=60u;
    Vary s;s.pos=project(p,v);s.col=col;s.norm=n;s.type=a.type+((airCat||shadowCat)?256u:0u);s.uv=a.uv;s.w=p;s.local=loc;
    return s;
}
fragment GBuffer surfaces(Vary s [[stage_in]]){
    half4 c=s.col;uint k=s.type&255u;
    float3 p=s.w;
    if(k==12u){
        float2 xy=float2(s.uv)*2.-1.;
        float2 q=abs(xy);
        float a=atan2(xy.y,xy.x),r=length(xy);
        bool flower=abs(r-.36-.13*cos(6.*a))<.088||r<.11;
        bool lace=length(fract(float2(s.uv)*float2(9.,7.))-.5)<.222;
        if((q.y>.69||q.x>.72)&&lace)discard_fragment();
        if(flower||q.y>.932+.064*cos(17.*q.x)||(q.x>.38&&q.x<.69&&q.y>.28&&q.y<.62&&lace))discard_fragment();
    }
    if(k==22u){
        float2 uv=float2(s.uv);
        float fade=smoothstep(.13,.958,uv.y);
        float h=hash3i(int3(floor(s.w*10.7)));
        if(h<fade*.91+.029)discard_fragment();
        c.rgb*=half(.71+.54*h);
    }
    if(k==10u){
        float2 d=float2(s.uv)*2.-1.;
        if(dot(d,d)>.96+.12*sin(d.x*9.+d.y))discard_fragment();
    }
    if(k==4u){
        half2 q=abs(s.uv-.5h)*2.h;
        c.xyz*=half(1.03h-.43h*max(q.y,q.x)*max(q.y,q.x));
    }
    // Riveted sheet metal carries baked enamel, oxidised near panel seams.
    if(k==31u||k==32u||k==34u){
        float3 v=s.local;
        float2 st=k==32u?float2(length(v.xy-float2(-.515,-.018)),v.z):v.xz;
        if(k==31u)st=float2(s.uv)*float2(4.,1.2);
        if(k==34u)st+=float2(v.y*.5,v.z*.196);
        float pitch=k==32u?170.:k==34u?313.:112.;
        float2 u=st*pitch;
        float fade=1.-smoothstep(.18,1.3,length(fwidth(u)));
        float stripe=cos(TAU*u.x)*sin(TAU*u.y)*.15;
        if(k==32u)stripe=.124*sin(TAU*u.x)+.081*sin(38.*atan2(v.x+.515,v.y+.018));
        float random=hash3i(int3(floor(v*(k==34u?581.:313.))));
        c.rgb*=half(1.+fade*((k==34u?.257:.44)*(random-.5)+(k==34u?.074:.583)*stripe));
    }
    if(k==26u||k==27u||k==28u){
        float2 uv=float2(s.uv);
        float2 q=k==27u?uv.yx:uv;
        float2 dd=fwidth(q);
        float fine=1.-smoothstep(.009,.088,dd.y);
        float3 w=s.local;
        float phase=dot(floor(float3(c.rgb)*31.),float3(33.636,17.82,9.56));
        float2 knot=q-float2(.42+.231*sin(phase),.46+.29*cos(phase));
        knot.x*=6.8;
        float klen=length(knot);
        float edge=min(q.y,1.-q.y);
        float gr=q.y+sin(q.x*7.12+phase)*.06+.016*cos(17.331*q.x+phase)+.182*exp(-klen*6.)*sin(phase);
        float soft=sin(gr*21.+phase)*.073+.076*sin(gr*41.72+phase*.217);
        float fiber=rand2(floor(float2(q.x*7.,gr*138.+phase)));
        float grain=rand2(floor(float2(q.x*68.,gr*213.+phase)));
        float ring=.084*cos(klen*85.3)*exp(-klen*2.78);
        float dark=1.-smoothstep(.012,.068,klen);
        float cracked=smoothstep(.683,.989,.54*fiber+.46*grain);
        float up=(.053+.867*max(0.,1.-45.*edge));
        c.rgb*=half(1.054+fine*(ring-.61*dark+.268*(fiber-.5)+.47*(grain-.5)-.44*cracked-up*.32)+soft*(1.-smoothstep(.05,.27,dd.y)));
    }
    if(k==25u){
        float3 local=s.local;
        float2 edge=min(float2(s.uv),1.-float2(s.uv));
        float seam=1.-smoothstep(.0,.065,min(edge.x,edge.y));
        float f=hash3i(int3(floor(local*float3(163,163,95))));
        float pitting=hash3i(int3(floor(local*42.)));
        float weather=hash3i(int3(floor(local*float3(94,94,2.7))));
        float aa=1.-smoothstep(.005,.067,length(fwidth(local)));
        float erosion=(.55*f+.33*pitting+weather*.12+.19*seam);
        half3 oil=half3(.082h,.021h,.019h);
        c.rgb*=half(1.05-.17*seam+.21*(weather-.5)*aa+.44*(f-.5)*aa);
        c.rgb=mix(c.rgb,oil,half(aa*smoothstep(.784,.939,erosion)));
    }
    if(k==62u||k==65u){
        float2 uv=float2(s.uv);
        float w=rand2(floor(float2(uv.x*231.+.48*cos(uv.y*6.78),uv.y*5.1)));
        float ridge=rand2(floor(float2(uv.x*69.+.94*sin(uv.y*5.44),uv.y*9.17)));
        float fibre=.895+.167*ridge+.283*(w-.5);
        c.rgb*=half(mix(fibre,1.,smoothstep(.017,.064,length(fwidth(uv)))));
    }
    if(k==58u){
        // Tangled fibres embedded in coat UVs. Fade to the base pigment
        // before a single moving hair can flicker across adjacent frames.
        float2 uv=float2(s.uv);
        float2 dx=fwidth(uv);
        float wave=sin(13.7*uv.x+4.15*uv.y)+.28*cos(65.*uv.x+17.*uv.y);
        float2 strand=float2(1271.*uv.x+6.29*wave,29.63*uv.y+3.97*wave);
        float2 cell=floor(strand);
        float t=fract(strand.y);
        float fibre=mix(rand2(cell),rand2(cell+float2(0.,1.)),t*t*(3.-2.*t));
        float clump=rand2(floor(float2(376.*uv.x+1.63*wave,16.37*uv.y+wave)));
        float filtered=(.56*(fibre-.5)*(1.-smoothstep(.00053,.0037,dx.x))
                      +.214*(clump-.5)*(1.-smoothstep(.00083,.0092,dx.x)));
        c.rgb*=half(1.+filtered*(1.-smoothstep(.012,.041,dx.y)));
    }
    if(k==59u){
        // The barbs radiate from each rachis. Both scales of detail move
        // with the actual feather and vanish gradually at grazing angles.
        float2 uv=float2(s.uv);
        float d=abs(2.*uv.x-1.);
        float rib=uv.y-.164*d+.054*d*d;
        float aa=fwidth(rib);
        float fine=rand2(float2(floor(rib*131.),floor(uv.x*2.)));
        float coarse=rand2(float2(floor(rib*19.),floor(uv.x*2.+.06)));
        float whorl=(.47*(fine-.5)*(1.-smoothstep(.0029,.019,aa))
                   +.294*(coarse-.5)*(1.-smoothstep(.009,.075,aa)));
        float shaft=(1.-smoothstep(.0,.043+.16*fwidth(d),d))*(1.-smoothstep(.14,.57,fwidth(d)));
        float edge=smoothstep(.631,1.,d)*(1.-smoothstep(.18,.65,fwidth(d)));
        c.rgb*=half(1.+whorl+.31*shaft-.259*edge);
    }
    GBuffer g;g.c=c;g.n=half4(half3(s.norm),half(k+(s.type&256u)));return g;
}
float getNoise(texture3d<half> noise,float3 uv,float mip=0){return float(noise.sample(wrp,uv,level(mip)).x);}
float3 sky(float3 dir,constant View& v,texture3d<half> noise){
    float elev=dir.z;
    float a=getNoise(noise,dir*.82+float3(.2,.02,0)+v.eye.w*.00012);
    float b=getNoise(noise,dir*1.81+float3(.45,.18,.2));
    float3 c=mix(float3(.075,.057,.185),float3(.009,.007,.031),smoothstep(.05,.8,elev));
    float w=smoothstep(.37,.82,a+.36*(b-.5));
    c+=mix(float3(.019,.018,.039),float3(.077,.132,.33),w)*(1.1-.86*smoothstep(0.,1.,elev));
    c+=float3(.135,.061,.16)*pow2(saturate((a-.52)*3.1));
    float3 moon=normalize(float3(-.38,.94,.42));
    float dis=distance(moon,dir);
    c+=(float3(.37,.68,1.1)*exp(-dis*5.)+float3(.42,.57,.85)*exp(-dis*19.))*(1.-w*.43);
    float3 g=dir*420.;int3 cell=int3(floor(g));
    float r=hash3i(cell);float d=length(fract(g)-.5);
    c+=float3(.8,.9,1.)*saturate((r-.962)*26.)*exp(-d*d*37.)*smoothstep(.06,.44,elev);
    return c;
}
// Near-quadratic view-space depth slicing for accumulated in-scatter and opacity.
float fogZ(float u){return 1800.*u*u*u;}
float fogCoord(float z){return pow(saturate(z/1800.),1./3.);}
float4 fogSample(texture3d<half> fog,float2 uv,float z){
    float w=fogCoord(z);w=clamp(w-.5/float(fog.get_depth()),.5/float(fog.get_depth()),1.);
    return float4(fog.sample(linearClamp,float3(uv,w),level(0)));
}
float shallows(float3 p){
    float radial=length((p.xy-float2(-272.,-23.))*float2(1.,.842));
    return (1.-smoothstep(32.,88.,radial))*(1.-smoothstep(1.,30.,p.z));
}
kernel void atmosphere(constant View& v [[buffer(0)]],texture3d<half> field [[texture(0)]],texture3d<half> mist [[texture(1)]],
    texture3d<half> noise [[texture(2)]],texture3d<half,access::write> output [[texture(3)]],uint2 p [[thread_position_in_grid]]){
    uint2 wh=uint2(output.get_width(),output.get_height());if(any(p>=wh))return;
    uint N=output.get_depth();
    float2 uv=(float2(p)+.5)/float2(wh);
    float3 rd=ray(uv,v);float rayLen=length(rd);float3 dir=rd/rayLen;
    float3 acc=0.;float trans=1.;float last=0.;
    float t=v.eye.w;float3 drift=float3(t*.73,-t*.25,t*.12);
    float3 base=mix(float3(.014,.019,.061),float3(.029,.055,.167),smoothstep(-.25,.39,dir.z));
    float phase=pow(saturate(dot(dir,normalize(float3(-.69,.88,.48)))),11.);
    for(uint i=0;i<N;i++){
        float pos=fogZ(float(i+1)/float(N));float z=(pos+last)*.5;
        float3 q=v.eye.xyz+rd*z;
        float3 guv=(q-giLo)/giExtent;
        float3 buv=(q-cloudLo)/cloudExtent;
        float ds=(pos-last)*rayLen;
        float mip=clamp(log2(.12*ds),0.,3.);
        float4 light=float4(field.sample(cubeEdge,guv,level(1.42+mip*.48)));
        float3 glow=float3(mist.sample(cubeEdge,buv,level(.05+mip*.44)).rgb);
        float n=getNoise(noise,(q+drift)*float3(.00137,.00147,.0026),mip*.33);
        float n2=getNoise(noise,(q+1.7*drift)*float3(.0037,.0041,.0065),mip*.58);
        float f=saturate((n-.345)*2.81+(n2-.5)*1.23);
        float low=1.-smoothstep(-25.,115.,q.z+100.*(n2-.5));
        float density=(.000095+.00147*f*f+.00119*low+.00256*smoothstep(201.,676.,z))*v.air.x;
        float3 tint=base*(.24+1.26*f*f)+phase*float3(.048,.085,.224);
        tint+=float3(.018,.021,.066)*smoothstep(.52,.77,n2);
        tint*=1.-.6*light.a;
        tint+=glow*float3(.54,.74,.69)*(.72+f*.97);
        float3 illuminated=light.rgb*float3(1.02,.91,1.08);
        // Cold and warm wisps are correlated on the scale of a couple of floors.
        float upland=smoothstep(37.,103.,q.z)*smoothstep(-191.,-35.,q.y);
        if(upland>0.&&z>11.){
            float turns=getNoise(noise,(q-drift*.51)*float3(.006271,.005271,.009217),.517*mip);
            float band=smoothstep(.289,.724,.84*turns+(.238*n2)+.09*(f-.58));
            float smoke=upland*(.397+.836*band);
            float form=1.+upland*(1.4*band-.77);
            density*=mix(1.,form,smoothstep(11.,136.,z)*.854);
            tint*=mix(float3(1.),float3(.742,.906,1.112),min(1.,smoke));
            tint+=upland*smoothstep(.617,.761,turns)*float3(.015,.038,.132);
            illuminated*=mix(1.,.16+1.723*band,upland);
        }
        float floral=1.-smoothstep(-216.,-73.,q.y);
        illuminated*=1.-floral*.78;
        // Cool eddies between the river and the first row of houses.
        if(q.y<109.&&q.y> -544.&&q.z>6.&&q.z<386.&&abs(q.x)<536.){
            float swirl=getNoise(noise,(q-drift*.71)*float3(.00321,.00248,.00743),mip*.384);
            float h=64.+10.*(swirl-.516);
            float width=1.-smoothstep(217.,526.,abs(q.x));
            float lane=(1.-smoothstep(-118.,3.,q.y))*smoothstep(-523.,-384.,q.y);
            float rim=exp(-pow2((q.z-h)*.052))*(1.-smoothstep(36.,104.,abs(q.y+376.)));
            float veil=(saturate((swirl+.381*n2-.461)*2.174));
            float low=smoothstep(3.,45.,q.z)*(1.-smoothstep(66.,131.,q.z));
            float blue=width*lane*low*exp(-pow2((q.y+267.)*.0097));
            float high=smoothstep(103.,212.,q.z)*(1.-smoothstep(272.,381.,q.z));
            float band=high*width*exp(-pow2((q.y+29.)*.00936));
            float smoke=(.00138*blue+.00198*rim+.000622*band)*(.147+.941*veil)*v.air.x;
            float3 tone=mix(float3(.069,.124,.487),float3(.052,.126,.46),swirl);
            tone+=float3(.082,.015,.096)*smoothstep(.53,.68,n);
            tone=mix(tone,float3(.094,.069,.208),band);
            tint=(tint*density+tone*smoke)/(density+smoke+.0000001);
            density+=smoke;
            float reach=width*exp(-pow2((q.y+18.)*.0062))*smoothstep(34.,87.,q.z)*(1.-smoothstep(222.,385.,q.z));
            tint+=reach*(.012+.13*veil)*float3(.047,.224,.872);
            illuminated*=1.-.246*reach;
        }
        if(q.y< -109.){
            float rim=(1.-smoothstep(-290.,-111.,q.y))*smoothstep(14.,173.,abs(q.x));
            float ground=exp(-pow2((q.z+12.-18.*(n2-.33))*.036));
            float eddy=smoothstep(.351,.732,n-.143+f*.223+.36*(n2-.42));
            float vapor=ground*rim*(.0004+.00316*eddy)*v.air.x;
            float3 color=mix(float3(.029,.014,.059),float3(.089,.043,.133),n)+glow*float3(.333,.254,.619);
            tint=(tint*density+vapor*color)/max(.0000001,density+vapor);density+=vapor;
            float costera=smoothstep(88.,225.,abs(q.x))*(1.-smoothstep(-341.,-132.,q.y))*smoothstep(-6.,90.,q.z);
            tint+=float3(.041,.044,.173)*costera*(.283+.94*f);
        }
        float hollow=shallows(q);
        if(hollow>.0001){
            float gust=getNoise(noise,(q+drift*.46)*float3(.009,.008,.021),mip*.22);
            float volume=hollow*(.011+.081*gust*gust)*v.air.x;
            float vein=saturate((q.z+13.75)*.091);
            float flare=saturate((q.y+30.)*.026);
            float3 cold=mix(float3(.008,.012,.029),float3(.03,.052,.205),vein);
            cold+=float3(.017,.027,.157)*flare*vein*(.37+gust*1.5);
            float3 rel=(q-float3(-273.,7.,-2.7))*float3(.092,.083,.125);
            float shaft=exp(-dot(rel,rel)*.61);
            cold=cold*(.48+.78*gust)+glow*.031;
            cold+=float3(.071,.132,.527)*shaft*(.36+.83*gust);
            cold+=float3(.051,.072,.167)*pow2(max(0.,gust-.38));
            tint=(tint*density+cold*volume)/(volume+density+.0000001);
            density+=volume;
            illuminated*=1.-hollow*.54;
        }
        float3 delta=q-float3(-88.,181.,-5.01);
        float radius=length(delta.xy);
        if(radius<138.&&abs(delta.z-116.)<188.){
            float clear=(1.-smoothstep(50.,134.,radius))*(1.-smoothstep(36.,154.,delta.z));
            illuminated*=1.-clear*.862;
            tint=mix(tint,float3(.036,.037,.111),clear*.781);
            density*=1.-clear*.378;
        }
                if(radius<40.&&delta.z>247.&&delta.z<298.){
            float3 room=float3(.23458956*delta.x+.9720945*delta.y,-.9720945*delta.x+.23458956*delta.y-8.459,delta.z-259.334);
            float inside=1.-smoothstep(.881,1.094,max3(abs(room-float3(0.,0.,10.84))/float3(19.116,14.239,13.714)));
            float bright=smoothstep(1.37,18.84,room.z);
            if(inside>.001){
                float3 top=mix(float3(.061,.014,.054),float3(.612,.023,.339),bright);
                float vol=inside*(.0076+.0151*f)*v.air.x;
                tint=(tint*density+vol*top)/(density+vol+.000001);density+=vol;
                illuminated*=1.-.84*inside;
            }
        }
                // Blue downlight between the roofs, scattered by incense from the square.
        // The lamps below the little arcade scatter in a warmer, shallower layer.
        float3 dPl=abs(q-float3(10.5,43.,64.76));
        float inPl=1.-smoothstep(.78,1.091,max3(dPl/float3(38.,65.,21.148)));
        if(inPl>.0001){
            float puff=getNoise(noise,(q+drift*.56)*float3(.0034,.0047,.0069),mip*.66);
            float3 local=q-float3(.38,32.,58.1);
            float canyon=(1.-smoothstep(1.36,6.61,abs(local.x)))*(1.-smoothstep(2.,9.3,abs(local.z)));
            float blueMist=canyon*(1.-smoothstep(1.8,13.,local.y))*(1.-smoothstep(4.,19.,-local.y));
            float3 gate=q-float3(.38,53.6,60.6);
            float curtain=(1.-smoothstep(1.,6.76,abs(gate.x)))*(1.-smoothstep(3.,9.81,abs(gate.y)));
            float fade=1.-smoothstep(3.,14.,abs(gate.z));
            float high=smoothstep(64.,79.,q.z);
            float d=inPl*(.0021+.0092*high+.017*curtain*fade+.061*blueMist+.0017*canyon)*v.air.x*(.428+1.28*puff);
            float3 c=mix(float3(.051,.058,.21),float3(.253,.172,.558),high);
            c=mix(c,float3(.22,.054,.189),curtain*fade);
            c=mix(c,mix(float3(.452,.213,.28),float3(.057,.228,.583),smoothstep(-1.,2.,local.x)),blueMist);
            tint=(tint*density+c*d)/(density+d+.0000001);
            density+=d;
            illuminated*=1.-.514*inPl;
            float3 backdrop=abs(q-float3(-4.,10.,86.));
            float violet=1.-smoothstep(.52,1.1,max3(backdrop/float3(38.,31.,24.)));
            tint+=violet*float3(.168,.091,.248);
        }
        float3 fpos=q-float3(-139.118,57.412,112.793);
        if(dot(fpos,fpos)<7200.){
            float3 a=float3(dot(fpos.xy,float2(.967915,-.251277)),dot(fpos.xy,float2(.251277,.967915)),fpos.z);
            float volume=1.-smoothstep(.714,1.,max3(abs(a-float3(0.,-4.,4.))/float3(32.,44.,24.)));
            float hang=(1.-smoothstep(7.4,11.7,abs(a.x)))*(1.-smoothstep(4.,8.,abs(a.y-2.7)))*(1.-smoothstep(5.1,6.8,abs(a.z-4.)));
            float smoke=getNoise(noise,(q+drift*.576)*float3(.00831,.0074,.0131),mip*.28);
            float vapor=(.0031*volume+.0211*hang)*v.air.x*(.423+1.091*smoke);
            float3 c=mix(float3(.083,.078,.213),float3(.042,.093,.216),hang);
            c=mix(c,float3(.186,.077,.253),smoothstep(4.,17.,abs(a.x))*.781);
            tint=(tint*density+c*vapor)/(density+vapor+.00000001);
            density+=vapor;
            illuminated*=1.-.743*volume;
        }
        float3 aLocal=abs(q-float3(21.,117.5,63.88));
        float interior=1.-smoothstep(.945,1.292,max3(aLocal/float3(28.,13.6,7.2)));
        if(interior>.0001){
            density*=1.-interior*.538;
            illuminated*=1.-interior*.729;
            tint=mix(tint,float3(.264,.141,.118)+.065*glow,interior*.836);
        }
        float3 zeta=abs(q-float3(-12.,-21.,95.));
        float plume=1.-smoothstep(.31,1.118,max3(zeta/float3(59.,57.,43.)));
        float shadeV=plume*(.005+.011*f)*v.air.x;
        tint=(tint*density+float3(.273,.171,.408)*shadeV)/(density+shadeV+.00000001);
        density+=shadeV;
        // Scattered light from each burst. The visible particles illuminate a
        // volume that expands and then drifts after the stars have burnt out.
        for(int j=0;j<int(v.wind.x);j++){
            Light a=v.flashes[j];
            float age=a.f.w;
            float radius=max(.1,a.c.w);
            if(age<0.)continue;
            float seconds=age*.79;
            float expand=1.-exp(-1.623*seconds);
            float3 center=a.c.xyz+float3(1.132*seconds*seconds,-seconds,-1.39*seconds*seconds+1.17*expand);
            float3 d=(q-center)/radius;
            float d2=dot(d,d);
            if(d2>5.71)continue;
            float end=1.-smoothstep(1.54,4.343,age);
            float air=.782+.677*f+.58*n2;
            float flash=exp(-age*7.13);
            float l=smoothstep(0.,.217,age)*exp(-age*.634)*end;
            float3 hue=a.f.xyz;
            float3 plume=d*float3(.157,.12,.169)+a.c.xyz*.0092+float3(-.013,.004,-.003)*seconds;
            float gust=getNoise(noise,plume,mip*.34);
            float fine=getNoise(noise,plume*2.481+float3(.571,.187,.0)+.17*gust,mip*.35);
            float fogbank=saturate(.433+2.803*(gust-.5)+1.374*(fine-.51));
            float cloud=fogbank*fogbank;
            float w=.321+.228*expand;
            float centerGlow=exp(-d2/(w*w));
            float dr=sqrt(d2)+.247*(gust-.5)+.136*(fine-.5);
            float wisps=exp(-pow2((dr-.74*expand)*3.131));
            float tails=wisps*(.281+.797*cloud);
            float3 hot=mix(hue,float3(max3(hue)),.249*flash);
            float3 start=hot*(.0153*exp(-1.101*d2)+.187*centerGlow);
            float3 after=hue*(.084*centerGlow+.16*tails);
            illuminated+=(55./radius)*air*(start*(6.14*flash+.94*l)+after*l);
            float smoke=(.66*wisps+.47*centerGlow)*cloud*expand*end*.891/radius;
            float3 soot=mix(float3(.034,.028,.061),.543*hue,l);
            tint=(tint*density+soot*smoke)/max(1.e-7,density+smoke);
            density+=smoke;
        }

        float ext=exp(-ds*density);
        acc+=trans*((1.-ext)*tint+illuminated*(ds*.0049*v.air.x)*(.44+f*.72));
        trans*=ext;last=pos;
        output.write(half4(half3(acc),half(trans)),uint3(p,i));
    }
}
float4 localAO(depth2d<float,access::read> depth,texture2d<half,access::read> base,uint2 pixel,float3 w,float3 n,float z,constant View& v){
    float r=clamp(1.7*v.screen.x/(z*v.right.w),3.,58.);
    float occ=0;float3 bleed=0.;
    float phase=rand2(float2(pixel))*.637;
    int taps=v.film.w<.8?6:12;
    for(int i=0;i<taps;i++){
        float a=phase+float(i)*2.39996;float t=(float(i)+.85)/float(taps);
        float2 uvp=float2(pixel)+.5+(r*t*t+1.)*float2(cos(a),sin(a));
        uint2 samplePos=uint2(clamp(uvp,float2(0),v.screen.xy-1.));
        float dep=depth.read(samplePos);
        float sz=v.fwd.w/max(dep,.000001);
        float3 q=v.eye.xyz+ray((float2(samplePos)+.5)/v.screen.xy,v)*sz;
        float3 d=q-w;
        float d2=dot(d,d);
        float cosine=saturate(dot(n,d)*rsqrt(d2+.0001)-.064);
        float weight=cosine/(1.+d2*.42);
        occ+=weight;
        float4 m=float4(base.read(samplePos));bleed+=weight*m.xyz*min(2.,m.w);
    }
    return float4(bleed*(.26/taps),saturate(1.-occ*(1.64/taps)));
}
float2 materialUV(float3 p,float3 n){
    float3 an=abs(n);
    return an.z>max(an.x,an.y)?p.xy:(an.x>an.y?p.yz:p.xz);
}
float joint(float2 st,float2 width,float footprint){
    float2 f=abs(fract(st+.5)-.5);
    float2 j=1.-smoothstep(width-.5*footprint,width+footprint+.0001,f);
    return max(j.x,j.y)*(1.-smoothstep(.15,.6,footprint));
}
#if TRACE
using RayWorld=raytracing::instance_acceleration_structure;
struct RayInfo {Transform world;uint vertexBase,index,mask,flags;};
struct RayBounce {float3 p;float3 n;float3 col;float e,dist;uint type;};
bool blocked(RayWorld scene,float3 start,float3 end,float margin){
    float d=distance(start,end);
    if(d<margin+.024)return false;
    raytracing::intersector<raytracing::triangle_data,raytracing::instancing> test;
    test.assume_geometry_type(raytracing::geometry_type::triangle);
    test.accept_any_intersection(true);
    auto h=test.intersect(raytracing::ray(start,(end-start)/d,.013,d-margin),scene,1);
    return h.type!=raytracing::intersection_type::none;
}
RayBounce castRay(RayWorld scene,float3 o,float3 d,float far,uint mask,
          device const RayInfo* scopes,device const Vertex* verts,device const uint* tris){
    raytracing::intersector<raytracing::triangle_data,raytracing::instancing> test;
    test.assume_geometry_type(raytracing::geometry_type::triangle);
    auto h=test.intersect(raytracing::ray(o,d,.014,far),scene,mask);
    RayBounce b;
    if(h.type==raytracing::intersection_type::none){b.dist=-1.;return b;}
    b.dist=h.distance;
    b.p=o+d*h.distance;
    RayInfo info=scopes[h.instance_id];
    Vertex v=verts[info.vertexBase+tris[info.index+h.primitive_id*3]];
    b.n=normalW(info.world,v.n);
    if(dot(b.n,d)>0)b.n=-b.n;
    b.e=float(v.col.w)*info.world.tint.w;
    b.col=float3(v.col.xyz)*mix(info.world.tint.xyz,float3(1),saturate(float(v.col.w)*1.2));
    b.type=v.type;
    return b;
}
float3 incoming(RayBounce b,texture3d<half> field,texture3d<half> mist,
        device const uint* starts,device const uint* ids,device const Light* lights){
    float3 guv=(b.p+b.n*1.51-giLo)/giExtent;
    float4 color=float4(field.sample(cubeEdge,guv,level(.23)));
    float3 glow=float3(mist.sample(cubeEdge,(b.p-cloudLo)/cloudExtent,level(.5)).rgb);
    float3 energy=color.rgb*.49+glow*.13+mix(float3(.052,.027,.06),float3(.19,.185,.35),saturate(b.n.z*.5+.5))*(1.-.69*color.a);
    uint2 span=listRange(b.p,starts);
    if(b.e<.75)for(uint j=span.x;j<span.y;j++){
        Light l=lights[ids[j]];
        float3 d=l.c.xyz-b.p;float rr=dot(d,d);
        if(rr<l.c.w*l.c.w){
            energy+=falloff(l,rr)*saturate(.13+dot(d,b.n)*rsqrt(rr+.001))*.86;
        }
    }
    return b.col*(energy+float3(b.e));
}
#endif
float3 localAxis(float3 n){return normalize(cross(n,abs(n.z)>.83?float3(0,1,0):float3(0,0,1)));}
float3 randomHemisphere(float3 n,float2 uv) {
    float3 t=localAxis(n),b=cross(n,t);
    return n*sqrt(1.-uv.x)+sqrt(uv.x)*(t*cos(TAU*uv.y)+b*sin(TAU*uv.y));
}
float2 rng2(uint2 pixel,constant View& v){
    uint seed=hash(pixel.x+pixel.y*7193);
    return fract(float2(random(seed),random(seed+671u))+float2(.754877666,.569840291)*(v.extra.x+.5));
}
float3 waveNormal(float2 pos,float time,float footprint,texture3d<half> noise){
    float3 a=float3(pos,.3);
    float2 grad=0.;
    for(int j=0;j<12;j++){
        float f=1.93*pow(1.377,float(j));
        float2 d=float2(cos(.51+j*2.39996),sin(.51+j*2.39996));
        float phase=dot(pos,d)*f+time*sqrt(9.8*f);
        grad+=d*(cos(phase)*(.011+.0021*j)/(1.+footprint*f*.33));
    }
    float r=getNoise(noise,a*float3(.05,.16,1.)+time*.048,0)-.5;
    return normalize(float3(grad*float2(.63,.93)+float2(r,.6*r)*.17,1.));
}

// Integrate a soft-edged cone over the section of a camera ray in front of the
// nearest surface. A transverse Gaussian has a stable integral even for beams
// much narrower than the atmosphere's depth slices.
float shaftIntegral(float3 eye,float3 rd,float limit,float3 lamp,float3 axis,float reach,float waist,float spread,float attenuation){
    axis=normalize(axis);
    float3 r=eye-lamp;
    float k=dot(axis,rd),l=dot(axis,r);
    float3 q=r-axis*l,d=rd-k*axis;
    float inv=1./max(dot(d,d),.000017);
    float u=-dot(q,d)*inv;
    float near=0.,far=limit;
    if(abs(k)>.0004){
        float a=-l/k,b=(reach-l)/k;
        near=max(near,min(a,b));far=min(far,max(a,b));
    }else if(l<0.||l>reach)return 0.;
    if(near>=far)return 0.;
    float midpoint=clamp(u,near,far);
    float t=l+midpoint*k;
    float radius=waist+spread*t;
    float3 v=q+d*midpoint;
    float d2=dot(v,v)/(radius*radius);
    if(d2>8.)return 0.;
    float length0=radius*sqrt(inv);
    float delta=length0*1.17;
    float len=min(far-near,(smoothstep(-delta,delta,far-midpoint)-smoothstep(-delta,delta,near-midpoint))*length0*1.286);
    float radial=exp(-1.89*d2)+.046*exp(-.669*d2);
    return len*radial*(1.-smoothstep(reach*.748,reach,t))/(1.+attenuation*t*t);
}
float3 coliseo(float3 d){
    return float3(-.9189397*d.x+.394398*d.y,-.394398*d.x-.9189397*d.y,d.z);
}
float3 festival(float3 camera,float3 dir,float depth,float t){
    float3 origin=camera-float3(322.,749.,201.7);
    if(dot(origin,origin)>380.*380.)return 0.;
    float3 o=coliseo(origin),d=coliseo(dir);
    float3 sum=0.;
    float preshow=(1.-smoothstep(-2.41,1.716,t));
    float dark=smoothstep(2.37,5.631,t);
    float concert=1.-dark;
    float3 b= o-float3(0.,0.,11.);
    float near=clamp(-dot(d,b),0.,depth);
    float3 p=b+d*near;
    float dist2=dot(p,p);
    if(dist2<104.*104.){
        if(preshow>.004){
            for(int i=-6;i<=6;i++){
                float a=float(i)*.317;
                float3 lamp=float3(85.48*sin(a),-85.48*cos(a),29.39);
                float3 axis=float3(-sin(a),cos(a),-.339);
                float value=shaftIntegral(o,d,depth,lamp,axis,79.,2.363,.18,.00056);
                sum+=float3(.142,.213,.343)*value*.01521*preshow;
            }
            sum+=float3(.019,.03,.061)*(1.-smoothstep(48.,94.,sqrt(dist2)))*preshow*min(depth*.033,1.);
        }
        if(concert>.003){
            for(int j=0;j<10;j++){
                float side=j%2==0?-1.:1.,i=float(j/2);
                float3 lamp=float3(side*(21.947+6.863*i),43.11-i*1.733,44.78);
                float3 axis=float3(side*(.371-.126*i+.247*sin(t*1.13+i*1.507)),-1.,.097+.144*cos(t*.847+side*i));
                float value=shaftIntegral(o,d,depth,lamp,axis,83.,1.11,.134,.000898);
                sum+=float3(.312,.328,.716)*value*.157*concert*(1.-.991*preshow);
                float flare=saturate(dot(normalize(lamp-o),d));
                if(flare>.947&&length(lamp-o)<depth+3.77&&o.y<15.){
                    float r=1.+cos(t*2.57+i*2.114);
                    float3 glow=float3(.321,.419,.889)*pow(flare,229.)+float3(2.717,2.71,3.12)*pow(flare,1938.);
                    sum+=glow*concert*(1.-preshow)*(.878+.717*r);
                }
            }
        }
        for(int j=0;j<6;j++){
            float s=j%2==0?-1.:1.,i=float(j/2);
            float3 lamp=float3(s*(27.174+7.94*i),41.484-2.03*i,.67);
            sum+=float3(.238,.091,.623)*shaftIntegral(o,d,depth,lamp,float3(s*.04,.11,1.),23.42,.814,.089,.0023)*(.133-.093*dark);
        }
        if(t>62.47){
            for(int j=0;j<6;j++){
                float s=j%2==0?-1.:1.,i=float(j/2);
                float3 lamp=float3(s*(15.83+15.1*i),-82.27+5.1*i,23.17);
                float f=t-62.62-.294*i;
                float swing=.074+(.094+.108*i)*sin(.86*f-1.63+.63*i)+.144*i;
                float3 axis=float3(s*swing,.03+.291*i+.027*s,1.);
                float value=shaftIntegral(o,d,depth,lamp,axis,124.,.31,.056,.00056);
                float intensity=smoothstep(-.02,.47,f)*(.76+.203*cos(1.481*f+.21*i));
                float3 hue=i==1.?float3(.864,.41,.18):float3(.439,.473,.872);
                sum+=hue*value*.036*intensity;
            }
        }
        float3 lamp=float3(0.,-84.65,29.84);
        float3 axis=float3(0.,30.817,3.82)-lamp;
        float value=shaftIntegral(o,d,depth,lamp,axis,157.,.342,.024,.000034);
        float focus=smoothstep(2.31,4.84,t)*(1.-smoothstep(60.88,63.271,t));
        sum+=float3(.123,.331,.827)*value*(.00072+.0411*focus)*(1.-.67*preshow);
        float up=dot(normalize(lamp-o),d);
        if(up>.983&&length(lamp-o)<depth+4.14)
            sum+=(pow(up,384.)*float3(.098,.211,.421)+pow(up,8761.)*float3(1.41,2.937,5.989)+pow(up,86671.)*float3(3.,4.501,6.))*focus;
    }
    if(o.y<-64.){
        for(int j=0;j<4;j++){
            float side=j%2==0?-1.:1.,k=float(j/2);
            float3 lamp=float3(side*(17.714-6.846*k),-99.32,13.818);
            float3 axis=float3(side*(.249-.537*k+.18*sin(t*.512+side*2.37)),-.19,1.);
            float value=shaftIntegral(o,d,depth,lamp,axis,73.,1.11,.116,.0019);
            sum+=float3(.971,.633,.374)*.108*value;
        }
    }
    return sum*exp(-.0038*near);
}
float3 spotlights(float3 camera,float3 dir,float depth,float t){
    float3 offset=camera-float3(-139.118,57.412,112.793);
    float3 X=float3(.967915,-.251277,0.),Y=float3(.251277,.967915,0.);
    float3 o=float3(dot(offset,X),dot(offset,Y),offset.z);
    float3 d=float3(dot(dir,X),dot(dir,Y),dir.z);
    float3 result=0.;
    if(dot(o,o)<2500.){
        for(int j=0;j<4;j++){
            float side=j%2?1.:-1.,i=j>1?1.:0.;
            float3 lamp=float3(side*5.208,.294+1.848*i,7.629);
            float3 angle=float3(-side*(.641-.209*i)+.153*sin(t*1.28+float(j)*1.37),.176+.126*cos(.661*t+float(j)*2.2),-1.);
            float value=shaftIntegral(o,d,depth,lamp,angle,9.02,.138,.084,.164);
            result+=value*(j<2?float3(.984,1.038,1.33):float3(.641,.728,1.288))*1.824;
        }
    }
    // Searchlights on the crown and on the two seawall piers.
    float3 q=camera-float3(-88.,181.,-5.01);
    const float3 xx=float3(.23458956,.9720945,0.),yy=float3(-.9720945,.23458956,0.);
    o=float3(dot(q,xx),dot(q,yy),q.z);
    d=float3(dot(dir,xx),dot(dir,yy),dir.z);
    float3 ctr=o-float3(0.,0.,323.);
    float near=clamp(-dot(ctr,d),0.,depth);
    float3 sep=ctr+d*near;
    float height=length(sep);
    if(height<183. && dot(ctr,ctr)<1.6e6){
        float fall=exp(-.00384*near)*(1.-smoothstep(146.,183.,height));
        for(int j=0;j<6;j++){
            float side=(j%2)?1.:-1.,i=float(j/2);
            float3 lamp=i==0.?float3(side*22.878,-24.741,256.921):i==1.?float3(side*34.874,-3.892,261.42):float3(side*22.84,31.,261.27);
            float swing=sin(t*.403+.98*i+.163*side);
            float3 angle=float3(side*(-.29+.351*i+.168*swing),-.34+.347*i+.20*cos(t*.39+float(j)),1.);
            float value=shaftIntegral(o,d,depth,lamp,angle,215.,.828,.079,.000342);
            result+=value*float3(1.,.826,.567)*.148*fall*(1.+2.23*smoothstep(184.,434.,near));
        }
    }
    ctr=o-float3(0.,-47.,14.);
    near=clamp(-dot(ctr,d),0.,depth);
    sep=ctr+d*near;
    if(dot(sep,sep)<4900.){
        for(int j=0;j<2;j++){
            float side=j?1.:-1.;
            float3 lamp=float3(side*22.473,-49.679,1.533);
            float3 angle=float3(side*.467,.51,1.);
            result+=shaftIntegral(o,d,depth,lamp,angle,36.4,.591,.132,.0046)*float3(.609,.46,.282)*.638*exp(-.0064*near);
        }
    }
    o-=float3(0.,8.459,259.334);
    if(abs(o.z-9.)<22.&&abs(o.x)<28.&&abs(o.y)<27.){
        for(int j=0;j<6;j++){
            float side=(j%2)?1.:-1.,i=float(j/2);
            float3 lamp=float3((i-1.)*6.137,side*10.867,8.065);
            float3 angle=float3(.46*sin(t*.871+2.48*i+side),-side,-.436+.186*cos(t*.79+float(j)));
            float z=shaftIntegral(o,d,depth,lamp,angle,19.311,.318,.081,.018);
            result+=float3(.131,.149,.883)*z*.521;
        }
    }
    return result;
}

// A shaft of humid air as seen through both moving lenses at the instant
// of the match. Turbulence travels with the lens instead of the buildings.
float3 breath(float2 uv,float age,texture3d<half> noise){
    float2 p=(uv-.5)*float2(1.,.42);
    float2 center=float2(.021,-.086);
    float r=length(p-center);
    float3 v=float3(p*(.584-.147*age),.49+.113*age);
    float a=getNoise(noise,v+float3(.17,.73,.42),.43);
    float b=getNoise(noise,v*2.53+a*.13,.372);
    float cloud=saturate(.59+1.88*(a-.5)+.946*(b-.5));
    float3 sky=mix(float3(.046,.085,.242),float3(.228,.383,.591),cloud);
    sky+=float3(.712,.632,.592)*exp(-r*r*16.36)*(.314+.686*cloud);
    sky+=float3(.276,.032,.145)*smoothstep(-.113,.238,p.y);
    return sky;
}
float3 feathersInMist(float3 background,float3 surface,float3 n,float3 rd,float age){
    float rim=pow(1.-saturate(abs(dot(n,rd))),3.);
    float pigment=smoothstep(-.614,.513,age);
    float3 dark=float3(.013,.034,.073)+float3(.134,.212,.299)*rim;
    float3 lit=surface*float3(.42,.57,.61)+float3(.047,.067,.086)+float3(.224,.143,.101)*rim;
    float3 fur=mix(dark,lit,pigment);
    return mix(background,fur,smoothstep(-.961,-.387,age)*(.827+.138*pigment));
}
kernel void illuminate(constant View& v [[buffer(0)]],device const uint* starts [[buffer(1)]],device const uint* ids [[buffer(2)]],device const Light* lights [[buffer(3)]],
    texture2d<half,access::read> base [[texture(0)]],texture2d<half,access::read> norm [[texture(1)]],
    depth2d<float,access::read> depth [[texture(2)]],texture3d<half> field [[texture(3)]],texture3d<half> mist [[texture(4)]],
    texture3d<half> noise [[texture(5)]],texture2d<half,access::write> out [[texture(6)]],texture3d<half> fog [[texture(7)]],
    texture3d<half> walls [[texture(8)]],device const Light* mobile [[buffer(8)]],
#if TRACE
    RayWorld scene [[buffer(4)]],device const Vertex* verts [[buffer(5)]],device const uint* tris [[buffer(6)]],device const RayInfo* scopes [[buffer(7)]],
#endif
    uint2 pixel [[thread_position_in_grid]]){
    if(any(pixel>=uint2(v.screen.xy)))return;
    float2 uv=(float2(pixel)+.5)/v.screen.xy;
    float3 rd=ray(uv,v);float3 dir=normalize(rd);
    float dep=depth.read(pixel);
    float z=v.fwd.w/max(.000001,dep);
    float waterZ=(-13.75-v.eye.z)/min(-1.e-5,rd.z);
    bool sea=rd.z<-.0001&&waterZ>0.1&&waterZ<z&&waterZ<2200.;
    if(sea)z=waterZ;
    float4 foggy=fogSample(fog,uv,z);
    foggy.rgb+=spotlights(v.eye.xyz,dir,z*length(rd),v.eye.w);
    if(v.eye.y>615.&&v.eye.y<900.){
        float3 e=coliseo(v.eye.xyz-float3(322.,749.,201.7));
        float studio=(1.-smoothstep(80.,98.,length(e.xy)))*(1.-smoothstep(11.,36.,e.z));
        float on=smoothstep(2.617,5.71,v.eye.w);
        foggy.xyz*=1.-studio*mix(.533,.925,on);
        foggy.w*=1.-studio*on*.532*smoothstep(131.,243.,z);
    }
    foggy.rgb+=festival(v.eye.xyz,dir,z*length(rd),v.eye.w);
    // Subterranean air in the well is cooler and more humid than the city.
    float3 well=v.eye.xyz-float3(-100.,244.,-23.81);
    float wet=(1.-smoothstep(17.62,20.58,well.z))*(1.-smoothstep(23.4,25.6,length(well.xy)));
    if(wet>.0001){
        float reach=z*length(rd);
        float3 spot=float3(.04,.761,19.52);
        float3 pole=normalize(float3(.036,.018,-1.));
        float3 top=well+dir*clamp((18.86-well.z)/max(dir.z,.001),0.,reach);
        float cap=(1.-smoothstep(4.38,4.927,length(top.xy)))*smoothstep(18.63,18.973,top.z+.141);
        float burst=shaftIntegral(well,dir,reach,spot,pole,26.,4.77,.083,.016);
        float shafts=0.;
        for(int j=0;j<13;j++){
            float a=float(j)*2.3999632;
            float3 disp=float3(cos(a),sin(a),0.)*(.381+.113*j);
            float3 center=spot+disp*2.47;
            float3 aim=pole+disp*.068;
            float amount=shaftIntegral(well,dir,reach,center,aim,29.,.337+.14*cos(a),.026,.0031);
            shafts+=amount*(.241+.071*cos(v.eye.w*.681+a));
        }
        float dither=getNoise(noise,well*.085+dir*1.762+float3(.0061,.0017,.0021)*v.eye.w);
        float3 color=(float3(.019,.047,.061)*burst+float3(.006,.011,.015)*shafts)*(.56+.78*dither);
        float3 radiance=float3(.241,.383,.403)*(.811+.47*dither);
        // Returning light passes from the water to the oculus.
        float ctime=(v.eye.w+.88671994)*(4./6.71237989);
        float answer=smoothstep(2.482,2.682,ctime)*(1.-smoothstep(2.79,3.51,ctime));
        float3 source=float3(-.194,.729,1.058);
        float3 toward=source-well;
        float3 after=dir*clamp(dot(dir,toward),.0,reach)-toward;
        float sqr=dot(after,after);
        color+=float3(1.1,.421,.031)*answer*(.114*exp(-sqr*4.)+.268*exp(-sqr*59.));
        float approach=smoothstep(2.639,3.983,ctime);
        float3 warmth=float3(.058,.019,.002);
        color+=warmth*shafts*approach*(.512+.921*dither);
        color+=burst*float3(.028,.028,.024)*approach;
        color+=radiance*cap*mix(float3(1.),float3(1.313,1.19,1.14),approach);
        float dense=1.-exp(-min(reach,46.)*(.0148+.0117*dither)*v.air.x);
        float reverse=1.-max(dense,cap);
        float3 fogColor=mix(float3(.026,.062,.065),float3(.004,.008,.0081),smoothstep(.0,.55,dir.z));
        foggy=mix(foggy,float4(fogColor*dense+color,reverse),wet);
    }
    // The physical rim is the matte. Its upper surface comes level with
    // the entrance pupil just before the moving head rig changes coordinate
    // system. Keep the rocks, roots, petal and individual feathers in depth.
    bool skyFlight=v.eye.w>=-24.1 && v.eye.w< -23.33 && v.eye.z>250.;
    bool atGate=wet>.94 && v.eye.w>4.151 && v.eye.w<7.42;
    float transitionTime=atGate?(v.eye.w+.88671994)*(4./6.71237989)-4.902:(v.eye.w+24.0986)/.8964;
    if(atGate && dir.z>.29){
        float distanceToRim=(18.80-well.z)/dir.z;
        float2 point=well.xy+dir.xy*distanceToRim;
        float opening=length(point);
        float edge=1.-smoothstep(4.33,4.751,opening);
        float outside=smoothstep(18.69,18.823,well.z+z*rd.z);
        float light=smoothstep(-1.423,-.919,transitionTime);
        float alpha=outside*edge*light;
        if(alpha>.0001){
            float3 portal=breath(uv,transitionTime,noise);
            float4 gl=float4(norm.read(pixel));
            if(gl.w>255.)portal=feathersInMist(portal,float3(base.read(pixel).rgb),gl.xyz,dir,transitionTime);
            float keep=smoothstep(-1.124,-.534,transitionTime);
            foggy=mix(foggy,float4(portal,0.),alpha*(.71+.29*keep));
        }
    }
    if(skyFlight){
        float3 portal=breath(uv,transitionTime,noise);
        float4 gl=float4(norm.read(pixel));
        bool cat=gl.w>255. && z<52.;
        if(cat)portal=feathersInMist(portal,float3(base.read(pixel).rgb),gl.xyz,dir,transitionTime);
        float keep=cat?smoothstep(.0,.537,transitionTime):smoothstep(0.,.826,transitionTime);
        foggy=mix(float4(portal,0.),foggy,keep);
    }
    float2 rv=rng2(pixel,v);
    if(sea){
        float3 p=v.eye.xyz+rd*z;
        float m=2.*z*v.right.w/v.screen.x;
        float3 nn=waveNormal(p.xy,v.eye.w,m,noise);
        float3 reflectDir=reflect(dir,nn);
        reflectDir.z=max(.006,reflectDir.z);
        float hollow=shallows(p);
        float3 c=mix(float3(.020,.016,.065),float3(.007,.011,.024),hollow);
        float3 reflected=sky(reflectDir,v,noise)*.27;
        float reach=1.-saturate(-dot(dir,nn));
        float shine=.28+.62*pow(reach,3.);
#if TRACE
        RayBounce b=castRay(scene,p+nn*.054,reflectDir,1100.,3,scopes,verts,tris);
        if(b.dist>0){
            float3 source=incoming(b,field,mist,starts,ids,lights);
            if(b.type==22||b.type==14)source=float3(.88,.133,.018)*(.4+.88*max(0.,b.e));
            float trans=exp(-.00366*b.dist);
            float3 bg=float3(.044,.052,.16)+.41*float3(mist.sample(cubeEdge,(mix(p,b.p,.57)-cloudLo)/cloudExtent,level(.63)).xyz);
            reflected=mix(bg,source,trans);
        }
#else
        for(int i=0;i<11;i++){
            float3 q=p+reflectDir*(5.+float(i*i)*3.9);
            reflected+=float3(field.sample(cubeEdge,(q-giLo)/giExtent,level(1.62)).xyz)*.091;
            reflected+=float3(mist.sample(cubeEdge,(q-cloudLo)/cloudExtent,level(.21)).xyz)*.054;
        }
#endif
        if(hollow>.001){
            float3 waterLight=0.;
            uint2 range=listRange(p,starts);
            for(uint i=range.x;i<range.y;i++){
                Light l=lights[ids[i]];
                float3 d=l.c.xyz-p;float d2=dot(d,d);
                if(d2>l.c.w*l.c.w)continue;
                float3 ldir=d*rsqrt(d2+.0001);
                float angle=saturate(dot(ldir,reflectDir));
                waterLight+=falloff(l,d2)*(.21*pow(angle,75.)+.526*pow(angle,580.));
            }
            c+=waterLight*hollow;
            c+=float3(.092,.137,.29)*hollow*pow(saturate(dot(reflectDir,normalize(float3(-.09,1.,.28)))),44.);
            float r=.16;
#if TRACE
            r=(b.dist>0.)?exp(-.042*b.dist):.013;
#endif
            reflected=mix(reflected,mix(float3(.021,.037,.091),reflected,r),hollow);
        }
        c+=reflected*float3(.91,.87,1.04)*shine;
        c+=float3(mist.sample(cubeEdge,(p-cloudLo)/cloudExtent,level(.43)).xyz)*(.11-.096*hollow);
        out.write(half4(half3(foggy.xyz+foggy.w*c),.5h),pixel);return;
    }
    if(dep==0.){
        float3 skyRGB=sky(dir,v,noise);
        float f=.22+.73*smoothstep(.18,.74,dir.z);
        out.write(half4(half3(mix(foggy.xyz+skyRGB*foggy.w,skyRGB,f*(1.-wet)*(skyFlight?smoothstep(.0,.826,transitionTime):1.))),1.),pixel);return;
    }
    float3 p=v.eye.xyz+rd*z;
    float4 g=float4(norm.read(pixel));
    uint k=uint(g.w+.5)&255u;
    float3 n=normalize(g.xyz+1.e-9);
    n=dot(n,dir)>.0?-n:n;
    float4 bc=float4(base.read(pixel));
    float3 c=bc.xyz;float emission=bc.w;
    float metres=2.*z*v.right.w/v.screen.x;
    float4 ao=localAO(depth,base,pixel,p,n,z,v);
    float2 st=materialUV(p,n);
    float3 refl=reflect(dir,n);
    float fres=pow(1.-saturate(dot(-dir,n)),4.);
    float3 guv=(p+n*1.85-giLo)/giExtent;
    float4 bounce=float4(field.sample(cubeEdge,guv,level(.24)));
    float4 farBounce=float4(field.sample(cubeEdge,guv,level(2.05)));
    float3 fieldC=float3(mist.sample(cubeEdge,(p-cloudLo)/cloudExtent,level(.1)).xyz);
    float shade=1.-.62*saturate(.85*bounce.w+.76*farBounce.w);
    float spec=.095,expn=23.;
    float3 glossTint=float3(1);
    float3 lampColor=0.;
    float grain=getNoise(noise,p*.27,clamp(log2(metres*17.),0.,5.));
    float dust=getNoise(noise,p*.087,clamp(log2(metres*6.),0.,5.));
    float t=v.eye.w;
    float key=saturate(dot(n,normalize(float3(-.54,-.18,.82))));
    float horizon=saturate(n.z*.5+.5);
    float3 moonTint=float3(.154,.159,.283);
    float3 ambient=mix(float3(.038,.019,.035),float3(.054,.069,.154),horizon);
    if(k==63u){
        float scale=clamp(log2(metres*32.),0.,5.);
        float3 pebbles=float3(getNoise(noise,p*.191+float3(.21,.66,.14),scale),grain,getNoise(noise,p*.486,scale+.19))-.5;
        float3 fines=float3(getNoise(noise,p*.96+.412,scale),getNoise(noise,p*.997-.13,scale),getNoise(noise,p*1.56,scale))-.5;
        float darken=max(0.,1.58*(.62-dust)+.697*pebbles.x);
        c*=clamp(.984+1.117*(grain-.5)+.797*pebbles.x+.691*fines.x,.191,1.543);
        c*=mix(float3(1.12,1.11,1.),float3(.492,.528,.619),saturate(darken));
        n=normalize(n+(.452*pebbles+.371*fines)*(1.-smoothstep(.024,.061,metres)));
        spec=.066+.146*saturate((grain-.61)*8.);
        expn=19.;
    }else if(k==64u){
        c*=.826+.311*grain;
        spec=.231;
        expn=34.;
        emission*=.731+.378*abs(n.z);
    }else if(k==41u){
        // Long blocks of cut limestone. The mortar joints soften as they become subpixel.
        float2 xy=st*float2(.409,1.046);
        xy.x+=.5*floor(xy.y);
        float joins=joint(xy,float2(.007,.019),metres*1.113);
        float tile=rand2(floor(xy));
        float quartz=.37*(grain-.5)+.43*(dust-.5);
        float luma=1.+quartz+.19*(tile-.5);
        c*=luma*(1.-.252*joins);
        spec=.074+(.03*tile);
        expn=18.;
    }else if(k==42u){
        float2 pos=p.xy;
        n=waveNormal(pos*1.09,t*.701,metres,noise);
        n=normalize(float3(n.xy*1.247,1.));
        refl=reflect(dir,n);
        fres=pow(1.-saturate(dot(-dir,n)),4.);
        float2 bed=pos+dir.xy*.814/max(.28,abs(dir.z))+n.xy*2.183;
        float2 uvw=bed*4.5;
        float join=joint(uvw,float2(.063,.063),metres*4.5);
        float a=getNoise(noise,float3(bed*.118,t*.073));
        float b=getNoise(noise,float3((bed.yx+.164*n.xy)*.197,t*(-.048)));
        float f=exp(-abs(a-.483)*22.)*exp(-.61*abs(b-.31));
        float g=exp(-abs(b-.428)*33.);
        float bright=.37+.173*(a+b)+.49*f+.28*g;
        float dim=1.-smoothstep(.21,.861,metres);
        bright=mix(.562,bright,dim);
        c*=.126;
        emission=.192;
        lampColor+=float3(.028,.529,.968)*(bright+.124*dust)*(1.-.103*join)*(1.-.474*fres);
        spec=1.229;expn=181.;
        if(p.z>240.){
            // Refract into a dedicated BLAS containing only the pool basin and
            // the hand-set cobalt inlay. Rays enter a real metre of water.
            float3 transmission=float3(.768,.91,.97);
#if TRACE
            float3 along=refract(dir,n,1./1.333);
            if(along.z<-.001){
                RayBounce hit=castRay(scene,p+along*.012,along,3.2,4,scopes,verts,tris);
                if(hit.dist>0.&&hit.type==43){
                    float3 x=hit.col;
                    transmission=mix(float3(.049,.317,.503),x*float3(2.83,1.673,1.394),.848);
                    transmission=mix(transmission,float3(.016,.289,.414),smoothstep(.7,2.65,hit.dist)*.337);
                }
            }
#endif
            float k1=sin(37.3*a+4.17*b)*cos(48.*b-17.38*a);
            float3 q=p-float3(-88.,181.,254.324);
            float2 co=float2(.23458956*q.x+.9720945*q.y,-.9720945*q.x+.23458956*q.y-8.459);
            float center=length((co-float2(5.38,0.))*float2(.126,.212));
            float head=length((co-float2(-5.913,0.))*float2(.2,.76));
            float ramp=.58+.416*exp(-center*center*1.22)+.275*exp(-head*head*1.6);
            float speck=.13*sin(43.*a+7.*b)*cos(19.*b+13.*a)+.143*(grain-.5);
            float3 radiation=transmission*float3(.226,1.681,1.943)*(ramp+speck);
            lampColor=lampColor*transmission*.547+radiation*(.756+.121*k1+.22*f+.11*g+.16*grain-.161*join)*(1.-.42*fres);
            spec=.119;
            foggy.xyz*=.391+.286*fres;
            c*=.097*transmission;
            emission=.021;
            spec=.133;
        }
    }else if(k==58u||k==59u||k==60u){
        float rim=pow(1.-saturate(abs(dot(dir,n))),3.14);
        float factor=.133+.72*saturate(dot(n,float3(-.42,-.417,.764)))+.29*saturate(dot(n,float3(.417,.541,.36)));
        c*=.581+.179*dust+.168*grain+.031*rim;
        if(k!=60u)emission*=.346+.632*factor;
        lampColor+=c*(.191+.122*grain)*factor+float3(.162,.382,.837)*rim*(.561+.439*n.z)+float3(.327,.031,.114)*rim*saturate(-n.z);
        spec=k==58u?.061:k==59u?.119:.167;
        expn=k==59u?43.:22.;
    }else if(k==57u){
        float r=1.-saturate(abs(dot(dir,n)));
        c*=.871+.131*dust+.341*r*r+.114*grain;
        spec=.042+.31*r*r;
    }else if(k==52u){
        float l=sin(p.z*.502+v.eye.w*.21);
        c*=.714+.36*dust+.19*l;
        spec=.174;expn=24.;
    }else if(k==53u||k==54u||k==55u||k==56u){
        float3 loc=coliseo(p-float3(322.,749.,201.7));
        float solo=smoothstep(2.718,5.61,t);
        float twinkle=sin(loc.z*5.189+loc.x*1.318+t*5.76)*.084+.989;
        if(k==53u)emission*=twinkle*(1.-.793*solo);
        if(k==54u){
            float edge=smoothstep(30.,43.,loc.z);
            float sweep=.29*cos(loc.x*.23+loc.z*.17+t*.616);
            c=float3(.21,.24,.667)*(.689+sweep+.21*grain);
            emission=(.443+.188*edge)*(1.-.949*solo);
        }
        if(k==55u)emission*=(1.-.971*solo);
        if(k==56u){
            float2 q=loc.xz-float2(0.,11.);
            float s=atan2(q.y,q.x);
            float radial=cos(s*28.)*.5+.5;
            c*=float3(1.,.614+radial*.491,.81)*(.821+.36*radial+.172*grain);
        }
    }else if(k==48u||k==51u){
        float3 q=p-float3(-100.,244.,-23.81);
        float3 detail=float3(getNoise(noise,p*.539),getNoise(noise,p*1.219),getNoise(noise,p*4.274));
        float salt=dot(detail,float3(.91,.62,.536))-1.03;
        float strata=smoothstep(.321,.836,.622*grain+.378*dust+.314*salt);
        float moss=(1.-smoothstep(-.12,1.4,q.z))*.52;
        c*=mix(float3(.764,.912,.942),float3(.567,.788,.688),strata+moss);
        c*=.939+.728*salt+.284*(dust-.5);
        n=normalize(n+.223*(detail-.5));
        float nr=saturate(dot(n,normalize(float3(-q.xy,18.-q.z))));
        float facade=1.-smoothstep(5.,12.,q.z);
        if(q.y>11.){
            lampColor+=float3(.008,.016,.021)*facade*(.41+.68*nr)*smoothstep(11.,19.,q.y);
        }
        float bright=.951+.344*(getNoise(noise,p*3.273)-.5)+.337*(getNoise(noise,p*1.19)-.5);
        c*=bright;
        c*=mix(1.,.59,smoothstep(1.,5.,q.z)*(1.-smoothstep(8.,11.,q.z)));
        c*=mix(1.,.72,smoothstep(9.,16.,q.x));
        if(q.z<1.812)c*=float3(1.09,.923,.939);
        spec=.141+.15*moss;expn=27.;
        if(k==51u){
            float sheen=pow(1.-saturate(dot(n,-dir)),2.);
            lampColor+=float3(.066,.11,.134)*(.043+.596*sheen+.337*nr)*(.928+salt);
        }
        if(q.z>2.31&&q.z<18.8){
            float lr=exp(-length(float3(q.xy,18.-q.z))*.045);
            c*=.846+.634*nr*lr;
        }
        if(q.z<2.5){
            float a=getNoise(noise,float3(q.xy*.293,t*.083));
            float b=getNoise(noise,float3(q.xy*.172+float2(q.z*.28,q.z*.44),-t*.062));
            c*=1.+.228*(exp(-abs(a-b*.58-.173)*42.)+.57*exp(-abs(b-.475)*74.))*(1.-smoothstep(.11,2.54,q.z));
        }
    }else if(k==49u){
        float2 q=p.xy-float2(-100.,244.);
        float time=t*.68;
        float3 ripple=waveNormal(q*.873,time,metres,noise);
        float ring=length(q-float2(-.047,.054))+.0001;
        float circle=sin(15.61*ring-time*5.783)*exp(-.497*ring);
        float clock_=(t+.88671994)*(4./6.71237989);
        float2 beneath=q-float2(-.194,.729);
        float rippleDistance=length(beneath)+.0001;
        float crest=rippleDistance-3.317*(clock_-2.553);
        float rippleMask=smoothstep(2.511,2.72,clock_)*(1.-smoothstep(2.948,3.926,clock_))*exp(-2.301*abs(crest));
        float2 radialWave=beneath*(.096*rippleMask*cos(18.14*crest)/rippleDistance);
        n=normalize(float3(.866*ripple.xy+.056*circle*q/ring+radialWave,1.));
        refl=reflect(dir,n);
        fres=pow(1.-saturate(dot(-dir,n)),4.);
        float3 through=refract(dir,n,1./1.333);
        float z0=2.27/max(.1,-through.z);
        float3 bed=float3(.145,.38,.32);
#if TRACE
        auto hit=castRay(scene,p+through*.021,through,4.73,8,scopes,verts,tris);
        if(hit.dist>.0){bed=hit.col;z0=hit.dist;}
#endif
        float2 st=q+through.xy*z0;
        float a=getNoise(noise,float3(st*.254,time*.091));
        float b=getNoise(noise,float3(st.yx*.17,-time*.129));
        float f=exp(-abs(a-b*.762-.116)*34.);
        float g=exp(-abs(b-.491+.18*(a-.5))*36.);
        float glaze=.521+.419*dust+.328*grain+.623*f+.266*g;
        float radial=exp(-dot(st,st)*.0197);
        float fall=.066+.934*radial;
        float3 poolLight=mix(float3(.063,.301,.326),bed*float3(.561,.933,1.077),.41+.59*exp(-1.1*z0));
        lampColor=glaze*fall*poolLight*(1.-.811*fres);
        lampColor+=float3(.041,.087,.126)*pow(saturate(dot(refl,normalize(float3(.013,1.,.36)))),31.)*fres;
        c*=.041;
        emission=.018;
        spec=.538;expn=145.;
    }else if(k==62u){
        float edge=pow(1.-abs(dot(n,dir)),3.);
        spec=.017;
        lampColor+=c*float3(.61,.43,.213)*edge;
    }else if(k==61u){
        spec=.033;
        float f=pow(1.-saturate(abs(dot(n,dir))),3.16);
        c*=.743+.371*grain;
        lampColor+=f*float3(.027,.038,.087);
    }else if(k==45u){
        float rimcloth=pow(1.-saturate(dot(n,-dir)),2.38);
        c*=.736+.338*dust+.232*grain;
        lampColor+=rimcloth*float3(.092,.046,.16)*1.154;
        spec=.036;expn=19.;
    }else if(k==46u){
        c*=(.816+.221*grain+.118*dust)*(.611+.614*getNoise(noise,p*.181));
        c*=.714+.468*getNoise(noise,p*.944)+.237*(getNoise(noise,p*4.24)-.5);spec=.36;expn=21.;
    }else if(k==44u){
        float2 u=p.xy;
        float2 co=float2(.23458956*u.x+.9720945*u.y,-.9720945*u.x+.23458956*u.y);

        float2 x=float2(co.x*2.167,co.y*.884+abs(fract(co.x*1.0835)-.5)*.817);
        float shade=.71+.56*rand2(floor(x));
        float lines=joint(x,float2(.021,.013),metres*2.);
        float grainW=sin(co.x*118.+33.*grain+6.*dust);
        c*=shade*(1.-.28*lines)*(.716+.491*dust+.142*grainW);
        spec=.387;expn=57.;
    }else if(k==0||k==2||k==13||k==18||k==17){
        c*=mix(.60,1.32,grain)*(.61+.77*dust);
        float patches=smoothstep(.29,.35,dust+.27*(grain-.5));
        c=mix(c*.62+float3(.051,.032,.021),c,patches);
        if(k==2||k==13||k==18){
            float2 scale=k==2?float2(.71,1.51):k==13?float2(2.6,5.7):float2(1.74,2.15);
            float2 xy=st*scale;xy.x+=floor(xy.y)*.5;
            float chunk=rand2(floor(xy));
            float dark=joint(xy,float2(.015,.023),metres*scale.y);
            c*=mix(.77,1.16,chunk)*(1.-dark*.45);
            if(k==18){spec=.37+chunk*.39;expn=62.;}
        }
        if(k==17){
            float2 q=abs(fract(st*.57)-.5);
            float r=length(q);
            float pat=smoothstep(.015,.035,abs(r-.22-.081*cos(atan2(q.y,q.x)*6.)));
            c=mix(c*float3(1.24,.91,.18)+.045,c,pat);
        }
    }else if(k==25){
        spec=.54;expn=51.;
        glossTint=mix(float3(1),c/max(.02,max3(c)),.38);
        lampColor+=glossTint*(farBounce.xyz*.077+moonTint*.067)*(.12+fres);
    }else if(k==1||k==6){
        c*=.56+.76*grain;
        spec=k==1?.50:.82;expn=k==1?42.:77.;
        glossTint=mix(float3(1),c/max(.02,max3(c)),.48);
        lampColor+=glossTint*(farBounce.xyz*.088+moonTint*.064)*(.22+fres);
    }else if(k==3){
        float2 q=st*float2(4.6,2.93);
        float ridge=cos(TAU*q.x);
        float pattern=.86+.20*ridge-.29*joint(q,float2(.045,.06),metres*3.5);
        c*=mix(pattern,1.,smoothstep(.08,.22,metres))*(.75+grain*.46);
        spec=.23;expn=34.;
    }else if(k==4||k==21){
        spec=.65;expn=97.;
        lampColor+=moonTint*(.031+fres*.43)+farBounce.rgb*.082;
    }else if(k==38){
        // Hand-painted glitter catching the follow spots.
        float scratch=hash3i(int3(floor(p*168.)));
        float sparkle=pow(scratch,19.)*(1.-smoothstep(.004,.049,metres));
        c*=.854+.192*scratch+.232*(grain-.5);
        lampColor+=sparkle*float3(.38,.239,.182);
        spec=.27;expn=63.;
    }else if(k==39){
        // Satin, a broad purple edge along the folds of the curtain.
        float sheen=pow(1.-saturate(abs(dot(n,dir))),1.67);
        c*=.71+.43*grain;
        lampColor+=sheen*float3(.063,.037,.18)*(.371+.627*grain);
        spec=.72;expn=29.;glossTint=float3(.64,.617,1.);
    }else if(k==40){
        float2 grainUV=float2(.967915*p.x-.251277*p.y,.251277*p.x+.967915*p.y);
        float w=sin(489.*grainUV.x+12.79*grain+2.*sin(grainUV.y*8.3));
        c*=.77+.39*grain+.086*w*(1.-smoothstep(.01,.056,metres));
        spec=.36;expn=92.;glossTint=float3(1.,.903,.821);
    }else if(k==37){
        // Slightly bowed, dressed pavers. Bevel the reflected normal as well as the diffuse one.
        float2 q=p.xy*float2(3.11,4.76);
        float b=getNoise(noise,p*float3(.067,.073,.011),clamp(log2(metres*7.5),0.,4.));
        float w=getNoise(noise,p*float3(.127,.113,.051),clamp(log2(metres*9.),0.,4.));
        q+=.176*(float2(b,w)-.5)+.061*(grain-.5);
        q.x+=.45*floor(q.y)+rand2(float2(13.69,floor(q.y)))*.44;
        float2 f=fract(q)-.5;
        float u=rand2(floor(q));
        float2 a=abs(f);
        float r=max(a.x,a.y)+.095*pow(saturate(min(a.x,a.y)*2.),7.);
        float filter=clamp(metres*2.8,.007,.281);
        float line=smoothstep(.451-filter,.493+filter,r);
        float weight=1.-smoothstep(.039,.176,metres);
        float rim=smoothstep(.297,.5,r);
        float2 edge=smoothstep(.284,.51,a)*sign(f)*.168+f*.089;
        float2 relief=edge*weight+weight*float2(b-.5,w-.5)*.172;
        c*=mix(.841,(.704+.474*u)*(1.-.544*line),weight)*(.71+.479*grain+.15*dust);
        c=mix(c,c.bgr*float3(.76,.879,1.071),smoothstep(.393,.731,dust)*.42);
        if(abs(n.z)>.773){
            n=normalize(n+float3(relief,0.)*sign(n.z));
            refl=reflect(dir,n);
            fres=pow(1.-saturate(dot(-dir,n)),4.);
        }
        spec=(.18+u*.38)*(1.-weight*line*.839);
        expn=57.+36.*u;
        glossTint=float3(.98,.956,.921);
    }else if(k==35){
        // Cut marble. A small amount of blue and cream runs through each tile.
        float2 q=float2(st.x+st.y,st.y-st.x)/1.278;
        float seam=joint(q+.5,float2(.0036),metres*1.45);
        float f=getNoise(noise,p*.419+float3(.021*dust),clamp(log2(metres*26.),0.,4.));
        float t=sin(dot(st,float2(6.81,3.776))+dust*39.+grain*2.91+f*1.81);
        float vein=(1.-smoothstep(.001,.215,abs(t)))*smoothstep(.55,.829,f);
        c=c*(.765+.467*f+.28*(grain-.5)-.53*seam)+float3(.097,.107,.111)*vein;
        spec=.442;expn=133.;glossTint=float3(.829,.879,.962);
    }else if(k==36){
        float2 o=abs(st*float2(.71,.559));
        float2 t=fract(o)-.5;
        float d=abs(length(t)-.337-.063*cos(atan2(t.y,t.x)*7.));
        c*=.364+1.1*grain+.21*dust;
        c=mix(c,float3(.391,.114,.071),.527*(1.-smoothstep(.003,.063,d)));
        spec=.051;
    }else if(k==31||k==32||k==34){
        c*=.62+.76*grain;
        spec=k==31?.041:.073;expn=11.;
        if(k==31)lampColor+=(fres*.053)*moonTint;
    }else if(k==26||k==27||k==28){
        float waterline=smoothstep(-13.73,-13.112,p.z+.19*(dust-.5));
        c*=mix(float3(.39,.56,.42),float3(.947),waterline)*(.42+1.08*dust);
        spec=k==28?.261:.093;expn=51.;
        glossTint=mix(float3(1),c,.21);
    }else if(k==5){
        float value=getNoise(noise,float3(st*float2(.08,1.86),.57),clamp(log2(metres*100.),0.,5.));
        c*=.52+.95*value;spec=.19;
    }else if(k==10||k==14||k==11||k==22||k==23){
        c*=.48+.96*grain+.076*sin(4.*dust+t*1.3+dot(p,float3(.8,.14,.9)));
        if(k==14){
            float2 pet=st*16.;
            float dust2=rand2(floor(pet+grain));
            c*=mix(.62+1.02*dust2,1.,smoothstep(.026,.14,metres));
        }
        spec=.02;
    }else if(k==7){spec=.12;ambient+=.028;}
    else if(k==9){spec=.9;expn=112.;}
    // The warm, nearly continuous emission of the marigold deck is an area fill.
    if(p.y<-161.&&abs(p.x)<11.1){
        float deck=34.2+34.*sin(PI*(-161.-p.y)/452.);
        float layer=1.-smoothstep(.21,3.06,p.z-deck);
        if(p.z>deck-.08)lampColor+=c*float3(.62,.153,.035)*layer*(.47-.44*n.z);
    }
    float shadeLow=shallows(p);
    if(p.z>201.&&p.z<218.&&abs(p.x+88.81)<2.24&&abs(p.y-429.1)<8.16){
        float recess=1.-smoothstep(1.32,2.24,abs(p.x+88.81));
        ambient*=1.-.71*recess;key*=1.-.73*recess;
    }
    float3 skyC=(ambient+key*key*moonTint+fieldC*.11)*shade;
    if(shadeLow>.001){
        skyC=mix(skyC,(float3(.012,.023,.051)+key*key*moonTint*.61)*shade,shadeLow);
        farBounce.rgb*=1.-shadeLow*.67;bounce.rgb*=1.-shadeLow*.48;
    }
    float interior=1.-smoothstep(.943,1.12,max3(abs(p-float3(21.,117.5,63.88))/float3(27.1,13.7,7.24)));
    if(interior>.001){
        skyC=mix(skyC,(float3(.026,.018,.019)+key*moonTint*.177)*shade,interior);
        bounce.xyz*=1.-.39*interior;farBounce.xyz*=1.-.496*interior;
    }
    float3 irradiance=skyC+(.35*bounce.xyz+.096*farBounce.xyz)+ao.rgb;
    float3 fp=p-float3(-139.118,57.412,112.793);
    if(dot(fp,fp)<1929.){
        float local=1.-smoothstep(29.,43.,length(fp));
        irradiance*=mix(float3(1.),float3(.71,.763,.986),local);
    }
    if(dot(fp,fp)<172.){
        float3 a=float3(dot(fp.xy,float2(.967915,-.251277)),dot(fp.xy,float2(.251277,.967915)),fp.z);
        if(a.y>-.46&&a.z>-.014&&a.z<7.3&&abs(a.x)<7.56){
            float3 beam=0.;
            for(int i=0;i<4;i++){
                float s=(i%2?1.:-1.),j=i>1?1.:0.;
                float down=7.629-a.z;
                float offset=.153*sin(t*1.28+float(i)*1.37);
                float2 slope=float2(-s*(.641-.209*j)+offset,.176+.126*cos(.661*t+float(i)*2.2));
                float2 center=float2(s*5.208,.294+1.848*j)+slope*down;
                float radius=.428+.184*down;
                float fall=1.-smoothstep(.166,1.22,length(a.xy-center)/radius);
                beam+=float3(1.18,1.176,1.647)*fall*saturate((.22+dot(normalize(float3(-slope,1.)),n))*.938);
            }
            irradiance+=beam;
        }
    }
    float3 stageDelta=p-float3(322.,749.,201.7);
    float arr=smoothstep(2.61,5.611,t);
    float3 stageP=coliseo(stageDelta);
    if(dot(stageDelta,stageDelta)<106.*106.&&stageP.y> -84.&&stageP.z>-.092){
        float3 source=float3(0.,-84.65,29.84);
        float3 axis=normalize(float3(0.,30.817,3.82)-source);
        float3 q=stageP-source;
        float focus=length(q-dot(q,axis)*axis);
        float attenuation=1.-smoothstep(1.13,3.349,focus);
        float incidence=saturate(.49-dot(coliseo(n),axis));
        irradiance+=float3(.701,1.117,2.14)*incidence*attenuation*(.422+1.127*arr);
        float start=1.-smoothstep(-2.41,1.716,t);
        if(stageP.z<30.){
            float daylight=saturate((.216+.86*n.z));
            irradiance+=float3(.478,.774,1.43)*daylight*start*1.031+float3(.321,.491,.864)*saturate(dot(coliseo(n),float3(.17,.748,.926)))*(1.-arr)*.531;
        }
    }
    float3 glints=0.;
#if TRACE
    float rayRange=1.-smoothstep(104.,220.,z);
    float radius=min(.18,.017+metres*.43);
    float3 origin=p+n*radius;
    bool solid=rayRange>0.&&emission<.81&&k!=11&&k!=22&&k!=14&&k!=10&&k!=23;
    bool litStone=k==63||k==64||k==49||k==46||k==44||k==42||k==40||k==37||k==35||k==28||k==25||k==18||k==1||k==6||k==4||k==21;
    float hiPower=0.,secondPower=0.;
    float3 hiDiffuse=0.,hiSpec=0.,hiPos=0.,secondDiffuse=0.,secondSpec=0.,secondPos=0.;
    float penumbra=0.,secondary=0.;
#endif
    uint2 span=listRange(p,starts);
    uint hiLight=span.y+uint(v.extra.w);
    for(uint i=span.x;i<hiLight;i++){
        Light l;
        if(i<span.y)l=lights[ids[i]];else l=mobile[i-span.y];
        float3 d=l.c.xyz-p;float r2=dot(d,d);
        if(r2>=l.c.w*l.c.w)continue;
        float inv=rsqrt(.0001+r2);float3 ldir=d*inv;
        float incidence=dot(n,ldir);
        float ndl=saturate((incidence+.125)*.89);
        if(k==7||k==8||k==12)ndl=.15+.77*abs(incidence);
        if(ndl<=0.)continue;
        float3 energy=falloff(l,r2);
        if(l.c.z>201.&&l.c.z<218.&&abs(l.c.x+87.58)<.63&&abs(l.c.y-429.11)<7.8){
            float a=dot(l.c.xyz,float3(.037,2.754,7.33));
            energy*=.99+.171*sin(t*8.72+a)+.071*cos(t*16.33+2.167*a)+.044*sin(25.39*t+a);
        }
        if(r2>19.){
            float3 mid=mix(p,l.c.xyz,.52)+n*.46;
            float block=float(walls.sample(cubeEdge,(mid-giLo)/giExtent,level(0)).a);
            energy*=1.-.78*block*smoothstep(19.,64.,r2);
        }
        // Modulate nearby radiance from the open brazier along the quayside.
        if(abs(l.c.x+265.71)<1.47&&abs(l.c.y+31.85)<1.61&&abs(l.c.z+11.55)<.18){
            energy*=.933+.182*sin(t*7.17)+.129*cos(t*16.9)+.07*sin(t*25.6);
        }
        if(l.c.w>1.789&&l.c.w<1.791){
            float phase=l.c.x*27.1;
            energy*=.978+.096*sin(t*11.81+phase)+.053*cos(t*17.6+phase*1.379);
        }
        float3 direct=energy*ndl;irradiance+=direct;
        float nh=saturate(dot(normalize(ldir-dir),n));
        float strength=pow(nh,expn)*spec*(.46+fres*1.9);
        glints+=direct*strength;
#if TRACE
        float power=luma(direct)*(.45+strength);
        if(solid&&power>secondPower&&power>.0075){
            float fall=clamp(l.c.w*.022,.071,.54);
            if(power>hiPower){
                secondDiffuse=hiDiffuse;secondSpec=hiSpec;secondPos=hiPos;secondPower=hiPower;secondary=penumbra;
                hiDiffuse=direct;hiSpec=direct*strength;hiPos=l.c.xyz;hiPower=power;penumbra=fall;
            }else{
                secondDiffuse=direct;secondSpec=direct*strength;secondPos=l.c.xyz;secondPower=power;secondary=fall;
            }
        }
#endif
    }
    float occ=clamp(ao.a,.14,1.);
    float3 mirror=0.;
#if TRACE
    if(solid){
        if(hiPower>.0075){
            float3 side=localAxis(normalize(hiPos-origin));
            float3 radiusVec=side*cos(rv.x*TAU)+cross(side,normalize(hiPos-origin))*sin(rv.x*TAU);
            float3 end=hiPos+radiusVec*penumbra*sqrt(rv.y);
            if(blocked(scene,origin,end,penumbra*1.47)){
                irradiance-=hiDiffuse*(.86*rayRange);glints-=hiSpec*(.98*rayRange);
            }
        }
        if(secondPower>.015){
            float3 end=secondPos+randomHemisphere(n,rv)*secondary;
            if(blocked(scene,origin,end,secondary*1.41)){
                irradiance-=secondDiffuse*(.83*rayRange);glints-=secondSpec*(.94*rayRange);
            }
        }
#if TRACE >= 2
        if(rayRange>.02){
            float3 bounceDir=randomHemisphere(n,fract(rv.yx+float2(.2471,.183)));
            RayBounce b=castRay(scene,origin,bounceDir,7.8,1,scopes,verts,tris);
            if(b.dist>0.){
                float a=rayRange/(1.+b.dist*.61);
                float3 contact=min(float3(2.31),incoming(b,field,mist,starts,ids,lights));
                irradiance+=.50*a*contact;
                occ*=1.-a*.41;
            }
            if(litStone&&z<107.){
                float rough=k==49?.011:k==46?.197:k==44?.129:k==42?.016:k==40?.077:k==37?.097:k==35?.053:k==28?.159:k==18?.111:(k==1||k==25)?.135:k==6?.081:.036;
                float3 dirR=normalize(refl+rough*(randomHemisphere(n,fract(rv+float2(.13,.18)))-n*.53));
                if(dot(dirR,n)>.014){
                    auto specHit=castRay(scene,origin,dirR,88.,1,scopes,verts,tris);
                    if(specHit.dist>.0){
                        float3 incomingR=min(float3(2.5),incoming(specHit,field,mist,starts,ids,lights));
                        float sheen=k==49?.046+.811*fres:k==46?.028+.094*fres:k==44?.041+.184*fres:k==42&&p.z>240.?.061+.492*fres:k==42?.28+.611*fres:k==40?.027+.209*fres:k==37?.027+.162*fres:k==35?.062+.36*fres:k==28?.008+.136*fres:k==18?.059+.32*fres:(.13+.31*fres);
                        mirror=incomingR*sheen*(1.-smoothstep(23.,102.,z));
                    }
                }
            }
        }
#endif
    }
#endif
    if(wet>.2){
        float3 b=p-float3(-100.,244.,-23.81);
        float3 d=float3(-.194,.729,1.051)-b;
        float clock_=(t+.88671994)*(4./6.71237989);
        float light=smoothstep(2.334,2.584,clock_)*(1.-smoothstep(2.83,3.724,clock_));
        float facing=saturate(dot(d,n)*rsqrt(dot(d,d)+.003));
        float flutter=.973+.046*sin(clock_*27.1);
        float3 bounce=float3(1.,.344,.043)*light*flutter*(.227+facing)/(1.+4.313*dot(d,d));
        irradiance+=bounce*1.844;
        if(k==49u){
            float radius=length(d.xy);
            float glimmer=exp(-pow2((radius-3.317*(clock_-2.553))*5.93));
            lampColor+=float3(1.18,.371,.041)*light*(glimmer*.418+1.612/(1.+9.48*radius*radius))*(.321+.719*grain);
        }
    }
    if(k==48&&wet>.2){
        float3 b=p-float3(-100.,244.,-23.81);
        float shadow=exp(-pow2(length((b.xy-float2(-.647,.774))*float2(4.64,7.9))))+exp(-pow2(length((b.xy-float2(2.34,1.091))*float2(4.17,4.83))));
        occ*=1.-.514*shadow;
    }
    if(stageDelta.y>62.&&stageDelta.y<147.&&stageP.y< -93.&&abs(stageP.x)<11.817&&k==6&&stageP.z>12.){
        float a=saturate(dot(coliseo(n),normalize(float3(.42,-1.,-.282))));
        irradiance+=float3(.571,.394,.316)*(.394+.811*a);
    }
    if(k==65u){
        irradiance*=.137;
        emission*=(.67+.446*ao.a)*(.567+.413*abs(n.z));
        c*=float3(1.372,.732,.768);
    }
    if(k==62u){
        irradiance*=.217;emission*=.487+.602*ao.a;
    }
    if(k==22||k==10||k==14||k==23||k==11){
        irradiance=irradiance*.068;
        emission*=.959+.19*grain+.081*sin(1.46*t+p.y*.47+2.*dust);
        if(k==22){c*=float3(.872,.642,.51)*(.408+1.13*dust);}
        if(k==14)c*=float3(.93,.737,.61);
        if(p.y< -161.&&abs(p.x)<13.) {
            float warmth=smoothstep(104.,227.,-161.-p.y);
            c*=mix(float3(1.),float3(1.,.594,.381),warmth);
        }
        if(k==23||k==10){c*=float3(1.07,1.12,.81);emission*=(.51+.57*abs(n.z))*(.31+.69*ao.a);}
    }
    float3 color=c*irradiance*occ+(glints*glossTint+lampColor)*sqrt(occ);
    color+=c*emission+mirror;
    if(k==9u){
        float swell=.5+.5*sin(p.y*.7+p.x*.33+v.eye.w*.8);
        color+=float3(.019,.016,.056)+farBounce.rgb*(.21+swell*.07);
    }
    if(dot(stageDelta,stageDelta)<102.*102.&&stageP.y>-83.&&stageP.z>-1.&&stageP.z<48.&&k!=53u){
        float circle=length((stageP.xy-float2(0.,30.817))*float2(1.,.531));
        float spill=mix(.095,1.,1.-smoothstep(2.781,9.996,circle));
        if(stageP.y>34.&&stageP.z>12.)spill=.147;
        if(stageP.y<20.&&stageP.z<24.5) {
            float3 sn=coliseo(n);
            float wash=.088+.824*saturate(sn.y*.62+sn.z*.72+.18*sn.x);

            spill+=.167*wash;
            color+=float3(.033,.052,.098)*wash*arr;
        }
        if(circle<5.31&&stageP.z>=2.66&&stageP.z<=2.701){
            float py=stageP.y-30.817;
            float shade=(1.-smoothstep(.198,.292+.023*abs(py),abs(stageP.x)))*smoothstep(-.23,-.036,py)*(1.-smoothstep(4.,7.94,py));
            float light=exp(-.413*circle*circle)*(.48+.34*cos(.484*stageP.x));
            color+=float3(.214,.337,.717)*arr*light;
            float contact=exp(-18.*(stageP.x*stageP.x+py*py));
            color*=(1.-shade*arr*.802)*(1.-contact*.923);
        }
        if(abs(stageP.x)<.56&&stageP.y>30.1&&stageP.y<31.475&&stageP.z>2.706&&stageP.z<5.){
            float edge=pow(1.-saturate(abs(dot(dir,n))),3.79);
            color=color*mix(float3(1.),float3(.49,.431,.314),arr)+float3(.417,.581,1.118)*edge*(.193+1.673*arr);
        }
        color*=mix(float3(1.),float3(.019,.044,.078)+float3(.39,.438,.662)*spill,arr);
    }
    if(dot(stageDelta,stageDelta)<102.*102.&&stageP.y> -83.&&stageP.z>-.03&&stageP.z<48.){
        if(stageP.y>34.&&stageP.z>24.){
            float prestage=1.-smoothstep(-2.68,.77,t);
            if(k==53u||k==54u||k==55u||k==21u||k==52u)color*=1.-prestage*.879;
        }
        if(stageP.z>28.&&stageP.y< -80.&&abs(stageP.x)<1.73&&k==21u)color+=float3(1.77,3.986,7.641)*arr;
        if(stageP.z>24.&&length(stageP.xy)>77.&&length(stageP.xy)<93.)color*=mix(1.,.004,arr);
    }
    if(p.y>638.&&p.y<864.&&p.x>212.&&p.x<432.&&v.eye.w>60.){
        float cheers=smoothstep(61.638,63.978,v.eye.w);
        float3 pos=coliseo(p-float3(322.,749.,201.7));
        float r=length(pos.xy);
        float sparkle=pow(max(0.,sin(floor(pos.z*2.)*3.471+round(r*.08)*5.146+dot(floor(pos.xy),float2(21.257,13.56))+v.eye.w*2.155)),8.);
        color+=float3(.344,.226,.676)*c*cheers*(.54+.51*saturate(n.z))*smoothstep(17.,38.,r);
        float distWave=length(pos-float3(0.,30.817,3.73));
        float onset=60.21+(distWave-6.)*.0166+.127*sin(.157*pos.x);
        if(pos.y<24.&&pos.y> -84.&&pos.z<25.){
            float wave=exp(-pow2((t-onset-.174)*2.634));
            float lit=smoothstep(.057,.841,t-onset);
            color+=float3(.979,.337,.079)*(wave+.377*lit)*(.012+.317*c)*(.479+.561*saturate(.3+n.z))*(.61+.87*sparkle);
        }
        if(r>40.&&r<81.81&&pos.z>1.&&pos.y<20.&&k==34u)
            color+=float3(.34,.203,.056)*cheers*sparkle;
    }
    for(int j=0;j<int(v.wind.x);j++){
        Light a=v.flashes[j];float age=a.f.w;
        float3 d=a.c.xyz-p;float d2=dot(d,d);
        float r=a.c.w;float fall=d2/(r*r);
        if(fall>52.||age<0.)continue;
        float3 axis=normalize(d+.0001);
        float power=15.8*exp(-5.5*age)+3.662*exp(-age*1.28);
        power*=smoothstep(.0,.065,age)*(1.-smoothstep(1.6,3.886,age));
        float normalLight=saturate(.164+.836*dot(n,axis));
        float3 reflected=c*(.38+.74*normalLight)*normalLight;
        float gloss=pow(saturate(dot(refl,axis)),20.);
        reflected+=gloss*(.17+spec*1.81);
        float3 strength=a.f.xyz*(power*1.32*(1.-smoothstep(22.,51.,fall))/(1.+fall*1.18));
        color+=strength*reflected;
    }

    color=color*foggy.w+foggy.xyz;
    out.write(half4(half3(max(color,float3(0))),half(k==9u?.5:1.)),pixel);
}
vertex LightPoint sparks(uint vid [[vertex_id]],uint iid [[instance_id]],constant View& v [[buffer(0)]],
    device const Dot* dots [[buffer(1)]],device const Transform* poses [[buffer(2)]]){
    Dot a=dots[vid];Transform m=poses[iid];float3 p=pointW(m,float3(a.p));float t=v.eye.w;
    float kind=float(a.c.a);float anim=1.;float3 cooling=1.,segment=0.;
    if(kind>=21.){
        // Each mote leaves its own point on the leaf. Keep it in the world
        // even as the flower turns over or is carried upward again.
        float3 raw=float3(a.p);
        float seed=hash3i(int3(floor(raw*30861.)));
        float r=hash3i(int3(floor(raw.zxy*14693.)));
        float s=(t+.88671994)*(4./6.71237989);
        float start=(kind-21.)*.25;
        float age=s-start;
        float flight=smoothstep(1.691,2.382,start);
        float takeoff=smoothstep(2.47,2.652,start);
        float life=.18+.34*seed+.41*takeoff+.23*flight;
        if(age<=0.||age>life){LightPoint o;o.pos=float4(-4.,-4.,2.,1.);o.size=1.;o.c=0.;o.brush=0.;return o;}
        float az=TAU*r+2.818*age;
        float inward=.387+seed*1.236;
        float spread=age*(.063+.238*flight+.483*takeoff)*inward;
        p=float3(-100.,244.,-23.81)+raw;
        p+=float3(cos(az),sin(az),.321+.764*seed)*spread;
        p.z+=age*(.103+.118*seed+.634*takeoff)-.437*age*age;
        anim=smoothstep(.0,.045,age)*(1.-smoothstep(.273*life,life,age));
        anim*=(.431+.673*pow2(.5+.5*sin(18.413*age+31.72*r)))*(.471+.313*flight)*(1.-.58*smoothstep(4.119,4.513,s));
        anim*=1./max(.65,m.tint.w*.51);
    }else if(kind>=20. && kind<21.){
        float j=fract(kind);
        float r=hash3i(int3(floor(float3(a.p)*32614.)));
        float2 k=float2((a.p.x+.167)*.94073+(a.p.y-.376)*.33913,a.p.z-.1831);
        float2 uv=k/float2(.286,.22356)+.5;
        float d=(paperTime(t)-paperFront(uv))*(1.35+.76*j);
        float age=max(0.,d);
        float lift=age*age*.084+age*.067;
        float turn=r*TAU+age*(5.21+2.74*j);
        p+=float3((.029+.111*r+.039*sin(turn))*age,-(.018+.075*j)*age,
                  (.486+1.12*j)*lift+.015*age*cos(turn));
        anim=smoothstep(-.024,.048,d)*(1.-smoothstep(.18,.721+.52*j,age));
        anim*=.36+1.146*pow2(.5+.5*sin(turn*2.67));
        anim*=smoothstep(1.14,1.38,t)*(1.-smoothstep(3.28,4.07,t))+smoothstep(8.239,8.64,t)*(1.-smoothstep(10.,10.21,t));
        if(anim<=.00001){LightPoint o;o.pos=float4(-4.,-4.,2.,1.);o.size=1.;o.c=0.;o.brush=0.;return o;}
    }else if(kind>=18.){
        float3 local=coliseo(p-float3(322.,749.,201.7));
        float r=length(local-float3(0.,30.817,3.73));
        float seed=hash3i(int3(floor(p*57.14)));
        float ph=seed*77.653;
        if(kind<19.){
            float along=(r-6.)/111.3;
            float offset=(.83+.22*seed)*along;
            float start=60.04+offset*1.97+seed*.183+.127*sin(.157*local.x);
            float lightup=smoothstep(-.057,.146,t-start);
            float crest=exp(-pow2((t-start-.067)*2.446));
            float pulse=.876+.374*cos(ph+t*3.17)+.183*sin(ph*2.-t*6.437);
            float ignite=.831+1.077*crest;
            anim=lightup*pulse*ignite*(.87-.37*smoothstep(62.54,64.34,t));
            p.x+=.094*cos(ph+t*3.39);
            p.z+=.085*sin(ph+2.83*t)+.192*lightup;
        }else{
            float z=length(local.xz-float2(0.,29.79));
            float u=t-61.75-.064*z;
            anim=smoothstep(-.056,.23,u)*(.72+.187*cos(ph+3.11*t)+1.106*exp(-pow2(3.07*(u-.2))));
        }
        if(anim<=.00001){LightPoint o;o.pos=float4(-4.,-4.,2.,1.);o.size=1.;o.c=0.;o.brush=0.;return o;}
    }else if(kind>=10.){
        float age=m.p.w;
        float3 vector=p-m.p.xyz;
        float delay=fract(kind);
        float3 raw=float3(a.p);
        float scatter=hash3i(int3(floor(raw*127.142)));
        float spin=hash3i(int3(floor(raw.zyx*49.04+7.)));
        float salt=hash3i(int3(floor(raw.yxz*74.32+23.)));
        float omega=hash3i(int3(floor(raw.zxy*37.91+222.)));
        float amplitude=0.;
        p=m.p.xyz;
        if(kind>=15. && kind<16.){
            float rt=age-.711*delay;
            if(rt<.008 && rt> -1.51){
                float u=saturate(-rt/1.51);
                p+=vector*((.45+.55*u)*u);
                p.xy+=float2(sin(10.2*rt+.47*p.y),cos(8.21*rt+.047*p.x))*.223*u;
                p.x-=.391*sin(u*2.872);
                p.z-=delay*delay*1.78;
                amplitude=(1.-smoothstep(.671,1.,u))*(1.47-1.36*delay)*(.54+.94*spin);
                amplitude*=1.-smoothstep(-.05,.005,rt);
            }
        }else if(kind<11.){
            amplitude=(.993*smoothstep(-.026,.019,age)+.049)*exp(-max(0.,age)*8.93)*smoothstep(-.083,-.024,age);
        }else{
            // One continuous trajectory per ray. The seed belongs to its
            // local vector so that all exposures trace the same curved path.
            bool flake=kind>=17.;
            bool trail=kind<12. || (kind>=16. && !flake);
            bool gem=kind>=13. && kind<14.;
            bool willow=kind>=14.;
            float air=willow?1.11+spin*.394:1.53+.487*spin;
            float g=(willow?12.79:10.41)*(1.+.303*salt);
            float life=willow?1.97+1.064*scatter:gem?.497+1.57*scatter:1.13+1.029*scatter;
            float time=age*.79-(gem?(.013+.227*delay):.026*omega);
            float lengthOfTrace=(willow?.94:.537)*(.878+.331*omega);
            float ds=lengthOfTrace/60.;
            float dt=trail?(delay*64.+.5)*ds:flake?delay*1.49:0.;
            float a=time-dt;
            float birth=willow?.028:.034;
            if(a>-.013 && a<life+.09 && time>0.){
                float u=max(.0,a);
                float expd=exp(-air*u);
                float d=1.-expd;
                float3 speed=vector*(air*expd);
                speed.z-=g*d/air;
                float3 wind=float3(.731+.224*omega,.362*spin,.043);
                float3 normal=float3(spin,scatter,omega)-.5;
                float3 kink=normal*(.217+.29*salt);
                float ph=4.87*spin+u*(5.11+1.36*salt);
                p+=vector*d+wind*u*u+kink*d*sin(ph)*u;
                p.z-=g*(u-d/air)/air;
                speed+=2.*u*wind+kink*(sin(ph)*(d+air*expd*u)+cos(ph)*d*u*(5.11+1.36*salt));
                // Afterglow is swept sideways and settles. The head keeps
                // travelling while the deposited flecks cool in its wake.
                float tail=dt/lengthOfTrace;
                float rough=hash3i(int3(floor(raw*62.18+delay*139.291)));
                float shiver=sin(31.617*rough+time*(12.423+7.81*spin));
                if(trail){
                    float2 ripple=float2(cos(18.21*u+omega*8.),sin(u*14.1-11.*omega));
                    p.xy+=ripple*(.034+.227*salt)*d*dt;
                    p.x+=dt*(.573+u*.674);
                    p.z-=.847*dt*dt;
                    speed.x-=.573+u*.674-.674*dt;
                    speed.z+=1.694*dt;
                    p+=float3(rough-.5,shiver*.344,salt-.5)*(.021+.229*tail*tail)*d;
                    segment=speed*(min(ds*1.117,max(.0,u)*1.42)*.5);
                }
                float twinkle=.35+1.34*pow2(.5+.5*sin(29.44*spin+u*(8.63+8.71*scatter)));
                float hot=smoothstep(0.,birth,u)*(1.-smoothstep(.393*life,life,u));
                amplitude=hot*mix(.95,twinkle,smoothstep(.11,.904,u));
                if(trail){
                    float paler=mix(.483,1.67,rough);
                    float intermittent=smoothstep(.119,.88,tail)*(.28+.72*spin);
                    amplitude*=mix(1.,paler,intermittent)*(1.-smoothstep(.0,1.,tail));
                    amplitude*=mix(1.18,.39,smoothstep(.37,1.981,u))*(.867+.181*shiver);
                    cooling=mix(float3(1.),float3(1.,.463,.169),saturate(.28*tail+.27*u));
                }else if(flake){
                    p+=float3((rough-.5)*1.35+.93,spin,u*.3+salt-1.4)*dt;
                    p.z-=1.53*dt*dt;
                    amplitude*=.78*pow(saturate(.5+.5*shiver),3.)*(1.-smoothstep(.21,1.,delay));
                    amplitude*=smoothstep(.051,.43,d);
                }else if(gem){
                    amplitude*=mix(.564,1.141,scatter)*(.12+1.83*pow2(.5+.5*shiver));
                    amplitude*=smoothstep(.0,.23+.517*omega,u);
                    p.z-=1.093*u*u*salt;
                }else{
                    amplitude*=.78+.391*spin;
                    cooling=mix(float3(1.),float3(1.,.472,.213),smoothstep(.136,life,u));
                }
                amplitude*=1.-smoothstep(3.747,4.321,age);
            }
        }
        anim=amplitude;
        if(amplitude<.0004){
            LightPoint o;o.pos=float4(-4.,-4.,2.,1.);o.size=1.;o.c=0.;o.brush=0.;return o;
        }
    }

    if(kind==8.)anim=1.-.982*smoothstep(2.682,5.78,t);
    if(kind==7.){
        float r=dot(p,float3(4.72,12.19,7.12));
        p+=float3(.127*sin(t*.74+r),.096*cos(t*.53+r*.38),.174*sin(t*.47+r*1.04));
        anim=.49+.281*sin(r+t*1.72);
    }
    if(kind==4.){
        float seed=dot(p,float3(11.11,31.2,-8.65));
        float u=fract(t*(.666+.16*sin(seed))+seed);
        p+=float3(.12*sin(seed+t),.084*cos(t*1.8+seed*7.),1.5*u);
        anim=pow2(1.-u)*4.;
    }
    if(kind==6.){
        float3 q=p-m.p.xyz;
        float phase=q.x*93.11+q.z*617.+q.y*68.74;
        float u=fract(.78+2.97*q.z+t*(.174+.031*sin(phase)));
        p.xy+=float2(.126*u*sin(phase+3.27*u)+.16*u*u,.083*u*sin(phase*2.+2.*u));
        p.z=m.p.z+.061+.207*u+.023*cos(phase+3.621*t);
        anim=(.3+.7*pow2(sin(phase+1.371*t)))*smoothstep(.061,.311,u)*(1.-smoothstep(.62,.983,u));
    }
    if(kind==3.){
        float a=dot(p,float3(.37,.19,.87));
        p+=float3(.32*sin(1.8*t+a),.26*sin(t+1.3*a),.47*sin(t*1.62+a*.77));
        anim=.69+.28*sin(3.*a+t*1.32);
    }
    if(kind==1.||kind==2.){
        float r=dot(p,float3(.71,3.2,1.77));
        anim=1.+.095*sin(t*3.+r)+.049*cos(r*1.55+t*4.);
        if(kind==2.){p+=float3(.69*sin(t*.84+r),.3*cos(t*1.3+r),1.1*sin(r+t*.66));anim*=.58+.42*sin(2.*r+t*1.86);}
    }
    if(kind<10.&&p.y>638.&&p.y<864.&&p.x>212.&&p.x<432.){
        float3 delta=coliseo(p-float3(322.,749.,201.7));
        if(length(delta.xy)<94.&&delta.y>-88.){
            float solo=smoothstep(2.823,5.38,t);
            float pre=1.-smoothstep(-2.743,.48,t);
            if(delta.y>33.&&delta.z>0.)anim*=(1.-.979*pre)*(1.-.872*solo);
            if(length(delta.xy)>77.&&delta.z>25.)anim*=1.-.998*solo;
        }
    }
    if(v.eye.w>=-24.1 && v.eye.w< -23.33 && v.eye.z>250.)
        anim*=smoothstep(.0,.711,(v.eye.w+24.0986)/.8964);
    if(v.eye.w>4.151 && v.eye.w<7.42 && v.eye.z< -5. && length(v.eye.xy-float2(-100.,244.))<20.)
        anim*=1.-smoothstep(6.182,7.061,v.eye.w);
    float4 clip=project(p,v);
    float diameter=abs(a.r)*v.screen.x/(v.right.w*max(.02,clip.w))*length(m.x.xyz);
    float minSize=clamp(v.screen.x/950.,1.45,4.2);
    float size=clamp(diameter*2.38,minSize,420.);
    float intensity=pow(saturate(diameter*2.45/minSize),1.47);
    if(kind==0.||kind==1.)intensity*=mix(1.07,2.16,smoothstep(59.,382.,clip.w));
    if(clip.w>54.&&kind<2.){
        float seed=dot(p,float3(.137,.227,.513));
        float flash=pow(saturate(.471+.529*cos(t*.946+seed+2.37*sin(seed*3.111))),23.);
        intensity*=1.+flash*.548*smoothstep(54.,206.,clip.w);
    }
    if(kind==3.)intensity*=smoothstep(1.9,17.5,clip.w);
    if(kind==9.){
        float ph=dot(p,float3(.714,.933,.695));
        float flash=pow(saturate(.5+.5*cos(t*.996+ph*2.416)),29.);
        float g=smoothstep(46.,148.,clip.w);
        intensity*=g*(.716+.19*sin(t*1.972+ph*2.668)+flash*3.471)*mix(.52,2.27,smoothstep(153.,584.,clip.w));
        if(g==0.)clip=float4(-4.,-4.,2.,1.);
    }
    if(kind==2.)intensity*=smoothstep(.74,3.8,clip.w);
    clip.z*=1.+min(.065,abs(a.r)*.94/max(clip.w,.01));
    if(clip.w<.13)clip=float4(-4.,-4.,2.,1.);
    LightPoint o;o.pos=clip;o.brush=0.;
    if(dot(segment,segment)>1.e-13 && clip.w>1.){
        float4 end=project(p+segment,v);
        // Analytic subframe stroke with a soft circular end cap. The gas
        // between strokes stays dark even at a low temporal sample count.
        float2 st=(end.xy/end.w-clip.xy/clip.w)*v.screen.xy*float2(.5,-.5);
        float wide=min(57.,max(abs(st.x),abs(st.y)));
        float span=length(st)/size;
        float cell=size+2.*wide;
        o.brush=half3(half2(2.*st/size),half(cell/size));
        intensity*=min(1.,.23+2.67*span);
        size=cell;
    }
    o.size=size;o.c=half4(half3(float3(a.c.rgb)*cooling*intensity*m.tint.w*anim),a.c.a);return o;
}
fragment half4 shine(LightPoint in [[stage_in]],float2 coord [[point_coord]],constant View& v [[buffer(0)]],texture3d<half> fog [[texture(0)]]){
    float2 d=coord*2.-1.;
    if(in.brush.z>0.){
        float2 v0=float2(in.brush.xy);
        d*=float(in.brush.z);
        d-=v0*clamp(dot(d,v0)/max(.0001,dot(v0,v0)),-1.,1.);
    }
    float d2=dot(d,d);
    float power=exp(-d2*12.5)+.139*exp(-d2*3.4);
    float trans=fogSample(fog,in.pos.xy/v.screen.xy,v.fwd.w/max(in.pos.z,.000001)).w;
    if(v.eye.z< -3.6&&length(v.eye.xy-float2(-100.,244.))<24.){
        trans*=1.-smoothstep(8.,48.,v.fwd.w/max(.00001,in.pos.z));
    }
    return half4(in.c.xyz*half(power*trans),0.);
}
kernel void accumulate(texture2d<half,access::read> src [[texture(0)]],texture2d<half,access::read_write> dst [[texture(1)]],constant float& weight [[buffer(0)]],uint2 p [[thread_position_in_grid]]){
    if(any(p>=uint2(dst.get_width(),dst.get_height())))return;
    half4 a=src.read(p);if(weight<.99999)a=mix(dst.read(p),a,half(weight));dst.write(a,p);
}
kernel void shrink(texture2d<half> src [[texture(0)]], texture2d<half,access::write> dst [[texture(1)]],constant int& first [[buffer(0)]],uint2 p [[thread_position_in_grid]]){
    float2 wh=float2(dst.get_width(),dst.get_height());if(any(float2(p)>=wh))return;
    float2 uv=(float2(p)+.5)/wh;
    float2 step=.5/wh;
    float3 a=float3(src.sample(linearClamp,uv,level(0)).xyz)*.36;
    a+=float3(src.sample(linearClamp,uv+step*float2(-.81,-.81),level(0)).xyz+src.sample(linearClamp,uv+step*float2(.81,.81),level(0)).xyz+
              src.sample(linearClamp,uv+step*float2(.81,-.81),level(0)).xyz+src.sample(linearClamp,uv+step*float2(-.81,.81),level(0)).xyz)*.16;
    if(first)a*=smoothstep(.115,.84,max3(a));
    dst.write(half4(half3(a),0.h),p);
}
kernel void spread(texture2d<half> low [[texture(0)]],texture2d<half,access::read_write> high [[texture(1)]],constant float& weight [[buffer(0)]],uint2 p [[thread_position_in_grid]]){
    float2 wh=float2(high.get_width(),high.get_height());if(any(float2(p)>=wh))return;
    float2 uv=(float2(p)+.5)/wh;
    float2 step=.88/float2(low.get_width(),low.get_height());
    half3 b=0.h;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
        half w=(i==0?.50h:.25h)*(j==0?.50h:.25h);
        b+=w*low.sample(linearClamp,uv+step*float2(i,j),level(0)).xyz;
    }
    high.write(half4(high.read(p).rgb+b*half(weight),0.h),p);
}
float3 shoulder(float3 x){
    float3 q=max(x,float3(0));
    return saturate((q*(2.51*q+.03))/(q*(2.43*q+.59)+.14));
}
kernel void grade(constant View& v [[buffer(0)]],texture2d<half> src [[texture(0)]],texture2d<half> bloom [[texture(1)]],texture2d<float,access::write> out [[texture(2)]],uint2 p [[thread_position_in_grid]]){
    float2 wh=float2(out.get_width(),out.get_height());if(any(float2(p)>=wh))return;
    float2 uv=(float2(p)+.5)/wh;
    float2 q=2.*uv-1.;
    float2 off=q*dot(q,q)*.00012;
    float3 sharp=float3(src.sample(linearClamp,uv,level(0)).rgb);
    sharp.x=src.sample(linearClamp,uv+off,level(0)).r;
    sharp.z=src.sample(linearClamp,uv-off,level(0)).b;
    float3 g=float3(bloom.sample(linearClamp,uv,level(0)).xyz);
    // Wide-angle lens veiling glare with a fine diffusion layer over bright point sources.
    float2 px=1./wh*clamp(wh.x/1730.,.92,2.7);
    float3 soft=(float3(src.sample(linearClamp,uv+px*float2(.47,.84),level(0)).rgb)+
                 float3(src.sample(linearClamp,uv-px*float2(.47,.84),level(0)).rgb)+
                 float3(src.sample(linearClamp,uv+px*float2(.84,-.47),level(0)).rgb)+
                 float3(src.sample(linearClamp,uv-px*float2(.84,-.47),level(0)).rgb))*.25;
    float3 col=mix(sharp,soft,.29)+g*(.157*v.film.y);

    col*=.818*v.film.x*(1.-.165*dot(q,q));
    col=mix(float3(luma(col)),col,1.026);
    float3 graded=shoulder(col*.92);
    graded+=float3(.0034,.0027,.0060)*(1.-graded);
    graded=mix(float3(luma(graded)),graded,1.003);
    graded=pow(saturate(graded),float3(.462));
    float dither=rand2(float2(p)+fract(v.eye.w*12.59)*161.)-.5;
    graded=(graded+dither*.009)*v.film.z;
    out.write(float4(saturate(graded),1.),p);
}
// The glass is a separate forward pass. The roof, clock hall and shop windows
// transmit the lit world, with edge frosting, bevels and coloured glints.
fragment half4 glazing(Vary s [[stage_in]],constant View& v [[buffer(0)]],
    texture3d<half> fog [[texture(0)]],texture3d<half> field [[texture(1)]],
    texture3d<half> noise [[texture(2)]],device const uint* starts [[buffer(1)]],device const uint* ids [[buffer(2)]],device const Light* lights [[buffer(3)]]){
    float3 p=s.w;float3 rd=normalize(p-v.eye.xyz);
    float3 n=normalize(s.norm);
    if(dot(rd,n)>0)n=-n;
    float rim=pow(1.-saturate(-dot(rd,n)),3.);
    float3 reflection=reflect(rd,n);
    float4 air=fogSample(fog,s.pos.xy/v.screen.xy,v.fwd.w/max(.00001,s.pos.z));
    float2 uv=float2(s.uv);float2 bevel=abs(uv-.5)*2.;
    float noiseA=getNoise(noise,p*.037);
    float patina=getNoise(noise,p*.34);
    float edge=smoothstep(.938,.999,max(bevel.x,bevel.y));
    float3 color=float3(s.col.rgb)*(.53+.66*noiseA+.36*(patina-.5));
    color+=float3(field.sample(cubeEdge,(p+n*2.-giLo)/giExtent,level(1.1)).rgb)*.126;
    color+=sky(reflection,v,noise)*(.19+rim*.81);
    float3 shine=0.;
    uint2 range=listRange(p,starts);
    for(uint i=range.x;i<range.y;i++){
        Light l=lights[ids[i]];float3 d=l.c.xyz-p;float distSq=dot(d,d);
        if(distSq>l.c.w*l.c.w)continue;
        float pulse=saturate(dot(reflection,d)*rsqrt(distSq+.0001));
        shine+=falloff(l,distSq)*pow(pulse,92.)*1.16;
    }
    float opacity=saturate(float(s.col.w)+.38*rim+.11*edge+.11*(patina-.5));
    if(s.type==47u){
        float build=smoothstep(.586,1.,max(bevel.x,bevel.y)+.431*(noiseA-.5));
        float grit=smoothstep(.214,.739,patina+.76*(noiseA-.5)+.631*(getNoise(noise,p*1.53)-.5));
        float show=saturate(.46*noiseA+.51*grit+.69*patina-.386);
        float cloud=pow(saturate(.35*build+.648*show+.38*grit),1.68);
        color=mix(color,mix(float3(.048,.022,.105),float3(.157,.138,.526),cloud),.793+.15*grit);
        color+=float3(.027,.018,.093)*(1.-rim);
        opacity=saturate(opacity+.327*grit*build+.118*(grit-.57)+.062*show);
        shine*=.046;
        edge*=.27;
    }
    color+=float3(.18,.12,.28)*edge;
    return half4(half3(air.xyz+air.w*(color+shine/max(.06,opacity))),half(opacity));
}
