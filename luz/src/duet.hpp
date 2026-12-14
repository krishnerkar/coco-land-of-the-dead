#pragma once
#include "folk.hpp"
namespace Dueto {
using namespace Gente;
const Mat jaqueta(0x411e4b,.011f),gold(0xffbd68,.082f,Gold),filo(0xf7dfe6,.056f),rose(0xf32955,.058f),velvet(0x20334b,.018f);
void vihuela(Part& m){
    // Five strings, a terraced headstock and the vaulted back of a Mexican vihuela.
    int l=m.lod;
    V a=unit(V{.964,0,.318}),b=unit(cross(a,Y)),o{-.069,-.276,1.16};
    auto at=[&](float u,float h,float depth){return o+a*u+b*h-Y*depth;};
    auto contour=[&](float f){
        float u=cosf(f),h=sinf(f);
        float r=.176+.024*u-.077*expf(-sq((u-.119f)*3.61f));
        return V{u*.273f-.025f,h*r*(u<0?1.46f:1.013f)};
    };
    // The two bouts are cut from a smooth waist.
    int n=l?30:84;
    Mat face(0xc86d2c,.074f,Wood),edge(0x782518,.019f,Enamel),strings(0xffde98,.248f,Gold);
    for(int i=0;i<n;i++){
        V c=contour(i*tau/n),d=contour((i+1)*tau/n);
        V p=at(c.x,c.y,0),q=at(d.x,d.y,0);
        V t=at(c.x,c.y,-.091f),v=at(d.x,d.y,-.091f);
        m.tri(o,p,q,face);m.quad(p,t,v,q,edge);m.tri(o+Y*.156,v,t,darkWood);
        m.rod(p,q,.0076,Taller::brass,5);
        if(!l){
            m.rod(lerp(o,p,.932f)-Y*.001f,lerp(o,q,.932f)-Y*.001f,.0032f,ink,4);
            if(i%2==0)m.ball(lerp(o,p,.9f)-Y*.004f,.004f,filo,5,4);
        }
    }
    V center=at(.013,.0,.005);
    m.tube(center+Y*.003,center-Y*.004,.057,.057,ink,24);
    m.ring(center-Y*.006f,a*.068f,b*.068f,.0065,filo,25,5);
    if(!l){
        m.ring(center-Y*.006f,a*.078f,b*.078f,.0034,ink,30,5);
        for(int i=0;i<21;i++){
            float f=PI*i/10.5f;V d=a*sinf(f)+b*cosf(f);
            m.ball(center+d*.07f-Y*.009f,.003f,rose,5,4);
        }
    }
    m.prism(at(.355f,0,.003),a*.439f,b*.073f,Y*.027f,ink);
    m.prism(at(.402f,0,-.029),a*.358f,b*.082f,Y*.041f,darkWood);
    m.prism(at(.639f,0,-.014),a*.158f+Y*.03f,b*.097f,Y*.057f,wood);
    m.prism(at(-.156,0,.013),a*.032,b*.142,Y*.021f,darkWood);
    m.prism(at(-.153f,0,.026),a*.011,b*.105,Y*.013f,porcelain);
    m.prism(at(.552,0,.021),a*.016,b*.079,Y*.018f,porcelain);
    if(!l){
        for(int i=0;i<12;i++){
            float u=.552f-.701f*(1-powf(.9439f,i));
            m.rod(at(u,-.036,.018f),at(u,.036,.018f),.0019,Taller::brass,4);
        }
        for(int j=-2;j<=2;j++){
            m.rod(at(-.157,j*.016,.034),at(.552,j*.015,.029),.00116,strings,4);
            m.rod(at(.552,j*.015,.029),at(.658,j*.018,.009),.0009,strings,4);
        }
    }
    for(float sign:{-1.f,1.f}){
        m.rod(at(.586,.029f*sign,.015f),at(.688,.029f*sign,-.005f),.009f,ink,6);
        for(int j=0;j<2+(sign<0);j++){
            float x=.598f+j*.045f;
            V q=at(x,sign*.067f,0);m.rod(q,q-b*(.046f*sign),.008f,gold,5);
            m.ball(q,{.014f,.009f,.017f},porcelain,8,4);
        }
    }
    m.rod(at(.255,.021f,-.021f),{.087f,.03f,1.379f},.012f,edge,6);
    m.rod(at(-.296,.013f,-.078f),{-.118f,-.027f,1.357f},.012f,edge,6);
}
void blooms(Part& m,V c,V n,float radius,Mat mat){
    V x=unit(cross(Z,n)),v=cross(n,x);int count=m.lod?7:17;
    for(int j=0;j<count;j++){
        float a=j*2.399963f,r=sqrtf((j+.3f)/count);
        V d=x*sinf(a)+v*cosf(a),u=unit(cross(n,d));
        V start=c+d*(.7f*r*radius)+n*(.43f*radius*(1-r));
        V p=d*.38f*r+n*.54f;
        m.tube(start-p*radius*.51f,start+p*radius*.32f,radius*.061f,radius*.25f,mat.dim(1.f-.46f*r),m.lod?5:8);
        m.ball(start+p*(radius*.316f),V(radius*.218f),mat.dim(1.17f-.42f*r),6,4);
    }
}
void makeActor(Part& p,bool lady){
    int l=p.lod;
    Dress d(lady?18:31);d.cargo=false;d.expressive=true;d.style=2;d.body=lady?.914f:.981f;d.blackTie=true;
    d.coat=true;d.hat=false;d.flare=.331f;d.frills=true;d.bob=true;
    d.main=lady?Mat(0x117a85,.013):jaqueta;d.lining=lady?Mat(0x075469,.016):Mat(0x301539,.014);
    d.accent=gold;d.band=rose;d.floral=rose;d.pants=Mat(0x271935,.004);d.haircol=Mat(0x29141a);
    Part body(l);d.build(body);
    // Replace the hanging sleeves with fitted, posed shoulders and wrists.
    p.v=std::move(body.v);
    for(int j=0;j<int(body.i.size());j+=3){
        int b=p.v[body.i[j]].type>>8;
        if(b!=7&&b!=8)p.index(body.i[j],body.i[j+1],body.i[j+2]);
    }
    size_t start=p.v.size();V head{0,-.012f,1.766f};
    if(!lady){
        auto hat=Mat(0x9b5b2f,.021f,Wood);
        p.revolve(head,{{.12f,-.026f},{.204f,-.036f},{.318,.007f},{.37f,.071f},{.374f,.087f},{.36f,.092f},{.31f,.024f},{.17f,.0f},{.162f,.066f},{.123f,.191f},{.091f,.218f},{.0f,.207f}},hat,l?20:48);
        p.tube(head+Z*.031,head+Z*.077f,.163f,.154f,jaqueta,32);
        for(int s:{-1,1}){
            V q{.087f*s,-.131f,1.642f};
            p.path([&](float f){return q+V{(f-.5f)*.082f*s,f*f*.027f,.011f*sinf(PI*f)-f*.011f};},8,.008f,d.haircol,5);
        }
        if(!l)for(int j=0;j<44;j++){
            float t=j*tau/44;
            V d=polar(t,.172f);
            V q=head+Z*.008f+d;
            V r=polar(t,.308f)+head+Z*.025f;
            p.rod(q,r,.0025f,Mat(0xc48244,.038f,Enamel),4);
        }
        for(int j=0;j<3;j++)p.ring(head+Z*(.074f+j*.009f),X*(.367f+j*.002f),Y*(.367f+j*.002f),.0056f,j==0?gold:j==1?rose:filo,48,5);
        if(!l){
            for(int j=0;j<56;j++){
                float a=tau*j/56;
                V c=head+polar(a,.333f)+Z*.041f;
                p.rod(c,c+polar(a+.17f,.033f)+Z*.045f,.0048,j%2?gold:jaqueta,5);
            }
            for(int j=0;j<21;j++){
                float a=tau*j/21;
                V c=head+polar(a,.162f)+Z*.048f;
                p.ball(c,.011f,j%2?gold:rose,7,4);
            }
        }
    }else{
        for(int i=0;i<8;i++){
            float a=i/7.f*PI*1.25f-.354f;
            V dir=polar(-a);
            V c=head+dir*.135f+Z*(.074f*sinf(a)-.041f);
            blooms(p,c,dir,.049f+.019f*cosf(i*3.14f),i%3?Mat(0xff8122,.129f):rose);
        }
        for(float s:{1.f,-1.f}){
            V a{.161f*s,-.044f,1.539f};
            p.ring(a-Z*.048f,X*.031f,Z*.044f,.005f,gold,16,5);
            p.ball(a-Z*.092f,.016f,rose,8,6);
        }
    }
    tag(p,start,11);
    start=p.v.size();
    if(lady){
        for(int i=0;i<24;i++){
            float a=i*PI/12.f;
            p.ball(V{.175f*cosf(a),.174f*sinf(a),1.345f+.059f*sinf(a)},.0123,pearl,7,4);
        }
        for(int i=0;i<16;i++){
            float u=tau*i/16;
            V v=polar(u);
            fest(p,v*.277f+Z*.32f,.021f,rose,gold,v,6);
        }
        for(int i=0;i<2;i++)p.ring({0,0,1.024f+i*.065f},X*.148f,Y*.149f,.008f,rose,16);
    }else{
        for(float s:{-1.f,1.f}){
            V p0{0,-.142f,1.364f},p1{.094f*s,-.143f,1.369f};
            p.tube(p0,p1,.018,.046,rose,9);
            p.ball(p0,.031,rose,10,5);
            p.rod({s*.151f,-.064f,1.347f},{s*.022f,-.161f,1.194f},.009f,gold);
            for(int j=0;j<12;j++){
                float amount=j/11.f;
                V q{(.151f-.019f*sinf(amount*PI))*s,-.057f-.048f*sinf(amount*PI),.832f-.054f*j};
                p.ball(q,.014f,gold,6,5);
                if(j%2)p.rod(q,q-Z*.036f,.005f,gold);
            }
            for(int j=0;j<3;j++){
                p.ball({s*.086f,-.097f,1.08f+j*.058f},.014f,gold,9,6);
            }
        }
        p.cyl({0,0,.954},.147f,.068f,rose,22);
        p.box({0,-.147,.954},{.083,.021,.062},Taller::brass);
        vihuela(p);
    }
    tag(p,start,13);
    for(float s:{-1.f,1.f}){
        V a{s*.172f,0,1.309f};
        V b=lady?V{s*.206f,-.12f,1.084f}:s<0?V{-.304f,-.139f,1.167f}:V{.296f,-.096f,1.116f};
        V c=lady?V{s*.122f,-.293f,1.16f}:s<0?V{-.083f,-.362f,1.176f}:V{.425f,-.239f,1.276f};
        V hand=lady?V{s*.054f,-.311f,1.172f}:s<0?V{-.019f,-.342f,1.183f}:V{.448f,-.284f,1.314f};
        start=p.v.size();
        p.ball(a,V(lady?.084f:.073f),d.main,13,7);
        p.tube(a,b,.068,.045,d.main,10);p.ball(b,.044f,d.main,10,7);
        p.tube(lerp(a,b,.543f),lerp(a,b,.612f),.063f,.069f,lady?rose:gold,10);
        if(!l)for(float u:{.316f,.422f,.722f})p.ball(lerp(a,b,u)+X*.053f*s,.014f,gold,8,5);
        tag(p,start,13);start=p.v.size();
        if(!lady){
            p.tube(b,c,.047,.051,d.main,12);
            p.tube(lerp(b,c,.806f),lerp(b,c,.859f),.05f,.051f,gold,12);
            p.tube(lerp(b,c,.949f),lerp(c,hand,.128f),.048f,.054f,pearl,12);
        }else{
            p.rod(b,c,.016,bone,9);p.rod(b+X*.024f*s,c+X*.013f*s,.012f,porcelain);
            p.tube(lerp(b,c,.77f),lerp(b,c,.939f),.031,.038,Taller::brass,12);
        }
        p.tube(c,hand,.027,.035,bone,11);p.ball(hand,.034,bone,10,6);
        V dir=lady?V{-.022f*s,-.023f,.041f}:s<0?V{.025f,.015f,-.061f}:V{-.012f,-.017f,.06f};
        for(int i=0;i<4;i++){
            V tip=hand+X*(i-1.5f)*.0134;
            if(lady)tip+=Z*(i-1.5f)*.009;
            V q=tip+dir;
            p.rod(tip,q,.007f,bone,7);p.ball(q,.008f,porcelain,7,4);p.rod(q,q+Y*.024f,.006f,pearl,6);
        }
        tag(p,start,!lady&&s<0?14:13);
    }
    if(lady){
        start=p.v.size();
        Rng rng(121);
        V o{0,-.328f,1.137f};
        for(int i=0;i<7;i++){
            float q=i/6.f*tau;
            V v=o+V{.105f*cosf(q),.076f*sinf(q),.136f+.021f*sinf(q)};
            if(i==6)v=o+Z*.183f;
            p.rod(o-Z*.135f,v,.007f,Taller::birch,5);
            blooms(p,v,unit(v-o-Z*.102f-Y*.073f),.073f,rng.yes(.4f)?Mat(0xffad1e,.237f):Mat(0xf5430d,.129f));
        }
        p.tube(o-Z*.031f,o+Z*.061f,.041,.051,rose,12);
        tag(p,start,13);
    }
}
void couple(World& w,Asset* express){
    auto a=w.model("Florista",2,[](Part& p,int l){makeActor(p,true);});
    auto b=w.model("Músico",2,[](Part& p,int l){makeActor(p,false);});
    a->gates=b->gates={.033f,.011f,.003f};
    w.motion.emplace_back([=](float t){
        for(auto& k:express->animated){
            // The florist and her musician ride the following cabin.
            Route cable=cableOne();float phase=.704f;
            Pose car=cable.matrix(fract(phase+(t-26.674f)*4.4f/cable.length));
            float sway=.018f*sinf(t*1.5f+phase*6.41f)+.009f*cosf(t*2.19f+phase);
            car=car*Pose({},X,Y*cosf(sway)+Z*sinf(sway),Z*cosf(sway)-Y*sinf(sway));
            V deck{Taller::porch,0,Taller::floorZ+.021f};
            a->move(car*Pose(deck+V{-.744f,.311f,0},-.981f,V(.936f)),white,4.54f);
            b->move(car*Pose(deck+V{-.537f,-.425f,0},-1.363f,V(1.0f)),white,5.03f);
        }
    });
}
} // namespace Dueto
