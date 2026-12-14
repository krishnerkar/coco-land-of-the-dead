#pragma once
#include "animal.hpp"
// Workshop for the passengers. Right-handed, Z is up, -Y is toward us,
// the origin is at the centre of the semicircular veranda floor.
namespace Viaje {
using Bestia::pathAt;
using Bestia::Girth;
using Bestia::Sweep;
using Bestia::mix;
using Viajero::hinge;
const Mat iris(0x803417,.041f,76), lacquer(0x1c0c16,.021f,76), eye(0xffede1,.327f,77),
    darkEye(0x100b19,.022f,76), glint(0xfffffb,1.961f,60),wet(0xfab762,.571f,76),
    skin(0xca7545,.082f,74),rosy(0xe45f39,.066f,74),lightSkin(0xe6905e,.132f,74),lip(0xa03927,.072f,74),
    locks(0x201724,.019f,75),sable(0x2c1b26,.016f,75),shadow(0x100a13,.022f,75),
    bone(0xf1dabc,.12f,78),tooth(0xffebc8,.185f,78),aged(0xd19a6f,.105f,78),boneDry(0xe5bd86,.105f,78),
    ink(0x170f21,.024f,75),dark(0x311831,.025f,75),gold(0xd98a3a,.146f,6),
    sail(0xebc8a4,.051f,45),clay(0x90462c,.032f,45),cream(0xffecd6,.082f,45),
    brick(0xb7281c,.035f,45),red(0xda1c23,.076f,45),cuff(0xbc1520,.055f,45),wine(0x690f29,.022f,45),
    ribbon(0xe85d34,.157f,45),charcoal(0x2b2230,.039f,45),cotton(0x51425c,.029f,45),sand(0xc37637,.144f,45),
    violet(0x6b396d,.052f,45),purple(0x472451,.051f,45),aubergine(0x331540,.051f,45),
    frost(0xfff0c2,.216f,78),navy(0x243353,.012f,45),denim(0x43547a,.044f,45);
float bell(float x){return expf(-x*x);}
float sqexp(float x,float y){return expf(-x*x-y*y);}
float norm(float x){return .5f+.5f*x;}
void strand(Part& p,vector<V> shape,float a,float b,Mat color,int steps=19,float swell=.0f,int sides=8){
    auto r=[=](float f){return max(.00012f,lerp(a,b,f)+swell*sinf(f*PI));};
    V v=shape.front();
    for(int i=1;i<=steps;i++){
        float u=float(i)/steps;
        V q=pathAt(shape,u);
        p.tube(v,q,r(u-1.f/steps),r(u),color,sides,false);
        v=q;
    }
}
void oval(Part& p,V o,V x,V y,V z,Mat m,int n=23,int k=13){
    Part b;
    b.ball({},{length(x),length(y),length(z)},m,n,k);
    p.append(b,Pose(o,unit(x),unit(y),unit(z)));
}
void stitch(Part& p,V a,V b,float r,Mat m){
    p.tube(a,b,r,r,m,9,false);
    p.ball(a,r,m,10,6);p.ball(b,r,m,10,6);
}
template<typename F,typename M>void surface(Part& p,F point,M ink,int nu,int nv,int dir=1){
    int base=p.v.size();
    for(int i=0;i<=nu;i++)for(int j=0;j<=nv;j++){
        float u=float(i)/nu,v=float(j)/nv;
        V a=point(u+.00086f,v)-point(u-.00086f,v);
        V b=point(u,v+.00116f)-point(u,v-.00116f);
        V n=unit(cross(a,b)*float(dir));
        p.v.emplace_back(point(u,v),n,ink(u,v),u,v);
        int k=base+i*(nv+1)+j;
        if(i&&j){
            if(dir>0)p.four(k-nv-2,k-1,k,k-nv-1);
            else p.four(k-nv-2,k-nv-1,k,k-1);
        }
    }
}
template<typename F>void cloth(Part& p,F point,Mat m,int nu=22,int nv=18,int dir=1){
    surface(p,point,[=](float,float){return m;},nu,nv,dir);
}
// Surface of revolution with independent sagittal and coronal profiles. The
// face is a single curved form, with the cheek and orbital muscles modelled
// in that surface instead of being pasted on the silhouette.
struct Ring{float z, w, d, c;};
using Rings=vector<Ring>;
V profile(const Rings& r,float z){
    int i=0;while(i+2<r.size()&&r[i+1].z<z)i++;
    auto q=[&](int k){
        auto t=r[std::clamp(k,0,int(r.size())-1)];return V{t.w,t.d,t.c};
    };
    float f=sat((z-r[i].z)/(r[i+1].z-r[i].z));
    return Bestia::cardinal(q(i-1),q(i),q(i+1),q(i+2),f);
}
V cheek(const Rings& r,float z,float a,float exponent=1.f){
    V q=profile(r,z);
    return {q.x*sinf(a),q.z-q.y*copysignf(powf(fabsf(cosf(a)),exponent),cosf(a)),z};
}
float fwd(const Rings& r,float z,float x,float exponent=1.f){
    V q=profile(r,z);
    return q.z-q.y*powf(max(.000133f,1-sq(x/q.x)),.5f*exponent);
}
void cigar(Part& p,V a,V b,float start,float middle,float end,Mat dye,V axis=X,float noise=.00081f,int k=22) {
    Sweep q{{{a,start,start},{lerp(a,b,.17f),lerp(start,middle,.42f),lerp(start,middle,.43f)},
        {lerp(a,b,.54f),middle,middle},{lerp(a,b,.83f),lerp(middle,end,.59f),lerp(middle,end,.55f)},{b,end,end}},axis};
    q.skin(p,dye,k,22,noise);
}
void irisDetail(Part& p,float side,float R,Mat tint,float life=1.f) {
    // The pupil cap is convex, with a limbal ring and two lights on the cornea.
    p.ball({0,0,0},{R,.386f*R,1.047f*R},lacquer,42,21);
    p.ball({0,-.04f*R,0},{R*.899f,R*.374f,.928f*R},tint,47,26);
    Rng r(side>0?365:393);
    for(int i=0;i<84;i++){
        float a=i*tau/84;
        V d(cosf(a),0,sinf(a)*1.03f);
        V q=R*d;
        float w=r(.708,.857);
        V start=q*.531f-Y*R*.348f,stop=q*w-Y*R*(.058f+.362f*sqrtf(1.-sq(w/.91f)));
        p.tube(start,stop,R*.032f,R*.0051f,Mat(0xf28a31,.22f,76).dim((.5f-.33f*sinf(a))*r(.4f,.996f)),5,false);
    }
    p.ball({0,-.183f*R,.047f*R},{.694f*R,.298f*R,.777f*R},darkEye,40,22);
    p.ball(V{-.32f,-.474f,.423f}*R,V{.19f,.061f,.177f}*R,glint.dim(life),21,11);
    p.ball(V{-.067f,-.49f,.509f}*R,V{.061f,.042f,.059f}*R,glint.dim(.817f),13,7);
    p.ball(V{.419f,-.432f,-.47f}*R,V{.077f,.038f,.122f}*R,wet,13,7);
    p.ring(-Y*R*.311f,X*R*.776f,Z*R*.849f,R*.025f,Mat(0xffc580,.49,76),14,5,PI*1.234f,PI*1.554f);
}
Pose centered(V pivot,V size){
    return Pose(pivot-pivot*size,0,size);
}
float pulse(float t,float a,float b,float c,float d){return smooth(a,b,t)-smooth(c,d,t);}
float blink(float t,float at){return pulse(t,at-.103f,at-.011f,at+.022f,at+.144f);}
float motion(float t,float c,float length){return sinf(sat((t-c)/length)*PI);}
} // Viaje
