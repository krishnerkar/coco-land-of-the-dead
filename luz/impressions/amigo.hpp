#pragma once
#include "cast.hpp"
namespace Viaje::Dante {
const V at{.911f,-.218f,.0014f};
Pose paws(float t) {
    // He balances on the timber edge. The paws stay planted during the gallop of the cable.
    float sniff=.0037f*sinf(t*11.3f)+.0091f*sinf(t*3.7f);
    Pose q(at,-1.802f,V(1.005f));
    q.z*=1+sniff;
    return q;
}
Pose face(float t){
    float look=pulse(t,16.811f,18.977f,19.691f,20.873f);
    float returnToCity=smooth(20.67f,22.058f,t);
    float sniff=.084f*sinf(3.343f*t)+.032f*sinf(7.998f*t);
    return paws(t)*hinge({0,.191f,.666f},-.163f+sniff+.211f*look+.099f*returnToCity,
        -.037f+.094f*cosf(3.184f*t)+.181f*returnToCity,.153f-.416f*look-.208f*returnToCity+.078f*sinf(2.91f*t));
}
void tongue(Part& p){
    const Mat rouge(0xcd2246,.129f,74),tip(0xf05369,.113f,74);
    const vector<V> line={{-.022,.401,.597},{-.039,.442,.598},{-.058,.488,.584},
        {-.064,.525,.569},{-.081,.545,.523},{-.091,.541,.499},{-.102,.527,.474},{-.104,.504,.479}};
    auto wave=[=](float u,float v){
        float r=.032f*(.849f+.159f*cosf(3.f*PI*u))*sqrtf(max(.0021f,1.f-sq(smooth(.86f,1.f,u))));
        V v1=pathAt(line,sat(u));
        V d=unit(pathAt(line,min(.99999f,u+.002f))-pathAt(line,max(.00001f,u-.002f)));
        V L=unit(cross(X,d)),e=cross(d,L);
        return v1+e*r*cosf(v)+L*r*(.374f*sinf(v)-.097f*sq(sinf(v)));
    };
    surface(p,[&](float u,float v){return wave(u,tau*v);},[=](float u,float v){
        return mix(rouge,tip,u*u*.721f+.257f*norm(cosf(4*PI*v)));},47,21);
    p.path([&](float u){return wave(.121f+.717f*u,1.569f);},24,.00147f,Mat(0x9b1633,.129,74),5);
}
template<class R>void passenger(World& w,R& role){
    auto take=[&](Part& p,const string& src){
        for(auto &a:w.assets)if(a.name==src){
            p.append(a.parts.front(),Pose());
            return;
        }
        throw std::runtime_error("No model of "+src);
    };
    role("Dante · torso",[&](Part& p){take(p,"Xoloitzcuintle");},paws);
    role("Dante · cola",[&](Part& p){take(p,"Xolo • cola");},[](float t){
        return paws(t)*hinge({0,-.291,.472},.164f+.23f*sinf(5.177f*t),.161f*sinf(7*t),.635f*sinf(6.7f*t));});
    role("Dante · hocico",[&](Part& p){
        take(p,"Xolo • hocico");
        // Open the lower jaw. Keep the upper fangs and tongue on separate pivots.
        for(auto &v:p.v){
            V q=v.p;
            float h=smooth(.641f,.601f,q.z)*smooth(.293f,.446f,q.y);
            v.p.z-=h*.041f;
        }
        for(float side:{-1.f,1.f}){
            strand(p,{{side*.048f,.373f,.576f},{side*.052f,.387f,.582f},{side*.048f,.401f,.615f}},
                .011f,.0017f,bone,12,.0012f,10);
        }
    },face);
    role("Dante · lengua",tongue,[](float t){
        return face(t)*hinge({-.048f,.442f,.62f},.094f*sinf(t*12.84f)+.093f*sin(5.52*t),
            .182f*cosf(10.27f*t),.181f*sinf(6.721f*t));});
    for(float s:{-1.f,1.f}){
        role(s<0?"Dante · oreja izquierda":"Dante · oreja derecha",[&](Part& p){
            take(p,s<0?"Xolo • oreja izquierda":"Xolo • oreja derecha");
        },[=](float t){
            float flap=.094f*sinf(t*9.24f+s*1.7f)+.068f*sinf(t*16.1f);
            float snap=.25f*motion(t,s<0?20.195f:20.417f,.357f);
            return face(t)*hinge({s*.095f,.216f,.762f},.033f+flap-.062f*s,s*(.319f+snap+flap*.69f),.036f+s*.263f);
        });
    }
}
} // Viaje::Dante
