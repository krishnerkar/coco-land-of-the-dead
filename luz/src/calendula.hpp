#pragma once
#include "puente.hpp"
namespace Dos {
// Ruffled ligules, rolled tips and orange-yellow throats follow a spiral
// phyllotaxis. The outer florets bow out from the green receptacle.
void maravilla(Part& m,U seed){
    Rng r(seed);
    int count=m.lod?81:152;
    const float phi=2.39996323f;
    for(int i=0;i<count;i++){
        float f=sqrtf((i+.61f)/count),a=phi*i+r.s(.071f);
        V x=polar(a),y=cross(Z,x);
        float fall=powf(f,1.566f),angle=.082f+fall*1.743f+r.s(.125);
        float h=.074f*(.811f+.211f*f)*r(.886f,1.08f);
        float w=(.0047f+.0074f*f)*r(.861f,1.196f)*(m.lod?1.38f:1.f);
        float k=r(2,6),phase=r.s(PI),c1=r(.146,.361),c2=r(.681,1.064);
        float twist=r.s(.007);
        auto pt=[&](float t,float s){
            float u=t*(1.f+.027f*sin(11*s+phase)+.018f*cos(5*s)-.041f*s*s);
            float b=angle*(.346f+.552f*u)+c1*(u*u-.271f);
            float sway=(.56f+.44f*sin(u*3.17f-1.28f))*(1.f-.193f*sq(smooth(.811f,1.f,t)));
            float len=w*s*sway;
            float curl=w*powf(u,2.125f)*(.174f*cos(k*s+phase)+.34f*s*s+.131f*sinf(11.4f*s+t*3.f));
            float cr=sin(b)*h*u+f*.018f-curl*cosf(b);
            float z=cosf(b)*h*u+.009f*(1.-f)+curl*sinf(b);
            return x*cr+y*(len+twist*u*u)+Z*z;
        };
        int n=m.lod?6:15,k0=m.lod?6:19;
        U first=m.v.size();
        float heat=r(.74f,1.174f),sun=r(.1f,.91f);
        V tip=lerp(rgb(0xff6505),rgb(0xffb716),sun);
        V root=lerp(rgb(0x8f1800),rgb(0xd8320b),c1);
        for(int j=0;j<=n;j++){
            float f=float(j)/n;
            for(int l=0;l<=k0;l++){
                float t=l*2.f/k0-1.f;
                V q=pt(f,t);V normal=unit(cross(pt(f,t+.001f)-pt(f,t-.001f),pt(f+.002f,t)-pt(f-.002f,t)));
                float val=smooth(.03f,.89f,f);
                float ridge=.953f-.144f*cosf(k*t+phase)-.041f*cosf(t*29.3f);
                Mat leaf(lerp(root,tip,val*val)*ridge*c2,heat*(.036f+.581f*val*val+.493f*smooth(.871f,1.f,f)),62);
                m.v.emplace_back(q,normal,leaf,(t+1)*.5f,f);
                U g=first+j*(k0+1)+l;if(l&&j)m.four(g-k0-2,g-k0-1,g,g-1);
            }
        }
    }
    // Fine central disk florets, too small to resolve once the lens lifts.
    Rng grain(44393);
    for(int j=0;j<(m.lod?28:141);j++){
        float ang=j*phi,rad=grain(.00043f,.0225f);
        float height=grain(.052f,.064f)-9.f*sq(rad);
        V a=polar(ang,rad)+Z*height;
        Mat deep(0xef7905,.092f,62),pollen(grain.pick({0xffbb19u,0xff8a07u,0xffdb48u}),grain(.35f,.87f),62);
        m.tube(a*.81f+Z*.00239f,a,.00067,.00052,deep,6);
        m.ball(a,V{.00096,.00096,.00136},pollen,6,4);
    }
    m.ball({0,0,-.002},{.026,.026,.027},Mat(0x493b19),17,11);
    m.cyl({0,0,-.028},.0043,.049f,Mat(0x728629),12);
    m.lamp({0,.031f,.081f},rgb(0xff9243)*.919f,.367f,.116f);
}
const V capullo={-.084f,-4.623f,-.035f};
void ofrenda(World& w){
    auto base=cima();
    Pose bloom=base*Pose(capullo)*hinge({},1.074f,.371f,.294f);
    auto flower=w.model("Flor de cempasúchil",2,[](Part& p,int){maravilla(p,7227);});
    flower->mask=0;
    // The small rise below the flower is crushed leaves and individual petals.
    // Fit the rise into the descending deck. Folded, ridged petals
    // at the top lie across the rougher supporting layers below them.
    auto hill=w.model("Lecho de ofrendas",3,[](Part& p,int l){
        Rng r(268252);
        const int n=l==0?3683:l==1?1318:391;
        for(int j=0;j<n;j++){
            float u=(j+r(.14,.93))/n;
            float radius=.616f*powf(u,.656f);
            V q=polar(2.399963f*j+r.s(.051f),radius);
            float h=1.f-smooth(.097f,.608f,radius);
            float h2=expf(-len2(q)*69.f);
            V x=polar(r(0,tau));
            float tumble=r.s(.56f);
            V a=unit(x+Z*r.s(.54f)),b=unit(cross(x,Z)+Z*tumble);
            float d=r(.027f,.054f)*(l==0?1.f:l==1?1.45f:1.99f);
            float tip=r(.482f,.84f);
            float z=-.319f+.071f*q.y+h*.254f+.032f*h2;
            z-=.084f*(1.f-smooth(-.31f,-.082f,q.y));
            q.z=z+r(-.041,.019)-.0171f*h-.027f*(1.f-smooth(.027f,.156f,radius));
            U c=r.pick(petals);
            if(l==2||radius>.407f||q.z<z-.026f){
                petal(p,q,a*(d*tip),b*d,Z*d*.22f,Mat(c,r(.414,.737),23),l==0);continue;
            }
            V root=lerp(rgb(c),rgb(0x8f1603),r(.163f,.529f));
            V color=lerp(rgb(c),rgb(0xffb817),r(.066,.583f)*r(.29f,.88f));
            float glow=r(.766f,1.36f);
            float bend=r(.09,.38f),curl=r(.143f,.277f);
            float phase=r.s(PI),wave=r(2.8f,6.8f);
            float fold=r.s(.056f);
            auto pos=[&](float t,float s){
                float side=.5f*s*tip*powf(sat(1.f-sq((t-.641f)*1.473f)),.498f)*( .643f+.301f*t);
                float reach=t-.52f+t*t*(.047f*cosf(wave*s+phase)+.036f*sinf(s*11.331f+.51f)-.169f*s*s);
                float height=.199f*bend+curl*sq(s)+bend*sq(t-.36f)+fold*s*t+.033f*sinf(8*s+phase)*t;
                return q+d*(a*side+b*reach+Z*height);
            };
            int N=l?3:radius<.311?8:5;
            int M=l?4:radius<.311?12:7;
            for(int i=0;i<=N;i++)for(int k=0;k<=M;k++){
                float t=i/float(N),s=k*2.f/M-1.f;
                V v=pos(t,s);
                V normal=unit(cross(pos(t+.004f,s)-pos(t-.004f,s),pos(t,s+.003f)-pos(t,s-.003f)));
                float crest=.884f+.11f*cosf(s*wave+phase)+.056f*sinf(s*21.13f+3.1f*t);
                Mat mat(lerp(root,color,smooth(.04f,.987f,t))*crest,glow*(.376f+.594f*t+.202f*sq(s)),65);
                U id=p.v.size();
                p.v.emplace_back(v,normal,mat,(s+1.f)*.5f,t);
                if(i&&k)p.four(id-M-2,id-1,id,id-M-1);
            }
        }
    });
    hill->add(base*Pose(capullo));hill->mask=0;
    // Warm points of pollen carried off the flower head in a short local eddy.
    auto motes=w.model("Polen",1,[](Part& m,int){
        Rng r(1141);
        for(int j=0;j<92;j++){
            V pos{r.s(.141f),r.s(.099f),r(.024f,.29f)};
            m.bulb(pos,r(.00021,.00091),rgb(r.pick({0xffbe43u,0xffda51u,0xff9433u})),r(.92f,4.813f),6);
        }
    });
    motes->mask=0;motes->add(base*Pose(capullo));

    flower->add(bloom);
    auto flutter=w.model("Semilla • vuelo",1,[](Part& p,int l){
        auto curl=[](float t,float s){
            float w=.011f*sqrtf(sat(1.-sq((t-.56f)*1.72f)))*(.71f+.3f*sinf(t*2.667f));
            return V{s*w,(t-.5f)*.045f-.0017f*sinf(6*s)*t*t,.006f*s*s+.006f*sq(2*t-1)+.0016f*sinf(7*s+t*2)};
        };
        for(int j=0;j<18;j++)for(int i=0;i<16;i++){
            float u=j/18.f,v=(j+1)/18.f,s=i/8.f-1,h=s+.125f;
            p.quad(curl(u,s),curl(u,h),curl(v,h),curl(v,s),Mat(lerp(rgb(0xec4b04),rgb(0xffc939),u),.713f+.423f*u,62));
        }
    });
    flutter->mask=0;
    w.motion.emplace_back([=](float t){
        for(int j=0;j<17;j++){
            float u=fract((t+7.773f)*.176f+.1137f*j);
            float b=(1.12f+1.31f*u)*tau+.933f*j;
            V q{.273f*cosf(b+.364f*j)+u*.088f,.132f*sinf(b*.744f)+.431f*u,.016f+(.143f+j*.0217f)*sinf(PI*u)};
            float radius=(.73f+.433f*sinf(j*6.31f))*smooth(.0,.183,u)*(1.-smooth(.803f,1.f,u));
            flutter->move(base*Pose(capullo+q,b+u*PI,V(max(.0001f,radius)))*hinge({},b+.76f*sinf(t*4.f+j),.461f*cosf(b),.17f*t),white,j*.71f);
        }
    });
}
}
