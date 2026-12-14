#pragma once
#include "terminal.hpp"
// Departamento de Reuniones Familiares. The public floor is framed by
// double-height galleries. An east door opens onto the circular archive.
namespace Palacio {
using Oficio::ashlar;
using Oficio::letras;
using Termino::filigree;
const V plaza{10.5f,78.f,53.46f},base=plaza+V{0,25.9f,3.46f};
constexpr float span=33.2f,half=span*.5f,depth=27.2f,ceilH=12.747f,gallery=5.13f,glide=10.7f;
const Mat amber(0xffd77f,2.21f,Opal),lemon(0xffdf9f,.37f),alabaster(0xe7ca9d,0),bronce(0x8d6337,.005f,Gold),
        jade(0x294039,.0f,Metal),filo(0xdeae65,.024f,Gold),madera(0x673f2d,0,5),nogal(0x472923,0,5),
        bruno(0x3c2d29,0,Metal),lampMetal(0x705337,.001f,Gold),mold(0xa17c5a,0),brick(0x785844,0,Brick),
        black(0x161721,0,Metal),cafe(0x966247,0,5),yeso(0xe0b777,0),deco(0xa07d58,0,Metal),marmol(0xb08d73,0,2);
const V warmth=rgb(0xffc479),oro=rgb(0xffe397),snow=rgb(0xfffaff);
void flute(Part& m,V o,float h,float radius,Mat cantera,int count=14,bool gold=false){
    float r=radius;
    float foot=1.342f*r,crown=h-1.232f*r;
    if(m.lod>1){m.tube(o,o+Z*h,r,.914f*r,cantera,10,true);return;}
    ashlar(m,o+Z*r*.196f,{r*2.932f,r*2.932f,r*.392f},.062f,cantera.dim(.83f));
    m.revolve(o,{{r*1.31f,r*.362f},{r*1.31f,.54f*r},{r*1.123f,.724f*r},{r*1.1f,.811f*r},
        {r*1.209f,.889f*r},{r*1.21f,.967f*r},{r*1.123f,1.116f*r},{r*1.06f,1.173f*r},{r*1.051f,foot},{r*.96f,foot}},cantera,22);
    if(!m.lod){
        // The light catches the sharp ridges between the concave flutes.
        int N=5*count;
        auto at=[&](int j,float v){
            float t=j/float(N);
            return o+polar(t*tau,r*(.957f-.106f*v+.048f*cosf2(t*count)))+Z*lerp(foot,crown,v);
        };
        for(int j=0;j<N;j++)m.quad(at(j,0),at(j+1,0),at(j+1,1),at(j,1),cantera.dim(j%5==2?.817f:1.f));
    }else m.tube(o+Z*foot,o+Z*crown,r,.91f*r,cantera,count,false);
    m.revolve(o,{{r*.88f,crown},{r*.97f,crown+.116f*r},{r*1.053f,crown+.139f*r},{r*1.031f,crown+.264f*r},{r*.942f,crown+.273f*r},{r*1.213f,h-.291f*r},{r*1.306f,h-.243f*r}},
        gold?bronce:cantera,19);
    ashlar(m,o+Z*(h-.13f*r),{r*2.841f,r*2.841f,r*.272f},.071f,gold?filo:cantera);
    if(!m.lod){
        for(int j=0;j<8;j++){
            V a=polar(j*PI/4);
            V base=o+a*r*.937f+Z*(h-.912f*r);
            V v=base+a*r*.226f+Z*r*.498f;
            m.tube(base,v,.151f*r,.321f*r,gold?filo:cantera,7);
            m.ball(v,r*.289f,gold?bronce:cantera.dim(.811f),9,6);
        }
        for(int s:{-1,1}){
            V u=o+V{.814f*s*r,-.948f*r,h-.497f*r};
            m.ball(u,r*.421f,gold?bronce:cantera,13,8);
            filigree(m,u-Y*.369f*r,X*r*.37f,Z*r*.34f,.058f*r,gold?gilt:cantera.dim(.719f),s);
        }
    }
}
void cornice(Part& m,V a,V b,float h,Mat c,bool detailed){
    V d=b-a,n=unit(cross(d,Z));
    m.beam(a-Z*h*.06f,b-Z*h*.06f,h*.64f,h*.68f,c);
    m.beam(a+Z*h*.329f,b+Z*h*.329f,h*1.17f,h*.229f,c.dim(1.17f));
    m.beam(a-Z*h*.397f,b-Z*h*.397f,h*.911f,h*.156f,c.dim(.89f));
    if(!m.lod&&detailed){
        int count=int(length(d)/(.446f*h));
        for(int j=0;j<count;j++){
            V p=lerp(a,b,(j+.5f)/count)+n*(.432f*h)+Z*.084f*h;
            m.prism(p,unit(d)*(.208f*h),-n*(.30f*h),Z*(.303f*h),c.dim(1.03f));
        }
    }
}
void farol(Part& p,V o,float s,bool glow=true){
    p.revolve(o,{{s*.22f,0},{s*.22f,.07f*s},{s*.136f,.112f*s},{s*.103f,.247f*s},{s*.163f,.305f*s},{s*.199f,.361f*s},{s*.227f,.402f*s}},lampMetal,p.lod?7:12);
    p.ball(o+Z*.661f*s,V{.319f,.319f,.332f}*s,Mat(0xffddac,2.37f,Opal),p.lod?8:18,p.lod?5:10);
    p.bulb(o+Z*.704f*s,.221f*s,oro,4.87);
    if(glow)p.lamp(o+Z*1.06f*s,warmth*2.38f,s*6.6f,s*.641f);
}
void lamp(Part& p,int tiers=1){
    int l=p.lod;
    Mat metal=lampMetal;
    if(l>=2){p.rod({},Z*-2.1f,.081f,metal,6);p.bulb(-Z*2.f,.37f,oro,4.f);return;}
    p.revolve({},{{.276,0},{.307,-.11},{.201,-.21},{.186,-.313},{.041,-.39},{.038,-1.281},{.169,-1.37},{.194,-1.42},{.123,-1.82},{.208,-1.92},{.232,-2.029},{.142,-2.27},{.069,-2.38},{.071,-2.53},{.0,-2.636}},metal,14);
    Rng rng(1671);
    for(int k=0;k<tiers;k++){
        int n=k==0?14:9;
        float radius=k==0?1.416f:.888f;
        float z=-2.014f+k*.719f;
        V center=Z*z;
        p.ring(center,X*radius,Y*radius,.069f,metal,l?22:56,6);
        p.ring(center-Z*.139f,X*radius,Y*radius,.027f,filo,l?22:56,5);
        for(int i=0;i<n;i++){
            float angle=(i+.25f*k)*tau/n;
            V a=polar(angle);
            V tip=center+a*radius;
            if(!l){
                V t=cross(Z,a);
                p.path([&](float f){return center+a*(.116f+f*(radius-.116f))-Z*.217f*sinf(f*PI);},10,.029f,bronce);
                p.rod(tip,tip-Z*.187f,.013f,bronce);
                p.tube(tip-Z*.211f,tip-Z*.351f,.044f,.0f,lemon,6);
                p.path([&](float f){return center+polar(angle+tau*f/n,radius)-Z*(.113f+.139f*f*(1-f)*4.f);},7,.013f,bronce,4);
                p.rod(tip-Z*.04,tip+Z*.11,.041f,filo);
                p.cyl(tip+Z*.098,.094,.026,metal,11);
                if((i&1)==0)p.rod(tip,center+Z*.778,.016f,metal,6);
            }
            p.cyl(tip+Z*.226,.038f,.214f,alabaster);
            p.ball(tip+Z*.402f,{.049f,.049f,.097f},{0xffd980,6.67f,Opal},8,5);
            p.bulb(tip+Z*.415f,.073f,oro,6.67f,1);
            if(i%3==0)p.lamp(tip+Z*.57f,oro*.812f,5.333f,.944f);
        }
    }
    p.lamp(-Z*2.658f,warmth*1.381f,8.61f,1.406f);
}
void grille(Part& p,float w,float h,Mat metal){
    float high=h*.891f;
    p.box(Z*h,{w,.092f,.105f},madera);
    p.box(Z*h*.927f,{w,.054f,.06f},filo);
    p.box(Z*.093f,{w,.036f,.091f},metal);
    if(p.lod>1)return;
    int n=int(w/.418f+.51f);
    for(int i=0;i<n;i++){
        V o=X*(w*((i+.5f)/n-.5f));
        p.rod(o,o+Z*h,.022f,metal,6);
        p.ball(o+Z*h,.059f,bronce,8,4);
        if(!p.lod){
            p.cyl(o+Z*.156f,.043,.114,metal,8);
            for(float s:{-1.f,1.f}){
                filigree(p,o+V{.112f*s,0,h*.661f},X*.133f,Z*h*.195f,.012f,metal,s);
                p.ring(o+V{s*.118f,0,h*.346f},X*.073f,Z*h*.173f,.012f,metal,13,5);
            }
            if(i%2==0)p.ball(o+Z*h*.49,.039,filo,7,4);
        }
    }
}
void mosaic(Part& p,V center,float r,bool glass,bool plain=false){

    int n=p.lod==0?44:24;V x=X*r,z=Z*r;
    if(!glass){
        p.ring(center,x,z,.021f*r,bruno,n);
        p.ring(center,x*.911f,z*.911f,.017f*r,jade,n);
        p.ring(center,x*.277f,z*.277f,.022f*r,black,19);
        if(plain)return;
    }else{
        p.tube(center-Y*.018f,center+Y*.018f,r*.261f,r*.261f,{0x3334bd,.848f,Glass},22);
    }
    for(int i=0;i<8;i++){
        float angle=i*PI/4;
        auto petal=[&](float t,float e){return center+V{r*(t*cosf(angle)-e*sinf(angle)),0,r*(t*sinf(angle)+e*cosf(angle))};};
        if(glass){
            Mat tint(i%2?0x4961ab:0xc1b7dc,.61f,Glass);
            p.quad(petal(.234f,-.098f),petal(.561f,-.237f),petal(.577f,.233f),petal(.234f,.098f),tint);
            Mat stain(i%2?0xbec842:0xf5406a,.805f,Glass);
            p.quad(petal(.551f,-.233f),petal(.812f,-.198f),petal(.812f,.197f),petal(.551f,.234f),stain);
            for(int j=0;j<11;j++){
                float a=PI*j/11-PI*.5f,b=a+PI/11;
                p.tri(petal(.812f,0),petal(.812f+.09f*cosf(a),.198f*sinf(a)),petal(.812f+.09f*cosf(b),.198f*sinf(b)),stain);
            }
        }else{
            V a=petal(.234f,-.098f),b=petal(.551f,-.233f),c=petal(.551f,.233f),d=petal(.812f,-.198f),e=petal(.812f,.197f),f=petal(.889f,0);
            float w=r*.017f;
            p.rod(a,b,w,black);p.rod(b,c,w,black);p.rod(b,d,w,bruno);
            p.rod(c,e,w,bruno);p.path([&](float u){float a=lerp(-PI*.5f,PI*.5f,u);return petal(.812f+.09f*cosf(a),.198f*sinf(a));},p.lod?4:11,w,bruno);
        }
    }
}
// A real opening with radiating voussoirs. Used on both sides of the glass.
void opening(Part& m,float w,float shoulder,float r,float narthex,float thickness,Mat wall,Mat trim){
    Wall f(m,{});
    int n=m.lod==0?26:13;
    float h=narthex;
    float sw=w*.5f-r;
    if(sw>.019f)for(float sign:{-1.f,1.f})
        f.box(sign*(r+sw*.5f),h*.5f,0,sw,h,thickness,wall);
    for(int i=0;i<n;i++){
        float a=i*PI/n,b=(i+1)*PI/n;
        float x=cosf(a)*r,x2=cosf(b)*r,z=shoulder+sinf(a)*r,z2=shoulder+sinf(b)*r;
        V q{x,-thickness*.5f,z},t{x2,-thickness*.5f,z2},d=Y*thickness;
        m.quad(q,q+d,t+d,t,wall.dim(.69f));
        m.quad(q,t,{x2,q.y,h},{x,q.y,h},wall);
        m.quad(q+d,t+d,{x2,-q.y,h},{x,-q.y,h},wall);
        if(!m.lod)for(float s:{-1.f,1.f}){
            float out=thickness*.5f+.044f;
            V n0{cosf(a),0,sinf(a)},n1{cosf(b),0,sinf(b)};
            V c{0,s*out,shoulder};
            m.quad(c+n0*(r+.007f),c+n1*(r+.007f),c+n1*(r+.304f),c+n0*(r+.304f),trim.dim(i%2?.94f:1.f));
            m.rod(c+n0*(r+.156f),c+n1*(r+.156f),.051f,trim,5);
        }
    }
    for(float sign:{-1.f,1.f})for(float face:{-1.f,1.f}){
        V o{sign*(r+.127f),face*(thickness*.5f+.046f),shoulder*.5f};
        m.box(o,{.276f,.139f,shoulder},trim);
    }
}
void stained(Part& m,bool glass,bool registerhall){
    float w=registerhall?10.22f:4.29f,r=registerhall?4.218f:1.718f;
    float z=registerhall?7.256f:5.115f;
    float high=registerhall?ceilH:7.59f;int n=m.lod==0?24:10;
    Wall f(m,{});
    if(!glass){
        opening(m,w,z,r,high,.63f,registerhall?mold.dim(.74f):brick,mold);
        f.box(0,.491,0,2*r,.982f,.486f,cafe);
        for(int s:{-1,1})f.arc(0,z,.327f*s,r,r,.085f,bruno,n,true);
        if(m.lod>1){f.pane(0,1.01f,0,2*r,z-1.01f,r,{0x624483,.391f,Glass},8);return;}
        for(int s:{-1,1}){
            m.box({s*r*.977f,0,(z+.94f)*.5f},{.121f,.127f,z-.962f},black);
            m.box({0,0,z-s*(registerhall?2.52f:1.3f)},{r*1.52f,.086f,.071f},bruno);
        }
        for(float h:{1.06f,2.834f,z-.12f})m.box({0,0,h},{2*r,.079f,.111f},bruno);
    }else{
        m.glass=true;
        f.pane(0,1.f,-.046f,r*2,z-1.f,r,Mat(registerhall?0x505d9f:0x4a3761,registerhall?.204f:.339f,Glass),n);
    }
    int divisions=registerhall?12:6;
    float mid=registerhall?7.104f:4.567f;
    float radius=registerhall?2.063f:.829f;
    if(!glass)for(int j=1;j<divisions;j++){
        float x=(j*2.f/divisions-1)*r;
        float maxZ=z+sqrtf(r*r-x*x);
        float dx=fabsf(x)-r*(registerhall?.509f:.426f);
        float gap=sqrtf(max(0.f,sq(radius)-dx*dx));
        if(gap<=.001f)m.rod({x,0,1},{x,0,maxZ},.031f,bruno);
        else{
            m.rod({x,0,1},{x,0,mid-gap},.031f,bruno);
            m.rod({x,0,mid+gap},{x,0,maxZ},.031f,bruno);
        }
    }
    for(float sign:{-1.f,1.f}){
        V c{r*(registerhall?.509f:.426f)*sign,.061f,mid};
        mosaic(m,c,radius,glass);
        if(!glass){
            float y=mid-radius;
            V low{r*(registerhall?.509f:.426f)*sign,.041f,y};
            if(registerhall){
                m.rod(low,low-Z*(y-2.834f),.037f,jade);
                m.ring(low-Z*.959f,X*.394f,Z*.936f,.029f,jade,22);
            }
        }
    }
    if(!glass&&registerhall){
        for(int j=-1;j<=1;j++){
            float u=j*r*.872f;
            m.rod({u,.051f,2.797f},{u,.051f,5.021f},.03f,jade);
            m.ring({u,.051f,4.17f},X*.396f,Z*.918f,.029f,jade,19);
        }
        for(int j=1;j<=3;j++){
            V a{r*((j-2)*.481f),.031f,10.173f};
            m.ring(a,X*.491f,Z*.464f,.029f,jade,17);
        }
        m.rod({0,.047f,10.624f},{0,.047f,11.515f},.031f,jade);
        for(int j=0;j<8;j++){
            float phi=(j+.5f)*PI/8;
            V o=V{cosf(phi)*r*.879f,.032f,z+sinf(phi)*r*.879f};
            m.ring(o,X*.261f,Z*.261f,.027f,jade,12);
        }
        // Old opalescent leaded glass darkens the arcade behind it.
        f.pane(0,1.068f,.141f,r*2,z-1.063f,r,{0x4e5b87,.385f,Glass},n);
    }
}

// File cabinets, volumes, tied bundles and the distinctive emerald task lamps.
const U covers[]={0x5d2e2c,0x91634d,0x5f4640,0x714e37,0x8b8067,0x3c5054,0x382630,0x87613d,0x789088,0x625135,0x514235};
const U pages[]={0xbd9069,0xf0dfb9,0xfdf1d1,0xd5b694,0xc69a6b,0xb79971,0xcebb9b};
void pileBooks(Part& m,V p,int n,Rng r,float scale=1){
    float h=0;
    for(int i=0;i<n;i++){
        Mat page(r.pick(pages)),cover(r.pick(covers));
        float w=r(.242f,.377f)*scale,d=r(.174f,.266f)*scale;
        float thick=r(.027f,.089f)*scale;
        V q=p+r.around(.062f*scale)+Z*h;
        float a=r.s(.296f);
        m.box(q+Z*(thick*.5f),{w*.962f,d*.958f,thick},page,a);
        if(!m.lod){
            m.box(q+Z*(.003f*scale),{w,d,.006f*scale},cover,a);
            m.box(q-Y*.004f+Z*thick,{w,d,.006f*scale},cover,a);
            if(i%3==0)m.box(q+turn({0,-d*.51f,thick*.5f},a),{w,.013f*scale,thick},cover,a);
            if(i%5==2){
                m.box(q+Z*(.5f*thick),{w+.004f,.011f,thick+.013f},alabaster.dim(.64f),a);
                m.box(q+Z*(.5f*thick),{.016f,d+.004f,thick+.013f},alabaster.dim(.64f),a);
            }
        }
        h+=thick+.006f*scale;
    }
}
void filing(Part& m,int flavor){
    Rng r(flavor+58791);
    float wid=1.261f,d=.571f,h=2.277f;
    Mat t(flavor%2?0x64503e:0x474137,0,Metal);
    m.box({0,0,h*.5f},{wid,d,h},t.dim(.691f));
    m.box({0,0,h-.049f},{wid+.063f,d+.068f,.098f},madera);
    if(!m.lod)for(float sign:{-1.f,1.f})m.box({sign*(wid/2-.046f),-d*.511f,h*.5f},{.049,.072,h},bronce);
    int n=flavor%2?3:2;
    int rows=flavor%2?8:5;
    for(int j=0;j<n;j++)for(int k=0;k<rows;k++){
        float dy=.041f+r(.0,.016f)+(r.yes(.046f)?r(.066f,.199f):0.f);
        float height=2.05f/rows,w=1.117f/n;
        V p{w*(j+.5f-n*.5f),-d*.5f-dy,.081f+height*(k+.5f)};
        m.box(p+Y*dy*.47f,{w-.011f,dy+.017f,height-.012f},t.dim(r(.691f,1.191f)));
        if(m.lod>0)continue;
        m.box(p+V{0,-.016f,.156f*height},{.174f,.027f,.061f},lampMetal);
        m.box(p+V{0,-.033f,.156f*height},{.151f,.009f,.036f},Mat(r.pick(pages)));
        for(float s:{-1.f,1.f})m.rod(p+V{s*.061f,-.008f,-.144f*height},p+V{s*.064f,-.073f,-.144f*height},.009f,bronce);
        m.rod(p+V{-.067f,-.073f,-.144f*height},p+V{.067f,-.073f,-.144f*height},.014f,filo);
    }
    if(!m.lod)for(int i=-1;i<=1;i++)pileBooks(m,{.369f*i,0,h+.011f},r.i(1,14),r.bits(),1.124f);
}
void shelves(Part& m,int flavor){
    Rng r(731+flavor);
    m.box({0,0,1.517f},{2.482f,.371f,3.034f},nogal);
    m.box({0,0,3.026f},{2.578f,.623f,.108f},madera);
    for(int s:{-1,1})m.box({1.214f*s,-.102f,1.484f},{.089f,.571f,3.037f},madera);
    for(int j=0;j<7;j++){
        float height=j*.416f+.062f;
        m.box({0,-.123f,height},{2.435f,.6f,.069f},cafe);
        int n=r.i(18,29);
        for(int k=0;k<n;k++){
            float w=2.359f/n;
            float x=(k+.5f)*w-1.1795f;
            if(r.yes(.081f))continue;
            float h=r(.201f,.357f);
            V c{x,r(-.226f,-.296f),height+.038f+h*.5f};
            m.box(c,{w-.009f,.224f,h},Mat(r.pick(covers)));
            if(m.lod==0){
                m.box(c-Y*.116f+Z*h*.184f,{w*.621f,.013f,h*.23f},Mat(r.pick(pages)));
                if(r.yes(.637f))m.box(c-Y*.119f-Z*h*.321f,{.96f*w,.013f,.009f},bronce);
            }
        }
    }
}
void banker(Part& m,V base){
    m.revolve(base,{{.0,0},{.118,0},{.118,.034},{.133,.034},{.107,.045},{.056,.056},{.034,.084},{.034,.098},{.018,.11},{.014,.384}},lampMetal,m.lod?7:16);
    V o=base+Z*.422f;
    m.ring(o+Z*.048f,X*.179f,Z*.141f,.011f,lampMetal,16,6,PI,tau);
    Mat jade(0x25df89,.348f,Opal);
    for(int i=0;i<17;i++){
        auto q=[&](float j,float s){float a=(j/17.f*1.034f-.041f)*PI;return o+V{s*.149f,.102f*cosf(a),.084f*sinf(a)};};
        m.quad(q(i,-1),q(i,1),q(i+1,1),q(i+1,-1),jade.dim(1.f-.12f*cosf(.91f*i)));
        for(float s:{-1.f,1.f})m.tri(o+X*(s*.149f),q(i,s),q(i+1,s),jade);
    }
    m.tube(o-X*.118f,o+X*.118f,.026f,.026f,Mat(0xeeffb0,3.204f),8);
    m.lamp(o-Z*.093f,{.887,3.25,.913},2.024f,.497f);
    m.bulb(o-Z*.036f,.058,{.54,1,.33},1.336f);
    if(!m.lod){
        m.rod(o+X*.118f,o+V{.141f,0,-.167f},.002f,filo,4);
        m.ball(o+V{.141f,0,-.167f},.014f,filo,6,5);
    }
}
void maquina(Part& m,V c){
    m.box(c+Z*.047,{.446f,.312f,.091f},black);
    m.box(c+Y*.064f+Z*.128f,{.411f,.147f,.149f},jade);
    m.tube(c+V{-.237,.061f,.23f},c+V{.237,.061,.23},.037,.037,bruno,16);
    for(int i=0;i<2;i++)m.rod(c+V{.258f*(2*i-1),.061f,.23f},c+V{.235f*(2*i-1),.061f,.23f},.031f,black);
    for(int j=0;j<3;j++)for(int k=0;k<11;k++){
        V p=c+V{(k-5)*.033f-.005f*j,-.061f-.037f*j,.153f-.021f*j};
        m.cyl(p-Z*.018f,.006f,.056f,iron,6);
        m.cyl(p,.014f,.009f,lemon,9);
        m.cyl(p+Z*.005f,.011f,.004f,black,9);
    }
    m.box(c+V{0,-.179f,.107f},{.187f,.023f,.011f},nogal);
    m.prism(c+V{0,.128f,.327f},X*.249f,Y*.002f,Z*.211f+Y*.087f,{0xf7ebce});
    for(int j=0;j<12;j++){
        float z=j*.0078f-.043f;
        m.box(c+V{-.026f,.124f+z*.412f,.327f+z},{.145f-.034f*(j%3),.003f,.0016f},nogal);
    }
}
void desk(Part& m){
    Rng r(16923);
    m.box({0,0,.771f},{2.38f,1.128f,.093f},madera);
    m.box({0,0,.801f},{2.448f,1.171f,.056f},cafe);
    m.box({0,-.363f,.417f},{2.188f,.121f,.659f},nogal);
    m.box({0,-.416f,.411f},{1.371f,.058f,.516f},cafe);
    m.box({0,-.44f,.412f},{1.311f,.051f,.47f},madera);
    for(float s:{-1.f,1.f}){
        m.box({s*.891f,0,.377f},{.458f,.99f,.711f},madera);
        m.box({s*.891f,0,.067f},{.531f,1.06f,.119f},nogal);
        m.box({s*.891f,0,.665f},{.496f,1.026f,.034f},filo);
        for(int i=0;i<3;i++){
            V a{s*.891f,.513f,.197f+i*.2f};
            m.box(a,{.393f,.077f,.173f},cafe);m.box(a+Y*.044f,{.138f,.051f,.028f},bronce);
        }
    }
    V o{0,0,.831f};
    banker(m,o+V{-.412f,-.268f});
    pileBooks(m,o+V{.861f,.062f},12,r.bits(),1.394f);
    pileBooks(m,o+V{-.826f,.115f},7,r.bits(),1.43f);
    m.box(o+Z*.006f,{.985f,.72f,.01f},jade);
    if(!m.lod){
        Part p;maquina(p,{});m.append(p,Pose(o+V{.126f,.158f,.009f},PI));
        for(int j=0;j<5;j++){
            V a{r.s(.134f),-.294f+r.s(.14f),.016f+j*.0031f};
            m.box(o+a,{.389f,.232f,.0026f},Mat(r.pick(pages)),r.s(.29f));
        }
        m.cyl(o+V{.613f,-.293f,.024f},.103f,.039f,bruno);
        m.ball(o+V{.613f,-.293f,.041f},{.084,.084,.071},bronce,14,7,0,PI*.5f);
        m.cyl(o+V{.613f,-.293f,.114f},.026f,.042f,gilt);
    }
}
void woodDoors(Part& m,float width,float h,bool ajar){
    for(float s:{-1.f,1.f}){
        V foot{.5f*width*s,0,0};
        V x=turn(X,ajar?s*1.27f:0),y=cross(Z,x);
        V o=foot-x*(.251f*width*s);
        m.prism(o+Z*h*.5,x*.496f*width,y*.118f,Z*h,nogal);
        for(int i=0;i<3;i++){
            V c=o+Z*((i+.5f)*h/3);
            for(float side:{-1.f,1.f}){
                m.prism(c+y*.068f*side,x*(width*.393f),y*.043f,Z*h*.269f,madera);
                m.prism(c+y*.088f*side,x*(width*.352f),y*.041f,Z*h*.234f,cafe);
            }
        }
        V latch=o-x*(.174f*width*s)+Z*1.129f;
        m.prism(latch,x*.107f,y*.216f,Z*.428f,bronce);
        m.ball(latch+y*.158f,.068f,gilt,10,6);
        m.ball(latch-y*.158f,.068f,gilt,10,6);
    }
    for(float s:{-1.f,1.f})m.box({.5f*width*s,0,h*.5f},{.183f,.313f,h},madera);
    m.box({0,0,h},{width+.471f,.366f,.213f},cafe);
}
void reception(Part& m){
    bool rich=m.lod==0;
    float width=3.212f,h=3.712f;
    m.box({0,.46f,.513f},{width,.686f,.932f},madera);
    for(int j=0;j<4;j++){
        V c{(j-1.5f)*.794f,.111f,.538f};
        m.box(c,{.731f,.069f,.713f},cafe);
        m.box(c-Y*.028f,{.656f,.068f,.617f},nogal);
    }
    m.box({0,.257f,1.036f},{width+.072f,1.017f,.096f},cafe);
    m.box({0,.236f,1.011f},{width+.14f,1.067f,.032f},bronce);
    for(int s:{-1,1}){
        V a{1.553f*s,0,1.06f};
        m.cyl(a+Z*1.663f,.092f,3.331f,bruno,10);
        m.cyl(a+Z*.109f,.136f,.216f,filo,9);
        m.cyl(a+Z*2.748f,.162f,.217f,filo,10);
        m.box(a+Z*3.416f,{.324f,.416f,.471f},madera);
        if(rich){
            filigree(m,a+V{-.491f*s,-.089f,2.117f},X*.436f,Z*.474f,.028f,bronce,-s);
            filigree(m,a+V{-.447f*s,-.089f,.54f},X*.419f,Z*.51f,.022f,bronce,s);
        }
    }
    Wall f(m,{});
    f.arc(0,2.676,.038f,1.476f,1.077f,.123f,nogal,26,true);
    f.arc(0,2.676,.098f,1.431f,1.032f,.051f,gilt,26,true);
    for(int j=-7;j<=7;j++)if(abs(j)>3){
        float x=j*.182f;
        m.rod({x,0,1.093f},{x,0,2.658f+1.05f*sqrtf(max(0.f,1.f-sq(x/1.423f)))},.018f,bronce);
    }
    m.box({0,0,4.289f},{width,.241f,.948f},madera);
    m.box({0,-.139f,4.23f},{2.66f,.049f,.637f},filo);
    m.box({0,-.177f,4.23f},{2.57f,.051f,.561f},jade);
    if(rich)letras(m,{0,-.226f,4.225f},X,Z,"REGISTRO",1.778f,.274f,lemon,true,0,false,.084f);
    banker(m,{-.853f,.323f,1.096f});
    pileBooks(m,{.91f,.328f,1.088f},6,8810);
    m.lamp({0,-.218f,3.191f},warmth*1.736f,5.333f,.995f);
}

void skylight(Part& p){
    // Coffered ceiling with a glazed central well.
    float z=ceilH;float halfWidth=glide;
    float a=3.31f,b=23.7f,mid=.5f*(a+b),length=b-a;
    Mat panel(0x6c442e,0,Wood),soffit(0xb18254,.038f,Wood);
    p.box({0,mid,z+1.53f},{halfWidth*2+.61f,length+.61f,.24f},{0xb9cbe1,.847f,Opal});
    for(int j=0;j<=18;j++){
        float y=lerp(a,b,j/18.f),x=lerp(-halfWidth,halfWidth,j/18.f);
        p.box({x,mid,z+1.361f},{(j%3)? .052f:.118f,length,.094f},jade);
        p.box({0,y,z+1.361f},{halfWidth*2,(j%3)?.056f:.126f,.094f},jade);
        if(p.lod>1)continue;
        for(int k=0;k<=18;k++){
            if(j%3||k%3)continue;
            V c{lerp(-halfWidth,halfWidth,k/18.f),y,z+1.279f};
            p.cyl(c,.138,.128f,filo,8);
            if(!p.lod&&j<18&&k<18){
                V o=c+V{halfWidth/6,length/12,0};
                for(int u:{-1,1})for(int v:{-1,1}){
                    V q=o+V{halfWidth*u/6,length*v/12,0};
                    p.rod(o,q,.017f,bruno);
                }
                p.ring(o,X*.477f,Y*.471f,.032f,filo,22);
                for(int u=0;u<8;u++){
                    V x=polar(u*PI/4),y=cross(Z,x);
                    p.ring(o+x*.231f,x*.251f,y*.136f,.021f,bronce,13);
                }
            }
        }
    }
    auto edge=[&](V start,V end){
        V x=unit(end-start),n=cross(x,Z);float d=dist(start,end);
        p.beam(start+Z*.711f,end+Z*.711f,.341f,1.597f,soffit);
        cornice(p,start+Z*1.212f,end+Z*1.212f,.419f,mold,false);
        cornice(p,start+Z*.023f,end+Z*.023f,.841f,cafe,true);
        p.beam(start+Z*.396f+n*.241f,end+Z*.396f+n*.241f,.057f,.068f,amber);
        if(p.lod<2){
            int count=int(d/1.04f);
            for(int j=0;j<count;j++){
                V q=lerp(start,end,(j+.5f)/count);
                Wall f(p,q,x);f.pane(0,.413f,.181f,.56f,.203f,.333f,madera.dim(.74f),10);
                f.arc(0,.616f,.201f,.28f,.333f,.036f,bronce,10);
            }
        }
    };
    for(float s:{-1.f,1.f}){
        edge({s*halfWidth,mid-.5f*s*length,z},{s*halfWidth,mid+.5f*s*length,z});
        edge({s*halfWidth,mid+.5f*s*length,z},{-s*halfWidth,mid+.5f*s*length,z});
    }
    auto coffers=[&](V center,float w,float d,int nx,int ny){
        p.box(center+Z*.269f,{w,d,.52f},panel.dim(.768f));
        for(int i=0;i<=ny;i++){
            V q=center+Y*(d*(i/float(ny)-.5f));
            p.box(q-Z*.057f,{w,.149f,.152f},panel);
            if(i%3==0)p.box(q-Z*.152f,{w,.229f,.187f},cafe);
        }
        for(int j=0;j<=nx;j++){
            V q=center+X*(w*(j/float(nx)-.5f));
            p.box(q-Z*.051f,{.153f,d,.151f},panel);
        }
        if(!p.lod)for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
            V q=center+V{w*((i+.5f)/nx-.5f),d*((j+.5f)/ny-.5f),-.03f};
            p.box(q,{w/nx-.311f,d/ny-.306f,.117f},cafe);
            p.box(q-Z*.042,{w/nx-.43f,d/ny-.427f,.109f},madera);
            p.cyl(q-Z*.112f,.077f,.028f,bronce,7);
        }
    };
    for(int s:{-1,1})coffers({s*((half+glide)*.5f),depth*.5f,z},half-glide,depth,5,24);
    coffers({0,a*.5f,z},glide*2,a,18,3);
    coffers({0,.5f*(depth+b),z},glide*2,depth-b,18,3);
    for(int x=-2;x<=2;x++)for(int y=0;y<5;y++){
        V o{x*4.25f,5.21f+y*4.311f,ceilH-.49f};
        p.lamp(o,V{.983f,.993f,.943f},14.85f,2.871f);
        p.lamp(o-Z*5.69f,V{.239f,.322f,.409f},11.407f,3.456f);
    }
}
void marble(Part& p){
    const Mat whiteTile(0xbcb69f,0,35),obsidian(0x253637,0,35),green(0x263738,0,35),ivory(0xd2c2ad,0,35);
    p.box({0,depth*.5f,-.273f},{span,depth,.493f},green);
    float dx=1.278f;
    int n=13;
    for(int i=-n;i<n;i++)for(int j=0;j<21;j++){
        V o{(i+.5f)*dx,(j+.5f)*dx,-.001f};
        V a=o-X*dx*.5f,b=o+Y*dx*.5f,c=o+X*dx*.5f,d=o-Y*dx*.5f;
        Mat tile=abs(i)==9?green:obsidian;
        p.quad(a,d,c,b,tile);
        p.tri(o-X*dx*.5f-Y*dx*.5f,d,a,whiteTile);
        p.tri(o+X*dx*.5f-Y*dx*.5f,c,d,whiteTile);
        p.tri(o-X*dx*.5f+Y*dx*.5f,a,b,whiteTile);
        p.tri(o+X*dx*.5f+Y*dx*.5f,b,c,whiteTile);
    }
    for(int i=-2;i<=2;i++){
        float x=i*6*dx;
        p.box({x,depth*.5f,-.004f},{.671f,depth,.016f},green);
        float y=(i+2)*6*dx;
        if(i!=2)p.box({0,y,-.003f},{span,.709f,.016f},green);
        if(!p.lod){
            for(float u:{-.313f,.313f}){
                p.box({x+u,depth*.5f,.0051f},{.032f,depth,.006f},ivory);
                if(i!=2)p.box({0,y+u,.0061f},{span,.033f,.006f},ivory);
            }
        }
    }
    p.box({0,depth-.291f,-.001f},{span,.581f,.006f},obsidian);
    p.block({0,depth*.5f,-1.66f},{span,depth,3.11f},green.c);
}
void grandStair(Part& p){
    // Left stringer and its opposite follow the nosings.
    const float width=2.592f,run=9.411f,rise=gallery;
    int n=28;
    p.beam({0,0,-.13f},{0,run,rise-.13f},width+.277f,.294f,madera);
    for(int i=0;i<n;i++){
        V a{0,run*((i+.5f)/n),rise*((i+.5f)/n)};
        p.box(a,{width,.017f+run/n,rise/n},nogal);
        p.box(a+V{0,-.026f,.5f*rise/n-.017f},{width+.062f,.056f+run/n,.051f},cafe);
        if(i%3==0)p.box(a+Z*(rise*.5f/n-.031f)-Y*.179f,{width,.042f,.024f},filo);
    }
    for(float s:{-1.f,1.f}){
        V l{width*.5f*s,0,0},r=l+V{0,run,rise};
        for(float h:{-.218f,.091f,.322f,1.069f})p.beam(l+Z*h,r+Z*h,h<0?.217f:.102f,h<0?.273f:.107f,h>1?madera:bruno);
        for(int j=0;j<=n;j++){
            V u=lerp(l,r,j/float(n));
            p.rod(u,u+Z*1.092f,.026f,bruno);
            if(!p.lod){
                p.ring(u+Y*.173f+Z*.727f,Y*.142f,Z*.291f,.016f,bruno,12);
                p.ball(u+Z*.407f,.051f,bronce,9,5);
            }
            if(j%7==0){
                p.cyl(u+Z*.541,.084f,1.071f,bruno);
                p.cyl(u+Z*.057,.124f,.196f,bronce);
                p.ball(u+Z*1.169,.105f,filo,9,6);
                if(j==0||j==n)farol(p,u+Z*1.242f,.728f);
            }
        }
    }
}
void galleryWall(Part& p,bool east){
    // Made in a horizontal local frame. +Y points into the thickness of the wall.
    Mat olive(0x493c35,0);
    p.box({0,.184f,2.51f},{depth,.57f,5.02f},olive);
    p.box({0,-.088f,1.119f},{depth,.193f,2.269f},nogal);
    p.box({0,-.123f,2.291f},{depth,.227f,.111f},cafe);
    for(int j=0;j<16;j++){
        V q{depth*((j+.5f)/16-.5f),-.21f,1.17f};
        p.box(q,{1.542f,.078f,2.026f},madera);
        p.box(q-Y*.051f,{1.431f,.061f,1.918f},nogal);
    }
    for(int j=-2;j<=2;j++){
        V center{5.281f*j,0,gallery};
        if(j==0&&east){
            Part cut(p.lod);opening(cut,5.34f,3.f,1.579f,ceilH-gallery,.384f,brick,mold);
            woodDoors(cut,3.154f,3.013f,true);
            p.append(cut,Pose(center));
        }else{
            p.box(center+Z*(ceilH-gallery)*.5f,{5.34f,.391f,ceilH-gallery},brick);
            Wall f{p,center};
            f.pane(0,.657f,.221f,3.771f,4.13f,1.885f,Mat(0x8c5979,.176f,Glass),15);
            f.frame(0,.657f,.243f,3.771f,4.13f,1.885f,mold,.249f);
            for(int q=-2;q<=2;q++)p.rod(center+V{q*.647f,-.371f,.68f},center+V{q*.647f,-.371f,6.618f-q*q*.19f},.038f,iron);
        }
        if(j%2==0){
            Part doors(p.lod);woodDoors(doors,2.837f,3.249f,false);
            p.append(doors,Pose({5.181f*j,-.294f,0}));
        }
        V lamp=center+V{0,-.319f,-1.495f};
        p.rod(lamp,lamp-Y*.406,.047,bronce);
        farol(p,lamp-Y*.439f,.743f);
    }
    for(float s:{-1.f,1.f})p.box({s*(depth*.5f-.146f),0,8.4f},{.492f,.461f,8.699f},mold);
}
void foyer(Part& p,bool pane){
    p.glass=pane;
    for(int j=-2;j<=2;j++){
        Part f(p.lod);
        float r=2.745f;
        if(!pane){
            opening(f,6.64f,8.591f,r,ceilH,.719f,brick,mold);
            if(j%2==0)woodDoors(f,3.735f,3.856f,j==0);
            else f.box({0,0,.321f},{r*2,.447f,.642f},mold);
            for(int k=-4;k<=4;k++){
                float x=k*.613f;float top=8.551f+sqrtf(r*r-x*x);
                float h=abs(k)<4&&j%2==0?3.901f:.05f;
                f.rod({x,.011f,h},{x,.011f,top},.047f,bruno);
            }
            f.box({0,0,3.93f},{r*2,.141f,.191f},bruno);
            f.box({0,0,8.381f},{r*2,.109f,.129f},bruno);
            f.ring({0,0,8.629f},X*1.954f,Z*1.829f,.049f,bruno,31,5);
            for(int k=0;k<10;k++){
                float a=tau*k/10.f;
                V d{cosf(a),0,sinf(a)},q{0,0,8.63f};
                f.ring(q+d*1.026f,d*.947f,cross(d,Y)*.291f,.041f,black,17);
            }
        }else{
            float low=j%2==0?3.93f:.284f;
            Wall section(f,{});
            section.pane(0,low,-.128f,r*2,8.591f-low,r,Mat(0x6a6a91,.193f,Glass),23);
            if(j%2==0)for(float sign:{-1.f,1.f})section.plane(2.282f*sign,1.956f,-.128f,.821f,3.96f,Mat(0x706394,.226f,Glass));
        }
        p.append(f,Pose({j*6.64f,0,0}));
    }
}
void atrium(Part& p){
    marble(p);skylight(p);
    for(float s:{-1.f,1.f}){
        V g{s*(glide+half)*.5f,depth*.5f,gallery};
        p.box(g-Z*.216f,{half-glide+.161f,depth,.432f},madera);
        cornice(p,{s*glide,depth*(1-s)*.5f,gallery-.24f},{s*glide,depth*(1+s)*.5f,gallery-.24f},.57f,cafe,true);
        Part wall(p.lod);
        galleryWall(wall,s>0);
        p.append(wall,Pose(V{s*half,depth*.5f,0},s*PI*.5f));
        for(float y:{3.31f,10.103f,16.909f,23.7f}){
            V o{s*glide,y,0};
            flute(p,o,ceilH,.356f,jade,12,true);
            if(p.lod<2)for(int d:{-1,1}){
                if((d<0&&y<4.f)||(d>0&&y>23.f))continue;
                V center=o+V{0,.049f*d,ceilH-2.746f};
                p.path([&](float t){return center+V{0,d*2.731f*(1.f-cosf(t*PI*.5f)),2.411f*sinf(t*PI*.5f)};},13,.093f,jade);
                p.tri(center,center+Z*2.48f,center+V{0,.331f*d,2.29f},jade);
                if(!p.lod)filigree(p,center+V{0,.613f*d,1.826f},Y*.432f,Z*.428f,.039f,filo,d);
            }
        }
        p.box({s*(half-.632f),depth,ceilH*.5f},{1.299f,.871f,ceilH},mold);
    }
    for(int j=0;j<4;j++){
        V loc{(j-1.5f)*10.147f,depth-.611f,0};
        flute(p,loc,ceilH,.484f,bruno,12,true);
        farol(p,loc+V{0,-.683f,4.f},.727f);
        p.box(loc+V{0,-.294f,3.986f},{.128f,.699f,.127f},bronce);
        p.lamp(loc+V{0,-.76f,4.663f},warmth*2.57f,8.32f,1.368f);
    }
    // Two staircases at the entrance, into the long galleries.
    for(int side:{-1,1}){
        Part f(p.lod);grandStair(f);
        p.append(f,Pose({side*8.27f,depth*.5f,.012f},PI));
        p.box({side*8.746f,2.114f,gallery-.172f},{4.037f,4.193f,.344f},madera);
    }
    p.block({0,depth,ceilH*.5f},{span,.801f,ceilH},mold.c);
    p.block({0,depth*.5f,ceilH+1.862f},{span,depth,.828f},madera.c);
    p.block({-half,depth*.5f,6.27f},{.413f,depth,12.56f},mold.c);
    p.block({half,depth*.5f,3.26f},{.413f,depth,6.52f},mold.c);
}

