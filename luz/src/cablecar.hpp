#pragma once
#include "carriages.hpp"
namespace Taller {
// A gondola assembled in three sections. Car No 8 has an open rear veranda
// and a cast roof. The catenary is z=0. A positive X heading follows the line.
constexpr float porch=-2.313f, floorZ=-4.024f, ceiling=-1.668f;
const Mat oxidized(0x6d7492,.018,Enamel),birch(0x58362e,.007,Wood);
void joinery(Wall f,float x0,float z0,float x1,float z1,float d,Mat c){
    f.box((x0+x1)*.5f,(z0+z1)*.5f,d,x1-x0,z1-z0,.05f,c);
    if(f.m.lod)return;
    for(float x:{x0+.021f,x1-.021f})studs(f.m,f.at(x,z0+.016,d+.024f),f.at(x,z1-.016,d+.024f),.116f,.011f,c.dim(.613f));
    if(x1-x0>.29f){
        for(float z:{z0+.038f,z1-.042f})studs(f.m,f.at(x0+.11,z,d+.027f),f.at(x1-.11,z,d+.027f),.128f,.0105f,c.dim(.57f));
    }
}
void overhead(Part& p,Mat top,Mat mid,Mat sealer){
    int l=p.lod;
    if(l==2){
        p.box({-.05,0,-1.47},{7.24f,2.63f,.38f},top);p.box({.17,0,-1.175},{5.73,1.505,.28f},steel);return;
    }
    // Bolted barrel roof with raised hems and pressed seams.
    float a=-3.66f,b=3.65f;
    auto arch=[&](float t,float x){return V{x,1.36f*cosf(t),ceiling+.455f*sinf(t)};};
    int n=l?6:18;
    for(int i=0;i<n;i++){
        float u=PI*i/n,v=PI*(i+1)/n;
        p.quad(arch(u,a),arch(u,b),arch(v,b),arch(v,a),top);
        for(float end:{a,b}){
            p.tri(arch(u,end),arch(v,end),{end,0,ceiling},mid);
            p.rod(arch(u,end),arch(v,end),.048f,steel);
        }
        if(l==0)for(int k=0;k<9;k++){
            float x=lerp(a+.17f,b-.19f,k/8.f);
            p.rod(arch(u,x),arch(v,x),.012f,molding,4);
            if(i%2==0){
                p.ball(arch(u,x+.051f),.016f,bronzed,5,4);
                p.ball(arch(v,x-.051f),.015f,top.dim(.48),5,4);
            }
        }
    }
    p.box({0,0,ceiling},{7.369,2.753,.092},mid);
    p.box({0,0,ceiling-.047f},{7.13,2.624,.051},sealer);
    p.box({0,0,ceiling-.092f},{6.817,2.451,.066f},birch);
    for(float s:{-1.f,1.f}){
        p.box({s*3.662f,0,ceiling},{.073,2.723,.091},steel);
        p.box({0,1.378f*s,ceiling},{7.3,.049f,.113},mid.dim(.721f));
        if(!l)studs(p,{a+.08f,1.406f*s,ceiling},{b-.081f,1.406f*s,ceiling},.112f,.011f,bronzed);
    }
    fanlight(p,{-.132,0,-1.437},2.834,.821f,.413f,steel);
    // Suspension arms end in a walking beam with two sets of grooved wheels.
    for(float s:{-1.f,1.f}){
        p.box({0,s*.243f,-.579f},{.164,.087,.936},steel);
        p.rod({0,s*.243f,-.884f},{s*.823f,s*.164f,-.06f},.063f,steel,8);
        p.rod({0,s*.243f,-.574f},{s*.953f,s*.26f,-1.089f},.047f,iron,6);
        p.beam({-.914f,s*.121f,-.149f},{.914f,s*.121f,-.149f},.115,.178,iron);
        for(int sign:{-1,1}){
            V wheel{s*.684f,.084f*sign,.077};
            p.tube(wheel,wheel+Y*(sign*.043f),.172f,.159f,strip,12);
            p.tube(wheel,wheel+Y*(sign*.093f),.079f,.073f,blackIron,8);
        }
        p.box({0,.235f*s,-1.022f},{1.99f,.14f,.172f},bronzed);
    }
    p.cyl({2.328f,0,-.796f},.02f,.667f,brass,8);
    V h{2.324f,0,-.51f};
    p.tube(h-X*.034,h+X*.034f,.277f,.277f,bronzed,30);
    p.tube(h-X*.041,h+X*.042f,.247f,.247f,steel,28);
    if(!l)for(int s:{-1,1})letras(p,h+X*(s*.046f),Y*s,Z,"8",.158f,.267f,Mat(0xffc478,.44f,Gold),true,0,false,.132f);
}
void veranda(Part& p,Mat paint,bool pane){
    int l=p.lod;
    V origin{porch,0,floorZ};
    Wall rear(p,origin,-Y);
    Mat tail(0x63889d,.022f,Enamel),enam(0x315167,.017f,Enamel);
    if(pane){
        rear.pane(0,.834f,.063f,.671f,1.165f,.127f,Mat(0x3992a3,.18f,Glass));
        return;
    }
    if(l==2){
        p.cyl(origin-Z*.131f,1.258f,.298,tail,9);
        p.box(origin+Z*1.125f,{.175f,2.42f,2.25f},tail);
        p.bulb(origin-X*.125f+Z*2.16f,.278f,turquoise,4.41f);
        return;
    }
    p.revolve(origin,{{1.013,-.588},{1.248,-.462f},{1.302,-.412f},{1.283,-.349f},{1.205,-.306f},{1.204,-.094f},{1.257,-.079f},{1.257,-.02f},{1.211,0}},tail,40);
    p.cyl(origin-Z*.554f,1.039f,.096f,steel,28);
    p.cyl(origin-Z*.026f,1.221f,.06f,wood,40);
    for(float z:{-.374f,-.111f}){
        p.ring(origin+Z*z,X*1.238,Y*1.238,.025f,molding,32,6,PI*.5f,PI*1.5f);
    }
    if(!l){
        for(int k=0;k<42;k++) {
            float a=PI*.5f+PI*k/41.f;V d=polar(a);
            for(float z:{-.249f,-.142f})p.ball(origin+d*1.208f+Z*z,.012f,strip,5,4);
            if(k%3==1)p.rod(origin+d*1.209f-Z*.096f,origin+d*1.209f-Z*.296f,.009f,steel,4);
        }
        for(int i=-6;i<=6;i++){
            float y=i*.175f;
            float x=sqrtf(sq(1.165f)-sq(y));
            p.rod(origin+Y*y+Z*.011f,origin+Y*y-X*x+Z*.011f,.009f,darkWood,4);
        }
    }
    for(int i=-4;i<=4;i++){
        V q=origin+polar(PI*(1+i/8.f),1.191f);
        p.cyl(q+Z*.507f,.021f,1.026f,steel,7);
        p.cyl(q+Z*.047f,.048f,.108f,brass,8);
        if(i%2==1||!l)p.ball(q+Z*.998f,.041f,brass,8,4);
        if(i==0){
            for(float z:{.18f,.924f})p.cyl(q+Z*z,.054f,.078f,bronzed,14);
            p.tube(q+Z*.144f,q+Z*.844f,.042f,.035f,oxidized,14);
            p.ball(q+Z*1.016f,.052f,brass,24,13);
        }
    }
    for(float z:{.104f,.559f,1.03f}){
        p.ring(origin+Z*z,X*1.192,Y*1.192,z>1?.055f:.023f,z>1?brass:steel,32,8,PI*.5f,PI*1.5f);
        if(!l&&z>1)p.ring(origin+Z*(z+.023f),X*1.206,Y*1.206,.045f,birch,32,8,PI*.5f,PI*1.5f);
    }
    // The frosted, divided door retains the cyan reflection above the rail.
    if(!l){
        rear.box(0,1.401f,.031f,.659f,1.15f,.032f,Mat(0x194765,.229f,4));
        for(int j=-1;j<=1;j++)rear.box(.157f*j,1.386f,.052f,.014f,1.116f,.021f,bronzed);
        for(float z:{.96f,1.77f,1.883f})rear.box(0,z,.054f,.639f,.014f,.021f,strip);
        for(float s:{-1.f,1.f}){
            for(int j=0;j<14;j++){
                rear.box(s*.64f,1.701f,.006f,.006f,.79f,.039f,steel);
                p.ball(rear.at(.438f*s,.22f+.1348f*j,.12f),.0112f,brass,10,5);
            }
        }
    }
    // Double round rear windows flank the varnished split door.
    for(float s:{-1.f,1.f}){
        float x=.809f*s;
        joinery(rear,x-.39f,.01f,x+.39f,2.262f,0,tail);
        V c=rear.at(x,1.593f,.055f);
        p.tube(c+X*.011f,c-X*.039f,.277,.269,steel,32);
        p.tube(c-X*.032f,c-X*.066f,.211f,.216f,Mat(0x254664,.086f,Glass),52);
        p.ring(c-X*.058f,Y*.253f,Z*.253f,.027f,brass,30,7);
        p.ring(c-X*.023f,Y*.29f,Z*.29f,.013f,steel,30);
        if(!l){
            // Enamel seams, pressed heads of the rivets and a soft reflection
            // from the opposite city windows in the dark round panes.
            for(int t:{-1,1}){
                float u=x+.314f*t;
                p.rod(rear.at(u,.041f,.022f),rear.at(u,2.238f,.022f),.00276f,steel,5);
                for(int n=0;n<33;n++){
                    float z=.076f+n*.066f;
                    p.ball(rear.at(u-.021f*t,z,.03f),{.009f,.0078f,.0078f},bronzed,8,6);
                }
            }
            for(int j=0;j<7;j++){
                float z=.071f+.156f*j;
                for(int i=0;i<2;i++){
                    float u=(i?.211f:-.213f)+x;
                    p.ball(rear.at(u,z,.023f),.006f,strip,7,5);
                }
            }
            for(int i=0;i<16;i++){
                float a=PI*i*.125f;
                p.ball(c-X*.05f+(Z*cosf(a)+Y*sinf(a))*.278f,.0135f,bronzed,6,4);
            }
            p.rod(c-X*.067f+Y*.211f,c-X*.067f-Y*.211f,.014f,steel,6);
            p.rod(c-X*.079f+Y*.159f+Z*.13f,c-X*.079f-Y*.032f+Z*.198f,.011f,Mat(0xb59cca,.317f,Glass),5);
        }
        rear.box(s*.453f,1.111f,.053f,.088f,2.24f,.121f,enam);
        rear.box(s*.384f,1.113f,.057f,.041f,2.235f,.079f,strip);
        rear.box(s*1.156f,1.11f,.038f,.097f,2.23f,.082f,tail);
        V a=rear.at(s*1.183f,.067f,.145f),b=rear.at(s*1.183f,1.71f,.158f);
        p.rod(a,b,.032,bronzed,8);
        p.rod(b,b+X*.168f,.032,brass,8);
        p.ball(b,.049f,brass,10,5);
    }
    rear.box(0,.437,.02,.816f,.841f,.066f,enam);
    rear.box(0,.406,.064,.611,.572,.049f,tail);
    rear.box(0,2.116,.031f,.771f,.308f,.072,tail);
    rear.frame(0,.837f,.081f,.673f,1.15f,.129f,steel,.056f);
    if(l>0)rear.plane(0,1.47f,.064,.694f,1.13f,Mat(0x2ea8c1,.429f,Glass));
    p.ball(rear.at(.321,.914,.161),.047f,brass,10,6);
    V q=rear.at(0,2.186,.153f);
    p.tube(q+Z*.063f,q-Z*.054f,.157,.13,steel,14);
    p.ball(q-Z*.05f,{.122,.134,.081},Mat(0x79eeff,3.9f,Opal),12,7);
    p.bulb(q-Z*.104f,.158f,turquoise,5.1f);
    p.lamp(q-X*.32f-Z*.292f,turquoise*4.17f,3.68f,1.07f);
    p.lamp(q-X*1.957f-Z*.73f,rgb(0xaa9aff)*1.28f,4.21f,1.77f);
    p.lamp(origin-Y*3.18f+Z*1.93f,rgb(0xff6c8a)*1.32f,5.12f,2.077f);
    p.lamp(origin+V{-.95f,2.317f,1.54f},rgb(0x599eff)*2.81f,4.38f,1.79f);
    p.lamp(origin+V{-.841f,-.418f,4.61f},rgb(0xbba0ff)*2.21f,5.31f,1.86f);
    p.lamp(origin+V{-2.04f,.61f,-1.83f},rgb(0x8db9ff)*2.218f,4.86f,1.95f);
}
void gondola(Part& p,int pick,bool pane=false){
    int l=p.lod;Mat paint(gondolas[pick],.045f,Enamel);
    Mat cream(pick==0?0xa94c24:0xae702c,.039,Enamel),aqua(0x424b6a,.012f,Enamel);
    Mat roof(0x95526c,.088,Enamel),right(0xe09449,.058f,Enamel);
    if(l==2&&!pane){
        p.box({.395,0,-3.294},{5.51,2.39,1.79},paint);
        p.box({.397,0,-2.346},{5.63,2.45,1.132},Mat(0xffc67c,.817,Glass));
        p.box({.507,0,-4.127},{5.581,2.46,.447},aqua);
    }
    if(!pane){
        overhead(p,roof,paint,aqua);
        if(l<2){
            shell(p,V{.45f,0,floorZ},2.813,1.229,.332,{{-.411,.161},{-.346,0},{-.012,0},{.005,.039}},aqua,true);
            shell(p,V{.45f,0,floorZ},2.846,1.261,.345,{{-.087,0},{-.011,.02}},steel);
            p.box({.451,0,floorZ+.037f},{5.488,2.366,.083},wood);
            p.box({.51,0,floorZ-.48f},{5.34,1.589,.286},molding);
            p.box({.644,0,floorZ-.637f},{4.724f,1.064,.104},aqua);
            if(!l)for(int j=0;j<6;j++){
                float x=j*.815f-1.695f;
                p.box({x,0,floorZ-.521f},{.085f,1.877,.244f},steel);
            }
        }
    }
    veranda(p,paint,pane);
    for(float s:{-1.f,1.f}){
        float y=1.188f*s;
        Wall f(p,{0,y,floorZ},-s*X);
        auto u=[&](float x){return -s*x;};
        if(!pane){
            V c{3.246,0,-3.062};
            if(l<2){
                p.rod({1.758f,s*1.202f,floorZ},{1.758f,s*1.197f,-1.768f},.069f,brass,7);
                p.rod({2.607f,s*1.198f,floorZ},{2.607f,s*1.219f,-1.774f},.067f,steel,7);
                p.rod({2.536f,s*1.28f,floorZ+.31f},{2.536f,s*1.28f,-2.035f},.027f,brass,8);
                for(int k=0;k<2;k++){
                    float z=floorZ-.123f*k-.032f;
                    p.box({2.177f,s*(1.198f+.101f*k),z},{.794,.267,.079},steel);
                    p.box({2.177f,s*(1.302f+.101f*k),z+.039f},{.791,.047,.034},brass);
                }
                joinery(f,u(-1.27f)-1.035f,.013f,u(-1.27f)+1.035f,.981f,0,paint);
                joinery(f,u(.766f)-.988f,-.282f,u(.766f)+.988f,.053f,.058f,right.dim(.71));
                joinery(f,u(.766f)-.988f,.02f,u(.766f)+.988f,.98f,.073f,cream);
                f.box(u(.768f),.93f,.112f,2.01f,.089,.061,bronzed);
                f.box(u(-1.254f),.416f,.061f,2.112f,.071,.053,steel);
                f.box(u(-1.261f),.691f,.073f,1.652f,.273f,.074f,bronzed);
                f.box(u(-1.261f),.69f,.114f,1.577f,.222f,.027f,Mat(0x926336,.038f,Enamel));
                f.box(u(-.207f),1.113f,.055f,.052f,2.257f,.125f,brass);
                f.box(u(porch+.04f),1.12f,.017f,.092f,2.268f,.062f,paint.dim(.62f));
                f.box(u(2.701f),1.122f,.008f,.199f,2.239f,.077f,aqua);
                if(!l){
                    letras(p,f.at(u(-1.261f),.692f,.134f),f.x,Z,"HIDALGO  Y  JUAREZ",1.412f,.112f,Mat(0x2f1e28,.016f),true,0.f,false,.12f);
                    letras(p,f.at(u(.753f),.527f,.124f),f.x,Z,"EL MUNDO",1.336f,.184f,brass,true,.126f,false,.082f);
                    p.ring(f.at(u(.765f),.515f,.126f),f.x*.91f,Z*.311f,.009f,bronzed,26,4);
                    for(int k=0;k<2;k++){
                        V c{-.959f+1.631f*k,.837f*s,floorZ+.519f};
                        p.box(c,{1.536f,.541,.094},darkWood);
                        p.box(c+Y*s*.292f+Z*.166f,{1.487f,.076f,.396f},wood);
                        p.rod(c+Z*.129f-X*.692f,c+Z*1.681f-X*.692f,.019f,brass,6);
                    }
                    V q{2.133f,s*.926f,-1.781f};
                    p.ball(q,{.124,.143,.054},Mat(0xffd5a6,1.62,Glass),12,5);
                    p.lamp(q-Z*.353f,lamp*1.19f,2.57f,1.37f);
                }
                p.bulb({2.13f,s*.983f,-1.837f},.094f,lamp,2.21f);
            }
            if(s>0){
                p.bulb(c+X*.237f,.181f,lamp,6.18f);
                p.lamp(c+X*.86f,amber*1.25f,4.76f,1.29f);
            }
            for(int j=0;j<5;j++)p.bulb(f.at(u(-1.836f+.771f*j),1.63f,.105f),.153f,lamp,l==0?.071f:l==1?1.11f:3.94f);
        }
        if(l<2){
            for(int j=0;j<3;j++){
                float a=u(-1.919f+j*.687f);
                sash(f,a,1.598f,.687f,1.309f,.545f,.918f,.037f,paint,molding,Mat(0x8386b3,.184f,Glass),pane,.012f);
                if(!pane)f.box(a,1.81f,.079f,.594f,.047f,.071f,molding);
            }
            for(int j=0;j<2;j++){
                float a=u(.267f+j*.98f);
                sash(f,a,1.597f,.98f,1.314f,.771f,.893f,.144f,cream,bronzed,Mat(0xbdb8ca,.126f,Glass),pane,.074f);
            }
            // Rounded driver's cab.
            for(int k=0;k<3;k++){
                float phi=(k+.5f)*PI/6;
                V norm{cosf(phi),s*sinf(phi)};
                V origin=V{2.621f,0,floorZ}+V{.665f*norm.x,1.203f*norm.y};
                V axis=unit(cross(Z,V{norm.x/ .665f,norm.y/1.203f}));
                float span=.527f*length(V{.665f*norm.y,1.203f*norm.x})+.012f;
                Wall nose(p,origin,axis);
                sash(nose,0,1.619f,span,1.308f,span-.088f,.73f,.049f,aqua,bronzed,Mat(0x8ea8b5,.146f,Glass),pane);
                if(!pane){
                    nose.box(0,.488f,.001f,span+.028f,1.036f,.069f,aqua);
                    nose.box(0,.274f,.023f,span+.031f,.054f,.115f,strip);
                    nose.box(0,1.04f,.04f,span+.014f,.066f,.105f,brass);
                }
            }
        }
    }
    if(!pane&&l<2){
        p.lamp({-.986,0,-2.193},rgb(0x9b8be3)*1.33f,2.65f,1.39f);
        p.lamp({.629,0,-2.15},rgb(0xff9953)*1.87f,2.79f,1.28f);
        p.lamp({-.375,-3.1,-.54},rgb(0xc157a8)*2.17f,5.21f,2.05f);
        V h{3.29f,0,-3.062f};
        p.tube(h-X*.023f,h+X*.112f,.211f,.184f,steel,16);
        p.ball(h+X*.133f,{.127,.159,.159},Mat(0xffcc7a,2.26f,Glass),12,6);
        p.ring(h+X*.148f,Y*.176f,Z*.176f,.023f,brass,22);
        p.box({2.936f,0,-3.106f},{.248f,1.611f,.114f},wood);
        p.rod({2.746f,0,-3.871f},{2.802f,0,-2.781f},.045f,brass);
        p.ring({2.802f,0,-2.763f},X*.183f,Y*.182f,.028,steel,18,6);
        for(int j=0;j<6;j++){
            V a{-2.04f+j*.725f,0,-1.817f};
            p.box(a,{.272,.761,.038},Mat(0xffca89,.571f,Glass));
            if(!l){
                p.rod(a-Y*.448,a-Y*.448-Z*.182f,.012f,bronzed);
                p.ring(a-Y*.448-Z*.231f,Z*.071f,Y*.071f,.016f,strip,10);
            }
        }
    }
}
} // namespace Taller
