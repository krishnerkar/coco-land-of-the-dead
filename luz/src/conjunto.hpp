#pragma once
#include "foro.hpp"
namespace Conjunto {
using namespace Gente;
const Mat oro(0xeea336,.075f,Gold),ivory(0xffe3c2,.055f,Enamel),lacquer(0xbc5523,.013f,Wood),ebony(0x201926,0,Wood),black(0x090c16,.004f,Enamel),
    vermell(0xcd172c,.041f,Enamel),rubi(0xce2452,.107f),turquesa(0x149ea9,.052f,Enamel),lav(0xb6548b,.018f),cream(0xeac598,.024f);
void microfono(Part& p){
    Mat chrome(0xac9e97,.039f,Metal),recess(0x17122b,.01f,Enamel),silver(0xf3d9b9,.047f,Gold);
    p.revolve({},{{0,.006f},{.183f,.006f},{.163f,.051f},{.105f,.076f},{.069f,.103f},{.041f,.156f},{.032f,.336f},{.016f,.387f},{.015f,1.277f},{.041f,1.297f},{.036f,1.339f},{.044f,1.349f}},chrome,23);
    V base=Z*1.527f;
    p.ring(base,X*.159f,Z*.188f,.013f,chrome,23,7,-PI,0);
    for(int side:{-1,1}){
        V q=base+X*side*.111f;
        p.tube(q,q+X*side*.067f,.028f,.024f,silver);
    }
    p.tube(base+Y*.079f,base-Y*.041f,.092f,.127f,chrome,24);
    p.tube(base-Y*.043f,base-Y*.063f,.121f,.114f,recess,24);
    p.ring(base-Y*.059f,X*.115f,Z*.115f,.0091f,silver,31,6);
    if(!p.lod){
        p.tube(base-Y*.071f,base-Y*.078f,.043f,.043f,silver,18);
        for(int j=0;j<20;j++){
            V u=X*cosf2(j/20.f)+Z*sinf2(j/20.f);
            V a=base+u*.037f-Y*.074f,b=base+u*.115f-Y*.064f;
            p.beam(a,b,.008f,chrome);
        }
        p.ring(base-Y*.071f,X*.084f,Z*.084f,.004f,chrome,18);
        for(int j=-1;j<=1;j++)p.cyl(Z*(.841f+j*.023f),.023f,.009f,silver,12);
    }
    p.path([&](float u){return V{.04f*sinf(PI*u),.104f*sinf(u*2.391f)+.067f,1.51f*(1-u)+.011f};},18,.009f,Fiesta::negro);
    p.path([&](float u){return V{u*3.11f,.106f+u*3.9f+.21f*sinf(9*u),.013f};},36,.01f,Fiesta::negro);
}
void trompeta(Part& p){
    V o={0,-.18f,1.499f};
    auto f=[&](float x,float y,float z){return o+V{x,-y,z+.159f*y};};
    p.tube(f(0,0,0),f(0,.06f,0),.017f,.006f,ivory,13);
    p.rod(f(0,.045f,0),f(0,.437f,0),.011f,oro,11);
    p.path([&](float u){float a=PI*u;return f(0,.436f+.063f*sinf(a),.062f*(cosf(a)-1.f));},14,.012f,oro,7);
    p.rod(f(0,.436f,-.124f),f(0,.156f,-.124f),.013f,oro,9);
    p.path([&](float u){float a=PI*u;return f(-.023f+.023f*cosf(a),.156f-.061f*sinf(a),-.124f+.034f*(1-cosf(a)));},14,.012f,oro,7);
    p.rod(f(-.046f,.156f,-.056f),f(-.046f,.317f,-.056f),.013f,oro,10);
    V d=f(0,1,0)-o;
    for(int j=0;j<3;j++){
        float q=.203f+.049f*j;
        p.tube(f(-.027f,q,-.164f),f(-.027f,q,.034f),.018f,.018f,oro,12);
        p.tube(f(-.027f,q,.027f),f(-.027f,q,.065f),.008f,.009f,ivory,10);
        p.cyl(f(-.027f,q,.067f),.017f,.006f,ivory,11);
        p.ring(f(.024f,q,-.091f),Y*.022f,Z*.032f,.006f,oro,13,5);
    }
    V x=X,y=unit(cross(d,X));
    auto a=[&](float u){return f(-.046f,.299f+.323f*u,-.056f);};
    auto R=[](float t){return .014f+.018f*t+.058f*powf(t,5);};
    Part bell(p.lod);V root=a(0);
    vector<std::pair<float,float>> profile;
    for(int j=0;j<=10;j++)profile.push_back({R(.1f*j),.327f*j*.1f});
    bell.revolve({},profile,oro,p.lod?12:26);
    for(auto &m:profile)m.first-=.003f;
    bell.revolve({},profile,Mat(0xb6651d,.016f,Gold),p.lod?12:26);
    bell.ring(Z*.327f,X*.09f,Y*.09f,.004f,oro,29);
    p.append(bell,Pose(root,x,y,unit(d)));
}
void violin(Part& p){
    V o={.092f,-.227f,1.424f};
    V x=unit(V{.716f,-.696f,.119f}),y=unit(cross(Z,x)),z=cross(x,y);
    auto at=[&](float s,float t,float d=0){return o+x*s+y*t+z*d;};
    auto shape=[&](float t,float r){
        float s=.191f*cosf(t),v=.098f*sinf(t);
        v*=.99f-.378f*expf(-sq(s*21.4f))-.149f*cosf(t);
        return at(s,v,r);
    };
    for(int j=0;j<54;j++){
        float a=tau*j/54,b=tau*(j+1)/54;
        V l=shape(a,.034f),r=shape(b,.034f),x0=shape(a,-.038f),x1=shape(b,-.038f);
        p.tri(o+z*.047f,l,r,Mat(0xd87532,.027f,Wood));
        p.tri(o-z*.051f,x1,x0,lacquer);p.quad(x0,x1,r,l,wood);
        p.rod(l,r,.003f,oro,4);
    }
    p.beam(at(.136f,0,.028f),at(.421f,0,.034f),.041f,.031f,lacquer,z);
    p.beam(at(.041f,0,.061f),at(.352f,0,.054f),.036f,.015f,ebony,z);
    p.beam(at(-.179f,0,.049f),at(-.073f,0,.052f),.039f,.018f,ebony,z);
    p.beam(at(-.032f,-.034f,.057f),at(-.032f,.034f,.057f),.009f,.029f,cream,z);
    p.ball(at(.428f,0,.037f),.023f,lacquer,13);
    if(!p.lod){
        for(int j=0;j<4;j++){
            float b=(j-1.5f)*.006f;
            V v=at(.351f+j*.019f,.038f*(j%2?1:-1),.017f);
            p.rod(v,at(.351f+j*.019f,0,.021f),.004f,ebony);
            p.ball(v,.008f,black,8,5);
            p.rod(at(-.113f,b,.067f),at(.378f,b,.069f),.0009f,ivory,4);
        }
        for(float s:{-1.f,1.f})p.path([&](float u){return at((u-.5f)*.106f,(.046f+.012f*sinf2(u))*s,.042f);},16,.0031f,black);
    }
}
void arco(Part& p){
    V origin{.097f,-.224f,1.497f},d=unit(V{.514f,.694f,.561f}),n=unit(cross(d,X));
    V a=origin-d*.472f,b=origin+d*.247f;
    p.rod(a,b,.0027f,ivory);
    p.path([&](float u){return lerp(a,b,u)-n*(.009f+.011f*sq(2*u-1));},15,.004f,wood);
    p.beam(a-n*.009f,a+d*.041f,.024f,.026f,ebony);
    p.beam(b-n*.021f,b,.014f,cream);
}
void charro(Part& p,V o,Mat felt,Mat band,float r,float h){
    p.revolve(o,{{.102f,-.012f},{.167f,-.031f},{r*.87f,.039f},{r,.083f},{r,.091f},{r*.86f,.05f},
        {.161f,-.007f},{.153f,.039f},{.133f,h*.72f},{.099f,h*.967f},{.063f,h},{0,h*.956f}},felt,p.lod?24:56);
    p.ring(o+Z*.09f,X*r,Y*r,.009f,oro,49,5);
    p.tube(o+Z*.035f,o+Z*.076f,.156f,.147f,band,29);
    if(!p.lod)for(int j=0;j<46;j++){
        float t=tau*j/46;
        V q=o+polar(t,r*.819f)+Z*.049f;
        p.rod(q,o+polar(t+.063f,r*.96f)+Z*.093f,.0036f,j%3?oro:cream);
        if(j%2==1)p.ball(o+polar(t,.157f)+Z*.047f,.009f,oro,6,4);
    }
}
void sleeve(Part& p,V a,V b,V wrist,V hand,Mat cloth,bool shortSleeve,float sign,int upper,int lower){
    int n=p.lod?7:12;
    size_t start=p.v.size();
    p.ball(a,shortSleeve?.079f:.067f,cloth,n,7);
    p.tube(a,b,.067f,.043f,cloth,n);
    p.tube(lerp(a,b,.43f),lerp(a,b,.519f),.072f,.067f,shortSleeve?oro:cream,n);
    p.ball(b,.042f,shortSleeve?bone:cloth,n,5);
    if(!p.lod)for(int j=0;j<4;j++){
        V o=lerp(a,b,.36f+.119f*j)+X*(.053f*sign);
        p.ball(o,.011f,oro,6,4);
    }
    tag(p,start,upper);start=p.v.size();
    if(shortSleeve){
        p.rod(b,wrist,.016f,bone,n);
        p.rod(b+X*sign*.026f,wrist+X*sign*.014f,.011f,porcelain,7);
        p.tube(lerp(b,wrist,.816f),lerp(b,wrist,.907f),.028f,.032f,oro,n);
    }else{
        p.tube(b,wrist,.044f,.047f,cloth,n);
        p.tube(lerp(b,wrist,.666f),lerp(b,wrist,.716f),.05f,.052f,oro,n);
        p.tube(lerp(b,wrist,.894f),wrist,.053f,.052f,cream,n);
    }
    p.tube(wrist,hand,.024f,.033f,bone,n);p.ball(hand,.034f,porcelain,n,6);
    V d=unit(hand-wrist);
    for(int i=0;i<4;i++){
        V q=hand+Y*((i-1.5f)*.014f);
        p.rod(q,q+d*.047f,.007f,ivory,6);
        p.rod(q+d*.047f,q+d*.047f-X*.031f*sign,.007f,ivory,6);
    }
    tag(p,start,lower);
}
Dress traje(int variant){
    bool lady=variant==0||variant==2;
    Dress d(lady?22:31);d.skirt=lady;d.hat=false;d.blackTie=true;d.bob=true;d.coat=true;d.cargo=false;d.style=2;d.body=lady?.967f:1.063f;
    d.haircol=variant==0?Mat(0x232442,.009f):Mat(0x3f2731);
    d.flare=variant==0?.497f:.368f;
    d.frills=true;d.expressive=true;
    d.main=variant==0?Mat(0xdf125b,.027f):variant==1?Mat(0x153263,.014f):variant==2?Mat(0x09685c,.017f):Mat(0x722740,.018f);
    d.lining=variant==0?Mat(0x9a1853,.037f):lady?Mat(0x2e415c,.012f):Mat(0x77213b);d.pants=d.main.dim(.78f);d.accent=oro;d.floral=rubi;d.band=rubi;
    return d;
}
void trajeBase(Part& p,const Dress& d){
    Part body(p.lod);d.build(body);
    p.v=std::move(body.v);
    for(int i=0;i<int(body.i.size());i+=3){
        int joint=p.v[body.i[i]].type>>8;
        if(joint!=7&&joint!=8)p.index(body.i[i],body.i[i+1],body.i[i+2]);
    }
    auto start=p.v.size();
    V o{0,.0f,1.767f};
    if(!d.skirt){
        charro(p,o,d.main,vermell,.397f,.192f);
        tag(p,start,11);start=p.v.size();
        for(float side:{-1.f,1.f}){
            for(int j=0;j<15;j++){
                float h=.827f-j*.048f;
                V q{(.153f-.016f*sinf(j*.47f))*side,-.062f-.043f*sinf(PI*j/15.f),h};
                p.ball(q,.013f,oro,7,4);
            }
            p.tube({0,-.149f,1.345f},{.107f*side,-.166f,1.351f},.017f,.051f,vermell);
            p.rod({side*.137f,-.074f,1.362f},{0,-.16f,1.143f},.008f,oro);
        }
        tag(p,start,13);
    }else{
        for(float s:{-1.f,1.f}){
            V a{.161f*s,-.037f,1.556f};
            p.ring(a-Z*.042f,X*.027f,Z*.045f,.0059f,oro,13);
            p.ball(a-Z*.087f,.016f,rubi);
        }
        for(int i=-4;i<=4;i++){
            float t=.374f*i;
            V q=o+V{.181f*sinf(t),-.051f,.139f*cosf(t)};
            Dueto::blooms(p,q,unit(q-o-Y*.113f),i%2?.059f:.072f,i%2?turquesa:rubi);
        }
        tag(p,start,11);start=p.v.size();
        p.cyl(Z*1.004f,.148f,.084f,rubi,29);
        for(int i=0;i<21;i++){
            float a=tau*i/21;
            V q=polar(a,.153f)+Z*1.021f;
            p.ball(q,.014f,oro,6,4);
        }
        tag(p,start,13);
        if(!p.lod)for(int j=0;j<19;j++){
            V u=polar(tau*j/19);
            start=p.v.size();
            fest(p,u*(d.flare*.707f)+Z*.371f,.028f,j%2?oro:vermell,ivory,u,6);
            tag(p,start,12);
        }
    }
}
void tocando(Part& p,int variant){
    Dress d=traje(variant);trajeBase(p,d);
    auto start=p.v.size();
    if(variant==0){
        violin(p);tag(p,start,13);
        start=p.v.size();arco(p);tag(p,start,16);
        sleeve(p,{-.165f,0,1.319f},{-.294f,-.266f,1.281f},{-.171f,-.478f,1.244f},{-.131f,-.526f,1.246f},d.main,true,-1,17,18);
        sleeve(p,{.17f,0,1.32f},{.321f,-.193f,1.182f},{.332f,-.406f,1.395f},{.312f,-.426f,1.457f},d.main,true,1,13,13);
    }else if(variant==1){
        trompeta(p);tag(p,start,13);
        sleeve(p,{-.164f,0,1.319f},{-.219f,-.264f,1.26f},{-.094f,-.406f,1.487f},{-.067f,-.43f,1.564f},d.main,false,-1,13,13);
        sleeve(p,{.173f,0,1.317f},{.246f,-.218f,1.251f},{.068f,-.392f,1.372f},{.024f,-.418f,1.44f},d.main,false,1,13,13);
    }else if(variant==2){
        Dueto::vihuela(p);tag(p,start,13);
        sleeve(p,{-.164f,0,1.319f},{-.304f,-.139f,1.167f},{-.083f,-.362f,1.176f},{-.019f,-.342f,1.183f},d.main,true,-1,13,14);
        sleeve(p,{.17f,0,1.32f},{.296f,-.096f,1.116f},{.425f,-.239f,1.276f},{.448f,-.284f,1.314f},d.main,true,1,13,13);
    }
}
}
