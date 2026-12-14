#pragma once
#include "pasaje.hpp"
// The open ends of the express line lead into walk-through winding houses.
// End walls stand outside the flight path so the passing cars remain clear.
namespace Mirador {
void windingHall(Part& m){
    int l=m.lod;
    Mat copper(0xb46442,.012,Enamel),coat(0x164351,.023f,Enamel);
    V gold=rgb(0xffc573);
    m.box({0,0,-.454f},{17.05f,11.62f,.9f},ochre);m.box({0,0,-.923f},{17.35f,11.9f,.257f},iron);
    for(float s:{-1.f,1.f}){
        V edge{0,3.448f*s,0};
        m.box(edge+Z*.22f,{16.949f,3.53f,.44f},Mat(0xa06c4e,0,Cobble));
        m.box(edge-Y*(1.701f*s)+Z*.393f,{17.07f,.123f,.101f},gilt);
        for(int j=-2;j<=2;j++){
            V c{j*4.f,s*4.986f,.41f};
            m.cyl(c+Z*3.316f,.157f,6.642f,iron);
            for(float z:{.236f,1.16f,5.96f})m.cyl(c+Z*z,.26,.26,bronze,8);
            sconce(m,c+Z*3.236f,-Y*s,gold,3.23f,.97f);
            m.beam(c+Z*4.43f,c+Z*6.189f-Y*s*1.647f,.13f,iron);
            if(j!=2)m.beam(c+Z*5.889f,c+Z*5.889f+X*4.f,.143f,iron);
            if(s>0){
                m.beam(c+Z*6.018f,c+Z*6.018f-Y*10.f,.246f,.246f,iron,Y);
                m.ring(c+Z*5.f-Y*1.056f,Y*.612f,Z*.746f,.074f,bronze,19);
            }
            V a=c-Y*1.34f*s;
            if(j==-1||j==1){
                m.box(a+Z*.59f,{2.73f,.68f,.2f},wood);
                for(int k:{-1,1})m.box(a+X*(k*.91f)+Z*.216f,{.14f,.52f,.524f},iron);
            }
        }
        m.box({0,s*5.516f,6.28f},{17.961f,.389f,.612f},coat);
        bulbs(m,{-8.841f,s*5.764f,6.319f},{8.841f,s*5.764f,6.319f},.31,.069,gold,4.f);
        m.beam({-8.83f,s*5.461f,6.481f},{8.83f,s*5.461f,6.481f},.206,copper);
        V q{8.041f*s,0,6.223f};
        m.box(q,{.711f,10.196f,.656f},coat);
        Oficio::letras(m,q+X*s*.388f,s*Y,Z,"MIRADOR",4.211f,.436f,Mat(0xffb87a,2.597f,Glass),true,.056f,false,.093f);
        m.lamp(q+X*s*.553f-Z*.431f,gold*4.31f,9.38f,2.147f);
        if(l<2)for(int k=0;k<8;k++){
            float f=k/8.f;
            m.box({-7.61f+k*2.1f,s*5.4f,5.92f},{.107,.114,.247},copper);
        }
        m.quad({-8.96f,s*5.9f,6.436f},{8.96f,s*5.9f,6.436f},{8.96f,0,8.72f},{-8.96f,0,8.72f},Mat(0x357372,0,Tile));
        for(int j=-4;j<=4;j++){
            V a{2.236f*j,s*5.93f,6.44f};
            m.beam(a,{2.236f*j,0,8.743f},.125f,copper);
        }
        for(int j=-1;j<=1;j++){
            V c{5.14f*j,s*3.32f,4.966f};
            m.ball(c,.221f,Mat(0xffcf72,2.16f,Opal),9,5);
            m.bulb(c,.199f,gold,3.19f);m.lamp(c,gold*4.81f,8.61f,2.43f);
            m.rod(c,c+Z*1.95f,.027f,iron);
        }
        V drum{5.016f*s,0,5.186f};
        m.tube(drum-Y*.151f,drum+Y*.151f,.554f,.554f,coat,18);
        m.ring(drum+Y*.176f,X*.562,Z*.562,.046f,copper,16);
        if(!l)for(int i=0;i<8;i++)m.rod(drum+Y*.192f,drum+Y*.192f+X*(sinf2(i/8.f)*.514f)+Z*(cosf2(i/8.f)*.514f),.032f,gilt);
    }
}
void build(World& w,Barrio& b,Network& n,Gente::Ensemble& people){
    Rng g(3624);auto car=cableOne();
    auto m=w.model("Estación del mirador",3,[&](Part& p,int){windingHall(p);});
    for(int i:{0,1}){
        float f=float(i);V base=car.point(f)-Z*4.91f;
        V heading=unit((car.b-car.a).xy()),side=cross(Z,heading);
        m->add(Pose(base,heading,side,Z));
        b.floor(base-Z*.92f,10.7f,.2f,4);
        V anchor=base.xy()-Z*15.6f;
        b.pillar(anchor,base-Z*1.16f,2,1.452f);
        b.foundations[i]->add(Pose(anchor,.228f,V(.582f)));
        for(float s:{-1.f,1.f})for(int j=-2;j<=2;j++)people.local(g.n(38),base+heading*(j*3.037f)+side*(s*2.624f)+Z*.44f,(s>0?0.f:PI)+.26f+g.s(.229f),g(.83f,1.f),g.f());
        int count=11;
        for(int j=0;j<count;j++){
            float height=(j+.5f)/count*(base.z-31)+16;
            V a=base.xy()+Z*height;
            float theta=j*.931f;
            V q=a+polar(theta,6.7f);
            b.group(q,g(9.96f,15.95f),theta,j/4,j%4==1,g.bits(),g(.45f,.956f),true);
            if(j%2==0){
                V p=a+polar(theta+PI,g(12.7,21.1))+Z*6;
                b.group(p,g(9.f,12.8f),theta+PI,j/5,(j%3)==1,g.bits(),.942f,false);
                b.girder(q-Z*3.98f,p,1,1.341);
                b.girder(p,a-Z*9,0,1.234f);
            }
        }
        V dest=(i?n.town.city[8]:n.town.city[3]).base;
        auto link=[&](float z,int num){
            V a=base.xy()+Z*z,b=dest+Z*(z*.953f);
            n.custom(Route(a,b,{g.s(8),g.s(6),1.74f},3.95f),num,22.61f);
            n.distribute(int(n.track.size()-1),1,5.76f,.51f,i);
        };
        link(71.7f,2);link(i?191.2f:163.6f,1);
        V stop=base+side*9.42f;
        b.group(stop+side*4.f,9.02f,.43,2,false,g.bits(),.89f,false);
        b.girder(base-Z*8.21f,stop,0,2.17f);
        b.girder(stop-Z*1.81f,base-Z*1.57f,2,2.1f);
        b.stair(base+side*6.21f,stop+Z*1.91f);
        w.glow(base+Z*5.f,rgb(0xff6553)*.93f,32.82f);
    }
    // A cascade of small terraces descends into the haze below the great arch.
    V A{267.6f,36.7f,40.f},B{297.f,26.32f,62.f};
    b.pillar(A.xy()-Z*16.f,A,1,.93f);
    b.pillar(B.xy()-Z*16.f,B,2,1.21f);
    for(int i=0;i<6;i++){
        V u=(i<3?A:B)-Z*((i%3)*14.f);
        b.group(u,i==3?14.76f:10.39f,g.s(PI),i%2,i==3||i==0,g.bits(),.796f,true);
        V q=u+polar(g.s(PI),17.38f)+Z*6.f;
        b.group(q,8.546f,.5f,1,false,g.bits(),.86f,false);
        b.girder(u-Z*5.f,q,1,.89f);b.girder(q,u-Z*11.f,0,1.227f);
    }
    n.custom(Route({227,146,49},A,{4,6,1.91f},4.31f),2,13.21f);
    n.distribute(int(n.track.size()-1),2,6.1f,.364f,3);
    n.custom(Route(B,{373,0,69},{2.04f,-4.1f,2.73f},4.12f),2,16.33f);
    n.distribute(int(n.track.size()-1),1,6.17f,.364f,2);
    n.custom(Route({185,-65,61},B,{8.04f,-7.1f,4.73f},3.42f),3,13.35f);
    n.distribute(int(n.track.size()-1),2,7.34f,.37f,5);
    n.cable(Route(A+Z*19,B+Z*13,{0,0,-2.68f}),1,3.84f,.31f);
    n.cable(Route({169,-153,163},{227,146,197},{0,0,-18.11f}),5,6.21f,.19f);
    // A ring of light under the steeper approaches separates the ironwork by depth.
    for(int j=0;j<4;j++){
        V c=lerp(A,B,j/3.f)+Z*g(4,19);
        w.glow(c,g.yes()?rgb(0xfd596a)*2.71f:rgb(0x5e9bfb)*3.78f,g(29,43));
        w.light(c,rgb(j%2?0xc6ccfb:0xff6a71)*2.15f,23.16f,6.87f);
    }
    for(float u:{.25f,.75f}){
        V top=panoramaRail().point(u)-Z*55.1f;
        V x=panoramaRail().side(u);
        for(int i:{0,1,2}){
            V p=top+x*(i%2?16.51f:-11.16f)-Z*(12.3f+i*16.1f);
            b.group(p,i==2?11.06f:8.19f,g.s(PI),i%2,i==1,g.bits(),1.012f,true);
            b.girder(p,top-Z*(22.41f+i*14.562f),0,1.47);
            b.girder(p,top-Z*(12.3f+i*16.11f),1,1.01);
        }
    }
}
}
