#pragma once
// Inside Carta. A salt print assembled from the second camera, with a warm
// brown silver density, cool lifted blacks and a faint hand tint.
namespace Ofrenda {
#include "plata.inc"
#include "ceniza.inc"
const Mat gilt(0xc48541,.066f,6), edge(0x79371c,.027f,25),pad(0x4d251d,.021f,34),
  thread(0xe9ac59,.105f,6), ivory(0xffdda1,.06f,34),flame(0xdd7136,.13f,6),dark(0x331f1a,.01f,5);
void photograph(Part& p,V center){
    constexpr int W=655,H=512;
    constexpr float width=.286f,height=width*H/float(W);
    int base=p.v.size();Rng r(4961);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=i/(W-1.f)-.5f,z=j/(H-1.f)-.5f;
        int index=3*(j*W+i);
        V q=V(plate[index],plate[index+1],plate[index+2])*(1.f/255);
        float lum=dot(q,V{.309f,.578f,.113f});
        float f=powf(sat((lum-.027f)*1.104f),1.392f);
        V tone=lerp(V{.019f,.009f,.018f},V{.958f,.781f,.559f},f);
        // Hand-tinted cheeks, velvet, and the sparkle from a turquoise door.
        V c=lerp(tone,q*q*V{1.08f,.941f,.798f},.341f);
        float edge=max(abs(x),abs(z));
        float wear=smooth(.461f,.527f,edge+r.s(.011f));
        c*=1.f-.353f*sq(x*x*2+z*z*2);
        c+=V(.011f,.008f,.006f);
        c=lerp(c,V{.667f,.455f,.222f},.571f*wear+r(0.f,.021f));
        if(r.yes(.0011f))c+=V{.19f,.149f,.056f};
        V pt=center+V{x*width,.000481f*(x*x*3+z*z*2),z*height};
        p.v.emplace_back(pt,unit(V{.01f*x,-1,.009f*z}),Mat(c,.156f,80),x+.5f,float(emptyPlate[j*W+i])/255.f);
        // Dust lifts off the emulsion from the exact points which change in the print.
        if(x>-.08f && abs(lum-emptyPlate[j*W+i]/255.f)>.055f && r.yes(.028f)){
            V tint=lerp(rgb(0xff6631),rgb(0xffefa0),r.f());
            float radius=r(.00012f,.000479f);
            p.bulb(pt-Y*.000665f,radius,tint,r(2.86,15.11),20.f+r(.0f,.96f));
        }
        int a=base+j*W+i;
        if(i&&j)p.four(a-W-1,a-W,a,a-1);
    }
    for(int k=0;k<13;k++){
        float x=r.s(.138f),z=r.s(.103f),l=r(.001f,.016f);
        auto paper=[&](float u){
            return center+V{x+u*r.s(.0002f)+.002f*u,-.000088f,z+l*(u-.5f)};
        };
        p.path(paper,6,.000069f,k%2?edge:ivory,4);
    }
}
void border(Part& p,V c,float w,float h,float r,Mat dye){
    for(float s:{-1.f,1.f}){
        p.rod(c+X*w*s-Z*h,c+X*w*s+Z*h,r,dye,9);
        p.rod(c+Z*h*s-X*w,c+Z*h*s+X*w,r,dye,9);
        for(float d:{-1.f,1.f})p.ball(c+X*w*s+Z*h*d,r,dye,10,6);
    }
}
void frame(Part& p,V base,float yaw){
    Part m;
    V o=Z*.1821f;
    m.box(o-Z*.011f,{.355,.031,.299},dark);
    m.box(o-Z*.005f-Y*.019f,{.351,.017,.289},gilt);
    m.box(o-Y*.024f,{.347,.012,.284},edge);
    m.box(o-Y*.029f,{.328,.011,.268},pad);
    m.box(o-Y*.034f,{.319,.007,.258},ivory);
    m.box(o-Y*.037f,{.297,.004,.236},dark);
    border(m,o-Y*.032f,.169f,.139f,.0041f,gilt);
    border(m,o-Y*.0331f,.165f,.135f,.00144f,thread);
    border(m,o-Y*.036f,.159f,.129f,.0024f,flame);
    border(m,o-Y*.037f,.153f,.122f,.00081f,gilt);
    border(m,o-Y*.041f,.144f,.113f,.00127f,gilt);
    photograph(m,o-Y*.041f);
    for(int x:{-1,1})for(int z:{-1,1}){
        V v=o+V{.162f*x,-.043f,.131f*z};
        m.ball(v,{.008f,.003f,.008f},gilt,22,11);
        for(int j=0;j<10;j++){
            V d=V{cosf(tau*j/10),0,sinf(tau*j/10)};
            V a=v+d*.0047f;
            m.ball(a-Y*.00183f,{.0021f,.0023f,.0021f},j%2?flame:thread,10,5);
            m.tube(a,v+d*.012f,.00181f,.000044f,j%2?gilt:flame,8);
        }
        m.ball(v-Y*.0032f,.00354f,gilt,17,8);
        for(int b:{0,1}){
            V a=b?-X*x:-Z*z,w=b?-Z*z:-X*x;
            for(int j=1;j<=20;j++){
                V u=v+a*(.0063f*j);
                m.ball(u,.000971f,thread,9,4);
                if(j<=7){
                    float k=(.017f-.001f*j);
                    V q=u+w*(.003f+.002f*j);
                    m.tube(u,q+a*.009f,.00037f,.00167f,gilt,6);
                    m.tube(q+a*.009f,u+w*k+a*.018f,.00171f,.0001f,flame,6);
                }
            }
        }
        m.tri(o+V{.14f*x,-.042f,.111f*z},o+V{.133f*x,-.042f,.111f*z},
              o+V{.14f*x,-.042f,.103f*z},dark);
    }
    m.beam(Z*.229f,{0,.121f,0},.041f,.008f,pad);
    for(float s:{-1.f,1.f}){
        V a{.13f*s,0,.026f};
        m.ball(a,{.016f,.012f,.022f},edge,18,11);
        m.cyl(a-Z*.021f,.019f,.012f,gilt,23);
    }
    V y=unit(V{0,1,-.141f}),z=cross(X,y);
    p.append(m,Pose(base,yaw)*Pose({},X,y,z));
}
}
