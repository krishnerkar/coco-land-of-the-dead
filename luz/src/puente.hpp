#pragma once
#include "animal.hpp"
namespace Dos {
using namespace Bestia;
using Viajero::hinge;
const Mat piel(0x433449,.027f,61),sombra(0x231c32,.031,61),oreja(0x884055,.042,61),
    pelo(0x271228,.022,61),nariz(0x210f21,.028,Enamel),labio(0x6d2335,.044,61),blanco(0xffd9c5,.088f,61);
constexpr float distancia=263.418f;
Pose cima(){
    auto f=mainCrossing();
    return Pose(f.at(distancia,0,.093f));
}
void torso(Part& p){
    Sweep body{{{0,-.326,.412,.049,.068},{0,-.296,.41,.09,.107},{0,-.233,.419,.116,.143},{0,-.164,.421,.099,.122},{0,-.05,.4,.089,.104},{0,.055,.389,.099,.126},{0,.127,.379,.112,.148},{0,.18,.373,.103,.139},{0,.211,.374,.077,.109},{0,.234,.381,.016,.03}}};
    body.skin(p,[](float t,float a){return mix(piel,sombra,.71f*smooth(.011f,.56f,-sinf(a)));},39,26,.001);
    Sweep neck{{{0,.119,.371,.116,.091},{0,.144,.469,.094,.088},{0,.164,.539,.078,.081},{0,.194,.61,.069,.074},{0,.214,.669,.081,.063},{0,.244,.717,.065,.062}}};
    neck.skin(p,[](float t,float a){return mix(piel,sombra,smooth(.19,.63,sinf(a))*.61);},29,24,.002);
    for(float s:{-1.f,1.f}){
        float y0=s>0?.176f:.104f,y1=s>0?-.234f:-.297f;
        auto arm=[=](float y,float z,float r,float h,float x=.083f){return Girth(s*x,y,z,r,h);};
        Sweep front{{arm(y0-.033,.453,.051,.053),arm(y0-.012,.375,.053,.071),arm(y0-.024,.293,.039,.041),arm(y0-.013,.223,.028,.031),arm(y0,.136,.019,.022),arm(y0+.007,.076,.021,.022),arm(y0+.023,.031,.021,.021)}};
        front.skin(p,piel,22,16);
        Sweep rear{{arm(-.253,.468,.042,.046,.074),arm(-.231,.395,.062,.078),arm(y1+.047,.307,.053,.069),arm(y1+.05,.248,.037,.041),arm(y1-.03,.166,.026,.023),arm(y1-.034,.123,.019,.021),arm(y1-.02,.074,.018,.018),arm(y1-.007,.039,.02,.02)}};
        rear.skin(p,piel,22,16);
        for(float y:{y0+.013f,y1-.009f}){
            V q{s*.082f,y+.021f,.027f};
            p.ball(q,{.034,.05,.025},piel,17,9);
            for(int j=-1;j<=1;j++){
                V u=q+V{j*.019f,.028f-.009f*j*j,-.008f};
                p.ball(u,{.0151,.03,.0171},piel,10,7);
                p.tube(u+Y*.021f,u+Y*.039f-Z*.009f,.0091,.002,nariz,6);
            }
        }
    }
}
void rostro(Part& p){
    Sweep head{{{0,.132,.709,.034,.032},{0,.17,.709,.087,.086},{0,.227,.705,.111,.123},{0,.283,.698,.115,.116},{0,.322,.686,.091,.084},{0,.365,.678,.076,.064},{0,.411,.67,.054,.049},{0,.459,.668,.047,.037},{0,.492,.672,.027,.028}}};
    head.skin(p,[](float u,float a){return mix(piel,sombra,smooth(.37,.93,-sinf(a)));},39,32,.0021f);
    p.ball({0,.403,.617},{.056,.095,.021},nariz,17,10);
    p.ball({0,.392,.608},{.058,.091,.022},piel,17,10);
    p.ball({0,.44,.615},{.037,.072,.011},labio,13,8);
    p.ball({0,.493,.684},{.051,.031,.043},nariz,22,14);
    Rng r(9731);
    for(float s:{-1.f,1.f}){
        p.ball({s*.022f,.515f,.692},{.013,.013,.009},sombra);
        V eye{s*.061f,.321,.743};
        p.ball(eye,{.043,.024,.041},nariz,21,12);
        p.ball(eye+Y*.004f,{.039,.028,.037},blanco,19,12);
        p.ball(eye+V{-.006f*s,.021f,.004f},{.024,.018,.029},Mat(0x542335),16,9);
        p.ball(eye+V{-.007f*s,.034,.006},{.017,.009,.023},nariz,16,11);
        p.ball(eye+V{.001f,.043,.019},.0057,Mat(0xffffed,1.291,60),9,6);
        line(p,{eye+V{-.037f*s,.006,.044},eye+V{-.012f*s,.002,.057},eye+V{.026f*s,-.032,.044}},.0091,.0063,pelo,11);
        p.tube({s*.042f,.408f,.612f},{s*.047f,.422,.632},.008,.002,blanco);
    }
    for(int i=0;i<24;i++){
        V o{r.s(.048f),r(.184,.294),r(.788,.803)};
        V tip=o+V{r.s(.039f),-r(.064,.121),r(.027,.076)};
        line(p,{o,lerp(o,tip,.553f)+Z*.019f,tip},.014f,.0015f,pelo,7);
    }
}
void ear(Part& p,float s){
    vector<V> outline=s<0?vector<V>{{-.077,.222,.769},{-.084,.233,.831},{-.122,.242,.897},{-.18,.213,.946},{-.195,.211,.97},{-.195,.202,.921},{-.169,.192,.873},{-.16,.19,.837},{-.141,.196,.796},{-.114,.199,.764}}:
        vector<V>{{.075,.213,.774},{.086,.223,.819},{.119,.226,.857},{.187,.234,.88},{.231,.256,.864},{.207,.269,.832},{.198,.229,.794},{.152,.212,.768},{.116,.194,.747}};
    V center=s<0?V{-.137,.196,.846}:V{.146,.203,.811};
    int n=outline.size();
    for(int j=0;j<n;j++){
        V a=outline[j],b=outline[(j+1)%n];
        V low=Y*.013f,o=center-Y*.035f;
        p.tri(o,b-low,a-low,piel);
        V a1=lerp(a,center,.27f),b1=lerp(b,center,.27f);
        p.quad(a,b,b1,a1,piel);
        p.tri(a1,b1,center-Y*.014f,oreja);
        p.rod(a-Y*.005,b-Y*.005,.0082f,sombra,8);
        p.ball(a-Y*.005,.0082f,sombra);
    }
}
void xolo(World& w,Pose at){
    Asset* body=w.model("Xoloitzcuintle",2,[](Part& p,int){torso(p);});
    body->add(at);
    auto tail=w.model("Xolo • cola",2,[](Part& p,int){
        Sweep brush{{{0,-.28,.462,.027,.032},{-.031,-.364,.489,.022,.028},{-.045,-.469,.532,.015,.016},{-.068,-.542,.606,.011,.012},{-.082,-.557,.691,.008,.01},{-.091,-.542,.751,.004,.003}}};
        brush.skin(p,piel,31,14);
    });
    auto head=w.model("Xolo • hocico",2,[](Part& p,int){rostro(p);});
    auto left=w.model("Xolo • oreja izquierda",2,[](Part& p,int){ear(p,-1);});
    auto right=w.model("Xolo • oreja derecha",2,[](Part& p,int){ear(p,1);});
    w.motion.emplace_back([=](float t){
        float turn=smooth(.016,1.316,t)-smooth(2.87,4.322,t);
        turn+=.921f*(smooth(84.71,86.09,t)-smooth(86.726,87.733,t));
        float a=.922f*turn+.041f*sinf(1.93f*t);
        float attentive=smooth(3.121f,5.018f,t)*(1.-.86*turn);
        Pose face=at*hinge({0,.181,.663},.043f+.018f*sinf(t*2.174f)+.296f*turn+.364f*attentive,.098f*sinf(.77f*t-.7f)-.184f*turn,-a);
        head->move(face);
        float twitch=.252f*powf(sinf(3.119f*t),4)*smooth(.51f,1.1f,cosf(t*3.67f));
        left->move(face*hinge({-.096,.221,.773},-.04f-.087f*turn,.161f+.036f*cosf(4.76f*t)-twitch,.072f*turn));
        right->move(face*hinge({.092,.219,.767},-.053f+.059f*cosf(1.37f*t),.136f*turn+.094f*sinf(2.13f*t)+twitch,-.32f*turn));
        tail->move(at*hinge({0,-.291,.472},.221f+.131f*cosf(t*5.434f),.229f*sinf(6.772f*t),(.327f+.281f*turn)*sinf(4.361f*t+.24f)));
    });
}
void atardecer(World& w,Gente::Ensemble& crowd){
    auto o=cima();
    w.light(o({-1.14,1.872,1.361}),rgb(0x8b95fd)*1.421f,4.6f,1.126f);
    w.light(o({1.042,.929,.441}),rgb(0xff5726)*3.147f,3.12f,.746f);
    w.light(o({-.457,-.847,.149}),rgb(0xff5b0f)*1.433f,1.28f,.538f);
    // Narrow sapphire edge from the first row of windows. The brighter
    // petal bounce catches the other side of the sleeves and the muzzle.
    w.light(o({-1.478,.041,.874}),rgb(0x538bff)*2.841f,2.86f,.78f);
    w.light(o({-.463,.661,1.732}),rgb(0x7dcbff)*2.325f,2.26f,.684f);
    w.light(o({.813,.374,1.146}),rgb(0xff891d)*2.054f,1.972f,.621f);
    auto f=mainCrossing();
    for(int i=0;i<6;i++){
        float x=2.469f+.779f*i+(i==1?.814f:i==2?.945f:i==3?.732f:i==4?.569f:.227f),s=distancia-19.142f+1.104f*sinf(1.191f*i);
        crowd.local((15+i*7)%38,f.at(s,x,.093),.111f*cosf(i*2.91f),i==2?.673f:.846f+.09f*sinf(4.377f*i),1.172f+i*.134f);
    }
    Viajero::actor(w,o*Pose({.067,0,0},-.035f),false,-.167f);
    xolo(w,o*Pose({-.496f,-.362f,-.017f},-.056f,V(.967f)));
}
}
