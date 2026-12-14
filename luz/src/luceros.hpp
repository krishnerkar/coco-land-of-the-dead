#pragma once
#include "terraces.hpp"
namespace Luceros {
// Clouds of lantern light and the small votives on the roofs. They have
// separate centres of gravity. The air often glows just above a street.
void vigilia(World& w,const Barrio& b){
    const U colors[]={0xff8d42,0xff5231,0xff345b,0xff5ea9,0x237dff,0x24b3ff,0x26e1bd,0x6a52ff,0x6946f2,0xffb262,0xff4654};
    Rng g(491726);
    vector<Asset*> votives;
    for(int v=0;v<22;v++){
        auto a=w.model("Candiles de azotea "+std::to_string(v+1),1,[&](Part& m,int){
            V base=rgb(colors[v%11]);
            int n=g.i(4,9);
            for(int k=0;k<n;k++){
                V x=polar(g.s(PI)),y=cross(x,Z),o=g.around(8.3f)+Z*g(-1.7f,5.3f);
                int qty=g.i(3,12);
                float space=g(.61f,1.41f),sag=g(.31f,1.9f);
                V color=g.yes(.26f)?rgb(g.pick({0xffcc72u,0xff82b2u,0xd9fffau,0x92fbffu,0xfffbb9u})):base;
                float bright=g(1.9f,6.611f);
                for(int i=0;i<qty;i++){
                    float u=i/float(qty-1);
                    V q=o+x*(space*i)-Z*(4.f*sag*u*(1-u))+g.in(.017f);
                    m.bulb(q,g(.067f,.147f),color,bright*g(.64f,1.14f),9);
                }
            }
            for(int k=0;k<42;k++){
                V o=g.around(12.8f)+Z*g(-4.3f,7.4f);
                V c=g.yes(.63f)?base:rgb(g.pick({0xffc572u,0xffe9beu,0x3ac5ffu,0xfe76adu}));
                m.bulb(o,g(.069f,.19f),c,g(.461f,10.4f),9);
            }
            m.bulb({},.298f,base,10.42f,9);
            m.bulb(Z*.073f,.822f,base,.917f,9);
        });
        a->mask=0;
        votives.push_back(a);
    }
    for(auto& s:b.city){
        bool distant=length(s.base)>693;
        for(auto& deck:s.levels){
            if(deck.c.z<32||deck.c.z>619)continue;
            int n=g.i(1,3)+(distant?1:0);
            for(int i=0;i<n;i++){
                int v=g.n(22);V hue=rgb(colors[v%11]);
                float angle=g.s(PI);
                V pos=deck.c+polar(angle,deck.size*g(.693f,1.21f))+Z*g(3.f,13.1f);
                if(dist(pos,Coliseo::plaza.p)<131||dist(pos,Torre::roof.p)<65||dist(pos,Escena::estudio.p)<37)continue;
                if(dist(pos,Foro::patio.p)<53||(pos.y<204&&pos.y> -146&&fabsf(pos.x)<86&&pos.z<107))continue;
                float br=g.yes(.71f)?g(.267f,1.06f):g(1.01f,2.31f);
                float size=distant?1.51f:g(.66f,1.423f);
                votives[v]->add(Pose(pos,g.s(PI),V(size)),white,0,br);
                w.glow(pos+Z*3.3,hue*(g(.273f,1.075f)*br),g(24.f,46.f),{1,1,g(.674f,1.21f)});
                if(!distant)w.light(pos+Z*.67f,hue*(br*2.6f),17.1f,4.38f);
            }
        }
    }
    // Localised pools illuminate different neighbourhoods as the camera clears the ridge.
    w.glow({-21,-22,194},{.086f,.52f,1.857f},87,{1,1,1.487f});
    w.glow({-125,-121,93},{3.12f,.994f,.153f},65,{1,1,.826f});
    w.glow({177,-85,129},{2.36f,.884f,.261f},76,{1,1,.754f});
    w.glow({115,-13,228},{.044f,.829f,2.491f},63,{1,1,1.31f});
    w.glow({48,103,89},{.131f,.444f,1.229f},88,{1,1,1.713f});
    w.glow({-244,-16,191},{.114f,1.418f,2.301f},68,{1,1,1.61f});
    w.glow({-97,23,258},{2.234f,.227f,.093f},62);
    w.glow({30,68,276},{.41f,.291f,1.886f},76,{1,1,.61});
    w.glow({266,-32,191},{.12f,.523f,2.02f},72);
    w.glow({255,-76,183},{1.611f,.116f,.643f},48);
    w.glow({61,-2,127},{.081f,.607f,1.91f},52);
}
}
