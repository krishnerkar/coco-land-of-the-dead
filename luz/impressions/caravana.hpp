#pragma once
#include "cordoba.hpp"
#include "viento.hpp"
#include "amigo.hpp"
namespace Viaje {
const Pose origin({Taller::porch,0,Taller::floorZ+.015f},-Y,X,Z);
const V neck{0,0,1.093f},headCentre{0,-.017f,1.257f};
Pose body(float t){
    float s=t-19.23f;
    float a=.906f+.048f*sinf(s*.775f)-.031f*sinf(s*1.682f);
    Pose feet({-.558f,-.628f,.044f},a,V(1.057f));
    Pose p=feet*hinge({0,0,.56f},.008f+.012f*sinf(s*2.119f),-.023f*sinf(1.145f*s),-.009f*cosf(1.982f*s));
    p.z*=1.f+.0053f*cosf(s*2.011f);return p;
}
Pose face(float t){
    float sing=pulse(t,17.6f,18.921f,20.36f,21.546f);
    float play=pulse(t,19.96f,20.57f,20.67f,21.511f);
    float beam=smooth(20.742f,22.217f,t);
    float angle=.030f+.159f*sing+.226f*beam-.084f*play+.022f*sinf(3.21f*t);
    float lift=-.247f-.064f*sing+.376f*play-.145f*beam+.035f*cosf(t*4.01f);
    float bank=.072f*sinf(t*1.66f)+.013f-.11f*beam;
    return body(t)*hinge(neck,lift,bank,angle)*Pose(headCentre);
}
Pose gaze(float t){
    float closed=blink(t,17.417f)+blink(t,20.272f)+blink(t,22.643f);
    return face(t)*Chico::wink(closed,.0036f+.0024f*sinf(t*2.286f),.0026f);
}
const V seat{.984f,-.706f,1.097f};
const V nape{-.068f,.002f,.541f},skullAt{-.139f,-.017f,.738f};
Pose hips(float t){return Pose(seat,-.312f);}
Pose rib(float t){
    float a=.032f*sinf(1.691f*t)+.024f*sinf(t*3.397f);
    float listen=pulse(t,17.99f,19.97f,21.453f,23.569f);
    return hips(t)*hinge(Z*.089f,.047f+.026f*listen+.026f*sinf(2.f*t),-.126f-.055f*listen+a,-.017f-.087f*listen);
}
Pose skull(float t){
    float nod=pulse(t,19.98f,20.58f,20.74f,21.473f);
    float admire=smooth(20.891f,22.636f,t);
    return rib(t)*hinge(nape,.091f+.151f*nod-.049f*admire+.034f*cosf(2.11f*t),
        .091f+.057f*sinf(t*1.67f),.029f-.066f*admire+.043f*nod)*Pose(skullAt);
}
Pose calaveraEyes(float t){
    float f=1.f-.967f*(blink(t,18.136f)+blink(t,21.267f));
    return skull(t)*Calaca::lidPose(-.005f-.0012f*sinf(1.23f*t),-.0046f+.003f*smooth(21.22f,22.5f,t),f);
}
void workshop(World& w){
    Asset* gondola=&w.assets[152];
    if(gondola->name!="Teleférico 1")throw std::runtime_error("Missing gondola");
    auto role=[&](string label,auto make,auto rig){
        auto m=w.model("El Mirador  /  "+label,1,[&](Part& p,int){
            if(label.starts_with("Miguel · ")){
                Calaca::FinishSurfaces finish(p);
                make(p);
            }else make(p);
        });
        m->weight=2.7f;
        w.motion.emplace_back([=](float t){
            if(gondola->animated.size()!=1)throw std::runtime_error("Missing lead car");
            Pose stage=gondola->animated[0].pose()*origin;
            m->move(stage*rig(t+.126f));
        });
        return m;
    };
    role("Miguel · rostro y cabello",Chico::cabello,face);
    role("Miguel · mirada",Chico::eyes,gaze);
    role("Miguel · sudadera",Chico::coat,body);
    role("Miguel · mangas",Chico::arms,body);
    role("Miguel · digitación",Chico::fret,[](float t){return body(t)*Pose(Chico::neckAxis*(.007f*sinf(2.4f*t)+.016f*smooth(20.7,21.3,t)));});
    role("Miguel · mano derecha",Chico::strum,[](float t){return body(t)*hinge(Chico::pickElbow,0,Chico::playing(t),.001f);});
    role("Miguel · guitarra",Chico::laúd,[](float t){return body(t)*Chico::stick;});
    role("Héctor · rostro y sombrero",Calaca::crown,skull);
    role("Héctor · ojos",Calaca::eyes,calaveraEyes);
    role("Héctor · chaqueta y pañuelo",Calaca::saco,rib);
    for(float s:{-1.f,1.f})role(s<0?"Héctor · manga izquierda":"Héctor · manga derecha",
        [&](Part& p){Calaca::sleeve(p,s);},[=](float t){return Calaca::followShoulder(hips(t),rib(t),s);});
    role("Héctor · manos",Calaca::hands,hips);
    role("Héctor · cinturón",Calaca::seated,hips);
    for(int j:{0,1}){
        role(j?"Héctor · pierna izquierda":"Héctor · pierna derecha",[&](Part& p){Calaca::leg(p,j);},[=](float t){
            float a=(j?.101f:.061f)*sinf(2.37f*t+j*2.79f)+.027f*cosf(5*t-j);
            return hips(t)*hinge(Calaca::knees[j],a,.022f*sinf(t*2.f),0);
        });
    }
    Dante::passenger(w,role);
    role("Cabina · faroles",[](Part& p){
        // Bounce from the cyan transom, footlights from the street below,
        // and a raking light from the warm station platform off left.
        p.lamp({-1.337f,-.667f,1.87f},rgb(0xff8571)*1.438f,2.09f,.593f);
        p.lamp({.774f,-.24f,1.911f},rgb(0x27deff)*1.712f,1.43f,.539f);
        p.lamp({-.88f,-1.69f,1.734f},rgb(0xffb068)*1.261f,2.93f,1.14f);
        p.lamp({1.878f,-.91f,.301f},rgb(0xff6332)*1.622f,2.283f,.608f);
        p.lamp({.711f,-1.862f,.232f},rgb(0x517cff)*1.041f,2.424f,.947f);
        p.lamp({1.492f,-.659f,.684f},rgb(0xaaddff)*2.679f,1.13f,.514f);
        p.lamp({.874f,-.053f,.668f},rgb(0xff774c)*1.133f,1.318f,.42f);
        for(float s:{-1.f,1.f}){
            V o{1.142f*s,-.103f,1.884f};
            p.cyl(o,.045f,.173f,gold,16);
            p.cyl(o,.062f,.113f,Mat(0xffc387,2.333f,60),12);
            for(int j=0;j<6;j++)p.cyl(o+Z*(.03f*(j-2.5f)),.065f,j==0||j==5?.026f:.004f,clay,12);
            p.lamp(o-Y*.092f,rgb(0xff904c)*.629f,1.473f,.438f);
        }
    },[](float){return Pose();});
}
} // Viaje
