// A new lens for the look across the bridge. Keep the original head joint,
// facial proportions, slender jaw and extraordinary ears. Round the cartilage
// and place the cornea on the plane of the cheekbone for a profile view.
#pragma once
namespace Carta{
void skull(Part& p){
    using namespace Dos;
    Sweep dome{{{0,.099,.666,.002,.002},{0,.104,.672,.029,.038},{0,.115,.677,.053,.062},{0,.141,.682,.089,.101},{0,.193,.689,.119,.129},{0,.255,.695,.123,.134},{0,.307,.693,.097,.098},{0,.335,.685,.073,.072},{0,.372,.677,.063,.054},{0,.424,.672,.051,.041},{0,.458,.672,.045,.035},{0,.493,.672,.024,.028}}};
    dome.skin(p,[](float u,float a){return mix(piel,sombra,smooth(.37,.93,-sinf(a)));},72,54,.0014f);
    Mat wet(0x311520,.009f,71), dark(0x160d1a,.005f,61);
    p.ball({0,.196f,.62f},{.095f,.079f,.093f},piel,36,20);
    p.ball({0,.388,.624},{.0467,.081,.024},dark,37,19);
    p.ball({0,.403,.613},{.056,.094,.019},dark,37,19);
    p.ball({0,.384,.602},{.058,.097,.021},piel,36,22);
    p.ball({0,.436,.626},{.043,.064,.012},Mat(0xa12941,.063f,61),31,16);
    p.ball({0,.493,.684},{.051,.031,.044},Mat(0x261329,0,71),41,23);
    p.path([](float u){return V{0,.523f-.004f*sq(u-.5f),.687f-.024f*u};},12,.00103f,dark);
    Rng r(393);
    for(float s:{-1,1}){
        p.tube({s*.042f,.408f,.61f},{s*.047f,.422,.633},.0083,.0024,blanco,16);
        p.ball({s*.047f,.422f,.633f},.00248f,blanco);
        // Two swept brows, with a subtle break near the crest of the skull.
        auto brow=[&](float u){
            float a=.664f-1.13f*u;
            return V{s*(.08f+.055f*(u-.5f)),.305f-.036f*u,.788f+.018f*sinf(u*PI)-.019f*u};
        };
        for(int i=0;i<23;i++){
            float u=i/23.f,k=(i+1)/23.f;
            p.tube(brow(u),brow(k),.0021f+.008f*sinf(PI*u),.0021f+.008f*sinf(PI*k),pelo,10,false);
        }
        for(int i=0;i<3;i++){
            V o(.051f*s,.414f+.01f*i,.651f+.009f*sinf(i*4.f));
            p.ball(o,.00171f,pelo,8,5);
        }
    }
}
void ears(Part& ear,float side){
    using namespace Dos;

    // A pair of soft layers, one cupped towards the face.
    vector<V> edge=side<0?vector<V>{{-.066,.224,.748},{-.077,.24,.836},{-.11,.24,.895},{-.167,.233,.964},{-.198,.212,.977},{-.195,.185,.925},{-.183,.172,.851},{-.155,.179,.789},{-.098,.185,.756}}:
       vector<V>{{.063,.232,.743},{.076,.243,.837},{.129,.221,.878},{.195,.229,.893},{.247,.274,.868},{.212,.289,.825},{.203,.224,.809},{.169,.204,.754},{.114,.196,.733}};
    auto at=[&](float u){
        int n=int(edge.size());
        float x=fract(u)*n;
        int i=int(x);float f=fract(x);
        V a=edge[(i+n-1)%n],b=edge[i%n],c=edge[(i+1)%n],d=edge[(i+2)%n];
        return b+(c-a)*(.5f*f)+(a*2-b*5+c*4-d)*(.5f*f*f)+(-a+b*3-c*3+d)*(.5f*f*f*f);
    };
    V mid=side<0?V{-.134,.209,.839}:V{.146,.217,.819};
    for(float rev:{1,-1}){
        auto point=[&](float u,float v){
            V q=lerp(mid,at(u),v);
            q.y+=rev*(.006f+.006f*sinf(v*PI))-.047f*(1-v*v)+.011f*sinf(2*PI*v);
            q.x+=.0067f*side*sinf(PI*v);
            return q;
        };
        U first=ear.v.size();
        const int n=99,l=23;
        for(int i=0;i<=n;i++)for(int j=0;j<=l;j++){
            float u=i/float(n),v=max(.001f,j/float(l));
            V normal=unit(cross(point(u+.001f,v)-point(u-.001f,v),point(u,v+.001f)-point(u,v-.001f)));
            Mat m=rev>0?mix(oreja,piel,smooth(.58f,.941f,v)):mix(piel,sombra,smooth(.439f,.98f,v));
            ear.v.emplace_back(point(u,v),normal,m);
            int k=first+i*(l+1)+j;if(i&&j)ear.four(k-l-2,k-1,k,k-l-1);
        }
    }
    ear.path(at,91,.0073f,sombra,10);
}
} // Carta
