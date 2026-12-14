#pragma once
#include "routes.hpp"
// New southern terraces fill the view east when the crane descends in front
// of the tram. They use the same full building kit and the same rail graph.
namespace Alba {
void cañada(World& w,Barrio& b,Network& n){
    Rng r(86799);
    vector<Stack> more;
    for(auto q:vector<V>{{392,-209,242},{561,-263,352},{769,-216,443},
                         {452,-387,419},{654,-428,342},{816,-396,521},{985,-223,441}}) {
        more.emplace_back(q.xy(),r(23,43),q.z,r.bits()%100000,r.i(0,3));
        auto &v=more.back();b.makeTower(v);
        w.glow(q*.5f+q.xy()*.5f,rgb(r.pick({0xff48d4u,0x665bffu,0x3074ffu,0x932affu}))*1.33f,121.f,V{1,1,1.57f});
    }
    auto tie=[&](int a,int c,float h,float k,float speed){
        V q=more[a].base+Z*h,d=(c<0?b.city[-c]:more[c]).base+Z*k;
        n.straight(q,d,r.n(2),r.bits());
        n.distribute(int(n.track.size()-1),r.i(2,4),speed,r.f(),r.n(6));
    };
    tie(0,1,126,135,10.7);tie(0,3,197,198,-8.9);tie(1,2,245,251,6.13);
    tie(0,-8,78,71,9.411);tie(1,-15,112,125,-10.7);tie(2,5,178,176,9.3);
    tie(1,4,88,88,7.8);tie(4,5,239,231,11.9);tie(6,2,138,133,8.34);
    // The roof lamps in the near bell tower diffuse in two separate banks of mist.
    w.glow({182,-70,184},rgb(0xf23952)*.48f,35,{1,1,.78});
    w.glow({205,-95,168},rgb(0x395eff)*1.287f,43,{1,1,.74});
    w.glow({136,-136,167},rgb(0xc64ccb)*.518f,26);
    w.glow({251,-29,124},rgb(0x2db6ff)*.831f,43,{1,1,.69});
    w.glow({312,11,88},rgb(0xb96cff)*1.436f,61,{1,1,1.29});
    w.light({182.7,-88.4,189.7},rgb(0xff6c38)*4.146,18.85,5.37);
    w.light({189.3,-91.5,197.6},rgb(0xffaf57)*2.643,17.64,4.117);
    w.light({197.8,-91.2,183.6},rgb(0x3da4ff)*3.581,18.91,4.862);
    w.light({168.55,-84.82,190.09},rgb(0xff446c)*3.536,18.46,3.992);
    w.light({193.4,-87.1,201.72},rgb(0xac8aff)*2.774,13.17,4.317);
    w.light({167.2,-65.2,205.26},rgb(0x4dbdff)*2.41,22.44,6.58);
    // Some of these houses are built above a casting of the foundations.
    // Pick out the plaster and the light in these particular windows.
    for(int i=0;i<100;i++){
        for(auto &s:b.houses[i]->fixed){
            V o=s.p.v;
            if(dist(o.xy(),V{182,-80,0})>32||o.z<155)continue;
            s.tint.w=std::clamp(s.tint.w*2.77f,.931f,1.693f);
            s.tint.v*=1.248f;
        }
    }
}
} // Alba
