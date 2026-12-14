#pragma once
#include "caravana.hpp"
namespace Viaje::Lago {
// Soft light in the flooded chamber. The little floating petal is a
// practical lamp. Its reflection travels with it across the water.
const Pose island(Manantial::ojo+V{2.34f,1.091f,.578f},-1.219f);
const V high{0,0,.923f};
float second(float t){return (t+.88671994f)*(4.f/6.71237989f);}
Pose lean(float t){
    float a=second(t);
    float f=pulse(a,-.434f,1.158f,1.732f,3.512f);
    return island*Pose(high)*hinge({0,0,.082f},.14f+.359f*f,-.04f-.091f*f,.043f+.137f*f);
}
Pose head(float t){
    float s=second(t);
    float up=smooth(.421f,1.163f,s);
    float see=pulse(s,1.29f,2.362f,2.723f,3.628f);
    float rise=smooth(2.774f,3.942f,s);
    // Start on Miguel. A blink and a small intake of breath precede the nod.
    float warm=1.f-smooth(-.134f,.253f,s);
    float pitch=.665f-.338f*warm-.413f*up+.109f*see-.614f*rise
               +.051f*pulse(s,.173f,.322f,.361f,.666f)
               -.035f*pulse(s,.793f,1.139f,1.252f,1.623f);
    float turn=-1.114f-.182f*warm-.147f*up-.032f*see+.034f*rise;
    float bank=.051f+.067f*warm+.078f*pulse(s,.21f,1.037f,1.381f,2.547f)-.127f*rise;
    Pose r=hinge({},pitch,bank,turn);
    V pos=lean(t)(nape);
    return Pose(pos)*r*Pose(skullAt-nape+V{.031f,-.011f,.014f});
}
void trousers(Part& p) {
    Calaca::FinishSurfaces finish(p);
    using namespace Calaca;
    p.ball(high+Z*.002f,{.131f,.101f,.087f},oliveShade,27,17);
    belt(p,high);
    for(float s:{-1.f,1.f}){
        V a=high+V{s*.068f,0,.011f};
        V b{.113f*s,-.139f+.114f*s,.537f+.031f*s};
        // The shore rises under his front toe. Plant that heel while
        // the back heel lifts slightly as he leans towards the boy.
        V c{.157f*s,-.039f+.147f*s,s<0?.0414f:.0537f};
        V d=unit(b-a);
        Sweep pant{{{a,.079f,.073f},{lerp(a,b,.379f),.062f,.066f},
            {lerp(a,b,.739f),.055f,.061f},{lerp(a,b,s<0?.904f:.821f),.06f,.054f}},X};
        stripe(p,pant,31,.926f);
        fray(p,pant,d,s<0?972:781);
        longBone(p,lerp(a,b,.492f),b,.0271f,Y,.961f);
        knee(p,b,s,false);
        if(s<0){
            Sweep shin{{{b-Z*.013f,.061f,.057f},{lerp(b,c,.204f),.053f,.058f},
                {lerp(b,c,.326f),.055f,.049f},{lerp(b,c,.398f),.054f,.048f}},X};
            stripe(p,shin,26,.821f);
            fray(p,shin,unit(c-b),731);
        }
        longBone(p,b,c,.021f,Y,.832f,-.0018f);
        longBone(p,b+X*.027f*s,c+X*.015f*s,.009f,Y,.795f,.001f);
        if(s>0)winding(p,b,c,.029f);
        V f=unit(V{.225f*s,-1.f,s<0?.060f:-.057f});
        foot(p,c,f,unit(cross(Z,f)),s);
    }
}
} // Viaje::Lago
#include "ofrenda.hpp"
namespace Viaje::Lago {
void offer(World& w){
    for(auto& a:w.assets)if(a.name=="Viejo músico"){
        for(auto& m:a.parts){m=Part(m.lod);trousers(m);}
        a.fixed.clear();a.add(island);a.finish();a.name="Viejo músico";
    }
    auto role=[&](string label,auto model,auto pose){
        auto a=w.model("Cenote  /  "+label,1,[&](Part& p,int){model(p);});
        a->weight=2.648f;
        w.motion.push_back([=](float t){a->move(pose(t));});
    };
    role("Héctor · costillas y abrigo",[](Part& p){Calaca::saco(p);atHeart(p);},lean);
    role("Héctor · sombrero",Calaca::blessing,head);
    role("Héctor · mirada",Calaca::quietEyes,[](float t){
        float a=second(t);
        float f=max(.007f,1.f-1.01f*(blink(a,-.066f)+blink(a,2.773f)));
        float focus=pulse(a,.413f,.608f,1.123f,1.374f);
        float follow=pulse(a,1.112f,1.437f,1.53f,1.984f);
        float rise=smooth(2.667f,3.177f,a);
        float warm=1.f-smooth(-.172f,-.021f,a);
        float x=-.0041f-.0022f*warm-.0019f*focus+.0026f*follow-.0014f*rise;
        float z=-.0046f+.0059f*warm+.0024f*smooth(.087f,.793f,a)+.0039f*focus-.0028f*follow+.0077f*rise;
        // The pupil keeps its shape as the upper lid descends.
        return head(t)*Calaca::lidPose(x,z,f);
    });
    for(float s:{-1.f,1.f})role(s<0?"Héctor · un regalo":"Héctor · manga",
        [=](Part& p){sleeve(p,s);},[=](float t){return arm(t,s);});
    auto firefly=w.model("Cenote  /  El hilo de oro",1,[&](Part& p,int){flower(p);});
    firefly->weight=2.648f;
    w.motion.push_back([=](float t){
        float a=second(t);
        float ignite=pulse(a,.948f,1.224f,1.429f,1.814f);
        float catchLight=pulse(a,2.334f,2.594f,2.79f,3.438f);
        float lamp=.69f+.49f*ignite+4.639f*catchLight+1.154f*smooth(1.577f,2.35f,a);
        lamp*=1.f+2.731f*pulse(a,2.961f,3.62f,4.271f,4.574f);
        firefly->move(petal(t),white,0,lamp);
    });
    V o=Manantial::ojo;
    w.light(o+V{1.31,-.41,2.641},rgb(0xffb475)*.674f,4.52f,1.236f);
    w.light(o+V{2.511,1.882,2.186},rgb(0x76e6ff)*2.089f,2.711f,.951f);
    w.light(o+V{-.957,1.64,1.777},rgb(0x549dff)*2.117f,2.848f,.732f);
}
} // Viaje::Lago
