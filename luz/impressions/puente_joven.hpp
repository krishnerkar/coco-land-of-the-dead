#pragma once
#include "cast.hpp"
namespace Viaje {
namespace Chico {
// Eye line is z=0. The chin blends under the round cheek, and the parting
// follows the forehead as the head turns. All distances are metres.
const Rings headShape={
    {-.176,.001,.001,-.070},{-.174,.028,.027,-.068},{-.166,.062,.055,-.059},
    {-.151,.093,.085,-.047},{-.130,.119,.110,-.036},{-.106,.141,.138,-.017},
    {-.077,.155,.152,-.008},{-.052,.161,.159,-.003},{-.026,.159,.160,.001},
    {.000,.155,.162,.005},{.033,.155,.164,.008},{.063,.156,.164,.010},
    {.095,.151,.158,.012},{.131,.132,.144,.014},{.163,.097,.108,.015},
    {.183,.057,.064,.015},{.192,.025,.031,.012},{.194,.001,.001,.012}};
constexpr float eyeRadius=.0471f, yaw=.236f, browClose=.881f, lowerClose=-.047f,
    eyeX=.0566f,eyeY=-.1078f,eyeZ=-.0087f;
Pose orbit(float side){return Pose({side*eyeX,eyeY,eyeZ},side*yaw);}
const Mat sienna(0xbe6444,.047f,74),terracotta(0xb73833,.042f,74),
          cheekRose(0xde543b,.056f,74),chestnut(0x321505,.015f,75),
          lash(0x1a0911,.009f,75),peach(0xd07850,.057f,74);
float browShift(float x,float z) {
    float X=fabsf(x);
    float d=0;
    // The cheek muscle lifts towards the temple. The recess at the inner
    // corner carries up into the glabella and under the eyebrow.
    d-=.0171f*sqexp((X-.086f)/.052f,(z+.048f)/.034f);
    d+=.0068f*sqexp((X-.056f)/.043f,(z-.004f)/.029f);
    d-=.0063f*sqexp((X-.056f)/.071f,(z-.045f)/.017f);
    d-=.0051f*sqexp(X/.069f,(z+.093f)/.028f);
    d+=.0033f*sqexp((X-.064f)/.013f,(z+.097f-.049f*x)/.014f);
    d+=.0019f*sqexp((X-.071f-.58f*(z+.091f))/.007f,(z+.096f)/.022f);
    d-=.0034f*sqexp(X/.043f,(z+.134f)/.017f);
    d+=.0015f*sqexp(X/.027f,(z+.122f)/.006f);
    // Continuous nose bridge, tip, alae, nostrils and philtrum.
    d-=.01182f*sqexp(X/.0242f,(z+.0258f)/.0436f);
    float height=.0168f+.0073f*smooth(-.061f,-.0487f,z);
    float cap=sq(X/.02849f)+sq((z+.055f)/height);
    d-=.01987f*expf(-cap*(.731f+.078f*cap));
    d-=.00927f*sqexp((X-.0299f)/.0108f,(z+.0581f)/.0131f);
    d+=.00186f*sqexp((X-.0405f+.133f*(z+.059f))/.00439f,(z+.059f)/.0116f);
    d+=.0025f*sqexp((X-.0187f)/.0063f,(z+.0678f)/.0038f);
    d-=.0038f*sqexp(X/.0108f,(z+.068f)/.0083f);
    d-=.0018f*sqexp((X-.0086f)/.0045f,(z+.085f)/.0102f);
    // The lidded eye sits in an almond-shaped window in the cheek. Solve
    // the front surface of the moving lid in head coordinates. This allows
    // a soft transition to the skin below, without a raised globe edge.
    if(X<.121f && z>-.071f && z<.052f){
        float R=eyeRadius+.00171f;
        float ratio=sq(R/(R+.0038f));
        float c=cosf(yaw),s=sinf(yaw),dx=X-eyeX;
        float A=c*c+ratio*s*s,B=dx*s*c*(ratio-1.f);
        float C=dx*dx*(ratio*c*c+s*s)+sq(z-eyeZ)-R*R;
        float discr=B*B-A*C;
        if(discr>0.f){
            float shell=eyeY-(B+sqrtf(discr))/A;
            float u=(X-.0643f)/.0358f;
            float h=z+.0097f+.00149f*u;
            float v=h/(h>0?.0404f:.00779f);
            float aperture=1.f-sqrtf(u*u+v*v);
            float offset=-.00174f+.00638f*smooth(-.031f,.096f,aperture);
            float at=fwd(headShape,z,x,.79f)+d;
            float rise=shell+offset-at;
            float rim=smooth(-.106f,.043f,aperture)*smooth(.0f,.012f,sqrtf(discr));
            // Blend the lower lid into the cheek without a contact seam.
            float near=.5f*(rise-sqrtf(rise*rise+.000019f));
            d+=lerp(near,rise,rim);
        }
    }
    return d;
}
float face(float x,float z){return fwd(headShape,z,x,.79f)+browShift(x,z);}
V mark(float x,float z,float front=.00048f){return {x,face(x,z)-front,z};}
// Slightly asymmetric smile. Keep the inner corners straight, then round into
// the lifting cheek. Both lips turn inward where they meet the teeth.
float lipZ(float a,bool upper,bool quiet){
    float r=a*a;
    float edge=quiet?-.1091f+.0068f*r+.0023f*a:-.0991f+.0093f*r+.0026f*a;
    if(upper)return edge+.0011f*bell((fabsf(a)-.202f)/.124f)-.00052f*bell(a/.093f);
    return edge-(quiet?.0129f:.0241f)*(1.f-r)*(.959f+.041f*cosf(PI*a));
}
void smile(Part& p,bool quiet=false){
    const float reach=quiet?.0551f:.0627f;
    auto form=[&](float u,float v){
        float a=2*u-1;
        return mark(a*reach,lerp(lipZ(a,false,quiet),lipZ(a,true,quiet),v),.00114f);
    };
    const Mat hollow(0x200510,.006f,74),tongue(0xbc3336,.043f,74);
    surface(p,form,[&](float u,float v){
        float a=u*2-1;
        return mix(hollow,tongue,(quiet?.043f:.814f)*smooth(.282f,.163f,v+.47f*sq(a+.072f)));
    },61,17);
    // The two central incisors are broader and project very slightly forward.
    const float gaps[]={.00123f,.01542f,.0273f,.0364f,.044f,.050f};
    for(float s:{-1.f,1.f})for(int i=0;i<(quiet?2:4);++i){
        float l=gaps[i],r=gaps[i+1]-.00043f;
        auto toothAt=[&](float u,float v){
            float x=s*lerp(l,r,u),a=x/reach;
            float len=(quiet?.0067f:.0118f)*(i==0?1.f:i==1?.853f:.693f)*(1.f-.69f*sq(a));
            float dome=(1.f-v)*(.00171f*powf(fabsf(2*u-1),3.1f)+.00062f*i*u);
            float z=lipZ(a,true,quiet)-.00047f-(1.f-v)*len+dome;
            return mark(x,z,.00217f+.00038f*sinf(PI*v)+.00054f*sinf(PI*u));
        };
        surface(p,toothAt,[&](float u,float v){
            float c=.61f+.39f*(1.f-.51f*sq(2*u-1.f))*(1.f-.92f*powf(v,1.68f));
            return Mat(0xffe1bd,.084f,78).dim(c*(quiet?.733f:.747f)*(1.f-.072f*i));
        },11,7,int(s));
    }
    for(bool upper:{true,false}){
        float side=upper?1.f:-1.f;
        auto fold=[&](float u,float v){
            float a=2*u-1;
            float w=powf(max(.0001f,1.f-a*a),.621f);
            float z=lipZ(a,upper,quiet)+side*w*v*(upper?.0067f:.0089f);
            float d=lerp(.00171f,-.00012f,v)+.00181f*sinf(PI*v);
            return mark(a*reach,z,d*(.37f+.63f*w));
        };
        surface(p,fold,[=](float u,float v){
            float a=2*u-1;
            Mat m=upper?Mat(0x9e342b,.017,74):Mat(0xc6453a,.046,74);
            return mix(m,mix(sienna,peach,.55f),smooth(.143f,1.003f,v))
                .dim((1.f-.46f*sq(a))*(.61f+.431f*smooth(.023f,.318f,v)));
        },64,10,int(side));
    }
    for(float s:{-1.f,1.f}){
        float x=reach*s,z=lipZ(s,true,quiet);
        V o=mark(x,z,.00014f);
        p.ball(o,{.0018f,.00131f,.00132f},Mat(0x5c1814,.026,74),13,9);
        strand(p,{mark(x-.006f*s,z-.0019f),o,mark(x+.0031f*s,z+.0029f),mark(x+.0036f*s,z+.0061f)},
               .00053f,.00017f,lip.dim(.74f),16,.00043f,6);
    }
}
// When he hears the answer, only a little air has passed his lips.
// The upper incisors catch a trace of window light.
void listening(Part& p){
    auto rim=[](float a,bool upper){
        float edge=-.1038f+.0013f*a-.0022f*a*a-.00074f*bell(a/.162f);
        return upper?edge:edge-.00567f*powf(max(0.f,1.f-a*a),.734f)*(1.f+.193f*a);
    };
    auto gap=[&](float u,float v){
        float a=2.f*u-1.f;
        return mark(a*.0371f,lerp(rim(a,false),rim(a,true),v),.00103f);
    };
    surface(p,gap,[&](float u,float v){return Mat(0x260912,.009f,74).dim(1.f+.37f*sq(2*u-1));},48,8);
    for(float s:{-1.f,1.f}){
        auto toothAt=[&](float u,float v){
            float x=s*(.00117f+.0131f*u);
            float a=x/.0371f;
            float z=rim(a,true)-.00017f-(1-v)*(.00149f-.000774f*sq(2*u-1.f)-.00031f*u);
            return mark(x,z,.00164f);
        };
        cloth(p,toothAt,Mat(0xbb7e60,.042f,78),12,5,int(s));
    }
    for(bool upper:{true,false}){
        float side=upper?1.f:-1.f;
        auto fold=[&](float u,float v){
            float a=2.f*u-1.f;
            float w=powf(max(.0001f,1.f-a*a),.514f);
            float z=rim(a,upper)+side*w*v*(upper?.0052f:.0097f);
            float d=lerp(.00142f,-.00021f,v)+.00183f*sinf(PI*v);
            return mark(a*.0371f,z,d*(.37f+.63f*w));
        };
        surface(p,fold,[=](float u,float v){
            float a=2*u-1;
            Mat m=upper?Mat(0x993525,.017,74):Mat(0xbe4033,.046,74);
            return mix(m,mix(sienna,peach,.47f),smooth(.081f,.931f,v))
                .dim((1.f-.247f*sq(a))*(.648f+.346f*smooth(.013f,.387f,v)));
        },49,13,int(side));
    }
}
// The surprise at the spring is a half breath. The lips ease apart
// without exposing the teeth, then join softly at the corners.
void wonder(Part& p){
    constexpr float reach=.0552f;
    auto rim=[](float a,bool high){
        float edge=-.1018f+.00141f*sq(a)+.00156f*a;
        float w=powf(max(.0001f,1.f-a*a),.816f);
        if(high)return edge+w*(.00078f*bell((fabsf(a)-.269f)/.184f)-.00027f*bell(a/.148f));
        return edge-.0096f*w*(1.f+.071f*a);
    };
    auto gap=[&](float u,float v){
        float a=2*u-1;
        return mark(reach*a,lerp(rim(a,false),rim(a,true),v),.00108f);
    };
    surface(p,gap,[&](float u,float v){
        float a=u*2-1.f;
        return mix(Mat(0x20050e,.007f,74),Mat(0x803027,.019f,74),
                   .316f*sq(1.f-v)*bell(a/.652f)+.252f*a*a);
    },63,12);
    for(bool high:{true,false}){
        float sign=high?1.f:-1.f;
        auto fold=[&](float u,float v){
            float a=2.f*u-1.f;
            float w=powf(max(.00001f,1.f-a*a),.622f);
            float z=rim(a,high)+sign*v*w*(high?.00559f:.00951f);
            float d=.00144f*(1.f-v)-.00012f*v+(high?.00153f:.00222f)*sinf(PI*v);
            return mark(a*reach,z,d*(.571f+.429f*w));
        };
        surface(p,fold,[&](float u,float v){
            Mat body=high?Mat(0x702022,.012f,74):Mat(0xa93931,.027f,74);
            return mix(body,mix(sienna,peach,.14f).dim(.721f),smooth(.182f,.942f,v))
                .dim((1.f-.173f*sq(2*u-1.f))*(.714f+.285f*smooth(.013f,.347f,v)));
        },64,16,int(sign));
    }
}
void ear(Part& p,float s){
    // A soft helix rolls into the lobe, with the concha behind the
    // little tragus. Continue over the back so it reads during the turn.
    const V centre{.1657f*s,-.0183f,-.0465f};
    const V across{.6475f*s,.7621f,0}, outward{.7621f*s,-.6475f,0};
    auto sample=[=](float u,float v){
        float a=tau*u,t=.000041f+(PI-.000082f)*v;
        float r=sinf(t),x=cosf(a)*r,z=sinf(a)*r;
        return V{x,z,cosf(t)};
    };
    // A rounded ledge protects the ear opening. It turns towards the
    // cheek at its root and casts a small crescent under the fold.
    auto ledge=[=](float x,float z){
        float a=(x+.528f)/.436f,b=(z-.058f-.037f*x)/.237f;
        float d=sqrtf(sq(max(a,0.f))+b*b);
        float rise=smooth(1.31f,.544f,d)*smooth(-.972f,-.718f,x);
        float under=bell((d-1.177f)/.237f)*smooth(-.137f,.21f,a-.281f*b);
        return V{rise,under,d};
    };
    auto point=[=](float u,float v){
        V q=sample(u,v);
        float x=q.x,z=q.y,r=length(q.xy());
        float h=.0214f*q.z;
        if(q.z>0){
            float lobe=sqexp((x+.029f)/.652f,(z+.687f)/.322f);
            V pad=ledge(x,z);
            float canal=sqexp((x+.134f)/.484f,(z-.041f)/.563f);
            float cartilage=bell((r-.769f)/.196f)*(.782f+.229f*z+.171f*x);
            float curl=bell((r-.451f)/.131f)*smooth(.036f,.398f,z+.39f*x);
            h+=(.01074f*cartilage-.01379f*canal+.00313f*curl+.00561f*lobe
                    +.0076f*pad.x-.00124f*pad.y)*smooth(0.f,.252f,q.z);
        }else h*=1.22f;
        float w=.0436f*x*(1.f+.129f*z)+.0067f*z;
        return centre+across*w+outward*h+Z*(.0541f*z+.0015f*x);
    };
    auto tint=[=](float u,float v){
        V q=sample(u,v);float x=q.x,z=q.y;
        float f=smooth(.0f,.351f,q.z);
        float radius=length(q.xy());
        V pad=ledge(x,z)*f;
        float bowl=sqexp((x+.122f)/.458f,(z-.013f)/.537f)*f;
        float arch=bell((radius-.542f)/.088f)*smooth(-.172f,.431f,z+.039f*x)*f;
        Mat m=mix(terracotta,peach,.512f+.165f*radius-.338f*bowl+.174f*pad.x);
        m=mix(m,Mat(0x7e2118,.018f,74),.181f*arch+.29f*pad.y);
        float scatter=.086f+.102f*radius+.011f*pad.x-.053f*pad.y;
        return m.dim(.913f-.353f*bowl+.204f*pad.x-.151f*pad.y+.071f*z+.026f*x).lit(scatter);
    };
    int first=p.v.size();
    surface(p,point,tint,72,57,-int(s));
    for(int i=first;i<p.v.size();i++){
        auto& v=p.v[i];
        V q=sample(v.u,v.v);
        float f=smooth(.745f,.126f,length(q.xy()))*smooth(.0f,.297f,q.z);
        V n=normunpack(v.norm);
        v.norm=normpack(unit(lerp(n,outward,f*.724f)));
    }
}
void brow(Part& p,float s,bool quiet,bool spring=false){
    auto arc=[=](float t,float f,float depth){
        float x=s*(.0191f+.0946f*t);
        float z=(quiet?.0528f:.0507f)-.018f*t+.0051f*sinf(PI*t)
                 -.00246f*s-.0091f*sq(t)+.00222f*sinf(PI*t+.97f*s)+.00373f*bell((t-.132f)/.153f);
        if(quiet){
            z=.0324f+.0197f*bell((t+.029f)/.215f)+.0032f*bell((t-.653f)/.192f)
                -.0117f*powf(t,4.f)-.00152f*s+.00138f*sinf(4.93f*t+s);
        }
        if(spring){
            z=.0409f+.0139f*bell((t-.016f)/.228f)+.0039f*bell((t-.569f)/.241f)-.00817f*t-.0142f*sq(t)
               -.00129f*s+.0017f*sinf(4.93f*t+.69f*s);
        }
        float r=.00024f+(.00397f*powf(sat(1.f-t),.661f)+.00132f*sinf(PI*t))*sqrtf(smooth(-.044f,.077f,t));
        z+=r*f*(spring?1.481f:quiet?1.169f:1.f);
        return mark(x,z,depth);
    };
    surface(p,[&](float u,float v){
        return arc(u,2.f*v-1.f,.00121f+.00283f*sinf(PI*v)*(1.f-u));
    },[&](float u,float v){return mix(chestnut,lash,.681f-.31f*u).dim(spring?.376f:1.f);},31,8,int(s));
    Rng rng(s<0?753:204);
    for(int k=0;k<69;k++){
        float t=rng(.003f,.928f),a=rng(-1.11f,1.12f),u=min(.991f,t+rng(.072,.168)),d=rng(.0012f,.00269f);
        V c=arc(t,a,d),e=arc(u,a-.36f+.54f*(1.f-u),d+.00048f);
        p.tube(c,e,rng(.00019f,.00077f),.000068f,mix(chestnut,lash,rng()).dim(rng(.592,1.782)),5,false);
    }
}
void head(Part& p,bool silent=false,bool listen=false) {
    // Denser angular and vertical samples near the centre preserve the
    // nostril crease without a separate joint or shell.
    auto point=[&](float u,float v){
        float x=2.f*u-1.f,z=2.f*v-1.f;
        float a=PI*x*(.373f+.627f*x*x);
        z=.009f+.185f*z-.035f*sinf(PI*z);
        V q=cheek(headShape,z,a,.79f);
        q.y+=browShift(q.x,q.z)*smooth(.017f,-.081f,q.y);
        if(silent)q.y-=.00329f*sqexp((fabsf(q.x)-.066f)/.011f,(q.z+.093f-.049f*q.x)/.018f)
                            *smooth(.012f,-.102f,q.y);
        return q;
    };
    auto pigment=[&](float u,float v){
        V q=point(u,v);float x=fabsf(q.x),z=q.z;
        float fg=smooth(.052f,-.128f,q.y);
        float blush=sqexp((x-.101f)/.047f,(z+.051f)/.035f);
        float bridge=sqexp(x/.0312f,(z+.056f)/.0217f);
        float orbit=sqexp((x-.063f)/.047f,(z-.004f)/.037f);
        float lower=sqexp(x/.051f,(z+.069f)/.0075f);
        float corner=sqexp((x-.061f)/.013f,(z+.098f-.043f*q.x)/.013f);
        float nostril=sqexp((x-.0186f)/.0067f,(z+.0653f)/.0028f);
        float spout=sqexp((x-.040f)/.0046f,(z+.060f)/.0103f);
        float lips=sqexp(x/.049f,(z+.102f)/.014f);
        Mat m=mix(sienna,peach,.843f*bell(z/.131f));
        m=mix(m,cheekRose,(.326f*blush+.247f*bridge)*fg);
        m=mix(m,lip,((listen?.283f:.229f)*lips+.241f*spout+.774f*nostril+.172f*lower+(silent?.018f:.122f)*corner)*fg);
        m=mix(m,Mat(0x53212a,.018f,74),.379f*orbit*fg);
        // Reflected colour from the lower lashes, especially at the canthi.
        float ex=(x-.0643f)/.0358f,ey=z+.0097f+.00149f*ex;
        float margin=sqrtf(ex*ex+sq(ey/(ey>0?.0404f:.00779f)));
        float fold=bell((margin-1.007f)/(ey>0?.171f:.411f));
        m=mix(m,Mat(0x582327,.016f,74),(.725f*fold+.131f*bell((margin-.94f)/.61f))*fg*smooth(1.398f,1.092f,margin));
        float root=sqexp((z-.063f)/.041f,x/.154f)*fg;
        float chin=sqexp((z+.173f)/.021f,x/.109f)*fg;
        float value=1.f-(.121f*lower+(silent?.013f:.136f)*corner+.563f*nostril+.213f*spout)*fg-.427f*root-.226f*chin;
        if(silent&&!listen){
            float light=.686f-.182f*orbit*fg-.059f*fg*bell((z+.125f)/.046f)
                        -.17f*bell((z+.007f)/.061f)*smooth(.146f,.049f,x)*fg;
            float apple=sqexp((x-.0934f)/.047f,(z+.0498f)/.0269f);
            m=mix(m,Mat(0xb85d45,.036f,74),.381f);
            m=mix(m,Mat(0xc4343e,.043f,74),(.318f*apple+.115f*blush+.191f*bridge)*fg);
            value*=light;
        }
        return m.dim(value);
    };
    surface(p,point,pigment,268,184);
    for(float s:{-1.f,1.f}){
        ear(p,s);brow(p,s,listen,silent&&!listen);
        auto nostril=[=](float u,float v){
            float a=2.f*u-1.f;
            float x=s*(.0183f+.00741f*a);
            float z=-.06692f+.0014f*a-.00191f*a*a+(2.f*v-1.f)*.00248f*sqrtf(max(0.f,1.f-a*a));
            return mark(x,z,.00054f);
        };
        surface(p,nostril,[=](float u,float v){
            float line=bell((u-.5f)/.42f)*smooth(.013f,.46f,v);
            return mix(Mat(0x923020,.012f,74),Mat(0x45100b,.006f,74),line);
        },19,8,int(s));
        auto lowerLash=[=](float u){
            float f=.95f*(2.f*u-1.f);
            float z=-.0097f-.00149f*f-.00779f*sqrtf(1.02f-f*f);
            return mark(s*(.0643f+.0358f*f),z,.00042f);
        };
        p.path(lowerLash,36,.00057f,Mat(0x76332b,.026f,74),6);
        Rng freckles(s<0?7846:548);
        for(int k=0;k<28;k++){
            float x=s*freckles(.038f,.115f),z=freckles(-.061f,-.032f);
            if(silent&&!listen){
                p.ball(mark(x,z,.00016f),freckles(.00046f,.00129f),mix(Mat(0x71291a,.011f,74),Mat(0xa84e38,.025f,74),freckles(.12f,.67f)),7,5);
            }else p.ball(mark(x,z,.000119f),freckles(.00037f,.00104f),mix(sienna,lip,freckles(.19f,.61f)),6,4);
        }
    }
    p.ball(mark(.0479f,-.0818f,.00039f),{.00146f,.00112f,.00154f},Mat(0x6f2a19,.018f,74),13,8);
    if(listen)listening(p);else if(silent)wonder(p);else smile(p);
}

// Each orbit contains a cornea and two independently moving lids. Express
// the iris pigment on the spherical section so it never stands off in profile.
V orb(float x,float pitch,float extra=0){
    float r=eyeRadius+extra;
    float h=sqrtf(max(.000003f,1.f-sq(x)))*r;
    return V{x*(r+.0038f),-h*cosf(pitch),h*sinf(pitch)};
}
float seam(float x,float side){
    return -.111f-.134f*x*side-.211f*x*x;
}
void lidMesh(Part& p,bool top,float side,bool spring=false) {
    float s=top?1.f:-1.f;
    auto at=[=](float u,float v){
        float x=sinf((u-.5f)*3.113f);
        float a=seam(x,side)+(top?browClose:lowerClose)+s*2.176f*v;
        if(spring&&top)a+=(.013f-.246f*x*x-.031f*side*x)*bell(v/.283f);
        return orb(x,a,.00137f-.000439f*bell((v-.138f)/.042f)+.00113f*bell((v-.216f)/.127f));
    };
    surface(p,at,[=](float u,float v){
        float q=(u-.5f)*2.f;
        Mat m=mix(sienna,peach,.816f*smooth(.036f,.341f,v));
        float fade=.543f*bell(v/.079f)+(top?.354f:.1f)*bell((v-.143f)/.051f);
        return mix(m,Mat(0x75212b,.025f,74),fade).dim(1.f-.21f*bell(v/.047f)-.149f*sq(q));
    },64,31,top?1:-1);
    auto hem=[&](float u){return at(.281f+.438f*u,.001f);};
    p.path(hem,56,top?.00124f:.000721f,top?lash:Mat(0x7e3027,.058f,74),7);
    if(top){
        for(int i=0;i<24;i++){
            float u=.317f+.361f*(i+.5f)/24.f;
            float f=.5f+(u-.5f)*side;
            V a=at(u,.001f),b=a+V{.00166f*side,-.0033f,-.00014f}*(.46f+f);
            V e=b+V{.0027f*side,-.00132f,.00189f}*f;
            p.tube(a,b,.000741f,.000419f,lash,5,false);
            p.tube(b,e,.000419f,.00009f,lash,5,false);
        }
    }else{
        p.path([&](float u){return at(.348f+.302f*u,.00041f)-Y*.00021f;},31,.000384f,Mat(0xffdbb7,.457f,74),6);
    }
}
void globes(Part& p,bool quiet,bool well=false){
    for(float s:{-1.f,1.f}){
        Part b;
        // The 30 cm catch would put the near pupil behind the inner corner.
        // Bias both irises towards the thumb, keeping both glints visible.
        float x=well?-.021f+.059f*s:(quiet?-.043f:.074f)+.019f*s;
        V aim=unit(turn(V{x,-1.f,well?.197f:quiet?.229f:.311f},-s*yaw));
        V r=unit(cross(Z,aim)),up=unit(cross(aim,r));
        auto point=[=](float u,float v){
            float a=tau*u,t=.000001f+v*1.626f;
            V n=aim*cosf(t)+(r*cosf(a)+up*sinf(a))*sinf(t);
            return n*V{eyeRadius+.0038f,eyeRadius,eyeRadius};
        };
        auto pigment=[&](float u,float v){
            V q=point(u,v);
            V n=unit(q*V{eyeRadius/(eyeRadius+.0038f),1,1});
            float radius=well?.475f:.487f;float x=dot(n,r)/radius,z=dot(n,up)/radius;
            float d=sqrtf(x*x+z*z);
            float side=fabsf(n.x);
            float shade=.446f+.44f*smooth(.728f,.027f,n.z);
            if(d>1.003f||dot(aim,n)<0.f){
                if(well){
                    float edge=smooth(.21f,.723f,side);
                    float shadeLid=smooth(.132f,.612f,n.z);
                    return mix(Mat(0xdcc2a7,.068f,77),Mat(0x976552,.039f,77),edge*.76f)
                        .dim(shade*(.887f-.216f*edge-.151f*shadeLid));
                }
                float duct=smooth(.367f,.891f,side)*.543f;
                return mix(Mat(0xf9dfc9,.096f,77),Mat(0xc08565,.086f,77),duct)
                    .dim(shade*(1.f-.31f*side));
            }
            float a=atan2f(z,x);
            float fibre=.101f*sinf(a*43.f+2.6f*cosf(d*5.f))+.061f*cosf(97.f*a+d*4.8f)
                     +.052f*sinf(141.f*a+7.3f*d);
            float band=smooth(.537f,.661f,d)*(1.f-smooth(.807f,.997f,d));
            float flare=sat(.597f-.512f*z-.141f*x+fibre);
            if(well){
                float hazel=sat(.659f-.36f*z-.168f*x+fibre*1.34f);
                float amber=.553f*(1.f-smooth(.735f,.928f,d))+.055f;
                Mat iris=mix(Mat(0x12070a,.012f,76),Mat(0x6e3215,.023f,76),hazel*amber);
                Mat pupil(0x040207,.001f,76);
                return mix(pupil,iris,smooth(.598f,.679f,d)).dim(.591f+.368f*shade);
            }
            Mat m=mix(Mat(0x1d080b,.009f,76),Mat(0x79300f,.032f,76),flare*band);
            m=mix(Mat(0x0b060a,.008f,76),m,smooth(.565f,.639f,d));
            return m.dim(shade*(.818f+.182f*bell((d-.718f)/.083f)));
        };
        surface(b,point,pigment,111,112,-1);
        auto spark=[&](float x,float z,float rad,Mat m){
            V q=unit(aim+r*x+up*z)*eyeRadius;
            q.x*=1.f+.0038f/eyeRadius;
            b.ball(q+unit(q)*.00017f,{rad,rad*.637f,rad},m,15,10);
        };
        spark(.153f,.073f,well?.00176f:.00142f,glint);
        spark(.187f,.0291f,.000534f,glint.dim(.714f));
        spark(-.252f,-.231f,.000742f,Mat(0xf5ccaf,.410f,76));
        p.append(b,orbit(s));
    }
}
void fixedEyes(Part& p,bool well){
    globes(p,false,well);
    for(float s:{-1.f,1.f})for(bool top:{true,false}){
        Part lid;lidMesh(lid,top,s,well);
        if(well)for(auto& v:lid.v)if(v.type==74){
            v.c[0]*=.702f;v.c[1]*=.623f;v.c[2]*=.659f;
        }
        Pose o=orbit(s);
        if(well)o=o*hinge({},top?.169f:.098f,0,0);
        p.append(lid,o);
    }
}

void eyes(Part& p){fixedEyes(p,false);}
// In the car and at the cenote the eyes share one pose. Rolling the
// shells lets the upper lid travel over the cornea into the cheek.
Pose wink(float closed,float x,float z){
    float f=sat(closed),a=f*.926f;
    return Pose({(1.f-f)*x,0,(1.f-f)*z})*hinge({0,eyeY,eyeZ},a,0,0);
}
void hair(Part& p) {
    const size_t first=p.i.size();
    const Mat night(0x120b14,.009f,75),noir(0x1e1520,.012f,75),silk(0x382832,.018f,75);
    Rng g(4786);
    // The hair parts on his right. Both sides grow from the offset crown
    // and follow a slightly asymmetric temple and nape line.
    auto dome=[&](float a,float m,float off){
        float w=atan2f(sinf(a),cosf(a)),h=fabsf(w);
        float k=1.264f+.294f*smooth(.312f,.962f,h)+.389f*smooth(.754f,1.243f,h)
               -.217f*bell((h-1.479f)/.232f)+.551f*smooth(1.395f,2.674f,h)
               -.186f*bell((w+.197f)/.243f)+.061f*bell((w-.474f)/.382f);
        float t=k*m;
        float f=sinf(t),z=cosf(t);
        float whorl=sq(1.f-m);
        V dir{f*sinf(w),-f*cosf(w),z};
        float c=.0028f*sinf(7*w+.62f+t)*f+.00139f*cosf(16*w+3.3f*t)*f;
        float depth=off+c-.0178f*smooth(2.312f,2.745f,t);
        float nape=smooth(1.77f,2.62f,t);
        return V{-.030f*whorl,.012f+.017f*whorl,.015f}
             + dir*V{.174f+depth,.192f+depth-.029f*nape,.181f+depth-.0062f*smooth(2.471f,2.84f,t)};
    };
    auto contour=[=](float u){
        float a=tau*u,w=fabsf(atan2f(sinf(a),cosf(a)));
        return .997f-.071f*bell((w-.751f)/.513f);
    };
    surface(p,[&](float u,float v){return dome(tau*u,contour(u)*(1.f-.9994f*v),.00018f);},
        [&](float u,float v){return mix(night,noir,.397f+.261f*sinf(7.f*u-v));},112,48);
    // Roll the edge under to the scalp. Seen from below, the far temple
    // stays dark even when the loose locks lift free of his skin.
    surface(p,[&](float u,float v){
        float m=contour(u)+.012f*sq(1.f-v)+.023f*sinf(PI*v);
        return dome(tau*u,m,.00018f-.046f*sq(1.f-v));
    },[&](float u,float v){return mix(night,noir,v*.38f).dim(.56f+.44f*v);},112,12);
    auto lock=[&](float a,float half,float end,float sweep,float loft,int fibres){
        float offset=g(-.041f,.041f),phase=g.s(PI);
        float direction=sweep<0?-1.f:1.f;
        auto sheet=[&](float t,float f,float extra=0.f){
            float u=t,v=powf(sat(t),4.f);
            float width=half*max(.012f,.41f+.698f*sinf(PI*t*.932f)-.592f*v);
            float b=a-sweep*(1.f-u)*(1.f+.317f*t)+offset*sinf(t*PI)
                      +direction*(.032f*sinf(t*PI*1.023f)-.051f*bell((t-.818f)/.132f))
                      +width*f;
            float m=(end-.016f*sq(f)*v)*t;
            float d=.00128f+loft*(.17f+.83f*(1.f-sq(f)))*sinf(PI*t*.891f)
                    +.00072f*sinf(11.73f*f+phase+t*1.31f)+extra;
            return dome(b,m,d);
        };
        auto paint=[&](float u,float v){
            float contrast=.37f+.22f*sinf(19.f*u+phase)+.085f*cosf(53.f*u+phase);
            return mix(night,noir,contrast).dim(.64f+.43f*sinf(PI*v)+.084f*cosf(22.f*u));
        };
        surface(p,[&](float u,float v){return sheet(1.f-v*.983f,2.f*u-1.f);},paint,11,27);
        // Each strand is a narrow tapered ribbon with a slight parabolic
        // lift. Its normal follows the growth surface through the curl.
        for(int i=0;i<fibres;i++){
            float f=g.s(.971f),m=g(.15f,.519f),tail=g(.949f,1.058f),df=g.s(.237f);
            float thick=g(.0091f,.0407f),height=g(.0001f,.00187f);
            float flare=g(.00018f,.00281f);
            Mat hue=mix(night,silk,g(.033f,.483f)).dim(g(.533f,1.51f));
            auto path=[&](float t,float side){
                float u=lerp(m,tail,t);
                float spread=thick*(1.f-.89f*powf(sat(t),3.1f));
                return sheet(u,f+df*t+spread*side,height+flare*sinf(t*PI));
            };
            const int n=16;
            int base=p.v.size();
            for(int j=0;j<=n;j++){
                float t=float(j)/n;
                V left=path(t,-1),right=path(t,1);
                V normal=unit(cross(path(t+.004f,0)-path(t-.004f,0),right-left));
                if(dot(normal,left-Z*.009f)<0)normal=-normal;
                p.v.emplace_back(left,normal,hue,t,0.f);
                p.v.emplace_back(right,normal,hue,t,1.f);
                if(j){
                    int z=base+2*j;
                    p.four(z-2,z,z+1,z-1);
                }
            }
        }
    };
    const float part=-.248f;
    for(int j=0;j<48;j++){
        float f=(j+.5f)/48;
        float a=part+f*tau+g.s(.042f);
        float h=fabsf(atan2f(sinf(a),cosf(a)));
        float sideways=j<25?g(.361f,.813f):-g(.197f,.601f);
        float l=h<.86f?g(.962f,1.019f):g(.991f,1.048f);
        lock(a,g(.109f,.217f),l,sideways,g(.0049f,.0121f),h<1.72f?19:11);
    }
    // Wisps brush the upper brow and interrupt the clean hairline.
    for(int j=0;j<12;j++){
        float a=part+.041f+.0974f*j;
        float end=1.009f+.041f*bell((a-.221f)/.121f)+g.s(.022f);
        lock(a,g(.056f,.131f),end,g(.568f,1.11f),g(.008f,.017f),16);
    }
    // Loose forelock. The tips leave the primary volume and turn across
    // the forehead, then dissolve into thinner individual hairs.
    for(int lockId=0;lockId<14;lockId++){
        float f=float(lockId)/13;
        float w=g(.0071f,.0141f),variant=g.s(.0089f),layer=g(.001f,.005f);
        float left=f<.09f?-.025f:0;
        vector<V> guide={{-.049f+f*.036f,0,.180f-.011f*f},
          {-.061f+.081f*f,0,.138f+.009f*f},{-.052f+.128f*f,0,.085f+.016f*f},
          {-.035f+.136f*f+.5f*left,0,.066f+.017f*f+variant},
          {.002f+.134f*f+left,0,.0501f+.019f*sinf(PI*f)-.003f*f+variant+.0081f*bell(f/.261f)}};
        auto lockAt=[&](float t,float bias,float extra=0.f){
            V q=pathAt(guide,t);
            V d=unit(pathAt(guide,t+.002f)-pathAt(guide,t-.002f));
            float width=w*(.73f+.296f*sinf(t*PI)-.716f*powf(t,3.72f));
            q+=V{-d.z,0,d.x}*width*bias;
            float cx=q.x+.015f*sq(1.f-t);
            float root=sqrtf(max(.018f,1.f-sq(cx/.176f)-sq((q.z-.015f)/.188f)));
            float y=.012f-.193f*root;
            q.y=y-(.0047f+layer+.0053f*(1.f-bias*bias))*sinf(t*PI*.864f)-extra;
            float brush=smooth(.614f,1.02f,t);
            q.y=lerp(q.y,face(q.x,q.z)-.0061f-layer-extra,.847f*brush);
            return q;
        };
        surface(p,[&](float u,float v){return lockAt(1.f-v*.984f,2.f*u-1.f);},
            [&](float u,float v){return mix(night,noir,.61f+.174f*sinf(u*27.f+f*4.f));},12,32);
        for(int j=0;j<20;j++){
            float lane=g.s(1.171f),lift=g(.00072f,.00371f),drop=g.s(.0063f),tip=g.s(.0096f);
            auto line=[&](float t){
                V q=lockAt(.113f+t*.887f,lane,lift);
                return q+V{tip,0,drop}*powf(t,3.3f);
            };
            V a=line(0);
            Mat hue=mix(night,silk,g(.009f,.289f));
            for(int i=1;i<=16;i++){
                float t=float(i)/16.f;
                V q=line(t);
                float r=.000281f*(1.f-.816f*t*t);
                p.tube(a,q,r+.00002f,r,hue,4,false);a=q;
            }
        }
    }
    for(int i=0;i<64;i++){
        float a=g.s(PI),lean=g(-.43,.49),m=g(.044,.79),tail=min(1.019f,m+g(.108f,.426f));
        if(i<12){a=g(-2.34f,2.34f);m=.014f;tail=g(.166f,.376f);}
        float loft=g(.0051f,.0166f);
        auto tip=[&](float t){return dome(a+lean*t,lerp(m,tail,t),.004f+loft*sinf(PI*t*.72f));};
        p.path(tip,15,g(.000186f,.000373f),mix(night,silk,g(.214,.648)),4);
    }
    for(float side:{-1.f,1.f}){
        for(int i=0;i<4;i++){
            float a=side*(1.022f+.04f*i);
            lock(a,.071f,1.f+.108f*sinf(i*PI/3.f),side*.243f,.0061f,8);
        }
    }
    // Tapered side locks curve back into the temple. Ribbon normals
    // follow the sweep to avoid a bright specular on every single hair.
    for(float side:{-1.f,1.f})for(int i=0;i<41;i++){
        float angle=side*(.426f+.0199f*i+g.s(.029f));
        float lean=side*g(.102f,.412f),twist=g.s(.051f);
        float end=g(.989f,1.031f)+.0218f*bell((fabsf(angle)-.714f)/.131f);
        float arc=g(.0019f,.0081f);
        int n=14;
        for(int j=0;j<8;j++){
            float lane=g.s(.029f),shift=g.s(.059f),drop=g.s(.029f);
            float width=(j==0)?g(.0113f,.0417f):g(.00176f,.00461f);
            Mat hue=mix(night,silk,g(.013f,.239f));
            auto fibre=[&](float t,float offset){
                float taper=.087f+.913f*(1.f-powf(sat(t),2.3f));
                float a=angle-lean*(1.f-t)+twist*sinf(t*PI)+lane+shift*sq(t)+width*offset*taper;
                float v=lerp(.587f,end+drop,t);
                float lift=.00138f+arc*sinf(t*PI)-.0032f*smooth(.791f,1.022f,t);
                return dome(a,v,lift);
            };
            int base=p.v.size();
            for(int k=0;k<=n;k++){
                float t=float(k)/n;
                V a=fibre(t,-1),b=fibre(t,1);
                V normal=unit(cross(fibre(t+.002f,0)-fibre(t-.002f,0),b-a));
                V tangent=unit(b-a);
                if(dot(normal,a-Z*.009f)<0)normal=-normal;
                normal=unit(normal+tangent*(.161f*sinf(7.f*t+angle*3.f)+shift*4.36f));
                p.v.emplace_back(a,normal,hue,t,0.f);
                p.v.emplace_back(b,normal,hue,t,1.f);
                if(k){
                    int z=base+2*k;
                    p.four(z-2,z,z+1,z-1);
                }
            }
        }
    }
    // As a ribbon turns past the hairline, keep its visible face on the
    // same side as the outward normal used by the viewport and exporter.
    for(size_t j=first;j<p.i.size();j+=3){
        auto &a=p.v[p.i[j]],&b=p.v[p.i[j+1]],&c=p.v[p.i[j+2]];
        V normal=normunpack(a.norm)+normunpack(b.norm)+normunpack(c.norm);
        if(dot(cross(b.p-a.p,c.p-a.p),normal)<0.f)std::swap(p.i[j+1],p.i[j+2]);
    }
}
void cabello(Part& p) {head(p);hair(p);}
} // Chico
} // Viaje
