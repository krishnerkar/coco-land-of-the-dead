#pragma once
#include "cast.hpp"

namespace Viaje::Calaca {
// Smooth sections in local bone space. Each joint ends in a broad, rounded
// contact surface. A little warm dye in the recesses keeps joints legible
// even in the broad light of the skylight over the spring.
const Mat chalk(0xc7b595,.037f,78),marrow(0x73543e,.026f,78),ash(0xaa9272,.036f,78);
float softSign(float f,float power){return copysignf(powf(max(.000001f,fabsf(f)),power),f);}
V shaftAxis(V d,V a){return unit(a-d*dot(d,a));}

void digit(Part& p,V a,V b,float r,float e,V up=Z,bool tip=false,bool close=false,float seed=0){
    V along=unit(b-a);
    V y=shaftAxis(along,fabsf(dot(along,up))<.966f?up:(fabsf(along.y)<.9f?Y:X));
    V x=cross(y,along);
    float bend=.037f*sinf(seed*2.176f),phase=seed*2.237f;
    float margin=min(.00019f,.006f*length(b-a));
    V root=a+margin*along,end=b-margin*along;
    auto point=[&](float u,float v){
        float h=v*PI,c=cosf(h);
        float t=.5f-.5f*softSign(c,tip?.981f:.777f);
        float w=powf(max(.0003f,sinf(h)),tip?.988f:.516f);
        if(tip)w*=1.086f+.626f*bell((t-.135f)/.309f)+.098f*bell((t-.768f)/.276f);
        else w*=.895f+.391f*sq(c)+.029f*smooth(.61f,.91f,t);
        float f=tau*u;
        w*=1.f+.019f*sinf(f*3.f+phase+2.61f*t)+.025f*cosf(4*f+phase-.72f*t);
        float flex=sinf(PI*t);
        float width=w*lerp(r,e,t);
        V q=lerp(root,end,t)+x*r*(bend*flex)+y*r*(.101f*flex+.024f*t);
        return q+x*(width*softSign(cosf(f),tip?.953f:.836f))+
                  y*(width*softSign(sinf(f),tip?.951f:.819f)*(.87f-.085f*c));
    };
    surface(p,point,[&](float u,float v){
        float t=sinf(v*PI),s=tau*u;
        float a=.515f*sq(1-t)+.061f+.023f*sinf(7*s+phase+2*v)+.046f*cosf(4*s+7*v);
        if(tip)a*=1.f-.43f*v;
        a+=.419f*powf(fabsf(cosf(v*PI)),6.2f);
        if(tip&&v>.5f)a*=.17f;
        return mix(chalk,marrow,sat(a));
    },close?25:14,close?20:13);
}

// Flared long bones with an offset ridge. The ends are bilobed instead
// of spherical, so the elbows read as joints in silhouette.
void longBone(Part& p,V a,V b,float r,V up=Y,float weight=1.f,float curve=0,int quality=1){
    V along=unit(b-a);
    V y=shaftAxis(along,fabsf(dot(along,up))<.956f?up:(fabsf(along.y)<.94f?Y:X));
    V x=cross(y,along);
    float gap=min(.00037f,length(b-a)*.011f);
    auto point=[&](float u,float v){
        float h=v*PI,t=.5f-.5f*cosf(h);
        float f=tau*u,s=sinf(f),c=cosf(f);
        float bulge=1.f-.296f*sq(s)*sq(cosf(h));
        float w=(.821f+weight*(.893f*bell((t-.065f)/.083f)+.742f*bell((t-.925f)/.099f)));
        w*=powf(max(.000001f,sinf(h)),.295f);
        w*=1.f+.036f*cosf(3*f+t*2.91f)+.074f*sq(c+fminf(0.f,.08f-s));
        V q=lerp(a+along*gap,b-along*gap,t)+sinf(PI*t)*(x*(curve+r*.138f)+y*r*.114f);
        return q+(x*(c*(1.062f+.098f*(1-t)))+y*(s*bulge))*r*w;
    };
    surface(p,point,[&](float u,float v){
        float f=tau*u;
        float age=.16f+.43f*powf(fabsf(cosf(PI*v)),4.f)+.061f*sinf(f*5.1f+v*1.971f)+
            .033f*cosf(4.f*f+15*v)+.029f*sinf(11*f+16*v);
        return mix(chalk,marrow,sat(age));
    },quality?30:18,quality?33:20);
}
void boneLink(Part& p,V a,V b,float radius) {
    if(length(b-a)<.128f)digit(p,a,b,radius,radius*.91f);
    else longBone(p,a,b,radius,Y,.83f,.0f,0);
}

void carpal(Part& p,V center,V radius,float angle,bool close=false){
    Pose basis(center,angle);
    size_t first=p.v.size();
    surface(p,[=](float u,float v){
        float a=tau*u,b=(v-.5f)*PI,ea=softSign(cosf(b),.741f);
        float bump=1.f+.058f*cosf(3.f*a+angle+v*1.47f)+.016f*sinf(9*a-v*7.14f);
        V q{softSign(cosf(a),.786f)*ea*bump,softSign(sinf(a),.798f)*ea*bump,softSign(sinf(b),.934f)};
        return basis(radius*q);
    },[=](float u,float v){
        return mix(ash,marrow,sat(.293f+.129f*cosf(u*tau*5+v)+.148f*sinf(PI*v)));
    },close?28:17,close?17:12);
    for(size_t j=first;j<p.v.size();j++){
        auto& q=p.v[j];
        float c=2.f*q.v-1.f;
        if(fabsf(c)>.81f)q.norm=normpack(unit(lerp(normunpack(q.norm),Z*(c<0?-1.f:1.f),smooth(.81f,1.f,fabsf(c)))));
    }
}

// The upper arm ends in two rounded condyles.  They straddle the ulna
// when the hand is raised. The radius crosses over towards the thumb.
// Offsets are in metres. Keep the attachment points independent of pose.
void armBone(Part& p,V a,V b,V across,int bone=0) {
    V along=unit(b-a),x=shaftAxis(along,across),y=cross(along,x);
    bool upper=bone==0, ulna=bone<0;
    auto point=[&](float u,float v){
        float phase=tau*u,h=PI*v,t=.5f-.5f*cosf(h);
        float c=cosf(phase),s=sinf(phase);
        float cap=sinf(h)/sqrtf(.054f+.946f*sq(sinf(h)));
        float one=bell((t-.075f)/.092f),two=bell((t-.944f)/.085f);
        float bend=sinf(t*PI);
        float wrinkle=.018f*sinf(phase*4+t*8.141f)+.032f*cosf(phase*3.0f+t*4.83f);
        V q;
        float r,d;
        if(upper){
            float root=bell((t-.065f)/.072f);
            float cleft=smooth(.871f,.985f,t)*bell((cap*c-.081f)/.205f);
            float taper=smooth(.392f,.696f,t);
            float ridge=.123f*bell((t-.324f)/.119f);
            float wid=1.f+wrinkle+ridge*(s+.27f*c);
            r=.0171f+.0145f*root+.0221f*two-.0023f*taper;
            d=.0159f+.0174f*root+.0097f*two-.0014f*taper;
            r*=wid;d*=wid*(1.f-.336f*cleft);
            q=lerp(a-along*.025f,b+along*.014f,t);
            q+=x*(.0041f*one+.0074f*bend-.0037f*two);
            q+=y*(.0062f*one-.0039f*two+.0053f*sinf(t*tau-.7f)*bend);
            q+=along*(.0043f*two*c-.0102f*cleft-.0039f*c*one);
        }else{
            float taper=ulna?1.f-t:t;
            float oneWide=ulna?.0102f:.0051f,twoWide=ulna?.0039f:.0076f;
            float capW=one*oneWide+two*twoWide;
            r=(.0091f+.0018f*taper+capW)*(1.f+wrinkle+.053f*c);
            d=(.0089f+.0013f*taper+capW*.83f)*(1.f+wrinkle+.068f*s);
            q=lerp(a-along*(ulna?.0111f:-.0028f),b+along*.0033f,t);
            q+=x*(bone*(.0059f*bend+.0017f*sinf(t*tau))-.0019f*one);
            q+=y*(.0037f*bend+bone*(.0041f*one-.0023f*two+.0027f*sinf(t*tau)));
            q+=along*(.0027f*c*one-.0028f*two*s);
        }
        q+=x*(cap*r*softSign(c,.858f))+y*(cap*d*softSign(s,.862f));
        return q;
    };
    surface(p,point,[&](float u,float v){
        float f=tau*u,t=.5f-.5f*cosf(v*PI);
        float end=upper?.218f:.273f;
        float age=.085f+end*powf(fabsf(cosf(PI*v)),7.f);
        age+=.041f*sinf(f*6+v*2.72f)+.039f*cosf(f*3+v*6.28f)+.017f*cosf(17*f-v*21.47f);
        if(upper)age+=.483f*smooth(.88f,.992f,t)*bell((cosf(f)-.08f)/.241f);
        else age+=.152f*sq(.5f-.5f*bone*cosf(f));
        return mix(chalk,marrow,sat(age));
    },upper?49:31,43);
}
void forearmPair(Part& p,V b,V c,V elbowAcross,V palmAcross) {
    V ax=unit(c-b);
    for(float s:{-1.f,1.f}){
        V a=b+elbowAcross*(.0144f*s)+ax*(s>0?.0062f:0.f);
        V end=c+palmAcross*(.012f*s)+ax*(s>0?.0014f:0);
        armBone(p,a,end,elbowAcross,s>0?1:-1);
    }
}

// Three irregular, tapered carpal blocks form the heel of the hand.
// Packing them together leaves narrow contact seams in the close-up.
void heel(Part& p,V c,V toward,V side,float size=1.f){
    V d=unit(toward),x=shaftAxis(d,side),up=cross(d,x);
    auto plate=[&](float offset,float breadth,float forward,float length,float tilt,float seed){
        size_t first=p.v.size();
        V root=c+size*(d*forward+x*offset);
        surface(p,[=](float u,float v){
            float a=tau*u,b=(v-.5f)*PI;
            float height=softSign(sinf(b),.748f);
            float span=softSign(cosf(b),.598f);
            float across=span*softSign(cosf(a),.674f);
            float along=span*softSign(sinf(a),.718f);
            float f=1.f+.053f*along+.027f*sinf(seed+tau*u*3.0f+1.617f*v);
            float y=across*breadth*f+tilt*along;
            float h=height*.0131f+.0027f*along+.0023f*across*tilt/.0081f;
            return root+size*(x*y-d*length*along*f+up*h);
        },[=](float u,float v){
            float a=u*tau;
            float age=.163f+.117f*sq(cosf(a*1.5f+seed))+.213f*powf(sinf(v*PI),5.f);
            return mix(chalk,marrow,sat(age+.042f*sinf(a*7.0f+.631f)));
        },23,17);
        for(size_t j=first;j<p.v.size();++j){
            auto &q=p.v[j];
            float h=2.f*q.v-1.f;
            if(fabsf(h)>.8f)q.norm=normpack(unit(lerp(normunpack(q.norm),h<0?-up:up,smooth(.8f,1.f,fabsf(h)))));
        }
    };
    plate(.0004f,.0228f,-.0011f,.0131f,.0011f,.18f);
    plate(-.0159f,.0179f,.0254f,.0169f,.0049f,.71f);
    plate(.0159f,.0158f,.0221f,.0153f,-.0073f,.35f);
}

// The kneecap is a thin triangular shield in front of two larger
// condyles. Its free lower edge leaves a narrow shadow over the tibia.
void knee(Part& p,V b,float side,bool seated){
    V front=unit(V{side*(seated?.217f:.074f),-1.f,seated?.096f:.017f});
    V x=unit(cross(Z,front)),up=unit(cross(front,x));
    for(float s:{-1.f,1.f}){
        V center=b+x*(s*.0161f)-front*.0021f+up*(s*side*.0029f);
        surface(p,[&](float u,float v){
            float a=tau*u,q=(v-.5f)*PI;
            float r=softSign(cosf(q),.718f);
            float z=softSign(sinf(q),.845f);
            float width=.0221f*(.95f-.181f*z+.036f*cosf(3.f*a+v));
            float depth=.0361f*(1.f-.089f*z+.036f*sinf(3*a+s));
            return center+x*(width*r*softSign(cosf(a),.727f))-
                front*(depth*r*softSign(sinf(a),.846f))+up*(.0331f*z);
        },[&](float u,float v){
            float contact=.242f-.19f*sinf(tau*u)+.17f*sq(2*v-1)+.052f*sinf(19*u+27*v);
            return mix(chalk,marrow,sat(contact));
        },23,17);
    }
    surface(p,[&](float u,float v){
        float a=tau*u,q=(v-.5f)*PI;
        float h=softSign(sinf(q),.849f);
        float r=softSign(cosf(q),.704f);
        float width=.0256f*(1.f+.405f*h+.051f*cosf(a*3.f+.71f));
        float depth=.0113f*(.931f+.174f*h);
        V center=b+front*(.04f-.0033f*sq(h))+up*(.005f+.0264f*h);
        return center+x*(side*.0041f*h+width*r*softSign(cosf(a),.736f))-
            front*(depth*r*softSign(sinf(a),.794f));
    },[&](float u,float v){
        float wear=.117f+.097f*cosf(13*u+9*v)+.149f*(1.f-v);
        return mix(chalk,ash,sat(wear));
    },26,19);
}

// Palm against the small calyx. Coordinates in metres, +X distal, +Z up.
// The palm cradles the petal just below (0,0,0). The second and third
// fingers support it while the ring and little fingers turn back in.
constexpr V carpus{-.104f,.0f,-.031f};
void offeringHand(Part& p) {
    size_t first=p.v.size();
    heel(p,carpus,V{1.f,.012f,.117f},Y,1.067f);
    struct Finger {V start,knuckle,joint,tip,nail;float width;};
    const Finger bones[]={
     {{-.063f,-.024f,-.024f},{.002f,-.034f,-.0175f},{.046f,-.041f,-.0082f},{.074f,-.044f,.014f},{.087f,-.044f,.038f},.0117f},
     {{-.059f,-.006f,-.031f},{.009f,-.011f,-.0166f},{.058f,-.013f,-.0109f},{.091f,-.014f,.001f},{.109f,-.015f,.023f},.0121f},
     {{-.06f,.009f,-.03f},{.004f,.012f,-.0181f},{.048f,.015f,-.0125f},{.074f,.015f,.0005f},{.089f,.014f,.022f},.0115f},
     {{-.064f,.024f,-.023f},{-.011f,.034f,-.0167f},{.021f,.041f,-.011f},{.040f,.046f,.001f},{.052f,.048f,.018f},.0099f}
    };
    int j=0;
    for(auto f:bones){
        float r=f.width;
        digit(p,f.start,f.knuckle,1.076f*r,1.054f*r,Z,false,true,j+1);
        digit(p,f.knuckle,f.joint,r,.966f*r,Z,false,true,j+2);
        digit(p,f.joint,f.tip,.946f*r,.89f*r,Z,false,true,j+3);
        digit(p,f.tip,f.nail,.873f*r,.901f*r,Z,true,true,j+4);
        ++j;
    }
    V start{-.085f,-.032f,-.024f},a{-.058f,-.061f,-.009f},b{-.025f,-.07f,.013f},c{.009f,-.066f,.032f};
    digit(p,start,a,.0153f,.0147f,Z,false,true,9);
    digit(p,a,b,.0139f,.0132f,Z,false,true,3);
    digit(p,b,c,.0124f,.0122f,Z,true,true,7);
    // Dye and contact in the crevices between the phalanges.
    for(size_t i=first;i<p.v.size();i++){
        auto& v=p.v[i];V q=v.p;
        float edge=0.f;
        for(Finger f:bones)for(V loc:{f.start,f.knuckle,f.joint,f.tip}){
            edge=max(edge,bell(dist(q,loc)/(f.width*1.14f)));
        }
        float shade=.957f-.484f*edge;
        float crease=bell((q.x+.028f)/.055f)*bell(q.y/.043f);
        float spill=smooth(-.024f,-.006f,q.z)*bell(q.y/.045f)*bell(q.x/.062f);
        float light=.841f+.094f*cosf(q.x*71.f+q.y*29.f)+.053f*sinf(q.z*281.f);
        V color=V{v.c[0],v.c[1],v.c[2]};
        color*=light*shade*(1.f-.209f*crease);
        color=color*V{.96f+spill*.29f,.977f-.112f*spill,1.036f-.32f*spill};
        for(int j=0;j<3;j++)v.c[j]=color[j];
    }
}
} // Viaje::Calaca
