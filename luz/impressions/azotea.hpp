#pragma once
#include "streets.hpp"
namespace Azotea {
// La calle de la campana, just before we turn out to the viaduct.
// Each set of windows uses the actual footprint, angle and height of its house.
void planter(Part& p, V c, float d, Rng& r) {
    Mat pot(r.pick({0xad3c36u,0xb85f31u,0x057776u,0x805434u}),.031,Tile);
    p.tube(c,c+Z*d,.55f*d,.767f*d,pot,9);
    p.cyl(c+Z*d*.85f,d*.794,d*.21,Mat(0xedb67e,.031,Tile),10);
    for(int i=0;i<13;i++){
        float a=i*2.39f;V v=polar(a);V t=c+(Z*(1.17f+r(.21f,1.))) *d+v*r(.38f*d,1.48f*d);
        V s=cross(v,Z)*.19f*d;V m=c+Z*d*.81f;
        p.tri(m+s,t,m-s,Mat(r.pick({0x1a7b52u,0x306237u,0x748346u}),.118,Leaf));
        if(i%2==0){
            Mat flower(r.pick({0xf74634u,0xfe8906u,0xffae09u,0xb51154u,0xff1863u}),.52f,Marigold);
            p.ball(t,.293*d,flower,6,4);
            p.ball(t+Z*d*.209f,.148*d,Mat(0xffb800,.736,Marigold),5,3);
        }
    }
}
void mirador(Part& p, const House& h, Rng& g, int side) {
    float a=side*PI*.5f, span=side%2?h.d:h.w, depth=side%2?h.w:h.d;
    Wall f(p,turn(-Y*(depth*.5f+.218f),a),a);
    float w=span*.91;
    int n=max(2,int(span/2.43f));
    Mat main(g.pick({0x713961u,0x158d9bu,0xa3503eu,0xad283cu,0x4456a0u,0x348370u}),.068f,Plaster);
    Mat trim(g.pick({0xfdbb63u,0x89ddcbu,0xffedacu,0xdaa981u}),.082f,Stone);
    auto cord=rgb(g.pick(strings));
    if(h.style==3) {
        f.box(0,h.h*.5f,-.027f,w,h.h-.319f,.128f,main,59);
        for(float s:{-1,1}) {
            f.box(s*w*.489f,h.h*.501f,.018f,.163f,h.h-.32f,.242f,trim);
            for(int i=0;i<2;i++)f.box(s*(w*.433f+.106f*i),h.h*.5f,.073f,.056f,h.h-.21f,.18f,trim);
        }
    }
    for(int j=0;j<h.floors;j++){
        float e=j*h.fh;
        V led=rgb(g.pick({0xff8c47u,0xffbddau,0xffc467u,0x89dce9u,0xd35affu}));
        if(h.style==3){
            for(int i=0;i<n;i++){
                float u=w*((i+.5f)/float(n)-.5f);
                float tw=std::min(w/n*.583f,1.176f);
                bool transom=(j%2==0);
                V tone=rgb(g.pick(filament));
                Mat lamp(tone,g.yes(.73f)?g(.63f,2.076f):.058,Glass);
                f.box(u,e+1.49,.061,tw+.19,2.12,.07,wood);
                f.box(u,e+1.47,.13,tw,1.87,.038,lamp);
                for(float along:{-1,1}) {
                    f.box(u+along*(tw*.5f+.071f),e+1.49,.112,.121,2.14,.174,trim);
                    f.box(u+along*tw*.177f,e+1.49,.19,.041,1.94,.046,darkWood);
                }
                f.box(u,e+1.971,.19,tw,.064,.051,darkWood);
                f.box(u,e+2.513,.124,tw+.431,.147,.364,trim);
                f.box(u,e+.427,.16,tw+.393,.174,.373,trim);
                if(transom){
                    f.arc(u,e+2.397,.192,tw*.58,.394,.112,trim,10,true);
                    for(int m=0;m<7;m++){
                        float v=m/6.f*PI;
                        p.rod(f.at(u,e+2.411f,.18f),f.at(u+tw*.56f*cosf(v),e+2.398f+.382f*sinf(v),.18f),.018f,gilt,5);
                    }
                }
                if(lamp.em>.4f&&g.yes(.46))
                    p.lamp(f.at(u,e+1.67f,.762f),tone*1.071f,4.28f,.826f);
            }
        }
        if((j+side)%2==0&&h.floors>1){
            V a=f.at(-w*.49f,e+.066f,1.091f),b=f.at(w*.49f,e+.066f,1.091f);
            f.box(0,e-.036,.452,w+.36,.187,1.69,trim);
            f.box(0,e-.162,.435,w+.42,.105,1.721,main);
            rail(p,a,b,.801f,blackIron,j==2);rail(p,a,a-f.front*1.07f,.808f);rail(p,b,b-f.front*1.07f,.808f);
            for(int k=0;k<=n;k++){
                float u=w*((k+.044f)/(n+.088f)-.5f);
                p.beam(f.at(u,e-.929f,-.071),f.at(u,e-.14f,1.03f),.119f,bronze);
                if(g.yes(.79f))planter(p,f.at(u,e+.093f,.706f),g(.249f,.48f),g);
                if(k%2==0)sconce(p,f.at(u,e+2.02,.332f),f.front,led,g(1.4,4.3),.811f);
            }
            bulbs(p,a+Z*.84f,b+Z*.84f,.231,.035f,led,3.68f,.273f,true);
            if(g.yes(.47f)){
                // Folded stripes of canvas, projecting above the doors.
                int m=int(w/.379f);
                for(int k=0;k<m;k++){
                    float u=w*(k/float(m)-.5),v=u+w/m;
                    V c=f.at(u,e+2.827f,0),d=f.at(v,e+2.827f,0);
                    V r=f.front*1.381f-Z*.54f;
                    Mat cloth=k%2?Mat(g.pick({0xf6cca4u,0xf9e7bdu}),.18,Cloth):Mat(0xc51b42,.086,Cloth);
                    p.quad(c+r,d+r,d,c,cloth);
                    p.quad(c+r-Z*.22f,d+r-Z*.22f,d+r,c+r,cloth.dim(.68f));
                    p.tri(c+r-Z*.2f,d+r-Z*.2f,(c+d)*.5f+r-Z*.328f,cloth);
                }
            }
        }else if(h.style==3){
            f.box(0,e+.197f,.084,w,.191,.297,trim);
        }
    }
    V a1=f.at(-.5f*w,h.h+.368f,.19f),b1=f.at(.5f*w,h.h+.368f,.19f);
    p.beam(a1,b1,.145,.21f,trim);
    bulbs(p,a1+Z*.086f,b1+Z*.086f,.277f,.073f,cord,6.4,.04,true);
    if(side%2==1){
        V u=f.at(w*.465f,.017f,.214f),v=f.at(w*.465f,h.h,.214f);
        bulbs(p,u,v,.356f,.054f,cord,5.2,0,true);
    }
}
void add(World& w) {
    auto set=w.build("Barrio de la campana • Galerías y faroles",[&](Part& p){
        Rng g(5864);
        for(int i=0;i<100;i++){
            House h(i,i/25);
            for(auto& piece:w.assets[i].fixed){
                Pose m=piece.pose();V o=m.p;
                if(o.z<164||o.z>201||dist(o.xy(),V{181,-82,0})>34)continue;
                Part q;
                for(int side=0;side<4;side++){
                    V d=unit(m.dir(turn(-Y,side*PI*.5f)));
                    if(dot(d,unit(V{147,-162,0}-o.xy()))<-.18f)continue;
                    mirador(q,h,g,side);
                }
                p.append(q,m);
            }
        }
        for(auto [a,b]:vector<std::pair<V,V>>{
          {{161,-73,197.28},{169,-82,192.94}},{{165,-74,202.97},{186,-84,204.21}},
          {{168,-83,196.82},{180,-87,187.24}},{{168,-83,191.57},{183,-84,196.25}},
          {{183,-84,201.14},{192,-92,193.74}},{{190,-93,192.22},{199,-86,188.143}},
          {{190,-93,186.52},{199,-86,191.113}},{{165,-77,185.12},{177,-84,180.432}}}) {
            festoon(p,a,b,dist(a,b)*.133f,.59f,g.bits());
            bulbs(p,a+Z*.6f,b+Z*.27f,.258f,.06f,rgb(g.pick(strings)),4.132f,dist(a,b)*.103f,true);
            for(V x:{a,b}){
                p.rod(x+Z*.48f,x-Z*1.94f,.05f,bronze,5);
                p.bulb(x+Z*.496f,.135f,rgb(0xffba79),6.9f);
            }
        }
    });
    // These meshes are added after the city's one-time lighting bake.
    for(auto& l:set->parts[0].lamps)w.lights.push_back(l);
}
}
