#pragma once
#include "duet.hpp"
#include "rotulos.hpp"
namespace Fiesta {
using Oficio::ashlar;
using Oficio::letras;
const Pose barrio(Palacio::plaza,PI);
constexpr float alto=1.92f,calle=10.12f;
const Mat adoquin(0x96776f,0,37),granite(0x8c655b,0,Stone),borde(0xc09879,0,Stone),
    rojo(0x983234,.031f),negro(0x392339,.0f,Metal),durazno(0xeca276,.006f),wallC(0xb24d66,.005f),
    tez(0xc89059,0,Stone),timber(0x704338,0,Wood),oliva(0x586534,0,Leaf);
const V miel=rgb(0xffbd6a),rosa=rgb(0xff3c89),cielo=rgb(0x4476ff),hielo=rgb(0x63deff),rosa2=rgb(0xfa6b96);
void stringsOver(Part& p,V a,V b,float sag,float pitch,int seed,bool light=false,float energy=1){
    Rng g(seed);int n=int(dist(a,b)/pitch);
    auto at=[&](float f){return lerp(a,b,f)-Z*(sag*4*f*(1-f));};
    if(p.lod<2)p.path(at,17,.014f,blackIron,4);
    const U colors[]={0xff3b26,0x914ad5,0xe9951b,0xc91a42,0x9fef3c,0xd45af9,0xfed25a,0x426cf3,0xff4580,0xffc06c,0x1be9cb};
    for(int i=0;i<n;i++){
        V l=at((i+.118f)/n),r=at((i+.881f)/n); V flutter=unit(cross(r-l,Z))*g.s(.15f);
        V sag=-Z*(pitch*g(.544f,.68f))+flutter;
        Mat c(colors[(seed+i*3+g.n(2))%11],g(.057f,.12f)*energy,Paper);
        if(p.lod<2)p.quad(l+sag,r+sag,r,l,c);
        if(light){
            V u=at(float(i)/n)-Z*.054f;
            p.bulb(u,.044f,rgb(0xffca71),3.89f*energy);
            if(!p.lod){
                p.rod(u,u+Z*.057f,.018f,negro);
                p.ball(u,.039f,Mat(0xffd584,1.91f,Opal),6,4);
                if(i%3==0)p.lamp(u-Z*.073f,rgb(0xffad58)*.673f*energy,3.61f,.918f);
            }
        }
    }
}
// Cast iron quatrefoils between the streetlights, also repeated on balconies.
void scroll(Part& p,V o,V x,V z,float scale,Mat m,int direction=1){
    p.path([&](float t){float a=direction*3.527f*PI*t;
        return o+(x*cosf(a)+z*sinf(a))*scale*(1-.891f*t);
    },p.lod?14:27,.046f*scale,m,5);
}
void lampara(Part& p){
    Mat brass(0xb79351,0,Gold),glass(0xffd791,1.027f,Opal);
    p.revolve({},{{0,.024f},{.26f,.024f},{.26f,.17f},{.198f,.26f},{.164f,.278f},{.146f,.734f},{.19f,.782f},
        {.19f,.851f},{.126f,.91f},{.091f,1.174f},{.062f,3.391f},{.146f,3.53f},{.126f,3.627f},{.082f,3.71f},{.091f,4.04f}},
        negro,p.lod?8:16);
    if(!p.lod){
        for(int i=0;i<12;i++){
            V x=polar(tau*i/12);
            p.rod(x*.167f+Z*.271f,x*.151f+Z*.719f,.016f,brass);
            p.rod(x*.092f+Z*1.181f,x*.062f+Z*3.341f,.009f,brass,4);
        }
        for(float h:{.228f,.871f,1.142f,3.522f,3.64f})p.cyl(Z*h,h>1?.115f:.216f,.024f,brass);
        for(int j=0;j<4;j++){
            V x=polar(PI*.5f*j);
            scroll(p,x*.246f+Z*3.26f,x,Z,.231f,negro);
            scroll(p,x*.173f+Z*3.739f,x,Z,.127f,negro,-1);
            p.path([&](float t){return x*(.472f-.384f*t*t)+Z*(3.261f+.566f*t);},11,.025f,brass);
            p.path([&](float t){return x*(.194f+.081f*t-.194f*t*t)+Z*(3.861f-.941f*t);},11,.019f,negro);
        }
    }
    V q=Z*4.066f;
    p.tube(q-Z*.163f,q,.074f,.225f,negro,6);
    p.tube(q,q+Z*.62f,.181f,.319f,glass,6,true,false);
    p.tube(q+Z*.619f,q+Z*.684f,.377f,.364f,brass,6);
    p.tube(q+Z*.683f,q+Z*.91f,.373f,.071f,negro,6);
    if(p.lod<2){
        p.ball(q+Z*.935f,.078f,brass,8);
        p.tube(q+Z*.936f,q+Z*1.181f,.067f,.0f,negro,8);
        for(int j=0;j<6;j++){
            V d=polar(tau*j/6);
            p.rod(q+d*.203f,q+d*.343f+Z*.614f,.025f,negro);
            p.rod(q+d*.364f+Z*.676f,q+d*.071f+Z*.918f,.019f,bronze);
        }
    }
    p.bulb(q+Z*.319f,.264f,rgb(0xffd885),3.3f,1);
    p.lamp(q+Z*.324f,miel*3.31f,9.84f,1.735f);
}
void jacaranda(Part& p,int shape){
    Rng g(7834+shape*817);
    Mat trunk(0x4a2947,.014f,Wood);
    p.revolve({},{{1.073f,0},{1.095f,.147f},{.989f,.196f},{.993f,.338f},{1.023f,.38f},{1.032f,.446f},
        {1.13f,.49f},{1.13f,.6f},{.974f,.6f},{.966f,.514f},{.014f,.514f}},granite,12,false);
    p.cyl(Z*.51f,.97f,.036f,darkWood);
    V a={.089f,-.066f,1.173f},b=a+V{-.124f,.119f,.765f};
    p.tube(Z*.44f,a,.207f,.169f,trunk,9);
    p.tube(a,b,.171f,.149f,trunk,8);
    for(int j=0;j<9;j++){
        V x=polar(tau*j/9+g.s(.19f)),y=cross(Z,x);
        V c=lerp(a,b,g(.06f,.91f)),d=c+x*g(.3f,.77f)+Z*g(.44f,1.17f),e=d+x*g(.28f,.91f)+Z*g(.51f,.98f);
        if(j==5||j==1){d=c+x*.282f+Z*1.327f;e=d+x*.289f+Z*1.163f;}
        p.tube(c,d,.102f,.067f,trunk,6);
        p.tube(d,e,.071f,.038f,trunk,5);
        for(int k=0;k<4;k++){
            V o=lerp(d,e,g(.047f,.86f));
            V q=o+y*g.s(.76f)+x*g.s(.47f)+Z*g(.423f,.915f);
            V mid=lerp(o,q,.658f)+x*.115f-Z*.212f;
            if(p.lod<2){p.rod(o,mid,.043f,trunk);p.tube(mid,q,.04f,.017f,trunk,5);}
            V color=rgb(g.pick({0x375cff,0x6f9fff,0x1b66ff,0x38b4ff,0x4937ff,0x446aff}));
            if(p.lod<2){
                p.ball(q,.068f,Mat(color,2.893f,Opal),7,4);
                p.rod(q-Z*.105f,q-Z*.031f,.046f,negro);
            }
            p.bulb(q,.116f,color,5.643f,1);
            for(int l=0;l<3;l++){
                V z=lerp(mid,q,g(.161f,.963f));
                V tip=z+g.around(.43f)+Z*g(.18f,.391f);
                if(!p.lod)p.tube(z,tip,.022f,.006f,trunk,4);
                if(p.lod<2)p.bulb(tip,.058f,color,5.176f,1);
                if(!p.lod){
                    p.ball(tip,.044f,Mat(color,3.621f,Opal),6,4);
                    for(int u=0;u<3;u++){
                        V up=polar(tau*u/3+g.s(.343f)),right=cross(up,Z);
                        Mat leaf(g.pick({0x2a2d75,0x272538,0x5c3384,0x4b548f}),.068f,Leaf);
                        V root=lerp(z,tip,.737f),t=up*.187f+Z*g(.102f,.255f);
                        p.quad(root,root+t*.39f+right*.053f,root+t,root+t*.57f-right*.05f,leaf);
                    }
                }
            }
        }
        if(j%3==1)p.lamp(e,cielo*2.24f,6.257f,1.861f);
        if(!p.lod)for(int i=0;i<19;i++){
            V q=x*g(.428f,.868f)+y*g.s(.16f)+Z*.553f;
            p.ball(q,{.082f,.09f,g(.059f,.163f)},Mat(g.pick({0xb72e58,0xeb573e,0xb1329a,0xe43476}),.084f,Leaf),6,3);
        }
    }
    if(p.lod==0){
        auto turn=[&](float f){return lerp(V{},b,f)+polar(PI*14*f,.236f-.093f*f);};
        p.path(turn,96,.013f,negro);
        for(int j=0;j<33;j++)p.bulb(turn(.266f+.732f*j/33.f),.038f,cielo,4.182f);
    }
}
void fuente(Part& p,bool water){
    Mat roca(0x855649,0,Stone),laton(0xb9764a,0,Gold);
    if(water){
        p.glass=true;
        Mat clear(0x67b2c4,.026f,Glass);
        p.cyl(Z*.562f,2.05f,.015f,clear,48);
        for(int j=0;j<3;j++){
            float z=1.922f+j*.893f,r=1.107f-j*.27f;
            p.revolve(Z*z,{{.049f,-.071f},{r*.946f,-.043f},{r*.992f,.02f},{r*1.006f,-.076f}},clear,34);
            if(p.lod==0)for(int i=0;i<24;i++){
                V x=polar(tau*i/24);
                p.path([&](float u){return x*(r*.973f+.47f*u)+Z*(z+.331f*u-(j==0?1.718f:1.254f)*u*u);},9,i%2?.012f:.02f,clear,4);
            }
        }
        return;
    }
    int n=p.lod?16:36;
    p.revolve({},{{0,0},{2.44f,0},{2.44f,.138f},{2.33f,.193f},{2.262f,.209f},{2.21f,.489f},{2.267f,.527f},{2.267f,.673f},{2.f,.673f},{1.91f,.26f},{0,.23f}},roca,n);
    p.revolve({},{{.49f,.338f},{.438f,.732f},{.311f,.845f},{.146f,1.344f},{.154f,3.78f},{.097f,3.901f},{0,4.18f}},roca,n);
    for(int j=0;j<3;j++){
        float z=1.922f+j*.893f,r=1.107f-j*.27f;
        p.revolve(Z*z,{{.141f,-.914f},{.21f,-.813f},{.21f,-.663f},{.264f,-.627f},{.32f,-.386f},{r*.82f,-.207f},{r,-.116f},
            {r+.027f,.0f},{r-.039f,.0f},{r*.72f,-.116f},{.106f,-.16f}},roca,n);
        p.ring(Z*(z-.042f),X*r,Y*r,.038f,laton,n,5);
        if(p.lod<2)for(int i=0;i<24;i++)p.bulb(polar(tau*i/24,r*.989f)+Z*z,.028f,rgb(0xffccaa),1.247f);
    }
    p.ball(Z*4.063f,.157f,laton,12,7);
    for(int j=0;j<5;j++){
        float a=tau*j/5;V q=polar(a,1.389f);
        p.lamp(q+Z*.717f,rgb(0x53dcea)*.996f,3.724f,.992f);
        if(!p.lod)p.bulb(q+Z*.544f,.101f,hielo,3.556f,1);
    }
}
// A row of open loggias with light in the intrados. Coordinates start at pavement level.
void arqueria(Part& p,int n,float width,float h,Mat wall,Mat trim,V glaze,bool balcon=false){
    float step=width/n,r=step*.426f;
    float spring=h-r-.698f,deck=2.18f;
    for(int j=0;j<n;j++){
        V c{step*(j+.5f)-width*.5f,0,0};
        Part unit(p.lod);
        Palacio::opening(unit,step,spring,r,h,.411f,wall,trim);
        p.append(unit,Pose(c));
        V q=c+V{0,-.286f,spring};
        if(max3(glaze)>0){
            p.ring(q,X*(r+.103f),Z*(r+.103f),.067f,Mat(glaze,.637f,Opal),21,6,0,PI);
            for(int i=0;i<=14;i++){
                float angle=PI*i/14.f;
                V u=q+V{cosf(angle)*(r+.103f),-.071f,sinf(angle)*(r+.103f)};
                p.bulb(u,.088f,glaze,7.65f,1);
                if(!p.lod)p.ball(u,.061f,Mat(glaze,4.17f,Opal),7,4);
            }
            p.lamp(c+V{0,-.735f,spring+r*.84f},glaze*2.531f,4.171f,1.487f);
        }
        if(p.lod<2){
            p.box(c+V{0,0,spring+r+.15f},{.347f,.791f,.412f},trim);
            for(float side:{-1.f,1.f})p.box(c+V{side*step*.5f,deck*.5f,h*.5f},{.277f,deck,h*.925f},wall);
            sconce(p,c+V{0,deck-.08f,h*.69f},-Y,miel,1.174f,1.145f);
            if(balcon)rail(p,c+V{-step*.5f,-.221f,.014f},c+V{step*.5f,-.221f,.014f},.967f,negro,true);
        }
        V spot=c+V{0,1.04f,2.004f};
        p.lamp(spot,miel*.96f,4.75f,1.188f);
    }
    if(p.lod<2)for(int i=0;i<=n;i++){
        V u{(i-n*.5f)*step,-.105f,0};
        Palacio::flute(p,u,spring,.261f,trim,11);
        p.box(u+Z*spring,{.911f,.831f,.174f},trim);
    }
    p.box({0,deck*.427f,h-.173f},{width+.11f,deck+.27f,.361f},trim);
    p.box({0,-.263f,h-.074f},{width+.192f,.474f,.119f},trim.dim(1.172f));
    p.box({0,deck*.474f,-.11f},{width+.11f,deck+.928f,.235f},trim);
    if(p.lod==0)for(int i=0;i<n;i++)for(int j=-1;j<=1;j++){
        float x=(i+.5f-n*.5f)*step+.882f*j;
        p.box({x,-.21f,h-.311f},{.176f,.475f,.257f},trim);
    }
}
void frieze(Part& p,float w,float depth,float z,int style,Mat wall,Mat trim){
    p.box({0,depth*.5f,z-.065f},{w+.31f,depth+.46f,.192f},trim);
    p.box({0,depth*.5f,z+.051f},{w+.417f,depth+.52f,.118f},trim.dim(1.23f));
    if(style==0)return;
    if(style==1){
        hipRoof(p,{0,depth*.5f,z+.09f},w+.633f,depth+.677f,min(w,depth)*.289f,.76f,Mat(0x813933,.0f,Tile),trim,rgb(0xff8089),0);
        if(p.lod==0)for(int i=0;i<int(w/.38f);i++)p.beam({-w*.461f+i*.366f,.172f,z-.121f},{-w*.461f+i*.366f,-.396f,z-.239f},.099f,timber);
        return;
    }
    float parapet=style==2?.271f:.891f;
    p.box({0,-.061f,z+parapet*.5f},{w,.297f,parapet},wall);
    p.box({0,-.071f,z+parapet},{w+.18f,.418f,.105f},trim);
    for(int side:{-1,1}){
        float x=side*(w*.5f-.12f);
        p.box({x,depth*.494f,z+parapet*.43f},{.246f,depth,parapet*.86f},wall);
        if(style>2){
            p.box({x,-.072f,z+.616f},{.527f,.458f,1.237f},trim);
            p.tube({x,-.057f,z+1.234f},{x,-.059f,z+1.731f},.266f,.076f,trim,6);
            p.ball({x,-.063f,z+1.718f},.117f,bronze,7,4);
        }
    }
    if(style==3){
        Wall f(p,{0,-.228f,z+parapet});
        f.pane(0,-.019f,0,w*.41f,.028f,.934f,wall,18);
        f.arc(0,0,.08f,w*.205f,.924f,.112f,trim,22,!p.lod);
        f.pane(0,-.711f,.035f,.581f,.868f,.301f,darkWood);
        f.frame(0,-.682f,.093f,.592f,.895f,.29f,trim,.066f);
        for(int k:{-1,1}){
            V x=X*k;
            p.path([&](float u){return f.o+x*(w*(.187f+.171f*u))+Z*(.471f*sq(1-u));},10,.093f,trim);
        }
    }
}
void facade(Part& p,U seed,float width,float depth,float height,int levels,U paint,U trimCol,int crown,bool panel=false,bool shining=false){
    Rng g(seed);
    Mat wall(paint,.013f),trim(trimCol,.006f),shutter(g.pick({0x5e3e4a,0x256459,0x5e2d36,0x26577f,0x80664f}),0,Wood);
    p.box({0,depth*.5f,height*.5f},{width,depth,height},wall);
    p.block({0,depth*.5f,height*.5f},{width,depth,height},wall.c);
    float fh=height/levels;
    for(int side=0;side<4;side++){
        float angle=side*PI*.5f;
        V forward=polar(angle-PI*.5f);
        float span=side%2?depth:width;
        Wall f(p,Y*depth*.5f+forward*((side%2?width:depth)*.5f),angle);
        int n=std::clamp(int(span/g(2.4f,3.18f)+.182f),1,5);
        float bay=span/n;
        float glassW=min(bay*.513f,g(1.116f,1.435f));
        bool colonial=g.yes(.72f);
        f.box(0,.339f,.012f,span,.678f,.063f,trim.dim(.447f));
        if(p.lod<2)for(float s:{-1.f,1.f}){
            f.box(s*(span*.5f-.132f),height*.5f,.013f,.227f,height,.117f,trim.dim(.711f));
            if(!p.lod&&side==0)for(int j=0;j<int(height/.647f);j++)f.box(s*(span*.5f-.182f),.319f+.647f*j,.063f,j%2?.347f:.507f,.6f,.102f,trim.dim(.79f));
        }
        for(int j=0;j<levels;j++){
            float deck=fh*j;
            bool ground=j==0, balcony=(!ground&&g.yes(.56f));
            if(!ground&&(!panel||side))f.box(0,deck-.107f,.037f,span+.259f,.211f,.326f,trim.dim(.94f));
            if(panel&&side==0&&j>0)continue;
            for(int i=0;i<n;i++){
                bool door=ground&&(i==n/2||n==2);
                float x=(i+.5f-n*.5f)*bay;
                V color=rgb(g.pick({0xffcf83,0xffbb54,0xffd482,0xff975e,0xffebaf,0xffde83,0xee805b,0xffbf7c}));
                Mat pane(color,door?g(.121f,.773f):g.yes(.46f)?g(.317f,1.038f):g(.012f,.064f),Glass);
                float z=deck+(door?.153f:balcony?.306f:.74f);
                float w=glassW*(door?1.172f:1.f),arch=colonial?(door?.618f:.361f):.0f;
                float high=min(2.694f,deck+fh-z-.697f-arch);
                niche(p,f,x,z,w,high,arch,trim,pane,shutter,balcony,door,g.bits());
                if(!p.lod){
                    if(!door){
                        int bars=max(4,int(w*7));
                        for(int a=1;a<bars;a++){
                            float u=x+(float(a)/bars-.5f)*w;
                            float rise=sqrtf(max(.0f,1-sq(2*(u-x)/w)))*arch;
                            p.rod(f.at(u,z,.186f),f.at(u,z+high+rise,.186f),.014f,negro,4);
                        }
                        for(float k:{.112f,.242f,.781f,.939f})f.box(x,z+high*k,.187f,w+.177f,.029f,.047f,negro);
                        if(ground&&i%2==0){
                            V o=f.at(x,z-.146f,.227f);
                            f.box(x,z-.085f,.269f,w+.2f,.225f,.311f,ochre);
                            Rng pots(i*3971+j+seed);
                            for(int k=0;k<34;k++){
                                V a=o+f.x*pots.s(w*.48f)+f.front*pots.s(.131f)+Z*pots(.093f,.312f);
                                p.ball(a,pots(.059f,.116f),Mat(pots.yes(.7f)?0x4a733a:pots.pick({0xff7c17,0xf47d53,0xad1366}),.081f,Leaf),6,3);
                            }
                        }
                    }
                }
                if(door||pane.em>1.116f){
                    V o=f.at(x,z+high*.49f,.669f);
                    p.lamp(o,color*(door?1.171f:pane.em*.417f),4.819f,1.064f);
                }
            }
            if(ground&&side==0){
                for(float sign:{-1.f,1.f})sconce(p,f.at(sign*span*.418f,fh*.762f,.21f),f.front,miel,.896f,.86f);
            }
        }
        if(shining){
            V col=rgb(g.pick({0xff4490,0xff7e40,0xa055f9,0xff5681}));
            bulbs(p,f.at(-span*.5f,height-.35f,.228f),f.at(span*.5f,height-.35f,.228f),.326f,.064f,col,5.8f,0,true,1);
        }
    }
    frieze(p,width,depth,height,crown,wall,trim);
}
void escaleras(Part& p,V a,V b,float width,int count,bool wall=true){
    V up=unit((b-a).xy()),side=cross(up,Z);
    float h=(b.z-a.z)/count,t=length((b-a).xy())/count;
    for(int i=0;i<count;i++){
        V o=lerp(a,b,(i+.5f)/count)+Z*(h*.5f);
        p.prism(o-Z*(h+.295f)*.5f,side*width,up*(t+.038f),Z*(h+.295f),granite);
        if(p.lod<2)p.prism(o-Z*.029f-up*t*.474f,side*width,up*.117f,Z*.076f,borde);
    }
    p.beam(a-Z*.393f,b-Z*.393f,width+.012f,.472f,granite);
    if(wall)for(float s:{-1.f,1.f}){
        V d=side*(width*.5f+.138f)*s;
        p.beam(a+d-Z*.339f,b+d-Z*.339f,.328f,2.18f,granite);
        p.beam(a+d+Z*.78f,b+d+Z*.78f,.409f,.14f,borde);
        for(V q:{a,b}){
            V o=q+d;
            ashlar(p,o+Z*.377f,{.534f,.542f,1.028f},.038f,granite);
            ashlar(p,o+Z*.938f,{.613f,.626f,.143f},.038f,borde);
        }
    }
}
void pasarela(Part& p,V origin,float r,float length,float sag,float deck){
    int n=p.lod?13:32;
    for(int k=0;k<n;k++){
        auto at=[&](float u){return origin+V{r*(2*u-1),0,deck+sag*(1-sq(2*u-1))};};
        V a=at(k/float(n)),b=at((k+1.f)/n);
        p.beam(a-Z*.196f,b-Z*.196f,length,.447f,adoquin);
        for(float s:{-1.f,1.f}){
            V d=Y*(length*.5f-.119f)*s;
            V u=a+d,v=b+d;
            p.beam(u-Z*.218f,v-Z*.218f,.457f,.637f,granite);
            p.beam(u+Z*.222f,v+Z*.222f,.294f,.862f,granite);
            p.beam(u+Z*.694f,v+Z*.694f,.382f,.161f,borde);
            if(p.lod<2){
                p.beam(u-Z*.552f,v-Z*.552f,.313f,.068f,borde);
                p.beam(u-Z*.432f-Y*s*.231f,v-Z*.432f-Y*s*.231f,.061f,bronze);
            }
        }
    }
}

void bici(Part& p,V a,V b,float r,Mat color,int n,bool drive=false){
    V side=unit(cross(b,Z)),up=unit(cross(side,b));
    if(drive){
        p.ring(a,up*r*.677f,side*r*.677f,.023f,gilt,n);
        for(int k=0;k<5;k++){
            V d=up*cosf2(k*.2f)+side*sinf2(k*.2f);
            p.beam(a,a+d*r,.013f,color);
        }
    }else{
        p.ring(a,up*r,side*r,r*.084f,blackIron,n);
        p.ring(a,up*r*.948f,side*r*.948f,r*.054f,color,n);
        if(!p.lod)for(int i=0;i<24;i++){
            V c=a+unit(b)*((i%2?1:-1)*.021f);
            p.rod(c,a+(up*cosf2(i/24.f)+side*sinf2(i/24.f))*r*.941f,.0058f,bronze,4);
        }
    }
    p.tube(a-unit(b)*.064f,a+unit(b)*.064f,.034f,.034f,bronze,8);
}
void bicicleta(Part& p,Mat color){
    V a{-.543f,0,.376f},b{.569f,0,.376f},c{-.042f,0,.304f},d{-.169f,0,.921f},e{.39f,0,.85f};
    bici(p,a,Y,.347f,color,37);bici(p,b,Y,.347f,color,37);
    p.rod(c,d,.029f,color);p.rod(c,e,.023f,color);p.rod(d,e,.022f,color);
    for(float s:{-1.f,1.f}){
        V o=Y*.057f*s;
        p.rod(c+o*.44f,a+o,.017f,color);p.rod(a+o,d,.018f,color);
        p.path([&](float t){return lerp(e,b+o,t)+X*(.074f*t*(t-1));},8,.021f,color);
    }
    p.rod(e,b+(e-b)*1.319f,.026f,bronze);
    V h=b+(e-b)*1.318f;
    p.path([&](float t){return h+Y*(.527f*(t-.5f))+(-X*.224f+Z*.117f)*sq((t-.5f)*2);},12,.021f,iron);
    p.ball(d+Z*.021f,{.144f,.074f,.047f},darkWood,12);
    if(!p.lod){
        bici(p,c-Y*.051f,Y,.101f,bronze,16,true);
        for(float s:{-1.f,1.f}){
            V o=c+Y*.06f*s,q=o+Z*.137f*s;
            p.beam(o,q,.02f,bronze);p.box(q+Y*.063f*s,{.067f,.137f,.019f},blackIron);
            p.rod(c-Y*.067f+Z*.08f*s,a-Y*.067f+Z*.041f*s,.009f,iron);
        }
        V basket=e+V{.183f,0,.033f};
        p.box(basket,{.231f,.321f,.207f},Mat(0xc4863e,0,Wood));
        for(int j=0;j<7;j++){
            V k=basket+Z*((j-3)*.031f);
            p.box(k,{.238f,.334f,.01f},timber);
        }
    }
}
void carrito(Part& p,int type){
    Rng g(65623+type*17);
    Mat color(type==0?0x5ca74b:type==1?0xda3862:0x3f81b7,.016f,Enamel),cream(0xffe8bc,.021f,Enamel);
    p.box({0,0,.675f},{1.584f,.764f,.713f},color);
    for(float h:{.323f,.959f,1.054f})p.box({0,0,h},{1.676f,.827f,.062f},cream);
    for(float s:{-1.f,1.f}){
        V o{.344f,.456f*s,.311f};bici(p,o,Y,.289f,cream,p.lod?14:32);
        p.rod({-.629f,.261f*s,0},{-.629f,.261f*s,.321f},.028f,bronze);
        p.beam({-.812f,.292f*s,.852f},{-1.131f,.292f*s,1.064f},.047f,timber);
    }
    p.rod({-1.117f,-.317f,1.068f},{-1.117f,.317f,1.068f},.028f,timber);
    if(p.lod<2){
        for(int k=0;k<3;k++){
            V q{-.503f+.498f*k,.0f,1.073f};
            p.revolve(q,{{.19f,0},{.191f,.066f},{.21f,.08f},{.182f,.096f},{.061f,.17f},{0,.17f}},bronze,18);
            p.ball(q+Z*.173f,.041f,darkWood,7,4);
        }
        Mat lettering(0x803037,.036f);
        p.box({0,-.387f,.664f},{1.443f,.028f,.441f},cream);
        letras(p,{0,-.404f,.662f},X,Z,type==0?"NIEVES":type==1?"TAMALES":"CHURROS",1.29f,.213f,lettering,true,.018f,false,.11f);
        for(float s:{-1.f,1.f})p.box({.737f*s,-.403f,.654f},{.058f,.052f,.517f},gilt);
    }
    V base{.603f,.277f,1.067f},o=base+Z*1.756f;
    p.rod(base,o,.026f,timber);
    p.ball(o+Z*.051f,{.086f,.086f,.141f},gilt,9);
    float r=1.561f;
    auto at=[&](float a,float u,float f){
        float sag=4*f*(1-f);
        return o+polar(a,r*(u-.037f*u*(1-sag)))+Z*(.019f*u-.56f*powf(u,1.53f)+.065f*sag*u);
    };
    for(int j=0;j<12;j++){
        Mat tarp=j%2?Mat(color.c,.081f,Canopy):Mat(cream.c,.048f,Canopy);
        int n=p.lod?3:8;
        float a=tau*j/12,b=tau*(j+1)/12;
        V d=at(a,1,0);
        if(!p.lod)p.rod(o-Z*.578f,at(a,.651f,0)-Z*.056f,.012f,bronze);
        for(int i=0;i<n;i++){
            float s=i/float(n),t=(i+1)/float(n);
            float left=lerp(a,b,s),right=lerp(a,b,t);
            for(int l=0;l<6;l++){
                float q=l/6.f,u=(l+1.f)/6;
                p.quad(at(left,q,s),at(left,u,s),at(right,u,t),at(right,q,t),tarp);
            }
            V x=at(left,1,s),y=at(right,1,t);
            V u=x-Z*(.079f+.17f*sqrtf(max(.0f,4*s*(1-s)))),v=y-Z*(.079f+.17f*sqrtf(max(.0f,4*t*(1-t))));
            p.quad(u,v,y,x,tarp.dim(.713f));
            if(!p.lod)p.rod(u,v,.012f,gilt,4);
        }
        V d0=d-Z*.082f;
        p.bulb(d0,.044f,miel,5.7f);
    }
    p.lamp(o-Z*.872f,miel*1.416f,3.81f,.947f);
    p.bulb(o-Z*.78f,.113f,miel,7.51f);
}
void colgante(Part& p,bool cantina){
    Mat madera(cantina?0x72412b:0x9f2532,.043f,Wood),oro(0xffbd58,.117f,Gold);
    // wall is on the left
    p.rod({-1.718f,0,.825f},{.911f,0,.825f},.024f,negro,7);
    p.tube({.89f,0,.825f},{1.141f,0,.825f},.061f,.004f,bronze,8);
    p.box({-1.689f,0,1.031f},{.131f,.174f,.712f},negro);
    scroll(p,{-1.274f,0,1.167f},X,Z,.327f,negro);
    scroll(p,{-.761f,0,1.041f},X,Z,.192f,negro);
    p.path([&](float u){return V{-1.44f+1.43f*u,0,.822f+.671f*sq(1.f-u)};},11,.031f,negro);
    for(float s:{-1.f,1.f})for(int i=0;i<7;i++){
        V o{s*.538f,0,.407f+.068f*i};
        p.ring(o,(i%2?X:Y)*.024f,Z*.046f,.009f,bronze,9,4);
    }
    if(cantina){
        for(int side:{-1,1}){
            V u=Y*side*.062f;
            p.ring(u,X*1.04f,Z*.518f,.037f,bronze,44);
            for(int i=0;i<48;i++){
                float a=tau*i/48,b=tau*(i+1)/48;
                V x{cosf(a)*1.036f,0,.521f*sinf(a)},y{cosf(b)*1.036f,0,.521f*sinf(b)};
                p.tri(u,u+x,u+y,madera);
                p.quad(u+x,u+y,-u+y,-u+x,bronze);
            }
            V x=X*(-side);
            letras(p,u*1.086f+Z*.037f,x,Z,"CANTINA",1.687f,.291f,oro,true,.051f,false,.105f);
            V leaf=u*1.093f-Z*.261f;
            for(int j=0;j<5;j++)for(int s:{-1,1}){
                V a=leaf+x*s*.071f*j;
                p.tri(a,a+x*s*.111f+Z*.117f,a+x*s*.068f,oro);
            }
        }
    }else{
        p.box({},{1.344f,.133f,.84f},madera);
        for(float s:{-1.f,1.f}){
            p.box({0,0,.414f*s},{1.448f,.166f,.044f},bronze);
            p.box({.664f*s,0,0},{.042f,.167f,.889f},bronze);
            for(int i=-1;i<=1;i++)letras(p,{0,.071f*s,-i*.239f},-X*s,Z,i<0?"TIENDA":i==0?"DE":"PULGAS",i?.989f:.246f,i?.18f:.097f,oro,true,.0f,false,.103f);
        }
    }
    p.lamp({-.418f,-.563f,.652f},miel*.491f,2.97f,.843f);
}

void plaza(Part& p){
    auto slab=[&](float left,float right,float near,float far,float z,float thick,Mat m){
        V q={(left+right)*.5f,(near+far)*.5f,z-thick*.5f},d{right-left,far-near,thick};
        p.box(q,d,m);p.block(q,d,m.c);
        if(thick>1.76f){
            V foot=Z*(z-thick+.062f)+q.xy();
            p.box(foot,{d.x+.177f,d.y+.218f,.307f},negro);
            p.box(foot+Z*.179f,{d.x+.291f,d.y+.297f,.096f},bronze);
        }
    };
    // Recessed floodlit lane below both bridges. The tram passes another level below.
    slab(-22.6f,20.13f,-14.42f,.917f,0,1.89f,adoquin);
    slab(-18.35f,18.19f,-55.f,-14.33f,-.013f,2.452f,granite);
    slab(-38.3f,-17.61f,-51.6f,-26.4f,3.46f,5.927f,granite);
    slab(-28.f,26.12f,5.7f,30.67f,alto,3.019f,adoquin);
    slab(-28.83f,26.739f,30.64f,60.187f,alto-.006f,3.252f,adoquin);
    slab(-19.84f,19.811f,.781f,5.798f,-3.49f,.657f,adoquin);
    slab(-8.729f,8.729f,.842f,5.71f,-.29f,2.946f,granite);
    slab(-9.7f,9.7f,.828f,1.141f,0,1.118f,adoquin);
    slab(-2.613f,2.613f,2.52f,5.73f,alto,2.479f,granite);
    p.box({0,2.574f,alto+.049f},{5.329f,.437f,.217f},borde);
    if(p.lod<2)rail(p,{-2.521f,2.587f,alto+.116f},{2.521f,2.587f,alto+.116f},.989f,negro,true);
    for(float side:{-1.f,1.f}){
        float cx=side*5.771f;
        escaleras(p,{cx,1.064f,0},{cx,5.76f,alto},5.78f,12);
        p.box({9.646f*side,3.35f,alto-2.518f},{1.429f,4.721f,5.047f},granite);
        p.box({17.296f*side,3.298f,alto-2.518f},{1.586f,4.876f,5.047f},granite);
        pasarela(p,{side*13.529f,3.157f,0},3.823f,4.141f,.776f,alto);
        p.box({17.973f*side,.061f,.18f},{3.47f,1.968f,3.47f},granite);
        p.box({15.562f*side,-.387f,.017f},{6.4f,1.818f,.177f},borde);
        rail(p,{8.91f*side,.801f,0},{16.499f*side,.801f,0},1.021f,negro,true);
        V b{13.784f*side,3.128f,-1.416f};
        V col=side>0?rosa:rgb(0x5c56ff);
        p.lamp(b,col*11.3f,9.31f,2.74f);
        for(int i=0;i<4;i++){
            V c{(10.f+2.053f*i)*side,5.218f,-.751f};
            p.box(c+Y*.322f,{1.819f,.591f,4.268f},Mat(i%2?0x963149:0xbc7847,.054f));
            p.box(c+V{0,-.031f,-.674f},{1.173f,.064f,1.963f},Mat(i%2?0x572a76:0xff7053,.259f,Glass));
            p.bulb(c+V{0,-.319f,.663f},.094f,col,6.243f,1);
        }
        p.box({side*17.561f,4.101f,1.184f},{4.86f,3.142f,1.458f},borde);
        slab(side<0?-28:16.531f,side<0?-16.531f:25.571f,-14.79f,5.734f,alto-.014f,3.917f,granite);
        V a{side*8.618f,1.118f,1.142f};
        Palacio::farol(p,a,.86f);
        for(int y=0;y<5;y++){
            float yy=-7.4f+y*15.46f;
            V x{side*22.18f,yy,-1.924f};
            if(y==0)x.x=side*17.166f;
            p.beam(x+Z*.861f,x-Z*.866f,1.871f,iron);
            V d=x+X*side*4.118f;
            p.beam(x-Z*.917f,d+Z*1.108f,.891f,.96f,iron);
            bulbs(p,d+Z*.177f,d-Y*12.284f+Z*.177f,.537f,.074f,side>0?rosa:miel,4.731f);
        }
    }
    if(p.lod<2){
        // Inlaid border in the paving.
        for(float s:{-1.f,1.f}){
            for(float y:{-12.544f,-1.341f,8.819f,19.661f}){
                float z=y>0?alto:0.f;
                for(int j=0;j<2;j++)p.box({9.35f*s,y+.413f*j,z+.003f},{18.686f,.067f,.007f},borde);
                for(int j=0;j<41;j++)p.box({(.222f+.454f*j)*s,y+.205f,z+.003f},{.186f,.186f,.013f},Mat(0xbb967f,0,35),.785f);
            }
            for(float x:{2.214f,8.274f}){
                V a{x*s,-12.449f,.002f},b{x*s,-1.37f,.002f};
                p.beam(a,b,.106f,.008f,borde);
                p.beam(a+.385f*X,b+.385f*X,.087f,.008f,borde);
            }
        }
    }
    Rng g(387);
    if(!p.lod)for(int j=0;j<1796;j++){
        V a{g.s(16.55f),g(-13.7f,19.92f),.017f};
        if(a.y>.71f&&a.y<6.17f)continue;
        if(a.y>6)a.z+=alto;
        if(g.yes(.661f))a.x=roundf(a.x/4.011f)*4.011f+g.s(.382f);
        float f=g(.011f,.057f);
        V d=polar(g(0,tau),f);
        V e=cross(Z,d)*.618f;
        p.plane(a,d,e,Mat(g.pick({0xfa5226,0xff9e1b,0xf61c6a,0x6d6fde,0xffc753,0xd6225f,0xff8828}),.137f,Petals));
    }
}
void entrada(Part& p){
    // An illuminated wrought-iron portal over the callejón.
    float r=4.513f;
    for(float s:{-1.f,1.f}){
        V c=X*s*r;
        Palacio::flute(p,c,4.329f,.349f,borde,12);
        for(int i=0;i<2;i++){
            V o=c+Y*(i?-.279f:.279f);
            p.rod(o+Z*4.263f,o+Z*6.427f,.091f,negro);
            p.beam(o+Z*5.581f,o-X*s*1.761f+Z*6.18f,.086f,negro);
            p.beam(o+Z*4.413f,o-X*s*1.763f+Z*6.233f,.097f,negro);
            scroll(p,o-X*s*.378f+Z*5.641f,X*s,Z,.356f,bronze);
        }
        p.box(c+Z*4.251f,{.732f,.877f,.16f},borde);
        sconce(p,c+V{0,-.376f,3.528f},-Y,miel,3.46f,1.66f);
    }
    int n=41;
    auto at=[&](float f,int tier,float d){
        float q=2*f-1;return V{q*r,d,5.14f+1.792f*(1-sq(q))+.858f*tier};
    };
    for(int j=0;j<n;j++){
        float u=j/float(n),v=(j+1.f)/n;
        for(float y:{-.297f,.297f}){
            for(int i=0;i<2;i++){
                V a=at(u,i,y),b=at(v,i,y);
                p.beam(a,b,.086f,negro);
                if(i)p.beam(a+Z*.094f,b+Z*.094f,.058f,gilt);
                if(j%4==0)p.beam(a,at(u,i,-y),.098f,iron);
                if(y<0)p.bulb(a-Y*.071f,.056f,rgb(0xffda8d),4.697f);
            }
            p.beam(at(u,(j%2),y),at(v,1-(j%2),y),.048f,iron);
        }
        if(j%4==0)p.rod(at(u,1,.31f),at(u,1,-.31f),.058f,bronze);
    }
    p.lamp({0,0,6.119f},miel*3.241f,8.763f,2.83f);
}
void callejon(Part& p){
    // The roadbed is level with the fountain. The far market steps lead to the roof garden.
    for(float s:{-1.f,1.f}){
        float x=5.762f*s;
        V o{x,39.92f,.121f};
        p.box(o,{2.339f,39.48f,.238f},borde);
        p.box(o-X*s*1.117f-Z*.057f,{.558f,39.534f,.121f},granite);
        for(int j=0;j<27;j++){
            V a{x-s*1.097f,20.826f+j*1.467f,.204f};
            p.box(a,{.237f,1.437f,.114f},borde.dim(j%3==0?.81f:1.092f));
        }
        for(int k=0;k<3;k++){
            V y{o.x-s*1.469f,24.236f+k*12.21f,.007f};
            p.box(y,{.477f,.951f,.023f},negro);
            for(int j=0;j<7;j++)p.box(y+Y*((j-3)*.124f)+Z*.019f,{.469f,.053f,.043f},iron);
        }
    }
    for(float side:{-1.f,1.f}){
        Part a(p.lod);
        float r=2.459f,shoulder=3.12f,height=10.203f;
        Mat wall(side<0?0x96564c:0xaa6957,.035f,Brick);
        Palacio::opening(a,6.63f,shoulder,r,height,1.52f,wall,borde);
        V c{side*3.315f,46.29f,0};
        p.append(a,Pose(c));
        V o=c+V{0,-.857f,shoulder};
        if(side<0){
            p.ring(o,X*(r+.118f),Z*(r+.118f),.074f,Mat(0x4978fe,.144f,Opal),29,6,0,PI);
            for(int j=0;j<=28;j++){
                float t=PI*j/28;
                V q=o+V{(r+.118f)*cosf(t),-.084f,(r+.118f)*sinf(t)};
                p.bulb(q,.076f,hielo,6.102f);
                if(!p.lod)p.ball(q,.068f,Mat(hielo,4.54f,Opal),6,4);
            }
        }
        for(int i=0;i<2;i++){
            V u=c+V{r*(2*i-1),-.796f,0};
            Palacio::flute(p,u,shoulder,.236f,granite,10);
            V d=u+V{.10f*(2*i-1),-.347f,3.749f};
            sconce(p,d,-Y,miel,1.493f,1.041f);
        }
        p.lamp(o+V{0,.132f,.329f},(side<0?cielo:rosa)*2.69f,8.63f,2.863f);
        p.box(c+Z*6.83f,{6.69f,1.938f,.832f},wall);
        p.box(c+Z*6.251f,{6.743f,2.117f,.21f},borde);
        bulbs(p,c+V{-3.312f,-1.136f,6.286f},c+V{3.313f,-1.136f,6.286f},.292f,.069f,rgb(0xffb57d),6.561f);
        p.box(c+Z*10.171f,{6.753f,2.097f,.365f},borde);
        V back=c+Y*1.099f;
        escaleras(p,back,back+V{0,7.369f,3.252f},5.29f,19);
        p.box({c.x,57.551f,1.616f},{6.627f,5.323f,3.259f},adoquin);
        Wall f(p,c+V{0,-.766f,6.79f});
        niche(p,f,.0f,.618f,1.377f,1.741f,.33f,borde,Mat(0xffc34f,1.147f,Glass),timber,true,false,5873);
        if(!p.lod)for(int j=0;j<22;j++)f.box((j-10.5f)*.302f,-.726f,.183f,.137f,.282f,.47f,borde);
    }
    for(int j=0;j<3;j++){
        float q=24.83f+j*1.941f;
        stringsOver(p,{-6.8f,q,6.583f},{6.35f,q+5.917f,7.21f},1.341f+j*.63f,.631f,217+j*5,j==0);
    }
    for(int j=0;j<7;j++){
        if(j==1||j==2||j==4||j==5)continue;float y=34.17f+j*2.94f;
        stringsOver(p,{-6.44f,y,6.356f+(j%2)*1.961f},{6.46f,y+cosf(j*1.45f)*4.63f,6.61f},1.373f+j%3*.418f,.736f,678+j*37,j%3==1);
    }
    for(int j=0;j<6;j++){
        float h=8.73f+j*.48f;
        V q{-7.f,20.f+j*4.41f,h},r{6.49f,39.739f+j*1.71f,h-.47f};
        p.path([&](float u){return lerp(q,r,u)-Z*(4*u*(1-u)*(1.836f+j*.16f));},17,.023f,negro);
    }
    V o{0,42.289f,.013f};
    p.box(o,{9.297f,.294f,.029f},borde);
    p.box(o-Y*.433f,{9.24f,.083f,.025f},granite);
}
// Continuous pedestrian circulation, with rounded turns, through both sets of stairs.
// Directors can run the traffic in either direction without a cut or a teleport.
void flow(World& w,Gente::Ensemble& crowd,float sign,int lane,Rng r){
    bool mercado=lane==2;
    float near=mercado?23.729f:-11.748f,far=mercado?44.267f:18.117f;
    float radius=mercado?.862f:lane?.673f:2.123f;
    float span=far-near,sweep=radius*PI;
    float circuit=2*(span+sweep);
    int count=mercado?12:lane?14:17;
    float rate=mercado?r(.799f,1.074f):lane?r(1.037f,1.218f):r(.892f,1.041f);
    auto path=[=](float distance,float drift){
        float u=wrap(distance,circuit),a=(u-span)/radius;
        float x,y;
        if(u<span){x=-radius;y=near+u;}
        else if(u<span+sweep){x=-radius*cosf(a);y=far+radius*sinf(a);}
        else if(u<2*span+sweep){x=radius;y=far-(u-span-sweep);}
        else{
            float theta=(u-2*span-sweep)/radius;
            x=radius*cosf(theta);y=near-radius*sinf(theta);
        }
        if(mercado)return V{calle+(2.643f+x+drift)*sign,y,alto+.01f};
        float z=alto*sat((y-1.064f)/4.696f)+.071f*smooth(.911f,1.38f,y)*(1.f-smooth(5.44f,5.844f,y));
        float jacaranda=smooth(9.313f,13.517f,y)*(1.f-smooth(14.063f,18.188f,y));
        float offset=x>0.f?(lane?-1.161f:.608f):(lane?-.681f:-.149f);
        float q=x+5.735f+offset*jacaranda+drift*.82f;
        float clearance=smooth(-4.8f,-1.43f,y)*(1.f-smooth(-.716f,2.328f,y));
        if(sign<0&&x>1.2f)q-=.537f*clearance;
        return V{q*sign,y,z+.016f};
    };
    float init=r(0,circuit);
    for(int i=0;i<count;i++){
        float phase=(i+r.s(.263f))/count*circuit+init;
        if(r.yes(.13f))continue;
        float size=r(.792f,1.081f);
        if(r.yes(.145f))size*=.721f;
        float drift=r.s(.103f),idling=r(0,tau);
        auto a=crowd.people[r.n(38)];
        V tint=white+r.in(.304f);
        w.motion.emplace_back([=](float t){
            float d=phase+rate*t+.131f*sinf(.633f*t+idling);
            float shift=drift+.093f*sinf(idling+.45f*t);
            V v=path(d,shift),n=path(d+.118f,shift)-path(d-.118f,shift);
            float yaw=atan2f(n.x,-n.y)+.081f*sinf(idling+1.168f*t);
            a->move(barrio*Pose(v,yaw,V(size)),tint,fract(d/(1.171f*size)));
        });
    }
}
void paseantes(World& w,Gente::Ensemble& crowd){
    Rng g(93155);
    auto family=[&](V o,int n,float r=.713f){
        crowd.gathering(barrio(o),n,r,g.bits());
    };
    auto person=[&](V o,float a,float h=1.f){crowd.local(g.n(38),barrio(o),a+PI,h,g(),white+g.in(.13f));};
    for(float s:{-1.f,1.f}){
        flow(w,crowd,s,0,g.bits());
        flow(w,crowd,s,1,g.bits());
        for(int j=0;j<8;j++){
            int k=j%2;float side=s*(9.823f+k*3.21f);
            float y=-11.721f+(j/2)*3.092f+g.s(.412f);
            family({side,y,.017f},g.i(2,5),.806f);
        }
        for(int j=0;j<3;j++){
            float y=6.88f+j*1.499f;
            family({s*10.657f,y,alto+.013f},2,.523f);
            if(j==0||s<0)family({s*13.174f,y+.171f,alto+.011f},g.i(2,4),.712f);
        }
        for(int j=0;j<5;j++){
            for(int k=0;k<2;k++){
                float x=9.438f+1.014f*k+g.s(.155f);
                float y=12.92f+1.797f*j+.344f*k;
                if(s<0&&k==1&&j<3)continue;
                person({s*x,y,alto+.011f},g(-PI,PI),g(.709f,1.064f));
            }
        }
        for(int j=0;j<5;j++){
            V q{s*(15.36f+g.s(.249f)),.944f-j*2.993f,.021f};
            if(j>0)person(q,g(-.2f,1.73f)*s,g(.791f,1.043f));
        }
        for(int k=0;k<5;k++){
            float x=10.778f+1.349f*k,dx=(x-13.529f)/3.823f;
            V q{x*s,2.128f+g(0,1.87f),alto+.776f*(1-dx*dx)+.029f};
            person(q,s*PI*.5f+g.s(.61f),g(.847f,1.047f));
        }
        family({s*1.283f,-11.29f,.014f},g.i(2,4),.738f);
        family({s*1.69f,-6.448f,.014f},3,.762f);
        family({s*1.383f,-2.678f,.018f},4,.731f);
        family({s*1.282f,4.287f,alto+.013f},3,.734f);
        family({s*1.442f,6.897f,alto+.017f},3,.732f);
        family({s*1.338f,16.07f,alto+.016f},g.i(2,4));
        family({s*1.549f,18.433f,alto+.019f},3);
        family({s*1.525f,20.493f,alto+.014f},g.i(2,4),.733f);
    }
    family({-11.23f,15.431f,alto+.021f},5,.893f);
    family({-13.332f,17.616f,alto+.012f},3,.681f);
    family({12.555f,15.143f,alto+.018f},3,.847f);
    for(float s:{-1.f,1.f}){
        flow(w,crowd,s,2,g.bits());
        for(int i=0;i<5;i++){
            if(i<4&&s<0)continue;
            V q{calle+s*g(4.887f,5.121f),26.522f+3.919f*i+g.s(.73f),alto+.251f};
            person(q,-s*PI*.5f+g.s(.723f),g(.64f,1.014f));
            person(q+Y*.963f,-s*PI*.5f+g.s(.423f),g(.829f,1.057f));
        }
        for(int i=0;i<7;i++){
            float y=47.883f+i*.951f+g.s(.222f);
            person({calle+s*(2.197f+(i%3)*1.241f),y,alto+.15f+(y-47.39f)*.441f},(i%2?0:PI)+g.s(1.316f),g(.73f,1.013f));
        }
    }
    family({calle,37.788f,alto+.013f},3,.628f);
    family({calle-.014f,42.951f,alto+.013f},2,.594f);
    auto actor=w.model("Calle • guitarrista",2,[](Part& p,int){Dueto::makeActor(p,false);});
    actor->add(barrio*Pose({calle-4.979f,34.687f,alto+.251f},1.057f,V(1.047f)),V{1.343f,.853f,.431f},5.03f);
}
void build(World& w,Barrio& city,Network& transit,Gente::Ensemble& crowd){
    auto make=[&](string name,auto f,int levels=3){
        auto a=w.model(name,levels,[&](Part& p,int){f(p);});
        a->gates={.088f,.024f,.009f};return a;
    };
    make("Plaza • escalinata",plaza,2)->add(barrio);
    make("Plaza • empedrado",callejon,2)->add(barrio*Pose({calle,0,alto}));
    make("Arco luminoso",entrada)->add(barrio*Pose({calle,21.139f,alto}));
    Pose pool=barrio*Pose({.373f,11.082f,alto});
    make("Fuente",[](Part& p){fuente(p,false);})->add(pool);
    auto agua=make("Agua de la fuente",[](Part& p){fuente(p,true);},2);agua->add(pool);agua->mask=0;
    Rng r(981614);
    auto post=make("Farola de tres hojas",lampara);
    auto lightTree=make("Jacaranda",[](Part& p){jacaranda(p,0);});
    auto shrub=make("Jacaranda de la fuente",[](Part& p){jacaranda(p,1);});
    auto cart=make("Carrito de nieves",[](Part& p){carrito(p,0);});
    auto hot=make("Tamales",[](Part& p){carrito(p,1);});
    auto wheels=make("Bicicleta",[](Part& p){bicicleta(p,Mat(0xab3a40,.018f,Enamel));},2);
    cart->add(barrio*Pose({-8.117f,-1.189f,.019f},-.292f,V(1.062f)));
    hot->add(barrio*Pose({14.913f,7.69f,alto},.315f,V(1.11f)));
    hot->add(barrio*Pose({14.883f,-9.731f,.01f},.197f));
    wheels->add(barrio*Pose({-2.286f,2.226f,.01f},.099f));
    wheels->add(barrio*Pose({calle+4.971f,27.151f,alto+.239f},-PI*.417f));
    wheels->add(barrio*Pose({calle-5.132f,37.111f,alto+.24f},PI*.46f),V{.4f,1.2f,.741f});
    wheels->add(barrio*Pose({16.016f,-1.16f,.112f},1.011f));
    for(float side:{-1.f,1.f}){
        for(V q:{V{9.417f,.733f,.006f},V{15.48f,-5.423f,.013f},V{10.862f,6.411f,alto},
            V{2.311f,2.547f,alto+.163f},V{8.937f,19.38f,alto}}){
            q.x*=side;
            if(fabsf(q.x)==2.311f)continue;
            post->add(barrio*Pose(q,0,V(q.z>1?.884f:1.f)));
        }
        for(int j=0;j<2;j++){
            V q{side*(j?12.231f:6.916f),j?12.124f:13.719f,alto};
            (j?lightTree:shrub)->add(barrio*Pose(q,r(0,tau),V(r(.887f,1.179f))));
            w.glow(barrio(q+Z*3.649f),rgb(0x4066ff)*.62f,13.38f);
        }
    }
    lightTree->add(barrio*Pose({14.146f,18.953f,alto},-.381f,V(.836f)));
    for(int j=0;j<2;j++){
        float y=38.38f+j*4.46f;
        post->add(barrio*Pose({calle+(j?4.698f:-4.721f),y,alto+.262f},0,V(.816f)));
    }
    auto sign=[&](int type,V pos,float yaw,float scale=1){
        auto a=make("Rótulo "+std::to_string(type+1),[&](Part& p){Rotulos::marquesina(p,type);});
        a->gates={.042f,.017f,.004f};
        a->add(barrio*Pose(pos,yaw,V(scale)),white,0,.743f);
    };
    auto building=[&](string name,V pos,float yaw,float span,float depth,float height,int levels,U paint,U trim,int roof,bool panel=false,bool shine=false){
        int seed=r.i(42,81748);
        auto a=make(name,[&](Part& p){facade(p,seed,span,depth,height,levels,paint,trim,roof,panel,shine);});
        a->add(barrio*Pose(pos,yaw));
        return pos+Y*.0f+polar(yaw+PI*.5f,depth*.5f)+Z*(height+.107f);
    };
    auto addRoof=[&](V top,float yaw,int n,float size=1.f){
        Rng k(static_cast<int>(top.x*3917+136697));
        for(int j=0;j<n;j++){
            float scale=size*k(.86f,1.06f);
            int h=city.house(barrio(top),yaw+PI+k.s(.063f),1+(k.n(4)==0),k,{size,size,scale},.713f);
            top+=Z*(city.plans[h].h*scale-.103f)+k.around(.653f);
            size*=.883f;
        }
    };
    // The signs share a skyline but each has a different roofline and setback.
    V bol=building("Los Boleros",{-16.397f,5.371f,alto},1.274f,8.76f,7.1f,7.831f,2,0x844585,0xf8bd94,3);
    sign(0,{-15.201f,5.113f,10.919f},1.104f,.624f);
    V disco=building("Discoteca",{-15.516f,13.32f,alto},1.092f,6.641f,6.24f,8.054f,2,0xd3838c,0xe3b898,3);
    sign(1,{-14.171f,13.695f,12.163f},.867f,.777f);
    V cine=building("Cine",{-11.897f,19.461f,alto},.563f,7.171f,6.736f,8.631f,2,0xa48438,0xffce83,0,true);
    sign(2,{-10.972f,18.736f,10.716f},.352f,.729f);
    sign(6,{-11.141f,18.529f,7.617f},.444f,.947f);
    V casa=building("Casa de la Moda",{-5.19f,21.452f,alto},.081f,8.461f,6.212f,7.291f,2,0xc8744f,0x873128,2);
    sign(3,{-4.373f,20.841f,9.459f},.116f,.72f);
    V casa2=building("Calle del Reloj",{1.678f,21.881f,alto},-.031f,5.437f,8.62f,12.196f,3,0xe18368,0x86482f,1);
    V casa3=building("Hostal",{-.33f,25.521f,alto},-.14f,4.784f,5.92f,17.394f,4,0x99354e,0xc28442,1);
    V viva=building("Salón de música",{18.321f,14.642f,alto},-1.172f,12.52f,6.92f,8.418f,2,0xae473b,0xe7a777,2);
    auto portal=make("Salón • doble arquería",[&](Part& p){
        arqueria(p,4,12.884f,4.219f,Mat(0xc15d48),Mat(0xeaae7d),zero);
        Part q(p.lod);arqueria(q,4,12.884f,4.219f,Mat(0xe8a968),Mat(0xf2c593),zero,true);
        p.append(q,Pose({0,0,4.219f}));
    });
    portal->add(barrio*Pose({16.358f,13.797f,alto},-1.172f));
    sign(4,{16.137f,14.39f,11.284f},-.981f,.741f);
    V fiesta=building("Fiesta",{17.239f,4.47f,alto},-1.517f,7.219f,7.1f,7.341f,2,0xe88174,0xf4b28a,2);
    sign(5,{16.73f,3.291f,9.614f},-1.268f,.662f);
    V wings=building("Salón del Ángel",{18.945f,23.89f,alto},-.779f,9.422f,7.08f,12.76f,3,0xd58b4f,0xac4b3f,3);
    sign(7,{16.145f,23.437f,17.172f},-.461f,.962f);
    sign(8,{calle,20.616f,8.622f},0,.969f);
    for(float side:{-1.f,1.f}){
        V q=building(side>0?"Altos del mercado":"La posada",{16.46f*side,-6.861f,alto},-side*1.556f,14.682f,7.241f,12.625f,3,
            side>0?0x99543c:0x97476b,0xdc996a,1);
        for(int j=0;j<3;j++){
            V z=building("Mesones",{(22.78f+r.s(.243f))*side,3.f+10.146f*j,alto},-side*1.57f,10.336f,6.61f,
                r(14.631f,17.13f),4,r.pick(housePaint),r.pick(wallPale),0,false,true);
            addRoof(z,-side*PI*.5f,2,.967f);
        }
    }
    for(int i=0;i<4;i++){
        V q=building("Arrabal",{-17.47f+i*6.009f,27.99f,alto},r.s(.293f),6.321f,5.874f,
                r(13.816f,19.26f),4,r.pick(housePaint),r.pick(wallPale),0,false,i==1);
        addRoof(q,.12f,i%2?1:2,.784f);
    }
    addRoof(viva+Y*2.384f,-1.02f,2,.889f);
    addRoof(disco+V{-2.519f,1.096f,0},1.016f,1,.793f);
    addRoof(bol+V{-1.973f,.188f,0},1.242f,1,.839f);
    addRoof(cine+V{-1.71f,1.481f,0},.534f,1,.728f);
    addRoof(casa+Y*1.271f,.04f,1,.741f);
    addRoof(wings+Y*1.949f,-.671f,1,.881f);

    for(int s:{-1,1}){
        for(int j=0;j<5;j++){
            float p=26.381f+j*7.539f;
            bool dance=s<0&&j==0;
            float depth=(j==0&&s==1)?4.118f:5.401f;
            float offset=(j==0||j==3)?7.171f:5.943f;
            U paint=dance?0xbf552d:j==1&&s>0?0x993851:r.pick(housePaint);
            V top=building("Callejón",{calle+offset*s,p,alto+.228f},-s*PI*.5f,7.616f,depth,12.183f+r.s(.741f),3,paint,r.pick(wallPale),j%3==0?0:1,false,j%2==1);
            if(j%3==0)addRoof(top,-s*PI*.5f,r.i(1,2),.78f);
            if(j==0||j==3){
                V tint=s<0?rgb(0x3455ff):rgb(0xaf3be7);
                auto arc=make("Bóveda del callejón",[&](Part& p){
                    arqueria(p,2,7.611f,4.958f,Mat(paint),Mat(0xc58966),tint);
                    Mat c=Mat(paint);
                    p.box({0,1.074f,5.44f},{7.717f,2.639f,.972f},c);
                    bulbs(p,{-3.841f,-.349f,5.619f},{3.841f,-.349f,5.619f},.153f,.054f,rosa,7.453f,0,true,1);
                    p.box({0,-.309f,5.917f},{7.838f,.493f,.175f},borde);
                    if(p.lod<2)rail(p,{-3.809f,-.231f,5.99f},{3.809f,-.231f,5.99f},1.113f,negro,true);
                    p.lamp({0,-.731f,5.611f},rosa*3.316f,6.54f,1.961f);
                });
                arc->add(barrio*Pose({calle+5.041f*s,p,alto+.241f},-s*PI*.5f));
            }
        }
        for(int j=0;j<4;j++){
            float x=(s<0?-22.862f:19.872f);
            V q=building("Barrio alto",{x,34.391f+j*7.271f,alto},-s*PI*.5f,7.625f,5.161f,
                r(16.226f,19.236f),4,r.pick(housePaint),r.pick(wallPale),j%2==0?1:3,false,true);
            if(j%2==1)addRoof(q,-s*PI*.5f,1,.889f);
        }
    }
    building("Casa de los músicos",{calle-3.323f,58.652f,alto+3.24f},0,6.293f,4.07f,10.786f,3,0x1f78a7,0xe4a668,1,false,true);
    auto hang=[&](bool cant,V q){
        auto a=make(cant?"Cantina":"Tienda de pulgas",[&](Part& p){colgante(p,cant);},2);
        auto pos=barrio*Pose(q,cant?.163f:.172f,V(cant?.796f:.802f));
        make("Ménsula",[](Part& p){
            p.beam({-2.621f,0,.825f},{-1.651f,0,.825f},.073f,negro);
            p.beam({-2.621f,0,1.43f},{-1.493f,0,.817f},.047f,negro);
        },1)->add(pos);
        w.motion.emplace_back([=](float t){
            float ang=.019f*sinf(t*2.143f+q.y)+.031f*sinf(t*1.927f);
            V d=Z*cosf(ang)+Y*sinf(ang);
            a->move(pos*Pose((Z-d)*.793f,X,cross(d,X),d));
        });
    };
    hang(true,{calle-3.882f,28.672f,alto+3.336f});
    hang(false,{calle-4.129f,33.923f,alto+2.786f});
    make("Ménsulas de las azoteas",[](Part& p){
        for(auto anchor:{V{16.145f,23.437f,17.172f},V{-15.201f,5.113f,10.919f},V{-14.171f,13.695f,12.163f}}){
            V dir=anchor.x<0?-X:X;
            V wall=unit(dir+Y*.51f);
            for(int j:{-1,1}){
                V u=anchor+cross(Z,wall)*j*1.284f;
                p.beam(u-Z*.525f,u+wall*3.51f-Z*2.754f,.108f,negro);
                p.beam(u-Z*.525f,u+wall*3.51f-Z*.461f,.081f,negro);
            }
        }
    },1)->add(barrio);
    auto papel=make("Guirnaldas y tendido de cobre",[](Part& p){
        stringsOver(p,{-16.f,.731f,6.56f},{-7.176f,.743f,3.836f},.627f,.783f,573);
        stringsOver(p,{-7.128f,.743f,3.836f},{-16.816f,-11.816f,4.658f},1.913f,.836f,411);
        stringsOver(p,{15.864f,-2.429f,6.687f},{7.197f,.729f,3.795f},.591f,.817f,717);
        stringsOver(p,{7.161f,.723f,3.767f},{16.821f,-11.817f,5.638f},2.021f,.788f,624);
        stringsOver(p,{-15.281f,10.291f,5.091f},{3.589f,22.231f,7.33f},1.217f,.601f,381);
        stringsOver(p,{-9.391f,18.967f,8.037f},{-.793f,21.713f,8.208f},.731f,.583f,461);
        stringsOver(p,{-6.23f,21.362f,7.831f},{17.724f,18.119f,7.057f},1.103f,.614f,993);
        stringsOver(p,{16.248f,14.195f,7.327f},{4.832f,21.548f,9.54f},2.064f,.759f,419,true);
        stringsOver(p,{-16.647f,-7.819f,12.142f},{16.463f,-12.372f,11.461f},2.317f,.643f,126,true);
        stringsOver(p,{-15.866f,-10.391f,15.167f},{16.197f,4.463f,16.756f},2.076f,.791f,871);
        for(int j=0;j<5;j++){
            V a{-18.376f,5.997f+4.338f*j,19.36f-j*.684f},b{16.596f,22.491f-6.41f*j,14.368f+.671f*j};
            p.path([&](float f){return lerp(a,b,f)-Z*(7.59f*f*(1-f));},23,.021f,negro);
        }
    },2);
    papel->mask=0;papel->add(barrio);
    paseantes(w,crowd);
    // Framed by the two theaters, the high line curves above the station nave.
    Route high({-91,-24.515f,92.7f},{91,-59,85.318f},{.51f,17.1f,-2.67f},3.691f);
    transit.custom(high,3,13.71f);
    transit.distribute(int(transit.track.size())-1,3,6.184f,.393f,1);
    Route paseo({-93,-49,96.7f},{93,-12.671f,105.6f},{.198f,11.327f,-.269f},3.211f);
    transit.custom(paseo,3,16.996f);
    transit.distribute(int(transit.track.size())-1,3,-6.691f,.57f,3);
    for(int j=0;j<2;j++){
        V q=j==0?paseo.a:paseo.b;
        city.pillar({q.x,q.y,-15.783f},q,j,.718f);
        city.group(q-Z*.17f,12.911f,.875f,1,false,Rng(4391+j),.653f,false);
    }
    for(int j=0;j<2;j++){
        V q=j==0?high.a:high.b;
        city.pillar({q.x,q.y,-14.21f},q,j,.91f);
        city.group(q-Z*.17f,12.911f,.875f,1,false,Rng(3181+j),.829f,false);
    }
    for(int j=0;j<4;j++){
        V q{-39.71f-22.669f*j,-114.427f+16.25f*j,63.f+8*j};
        if(j==0)q+=V{4.663f,-9.416f,0};
        city.pillar({q.x,q.y,29.f},q+Z*48.f,2,.943f);
        for(int i=0;i<5;i++){
            V zone=q+Z*(11.68f*i)+r.around(3.73f);
            city.group(zone,r(8.445f,12.313f),r(0,tau),1,i==4,r.bits(),r(.362f,.731f),false);
            w.glow(zone+Y*6.f,rgb(r.pick({0x775bd3,0x9d46af,0xb95776,0x667ddf}))*1.277f,31.63f);
        }
    }
    // Pools of cool and warm light come from stalls, the recessed alley and overhead strings.
    for(V q:{V{-14.62f,4.99f,4.587f},V{14.133f,4.934f,4.731f},V{-9.951f,13.227f,6.714f},V{5.44f,18.913f,4.881f}}){
        w.light(barrio(q),(q.y>10?rosa:rgb(0xb135ff))*3.089f,8.454f,2.413f);
        w.glow(barrio(q),rgb(0xff497a)*.531f,14.027f);
    }
    for(int j=0;j<5;j++){
        V q{calle,24.115f+j*7.81f,alto+4.179f};
        V c=j==0||j==4?rosa:rgb(0x514ecb);
        w.glow(barrio(q),c*(j==0?1.015f:.683f),16.519f);
        w.light(barrio(q),c*1.738f,10.81f,2.777f);
    }
    w.light(barrio({calle+3.115f,52.75f,alto+5.621f}),miel*4.518f,11.016f,3.96f);
    w.light(barrio({calle-3.115f,53.615f,alto+5.661f}),hielo*2.671f,10.872f,4.181f);
    for(V q:{V{5.992f,-5.203f,6.317f},V{-4.818f,-6.983f,6.721f},V{.7f,5.313f,7.56f}}){
        w.light(barrio(q),V{.513f,.575f,1.096f}*1.24f,12.031f,3.171f);
    }
    w.light(barrio({calle-2.781f,48.619f,alto+2.691f}),rgb(0x4275ff)*5.61f,11.526f,4.752f);
    w.light(barrio({calle+2.972f,47.618f,alto+2.322f}),rgb(0xef92a7)*6.35f,12.664f,3.328f);
    w.light(barrio({calle-2.166f,38.161f,alto+5.211f}),rgb(0x506cff)*2.13f,9.483f,2.617f);
    w.light(barrio({calle-3.495f,33.315f,alto+1.942f}),miel*1.07f,6.488f,1.642f);
    w.light(barrio({calle-1.337f,28.133f,alto+4.42f}),rgb(0x72a7ff)*1.781f,8.118f,2.809f);
    w.light(barrio({calle+.417f,24.542f,alto+2.92f}),V{.294f,.357f,.721f},7.781f,2.231f);
    w.light(barrio({-2.771f,1.159f,3.861f}),rgb(0xa6bcff)*1.741f,9.119f,2.974f);
    w.light(barrio({5.381f,.713f,5.833f}),rgb(0xfcb0a1)*1.838f,8.972f,2.817f);
    w.light(barrio({1.416f,6.891f,6.127f}),rgb(0x5a79fc)*1.315f,9.512f,2.781f);
    for(float x:{-21.131f,19.763f}){
        for(int k=0;k<5;k++){
            V q=barrio({x,k*13.34f+1.49f,-1.316f});
            V base=q;
            if(x<0)base.x+=4.482f;else base.x-=6.547f;
            base.z=-15.87f;
            city.pillar(base,q,k%3,.573f);
        }
    }
    for(float y:{-46.18f,-19.751f}){
        for(float x:{-11.681f,10.841f}){
            V q=barrio({x,y,-2.436f});
            city.pillar({q.x,q.y,-16.1f},q,0,.943f);
        }
    }
    // Several layers below the main plaza, apartments overlook the rail viaducts.
    for(int k=0;k<3;k++){
        V c=barrio({-2.f,-36.19f+k*36.137f,-15.016f});
        for(float s:{-1.f,1.f}){
            V q=c+X*s*19.33f;
            if(s<0&&k==1)continue;
            city.floor(q,10.377f,.13f*k,3+k);
            for(int j=0;j<6;j++)city.house(q+polar(tau*j/6,6.012f),PI*.5f+tau*j/6,1,r,V(.853f));
        }
    }
}
} // namespace Fiesta
