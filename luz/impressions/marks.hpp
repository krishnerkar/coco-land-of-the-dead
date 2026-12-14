#pragma once
#include "cinema.hpp"
#include "laud.hpp"
#include "cameo.hpp"
#include "retorno.hpp"
#include <fstream>
#include <sstream>
namespace Carta{
struct Mark{
 float t,u,gain,diffusion,glow;
 Camera cam;
};
struct Shot {
 string name;
 int id,n,spp;
 float shutter;
 vector<Mark> marks;
 vector<int> frames;
 Noche::Take take;
 bool read(std::istream &in){
    int nrender;
    if(!(in>>name>>id>>n>>spp>>shutter>>nrender))return false;
    if(id<50)take=Noche::byID(id);
    marks.resize(n+1);
    Pose base;
    if(id==51||id==57)base=mesa;
    if(id==52)base=Escena::estudio;
    if(id==53)base=Dos::cima();
    if(id==54)base=Coliseo::plaza;
    if(id==55)base=Torre::salon;
    if(id==56)base=Pose(Manantial::ojo);
    for(int i=0;i<=n;i++){
        auto& m=marks[i];
        in>>m.t>>m.u>>m.gain>>m.diffusion>>m.glow;
        if(id>=50){
            Camera& c=m.cam;
            in>>c.eye.x>>c.eye.y>>c.eye.z>>c.target.x>>c.target.y>>c.target.z
                >>c.fov>>c.bank>>c.focus>>c.aperture>>c.exp>>c.haze>>c.bloom>>c.fade;
            c.eye=base(c.eye);c.target=base(c.target);
        }
        if(id==58){auto p=Noche::chase(m.t+20.9125f);m.cam.eye=p(m.cam.eye);m.cam.target=p(m.cam.target);}
        if(i>0)ensure(m.t>marks[i-1].t,"ascending world clock");
    }
    frames.resize(nrender);
    for(int& i:frames){in>>i;ensure(i>=0&&i<n,"frame outside shot");}
    ensure(bool(in),"shot syntax");return true;
 }
 Camera view(float t){
    int j=std::upper_bound(marks.begin(),marks.end(),t,[](float t,const Mark& m){return t<m.t;})-marks.begin();
    j=std::clamp(j,1,n);
    auto &a=marks[j-1],&b=marks[j];
    float f=sat((t-a.t)/(b.t-a.t));
    Camera c;
    if(id<50){
        float u=lerp(a.u,b.u,f);
        // Let the eye of the cenote clear the frame, then breathe before the rescue.
        if(id==16){
            float v=smooth(.076f,.786f,u);
            u+=.184f*v*(.866f-u);
        }
        float cameraU=u;
        if(id==33){
            // Arrive on the bridge on the first answer from the guitar.
            // The actors and the fireworks stay on their original clock.
            cameraU=u+.819f*u*(1.f-u)*smooth(.007f,.488f,u);
        }
        c=take.view(take.local(take.duration()*cameraU));
        if(id==33){
            c.target.z-=1.074f*smooth(.301f,.586f,u);
            c.fade=1.-smooth(.8431f,.996f,u);
        }
        if(id==16){
            float rise=smooth(.245f,.846f,u);
            c.target.z+=16.f*.089f*rise;
            c.fov+=10.84f*rise;
        }
    }else{
        Camera &l=a.cam,&r=b.cam;
        c.eye=lerp(l.eye,r.eye,f);c.target=lerp(l.target,r.target,f);
        c.fov=lerp(l.fov,r.fov,f);c.bank=lerp(l.bank,r.bank,f);c.focus=lerp(l.focus,r.focus,f);
        c.aperture=lerp(l.aperture,r.aperture,f);c.exp=lerp(l.exp,r.exp,f);c.haze=lerp(l.haze,r.haze,f);
        c.bloom=lerp(l.bloom,r.bloom,f);c.fade=lerp(l.fade,r.fade,f);
    }
    c.exp*=lerp(a.gain,b.gain,f);c.haze*=lerp(a.diffusion,b.diffusion,f);c.bloom*=lerp(a.glow,b.glow,f);
    return c;
 }
};
}
