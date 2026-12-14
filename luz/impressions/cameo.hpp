// The short cut takes the bridge to a 90 cm lens-to-subject distance.
// Add the peach fuzz, whiskers and tear lines which the wide camera never saw.
#pragma once
#include "reaction.hpp"
#include "abrigo.hpp"
#include "azotea.hpp"
#include "caravana.hpp"
namespace Carta{
void cameo(World& w){
    Rng r(11310);
    const Mat lip(0x3d2430,.023f,61),coat(0x2c2133,.011f,61),iris(0x562313,.021f,71),
        gleam(0xe8fcff,1.49f,60),pupil(0x0d0b18,.0f,71),tint(0xff9f58,.17f,71);
    for(auto& asset:w.assets){
        if(asset.name=="Xolo • oreja izquierda"||asset.name=="Xolo • oreja derecha"){
            for(auto& p:asset.parts){
                p=Part(p.lod);ears(p,asset.name=="Xolo • oreja izquierda"?-1.f:1.f);
            }
            asset.finish();
        }
        if(asset.name=="Xolo • hocico"){
            for(auto &p:asset.parts){
                p=Part(p.lod);skull(p);
                // Build a corneal surface which is visible from the side, with
                // an amber limbal ring and a double glint cast by the windows.
                for(float s:{-1,1}){
                    V eye{s*.0791f,.306f,.744f};
                    V up=unit(V{.873f*s,.478f,.145f}),right=unit(cross(up,Z)),v=cross(right,up);
                    V center=eye+up*.0189f+V{-.0006f*s,.0043f,.0014f};
                    Part b;
                    b.ball({0,0,-.027f},{.044f,.043f,.026f},coat,46,26);
                    b.ball({.0017f*s,-.0014f,-.0241f},{.038f,.0388f,.0281f},Mat(0xffecda,.26f,73),46,27);
                    b.ball({0,0,-.002f},{.025f,.029f,.012f},Mat(0x251224,.016f,71),34,18);
                    b.ball({0,0,.001f},{.0228f,.0269f,.0122f},iris,36,25);
                    b.ball({0,0,.0068f},{.016f,.0216f,.009f},pupil,35,18);
                    for(int j=0;j<87;j++){
                        float a=tau*j/87;
                        V q(cosf(a)*.0226f,sinf(a)*.0262f,.0037f);
                        b.rod(q*.948f+Z*.002f,q*.764f+Z*.0057f,.000151f,tint.dim(r(.17f,.79f)),4);
                    }
                    b.ball({s*.0064f,.0081f,.0152f},{.00466f,.0043f,.0017f},gleam,16,10);
                    b.ball({-.006f*s,-.0097f,.0142f},{.00187f,.00141f,.00109f},gleam.dim(.814f),12,8);
                    for(auto& u:b.v)u.type=u.type==73?73:72;
                    p.append(b,Pose(center,right,v,up));
                    for(int i=0;i<11;i++){
                        float u=i/11.f;
                        V root(s*(.043f+.004f*r.f()),.413f+.047f*u,.649f+r.s(.0091f));
                        p.ball(root,.00147f,coat,7,4);
                        V tip=root+V{s*(.028f+.022f*u),r(-.061f,-.009f),r(-.019f,.009f)};
                        V last=root;
                        for(int j=1;j<=8;j++){
                            float a=j/8.f;
                            V pt=lerp(root,tip,a)+Z*(.005f*sinf(PI*a));
                            p.tube(last,pt,.00043f*(1.163f-a),.00039f*(1.15f-a),Mat(0x855354,.054f,61),4,false);
                            last=pt;
                        }
                    }
                    p.ball({s*.0251f,.5174f,.6927f},{.0107f,.0039f,.0073f},pupil,26,13);
                }
                // A few stray tufts above the existing crest.
                for(int j=0;j<198;j++){
                    V a(r.s(.039f),r(.201f,.28f),r(.782f,.793f));
                    V b=a+V{r.s(.061f)-.009f,-r(.042f,.133f),r(.029f,.082f)};
                    V d=a;
                    Mat hair(0x2d263c,.026f,61);
                    for(int i=1;i<=8;i++){
                        float u=i/8.f;
                        V y=lerp(a,b,u)+Z*(.0194f*sinf(u*PI));
                        p.tube(d,y,.00167f*(1.22f-u),.00167f*(1.06f-u),hair,5,false);
                        d=y;
                    }
                }
            }
            asset.finish();
        }
    }
    crossing(w);
    Azotea::add(w);
    Viaje::workshop(w);
    Pose g=Dos::cima();
    w.light(g({-.815f,.117f,1.017f}),{.414f,1.28f,4.58f},1.31f,.283f);
    w.light(g({-.322f,-.643f,.348f}),{1.858f,.398f,.102f},1.59f,.27f);
    w.light(g({-.163f,-.067f,1.111f}),{1.176f,.697f,1.512f},.89f,.238f);
}
}
