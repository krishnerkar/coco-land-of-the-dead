#pragma once
#include "duet.hpp"
namespace Pasaje {
// Lightly swaying passengers modelled in the local frame of a car.
void traveller(Part& p,int id,V at,float angle,float height,bool seated=true){
    Gente::Dress d(id);d.cargo=false;d.hatwidth=min(.277f,d.hatwidth);
    Part sub(p.lod?2:(id==39?0:1));
    d.build(sub);
    for(auto& v:sub.v){
        v.type&=255;
        if(v.p.z>1.42f)v.c[3]+=F16(.099f);
        if(seated){
            V q=v.p;
            if(q.z<.91f){
                float f=1.-smooth(.38f,.91f,q.z);
                q.y=(q.y*(1.-.51f*f))-.195f*f;q.z+=.327f*f;
                q.x*=.62;
            }
            v.p=q;
        }
    }
    p.append(sub,Pose(at,angle,V(height)));
}
void car(Part& p,int kind){
    Rng g(9331+kind*2);
    traveller(p,39,{3.45,-.32,.874f},PI*.53f,.966f,false);
    traveller(p,g.i(1,31),{3.23,.55,.891f},PI*.47f,.908f,false);
    for(int s:{-1,1}){
        for(int j=-2;j<3;j++){
            if(g.yes(.183f))continue;
            V c{j*.974f+g.s(.106f),s*.783f,.681f+g.s(.034f)};
            float angle=PI*(s>0?1:0)+g.s(.86f);
            if(j==-1)angle+=2.45f;
            traveller(p,g.n(36),c,angle,g(.896f,1.059f));
        }
    }
}
template<class Builder>
void nested(World& w,Asset* source,string name,Builder fill,bool glass=false,float lodCut=.048f){
    auto a=w.model(name,2,[&](Part& p,int l){
        p.glass=glass;
        if(l==0)fill(p);
    });
    a->mask=0;
    // The entire shell has a common screen-size threshold to avoid duplicate panes.
    a->center=source->center;a->radius=source->radius;a->gates={lodCut,.005,.002};
    w.motion.emplace_back([a,source](float t){
        a->animated=source->animated;
    });
}
void riders(World& w,Network& tr,Gente::Ensemble& people){
    for(int i=0;i<6;i++){
        auto gondola=tr.cabs[i];
        nested(w,gondola,"Cristal del teleférico",[&](Part& m){Taller::gondola(m,i,true);},true,gondola->gates[0]);
        nested(w,gondola,"Pasaje del teleférico",[&](Part& m){
            Rng g(1914+i*573);
            for(int s:{-1,1})for(int j=0;j<4;j++){
                float x=-1.73f+j*.996f+g.s(.096f);
                traveller(m,g.n(36),{x,s*.665f,Taller::floorZ+.01f},(s<0?0.f:PI)+g.s(.6f),g(.878f,1.078f),false);
            }
            traveller(m,39,{2.369,0,Taller::floorZ+.102f},PI*.499f,.968f,false);
        },false,.041f);
        auto carBody=tr.trains[i];
        nested(w,carBody,"Salón del tranvía",[&](Part& m){car(m,i);},false,.045f);
        nested(w,carBody,"Cristal del tranvía",[&](Part& m){Taller::trolley(m,i,true);},true,carBody->gates[0]);
    }
    Dueto::couple(w,tr.cabs[0]);
}
}