void seal(Part& m,V o,float r,bool bright){
    Mat metal=bright?filo:deco;
    auto pt=[&](float x,float z,float f=0.f){return o+V{x,-f,z}*r;};
    auto y=V{0,-r,0};
    m.tube(o-y*.021f,o+y*.051f,r,r,metal,26);
    m.tube(o+y*.052f,o+y*.058f,.918f*r,.918f*r,jade,36);
    m.ring(o+y*.061f,X*r*.773f,Z*r*.773f,.023f*r,metal,32,5);
    Mat a=bright?lemon:filo;
    m.ball(pt(0,.12f,.079f),{r*.461f,r*.11f,r*.461f},a,21,12);
    m.box(pt(0,-.291f,.094f),{.489f*r,.123f*r,.29f*r},a);
    for(float s:{-1.f,1.f}){
        m.ball(pt(.189f*s,.128f,.173f),{.128f*r,.021f*r,.138f*r},jade,14,9);
        m.ball(pt(.186f*s,.139f,.188f),r*.043f,a,7,4);
        m.rod(pt(.119f*s,-.207f,.163f),pt(.119f*s,-.418f,.163f),.026f*r,jade);
        if(!m.lod)for(int j=0;j<11;j++){
            float phi=PI*(.013f+j*.095f)-PI*.5f;
            m.ball(pt((.242f+.179f*cosf(phi))*s,.128f+.381f*sinf(phi),.137f),.038f*r,metal,6,4);
        }
    }
    m.tri(pt(-.071f,-.141f,.218f),pt(.071f,-.141f,.218f),pt(0,-.006f,.218f),jade);
    for(int i=0;i<16;i++)m.ball(pt(.853f*cosf2(i/16.f),.853f*sinf2(i/16.f),.072f),.039f*r,metal,7,4);
}
void outside(Part& p){
    Mat cream(0xc3a381,.0f),limestone(0xb99c82,.0f,Stone);
    for(int i=0;i<19;i++){
        float z=-3.46f*(1-(i+1)/19.f);
        float y=-11.411f+i*.371f;
        p.box({0,y,z-.14f},{span+2.f,.427f,.281f},limestone);
        if(p.lod<2)p.box({0,y-.211f,z-.027f},{span+2.06f,.104f,.068f},cream);
    }
    p.box({0,-2.173f,-1.938f},{span,4.68f,2.991f},brick);
    p.box({0,depth*.5f,-1.932f},{span+.271f,depth+.441f,2.917f},brick);
    p.box({0,-2.139f,-.235f},{span+2.008f,4.71f,.473f},limestone);
    p.beam({0,-11.521f,-3.733f},{0,-4.17f,-.41f},span+2.f,.661f,brick);
    for(float s:{-1.f,1.f}){
        V a{s*(half+.712f),-11.496f,-2.971f},b=a+V{0,7.14f,3.46f};
        p.beam(a-Z*.543f,b-Z*.543f,.814f,1.951f,mold);
        p.beam(a+Z*.53f,b+Z*.53f,1.f,.212f,cream);
        for(auto c:{a,b}){
            ashlar(p,c,V{1.418f,1.418f,1.822f},.116f,marmol);
            ashlar(p,c+Z*.984f,{1.637f,1.637f,.247f},.065f,cream);
            farol(p,c+Z*1.124f,1.067f);
        }
    }
    for(int j=-3;j<=3;j++){
        if(!j)continue;
        float x=(abs(j)-.5f)*6.487f*(j<0?-1:1);
        V o{x,-2.839f,.016f};
        flute(p,o,12.67f,.794f,limestone,17);
        if(p.lod<2)seal(p,o+V{0,-1.11f,.609f},.457f,false);
        p.lamp(o-Y*.872f+Z*1.681f,V{.82f,.553f,.367f},8.f,1.634f);
        p.lamp(o-Y*1.297f+Z*11.435f,V{1.113f,.664f,.317f},7.7f,1.591f);
    }
    for(float sign:{-1.f,1.f}){
        for(int k=0;k<3;k++){
            V q{sign*(1.5f+k*6.534f),-.611f,2.331f};
            p.box(q,{.14f,.516f,.189f},bronce);farol(p,q-Y*.193f,.776f);
        }
    }
    p.box({0,-2.188f,13.867f},{span+2.977f,5.23f,2.617f},limestone);
    p.box({0,-4.808f,13.93f},{31.433f,.231f,1.754f},nogal);
    p.box({0,-4.949f,13.91f},{31.184f,.121f,1.517f},jade);
    for(float z:{12.763f,15.087f})cornice(p,{-18.76f,-4.931f,z},{18.76f,-4.931f,z},.834f,cream,true);
    if(p.lod<2)letras(p,{0,-5.074f,13.937f},X,Z,"DEPARTAMENTO DE REUNIONES FAMILIARES",28.913f,.842f,{0xffdd97,.481f,Gold},true,0,false,.092f);
    for(int j=-5;j<=5;j++)p.lamp({j*2.9f,-5.661f,14.719f},warmth*1.966f,4.3f,1.173f);
    V a{-17.878f,-4.739f,15.288f},b{17.878f,-4.739f,15.288f},c{0,-4.739f,18.971f};
    p.tri(a,b,c,mold);
    p.tri(a+Y*4.921f,b+Y*4.921f,c+Y*4.921f,mold);
    for(auto d:{a,b}){
        p.quad(d,c,c+Y*4.89f,d+Y*4.89f,plinth);
        cornice(p,d-Y*.236f,c-Y*.236f,.694f,cream,false);
    }
    seal(p,{0,-5.17f,16.789f},1.458f,true);
    for(int s:{-1,1}){
        V center{s*4.987f,-5.037f,16.38f};
        if(!p.lod)for(int j=0;j<6;j++){
            filigree(p,center+X*(j-2.719f)*s*1.09f,X*.526f,Z*(.556f-.051f*j),.058f,cream,s);
        }
        p.lamp(center-Y*1.278f,warmth*2.41f,7.7f,1.73f);
        p.box({s*(half-.112f),depth*.5f,13.178f},{.891f,depth+.663f,1.274f},mold);
    }
}
const V study{26.3f,depth*.5f,gallery};
void rotunda(Part& m){
    // A fourteen-sided room, partly open on the gallery.
    int sides=14;
    float step=tau/sides,r=4.29f/(2*tanf(step*.5f)),rr=r/cosf(step*.5f);
    m.cyl({0,0,-.388f},rr+.35f,.76f,nogal,28);
    m.cyl({0,0,7.823f},rr+.371f,.524f,madera,28);
    m.revolve({},{{rr+.466f,7.839f},{rr+.536f,8.291f},{rr-.506f,8.377f},{rr*.837f,9.603f},{rr*.641f,10.61f},{rr*.32f,11.887f},{.65f,12.082f},{.619f,12.752f},{.121f,13.28f},{0,13.972f}},jade,28,false);
    for(int j=0;j<sides;j++){
        float a=step*j;
        V x=polar(a),n=cross(x,Z),p=n*r,t=polar(a+step*.5f-PI*.5f)*rr;
        m.rod(t+Z*8.22f,t*.681f+Z*10.72f,.063f,bronce);
        m.rod(t*.681f+Z*10.72f,t*.082f+Z*12.136f,.06f,bronce);
        m.bulb(t+Z*8.298f,.122f,warmth,4.91f);
        if(j==0){
            Part k(m.lod);opening(k,4.291f,3.041f,1.681f,7.601f,.516f,brick,mold);
            woodDoors(k,3.282f,3.04f,true);m.append(k,Pose(p));
        }
        if(j<2||j>sides-2)continue;
        flute(m,t-n*.381f,7.594f,.263f,bruno,10,true);
        V s=t-n*.856f+Z*4.618f;
        m.rod(s+n*.482f,s,.073f,bronce);
        farol(m,s,.556f);m.lamp(s+Z*.341f-n*.23f,warmth*1.674f,6.182f,1.066f);
    }
    // Inlaid parquet and a woven rug.
    for(int k=-48;k<=48;k++){
        float x=k*.19f,d=2*sqrtf(max(0.f,sq(r-.021f)-sq(x)));
        if(d<.001f)continue;
        m.box({x,0,-.011f},{.186f,d,.023f},madera.dim(.664f+.434f*fract(.673f*k)));
    }
    m.box({0,-1.f,.007f},{8.8f,10.661f,.023f},Mat(0x741e26,0,36));
    for(int j=0;j<4;j++){
        float dist=.119f*j;
        for(int s:{-1,1}){
            m.box({s*(4.29f-dist),-1,.023f},{.037f,10.482f-2*dist,.006f},Mat(0xa97d51));
            m.box({0,-1+s*(5.191f-dist),.023f},{8.651f-2*dist,.037f,.006f},Mat(0xa2764c));
        }
    }
    if(m.lod<2)for(int j=0;j<9;j++)m.ring({0,-1,.026f},X*(.708f+j*.107f),Y*(1.221f+j*.148f),.018f,Mat(0xa67c55),33,4);
    // Wooden wainscoting along the inside.
    m.block({0,0,-.633f},{17.381f,16.61f,.947f},nogal.c);
}
void waitingBench(Part& p){
    for(int s:{-1,1}){
        V x{1.27f*s,0,0};
        for(float y:{-.23f,.23f})p.cyl(x+Y*y+Z*.27,.051,.541,bruno,7);
        p.box(x+Y*.23f+Z*.643,{.086,.083,1.064},bronce);
        p.ring(x+Z*.571,Y*.276,Z*.113,.039,bruno,12,5,0,PI);
        p.ball(x+Y*.23f+Z*1.184,.077,filo);
    }
    for(int i=0;i<4;i++)p.box({0,(i-1.5f)*.131f,.516f},{2.553f,.122f,.061f},madera);
    for(int j=0;j<3;j++)p.box({0,.282f,.721f+j*.153f},{2.493f,.063f,.129f},cafe);
}
void build(World& w,Gente::Ensemble& crowd){
    Pose site(base);
    auto create=[&](string name,auto shape,int levels=2){
        auto a=w.model(name,levels,[&](Part& p,int){shape(p);});
        a->gates={.117f,.031f,.012f};return a;
    };
    create("Palacio • salón",atrium)->add(site);
    create("Palacio • acceso",[](Part& p){foyer(p,false);})->add(site);
    auto* facade=create("Palacio • vidrio",[](Part& p){foyer(p,true);});facade->mask=0;facade->add(site);
    create("Palacio • pórtico",outside,3)->add(site);
    auto* crystal=create("Candil de latón",[](Part& p){lamp(p,2);},3);
    auto* small=create("Araña",[](Part& p){lamp(p,1);},3);
    crystal->gates=small->gates={.041f,.014f,.004f};
    auto* lowWindow=create("Vitrales gemelos",[](Part& p){stained(p,false,true);},3);
    auto* crystalW=create("Vidriera de flores",[](Part& p){stained(p,true,true);});crystalW->mask=0;
    auto* archiveW=create("Ventana del archivo",[](Part& p){stained(p,false,false);});
    auto* archiveG=create("Cristal del archivo",[](Part& p){stained(p,true,false);});archiveG->mask=0;
    for(int j=-1;j<=1;j++){
        Pose win(base+V{10.22f*j,depth,0},PI);
        lowWindow->add(win);crystalW->add(win);
    }
    auto* queue=create("Mostrador",reception);
    auto* rail=create("Balaustrada",[](Part& p){grille(p,3.368f,1.113f,bruno);});
    auto* bench=create("Banca",waitingBench);
    auto* counter=create("Mesa del registro",desk);
    Asset* shelvesKit[4];Asset* cabinet[3];
    for(int j=0;j<4;j++)shelvesKit[j]=create("Biblioteca",[&](Part& p){shelves(p,j);});
    for(int j=0;j<3;j++)cabinet[j]=create("Expedientes",[&](Part& p){filing(p,j);});
    Rng rng(23845);
    for(float s:{-1.f,1.f}){
        for(int i=0;i<8;i++)if(i>0)rail->add(Pose(base+V{s*(glide-.014f),1.914f+i*3.361f,gallery},s*PI*.5f));
        for(int i=0;i<9;i++){
            float y=1.91f+i*2.917f;
            if(s>0&&fabsf(y-depth*.5f)<2.f)continue;
            shelvesKit[rng.n(4)]->add(Pose(base+V{s*(half-.467f),y,gallery},-s*PI*.5f));
        }
        for(int j=-1;j<=1;j++){
            small->add(Pose(base+V{13.411f*s,.5f*depth+j*7.317f,ceilH},0,V(.814f)));
            crystal->add(Pose(base+V{6.023f*s,depth*.5f+j*8.046f,ceilH+1.34f},.47f));
        }
        small->add(Pose(base+V{4.368f*s,1.817f,ceilH},0,V(.764f)));
        bench->add(Pose(base+V{s*5.12f,1.177f,0},PI));
        for(int i=0;i<6;i++){
            V o=base+V{13.71f*s,2.171f+i*4.52f,.61f};
            w.light(o+Z*2.642f,warmth*1.127f,7.45f,2.391f);
        }
        for(int j=0;j<3;j++){
            float y=6.51f+j*6.438f;
            crowd.gathering(base+V{s*12.791f,y,gallery},rng.i(2,3),.696f,rng.bits());
        }
    }
    for(int j=0;j<6;j++){
        float y=6.673f+j*3.207f;
        queue->add(Pose(base+V{-11.817f,y,0},PI*.5f));
        int people=1+(j%4);
        for(int k=0;k<people;k++)crowd.local(rng.n(38),base+V{-10.17f+k*1.081f,y+rng.s(.131f),0},-PI*.5f+rng.s(.11f),rng(.794f,1.099f),rng.f());
        crowd.local(rng.n(38),base+V{-13.17f,y,0},PI*.5f+rng.s(.172f),rng(.871f,1.028f),rng.f());
        if(j!=2)bench->add(Pose(base+V{14.724f,y,0},-PI*.5f));
    }
    for(int i=0;i<7;i++){
        V d=base+V{-14.531f,3.671f+i*3.12f,0};
        cabinet[i%3]->add(Pose(d,PI*.5f));
    }
    // Light pools from sconces along both walls.
    for(int j=0;j<=4;j++){
        V q=base+V{3.242f*j-6.485f,depth*.5f,4.416f};
        w.light(q,warmth*.493f,8.42f,3.413f);
    }
    Gente::Dress helper(39);
    helper.coat=true;helper.hat=true;helper.main=Mat(0xe1bd93);
    helper.band=Mat(0x451d27);helper.pants=Mat(0x272335);helper.straw=Mat(0x378455,.066f,Glass);
    auto* clerk=create("Oficial de archivo",[&](Part& p){helper.build(p);});
    // Clerks answering the queue, just below the large rose windows.
    for(int i=-2;i<=2;i++){
        V q=base+V{i*4.602f,22.491f,.0f};
        counter->add(Pose(q));clerk->add(Pose(q+Y*.926f,rng.s(.174f),V(.978f)),white,2.f+rng.f());
        for(int s:{-1,1})cabinet[rng.n(3)]->add(Pose(q+V{s*.679f,3.735f,0}));
        for(int a=0;a<3;a++)crowd.local(rng.n(37),q+V{rng.s(.213f),-1.117f-a*1.033f,0},PI+rng.s(.263f),rng(.78f,1.026f),rng.f());
    }
    // Families in conversation on the other side of the ticket rail.
    for(float s:{-1.f,1.f}){
        for(int j=0;j<4;j++){
            float x=s*rng(2.47f,2.84f);
            float y=3.51f+j*4.091f;
            float a=rng.s(PI);
            for(int i=0;i<2;i++){
                float rot=a+PI*i;
                V v=base+V{x,y,.011f}+polar(rot,.591f);
                crowd.local(rng.n(37),v,rot-PI*.5f+rng.s(.253f),rng(.778f,1.04f),rng.f());
            }
        }
        for(int j=0;j<3;j++){
            V pos=base+V{s*6.81f,15.83f+j*1.67f,.009f};
            crowd.local(rng.n(37),pos,s*1.23f,rng(.78f,.99f),rng.f());
        }
    }
    for(int j=0;j<4;j++)for(float s:{-1.f,1.f}){
        V c=base+V{4.766f*s+rng.s(.457f),4.987f+j*3.651f,.006f};
        crowd.gathering(c,rng.i(3,5),.885f,rng.bits());
    }
    for(int k=0;k<11;k++){
        float x=(k%3-1)*1.214f;
        V o=base+V{x,-1.153f,.015f},d=base+V{x,18.39f,.015f};
        if(k%3==2)std::swap(o,d);
        crowd.stroll(o,d,2.733f+float(k/3)*4.651f+(.347f*(k%3)),(k%3==1?1.023f:.907f),rng.n(37),rng(.78f,1.049f),rng.bits());
    }
    for(int j=0;j<3;j++){
        V q{0,26.991f,0};
        small->add(Pose(base+q+V{(j-1)*10.22f,-2.29f,ceilH},0,V(1.34f)));
    }
    // Keep cabinets and individual file piles instanced even inside the annex.
    Pose annex=site*Pose(study,-PI*.5f);
    create("Archivo circular",rotunda)->add(annex);
    float distance=4.29f/(2*tanf(PI/14));
    for(int i=0;i<14;i++){
        float phi=tau*i/14;
        Pose rim=annex*Pose(polar(phi-PI*.5f,distance),phi);
        if(i!=0){archiveW->add(rim);archiveG->add(rim);}
        if(i==0)continue;
        if((i<4||i>10)&&i%2==1)shelvesKit[rng.n(4)]->add(rim*Pose({0,-.98f,0},PI));
        else for(int k=0;k<3;k++)cabinet[rng.n(3)]->add(rim*Pose({(k-1)*1.317f,-.749f,0},PI,V(rng(.773f,1.086f))));
    }
    counter->add(annex*Pose({0,4.719f,.023f},0,V(1.263f)));
    small->add(annex*Pose({0,3.821f,7.456f},0,V(.927f)));
    small->add(annex*Pose({0,-3.047f,7.431f},0,V(.876f)));
    for(int i=0;i<2;i++){
        float s=i?1.f:-1.f;
        bench->add(annex*Pose({4.757f*s,-3.859f,.0f},-s*PI*.5f));
        for(int j=0;j<2;j++)cabinet[rng.n(3)]->add(annex*Pose({s*(2.371f+j*1.303f),5.613f,0},-s*.1f));
        w.light(annex({s*2.53f,5.61f,4.351f}),warmth*1.815f,8.416f,2.49f);
    }
    w.light(annex({.281f,7.61f,3.39f}),rgb(0x7f83ff)*1.79f,8.369f,2.376f);
    create("Legajos",[](Part& p){
        Rng r(79341);
        for(float s:{-1.f,1.f})for(int j=0;j<13;j++){
            float x=s*(2.287f+(j%4)*.617f);
            float y=4.093f-(j/4)*.694f;
            pileBooks(p,{x,y,.014f},r.i(7,24),r.bits(),1.257f);
        }
    })->add(annex);
    clerk->add(annex*Pose({0,5.892f,.011f},0,V(1.041f)),white,2.317f);
    crowd.local(32,annex({-.667f,3.263f,.041f}),PI*.5f,.968f,.58f);
    crowd.local(9,annex({.574f,3.117f,.041f}),PI*.5f,.979f,.51f);
    crowd.gathering(annex({-2.17f,-2.861f,.013f}),3,.708f,19286);
    for(int j=0;j<5;j++){
        V u=base+V{0,4.82f+j*3.023f,4.061f};
        V col{.676f,.581f,.429f};
        w.light(u,col,9.972f,2.483f);
        for(float s:{-1.f,1.f})w.light(u+X*s*6.32f,col*.76f,7.854f,2.191f);
    }
    w.glow(base+V{0,-4.f,8.f},rgb(0xffab69)*.64f,18.76f);
    w.glow(base+V{0,23.f,7.1f},rgb(0xe1c6a6)*.419f,18.2f);
}
}
