#pragma once
#include "barrancas.hpp"
// Ten smaller customs houses. The bases are built from lake level up, with
// separate processional stairs. Their back roads run into the lowest terraces.
namespace Calzada{
using namespace Estacion;
const Mat porphyry(0x8c7076,.061f,Stone),lip(0xab8f89,.16f,Stone),malva(0x6a5d68,.087f,Stone);
void plinths(Part& p,float height){
    const int n=height>60.f?6:5; float dz=height/n;int lod=p.lod;
    for(int j=0;j<n;j++){
        float width=52.32f+12.27f*(n-1-j);
        V c=Z*((j+.5f)*dz-height);
        p.box(c,{width,width,dz+.021f},porphyry.dim(.83f+j*.039f));
        V x=c+Z*(dz*.5f);
        p.box(x-Z*.288f,{width+.84f,width+.84f,.451f},lip);
        if(lod<2){
            p.box(x-Z*1.198f,{width+.176f,width+.176f,.295f},malva);
            p.box(x-Z*1.43f,{width+.14f,width+.14f,.13f},lip);
            p.box(c-Z*(dz*.5f-.312f),{width+.581f,width+.581f,.623f},malva);
        }
        for(int k=0;k<4;k++){
            V n=polar(k*PI*.5f),side=cross(Z,n);
            V a=x+n*(width*.5f+.48f);
            float half=width*.5f+.38f;
            for(float sign:{-1.f,1.f}){
                V u=side*sign;
                float gap=k==3?8.63f:5.48f;
                V b=a+u*gap,d=a+u*half;
                bulbs(p,b+Z*.057,d+Z*.057,.405f,.101f,rgb(0xffdf9c),9.27);
                p.beam(b-Z*.057,d-Z*.057,.097,.079,Mat(0xffca95,1.51,Glass));
                int count=int((half-gap)/3.47f);
                for(int i=0;i<count;i++){
                    V v=lerp(b,d,(i+.5f)/count);
                    if(lod<2){
                        V q=v-n*.539f-Z*(dz*.49f);
                        p.prism(q,u*3.131f,n*.331f,Z*(dz-3.24f),malva);
                        p.prism(q+n*.113,u*2.68f,n*.315f,Z*(dz-3.751f),porphyry);
                        if(!lod){
                            V o=q+n*.216;
                            p.prism(o,n*.43f,u*1.16f,Z*1.27f,lip);
                            p.prism(o+n*.164,n*.367f,u*.731f,Z*.86f,Estacion::shadow);
                            p.prism(o+n*.271,n*.31f,u*.346f,Z*.464f,porphyry.dim(1.33f));
                        }
                    }
                    if(i%3==0)p.lamp(v+n*.696f-Z*.211f,rgb(0xffbe94)*2.87f,10.6f,1.86f);
                }
            }
        }
    }
    p.block(-Z*(height*.5f),{67,67,height},porphyry.c);
    for(int k=0;k<4;k++){
        V n=polar(k*PI*.5f),s=cross(Z,n);
        V begin=n*26.134f,end=n*(height>60.f?66.81f:59.8f)-Z*height;
        float w=k==3?17.27f:9.65f;
        p.beam(begin-Z*.439f,end-Z*.439f,w,1.407f,porphyry.dim(.74));
        int count=ceilf(height/.295f);
        if(lod<2)for(int j=0;j<count;j++){
            V where=lerp(begin,end,(j+.5f)/count);
            p.prism(where-Z*.13f,s*w,n*(.084+length((begin-end).xy())/count),Z*(height/count+.082f),lip.dim(j%2==0?.74f:.789f));
        }
        for(float sign:{-1.f,1.f}){
            V a=begin+s*(.5f*w+.608f)*sign,b=end+s*(.5f*w+.608f)*sign;
            p.beam(a-Z*.199,b-Z*.199,1.319f,2.53f,malva);
            p.beam(a+Z*1.64f,b+Z*1.64f,1.56f,.63f,porphyry);
            p.beam(a+Z*2.115f,b+Z*2.115f,.934f,.251f,lip);
            bulbs(p,a+Z*2.466f,b+Z*2.466f,1.f,.126f,rgb(0xffac61),6.1f);
            for(int j=0;j<8;j++){
                V where=lerp(a,b,(j+.45f)/8.f);
                p.lamp(where+Z*3.6f,rgb(0xff915f)*2.23f,9.f,2.24f);
            }
        }
    }
}
void court(Part& m){
    int l=m.lod;
    pavement(m,Z*.017f,52.58,52.58,lip,1.275f,1.213f);
    for(int i=-2;i<=2;i++){
        Part p(l);tower(p,i);
        m.append(p,Pose({stride*i,.811f,0}));
        if(i<2){
            Part arch(l);passage(arch,i);m.append(arch,Pose({0,.811,0}));
        }
    }
    for(float k:{-1.f,1.f}){
        for(int i=0;i<3;i++){
            float h=5.18f-i*1.44f;
            V c{(20.237f+1.69f*i)*k,.811f,0};
            ashlar(m,c+Z*h*.5f,{1.701f,3.892f,h},.074f,cantera.dim(.78f));
            if(l<2)for(int j=0;j<int(h/1.63f);j++)meander(m,c+Z*(.837f+j*1.63f)-Y*1.97f,1.21f,.286f,cantera,int(k));
        }
        for(int j=0;j<4;j++){
            V x=polar(j*PI*.5f),y=cross(Z,x);
            float w=j==3?9.22f:7.16f;
            V a=x*25.984f+y*w*k,b=x*25.984f+y*25.98f*k;
            balustrade(m,a,b,false);
            bulbs(m,a+Z*1.132f,b+Z*1.132f,.633f,.077f,honey,7.98);
            if(j%2==1)brazier(m,x*24.47f+y*(w+.75f)*k,1.11f,1526+j+int(k));
            V u=x*23.884f+y*16.19f*k;
            streetLamp(m,u,4.29f,1.29f,true);
            if(j%2==1)festoon(m,u+Z*3.864f,lerp(a,b,.103f)+Z*1.762f,.756f,.49f,3633+j);
        }
        for(float j:{-1.f,1.f}){
            V a{23.884f*k,16.19f*j,3.864f},b{17.33f*k,.811f,5.885f};
            festoon(m,a,b,1.54f,.497f,2373+int(k*4+j));
            festoon(m,a,{9.183f*k,23.662f*j,1.521f},1.311f,.523f,3440+int(k*4+j));
            m.lamp({18.94f*k,8.541f*j,4.12},rgb(0xffb96b)*5.16,17.3f,4.042f);
        }
    }
}
void design(World& w,Flowers& flowers,Barrio& b,Gente::Ensemble& crowd){
    Rng g(83962);
    Asset* land[3];
    for(int j=0;j<3;j++){
        land[j]=w.model("Embarcadero • basamento "+std::to_string(j+1),3,[&](Part& p,int){plinths(p,40.f+20*j);});
        land[j]->gates={.628f,.212f,.062f};
    }
    auto house=w.model("Embarcadero • aduana",3,[](Part& p,int){court(p);});
    house->gates={.224f,.093f,.02f};
    for(int i=1;i<flowers.crossings.size();i++){
        Flor f=flowers.crossings[i];
        V c=f.at(-25.96f);c.z=f.gate.z;
        float angle=atan2f(f.side(0).y,f.side(0).x);
        Pose at(c,angle);
        int row=int(round((c.z-24.f)/20.f));
        land[row]->add(at*Pose({},0,{1,1,(c.z+16.f)/(40.f+20*row)}));
        house->add(at);
        w.glow(at({0,-4,7}),rgb(0x6bc9fa)*2.7f,20.2f);
        for(float s:{-1.f,1.f}){
            w.glow(at({14.f*s,-8,3.28}),rgb(0xff963f)*2.02f,24.f);
            w.glow(at({32.f*s,-12,-11.2}),rgb(0x685dbd)*.87f,35.f);
            for(int j=0;j<3;j++)crowd.gathering(at({s*(18.291f+g.s(2.f)),-19.855f+6.13f*j,.025}),g.i(2,4),.76f,g.bits());
            for(int j=0;j<5;j++)crowd.gathering(at({s*(9.285f+g.s(2.913f)),6.82f+3.96f*j,.025}),g.i(2,4),.69f,g.bits());
            for(int j=0;j<2;j++)crowd.local((j?38:39),at({s*((j+.5f)*stride)+1.387f,.23,.024}),angle+.614f,.96,g.f());
        }
        V front=at({0,25.93f,.013f}),target=at({0,155,4});
        float best=1e6;
        V dest=target;
        for(auto& t:b.city)for(auto& z:t.levels){
            V a=z.c;float d=dist(a.xy(),c.xy());
            V axis=unit(a.xy()-c.xy());float dotY=dot(axis,at.dir(Y));
            if(d<68.f||dotY<.27f||a.z<19||a.z>74)continue;
            float score=dist(a.xy(),target.xy())+fabs(a.z-target.z)*3.28f+115.f*sq(1.f-dotY);
            if(score<best){best=score;dest=a-axis*z.size*.388f;}
        }
        V dir=unit((dest-front).xy());
        V v=at.dir(Y);float l=dist(dest,front);
        V bow=(v-dir)*(l*.277f);
        Route path(front,dest,bow,10.989);
        int spans=max(2,int(l/35.f+.69f));
        auto road=w.model("Calzada de los muertos "+std::to_string(i),3,[&](Part& p,int){
            buildViaduct(p,path,spans,14.57,true,false);
            for(int k=1;k<spans*2;k++)for(int s:{-1,1}){
                V mark=path.at(k/float(spans*2),s*5.067f);
                streetLamp(p,mark,3.89f,1.f);
            }
            for(float s:{1.f,-1.f}){
                auto h=[&](float u){return path.at(u,s*5.324f,1.04);};
                p.path(h,44,.075f,iron);
                for(int j=0;j<l*.562f;j++){
                    V q=h(j/(l*.562f));p.cyl(q-Z*.52f,.061f,1.04f,bronze,5);
                }
            }
        });
        road->add({});
        b.floor(dest,12.697f,angle,i,1.04f);
        b.pillar(dest.xy()-Z*15,dest-Z*.377f,0,1.55);
        for(int lane:{-1,1})for(int j=0;j<12;j++){
            Asset* who=crowd.people[g.n(38)];
            float u0=(j+.53f+g.s(.37f))/12.f;
            float speed=g(1.099f,1.246f),off=lane*g(.952f,3.812f),size=g(.721f,1.053f);
            w.motion.emplace_back([=](float time){
                float u=fract(u0+lane*speed*time/l);
                V tang=path.tangent(u)*float(lane);
                V p=path.at(u,off,.032f);
                who->move(Pose(p,atan2f(tang.x,-tang.y),V(size)),white,fract(u0+speed*time/(1.19f*size)));
            });
        }
    }
}
}
