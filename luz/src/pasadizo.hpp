#pragma once
#include "calzada.hpp"
namespace Vela {
using Oficio::ashlar;
constexpr float width=1.238f, pitch=1.489f;
const Pose origin{{-88.814,429.116,207.99},PI};
const Mat arch(0x866158,0,63),rusty(0x472e2b,.002,Metal),sillar(0x684843,.007,63),
    grout(0x352e39,.0,63),peach(0xe19867,.006,Plaster),cobalt(0x124887,.013,Tile),
    rosa(0xbb4a4b,.002,Plaster),indigo(0x634378,.0,Tile),jade(0x267d77,0,Wood),
    darkIron(0x28212b,.0,Metal),ochre(0xd67232,.0,Plaster);
float level(float y){return std::clamp(y-std::clamp(y,-.93f,.93f),-6.14f,6.14f)*.431f;}
void cirio(Part& p,V loc,float height,Rng r,bool live=true){
    int l=p.lod;
    float rad=r(.028f,.053f);
    Mat cera(r.pick({0xffdfa6u,0xffcb72u,0xffbc82u,0xffce99u}),live?.39f:.127f,64);
    if(l>0){p.cyl(loc+Z*height*.5f,rad,height,cera,8);}
    else{
        p.revolve(loc,{{rad*1.28f,0},{rad*1.062f,.019f},{rad*.951f,height-.016f},{rad*.926f,height-.003f},{rad*.713f,height},{rad*.52f,height-.01f},{0,height-.014f}},cera,18);
        p.ball(loc,{rad*1.336f,rad*1.208f,.013f},cera,18,7);
        for(int i=0;i<14;i++){
            V u=polar(r.s(PI),rad*.958f);
            float d=r(.0027,.009f);
            V o=loc+Z*height+u-Z*r(.005f,.016f);
            V end=o-Z*r(.006,.641f*height)+unit(u)*r(.0,.004);
            p.tube(end,o,d*.62f,d,cera,6);
            p.ball(end,d*.83f,cera,6,4);
        }
    }
    auto tip=loc+Z*height;
    if(!l)p.rod(tip-Z*.013,tip+Z*.011f,.0018f,darkIron);
    if(live){
        V middle=tip+Z*.024f;
        p.ball(middle,{.0101f,.0101f,.0183f},Mat(0xffca31,7.476f,33),l?6:14,l?4:9);
        p.ball(tip+Z*.012f,{.0069f,.0069f,.0117f},Mat(0xfff9c0,14.91f,33),8,5);
        p.tube(middle,middle+V{r.s(.012),r.s(.012),r(.032,.056)},.0101,.0007,Mat(0xff962f,3.461f,33),10);
        p.bulb(middle,.027f,{1,.48,.131},2.17f,1);
    }
}
// A tapering wax ribbon that spills over the front edge of an alcove.
void melted(Part& m,V o,Rng& r){
    int l=m.lod;
    Mat mat(r.pick({0xffc079u,0xfeb46au,0xffcf84u,0xffd996u}),.179f,64);
    for(int i=0;i<9;i++){
        float offset=i*.0514f-.231f+r.s(.024f);
        V a=o+Y*offset;
        m.ball(a,{r(.166,.219),r(.038,.137),r(.014,.029)},mat,10,5);
        V b=a+X*.164f;
        float size=r(.011,.032);
        float fall=i==2?.31f:r(.026,.19f);
        V c=b-Z*fall+X*r.s(.008);
        m.tube(b,c,size,size*.182f,mat,7);
        m.ball(c,size*.29f,mat);
        if(l)continue;
        for(int j=0;j<4;j++){
            V u=b+Y*r.s(.037f)+X*.012f,v=u-Z*(r(.412,1.143f)*fall);
            float w=r(.0039f,.011f);
            m.tube(u,v,w,w*.49f,mat,6);
            m.ball(v,w*.57f,mat,6,4);
        }
    }
}
// A true recessed opening. The stone cap, soffit, pillars and backing are
// independent surfaces so that the little flames light each vault from below.
void nicho(Part& m,V o,Rng& r,bool hot){
    int l=m.lod;
    V t=o+Z*.343f;
    float w=.358f,H=.389f;
    V u=t-X*.371f;
    m.box(u,{.137,pitch,.727f},grout);
    ashlar(m,o-X*.097f-Z*.062f,{.48f,1.018f,.137f},.018f,arch);
    for(int j:{-1,1}){
        for(int k=0;k<2;k++)ashlar(m,o-X*.157f+Y*(.451f*j)+Z*(.091f+.178f*k),
                {.457,.188,.178f},.012f,arch.dim(r(.887,1.2)));
        for(int k=0;k<3;k++)ashlar(m,o-X*.175f+Y*(.637f*j)+Z*(.127f+.258f*k),
                {.395,.21,.258f},.024f,sillar.dim(r(.715,1.33)));
    }
    for(int j=0;j<11;j++){
        auto f=[&](float a,float thick,float d){
            return t+Y*((w+thick)*cosf(a))+Z*((H+thick)*sinf(a))+X*d;
        };
        float a=(j+.026f)*PI/11.f,b=(j+.974f)*PI/11.f;
        float d=r(.029,.085),h=j==5?.222f:.169f;
        V p=f(a,0,d),q=f(b,0,d),p1=f(a,h,d),q1=f(b,h,d),p0=f(a,0,-.361),q0=f(b,0,-.361);
        Mat m1=arch.dim(r(.746,1.35));
        m.quad(p,p1,q1,q,m1);
        m.quad(p,q,q0,p0,m1.dim(.924f));
        m.quad(p,p0,f(a,h,-.36),p1,m1.dim(.792f));m.quad(q,q1,f(b,h,-.36),q0,m1.dim(.789f));
        m.quad(p1,f(a,h,-.36),f(b,h,-.36),q1,m1);
        m.quad(f(a,0,-.039),f(b,0,-.039),t+Y*(w*cosf(b))+Z*.612f-X*.039,t+Y*(w*cosf(a))+Z*.612f-X*.039,sillar);
    }
    if(l<2)melted(m,o-X*.013f+Z*.009f,r);
    int n=hot?6:4;
    for(int i=0;i<n;i++){
        V a=o+Y*((i-(n-1)*.5f)*.106f)+X*(i%2?-.155f:.032f)+Z*.014f;
        cirio(m,a,(i%2?1.176f:.962f)*r(.097f,.246f),r.bits(),hot||r.yes(.62));
    }
    float scale=hot?1.04f:.721f;
    m.lamp(o+Z*.241f+X*.069f,rgb(0xff963b)*5.172f*scale,2.331f,.362f);
    m.lamp(o+Z*.256f+X*.438f,rgb(0xff984d)*2.637f*scale,3.624f,.612f);
    m.lamp(o+Z*.371f-X*.118f,rgb(0xff771f)*2.619f*scale,1.387f,.327f);
}
void wall(Part& m){
    Rng r(231681);int l=m.lod;
    for(int j=-5;j<=4;j++){
        float y=(j+.5f)*pitch;
        V c{-width,y,level(y)+.762f};
        m.box(c-X*.555f+Z*.37f,{.391f,pitch,9.1f},grout);
        m.block(c-X*.487f+Z*1.16f,{.69f,pitch,6.83f},sillar.c);
        int n=j==-5||j==4?1:2;
        for(int i=0;i<n;i++){
            nicho(m,c+Z*(1.061f*i),r,i==(j%2==0?1:0)||j==-3);
        }
        for(int k=-11;k<14;k++){
            if(k>=0&&k<n*3)continue;
            if(l&&k<-5)continue;
            float half=pitch*.5f;
            float x=-half;
            int count=k%2?3:2;
            for(int i=0;i<count;i++){
                float next=i==count-1?half:-half+pitch*(i+1)/count+r.s(.114f);
                float out=r(-.052f,.012);
                V a=c+Z*(.3521f*k+.035f)+Y*(x+next)*.5f-X*(.167f-out);
                ashlar(m,a,{.338f,next-x-.0014f,.3489f},r(.017f,.046f),sillar.dim(r(.699f,1.41f)),r.s(.008f));
                x=next;
            }
        }
        ashlar(m,c+Z*4.833f-X*.289,{.781,pitch,.291f},.018,arch);
        ashlar(m,c+Z*5.006f-X*.289,{.832,pitch,.082f},.009,sillar);
    }
    for(int j=-2;j<=1;j++){
        float y=(j+.5f)*2.5f*pitch;
        V c{width,y,level(y)};
        float W=2.5f*pitch-.009f,h=(j==1?5.091f:j==0?7.76f:7.9f);
        Mat color=j==-2?ochre:j==0?rosa:peach;
        ashlar(m,c+X*.427+Z*(h-3.67f)*.5f,{.85f,W,h+3.67f},.026f,color);
        m.block(c+X*.816f+Z*(h-3.67f)*.5f,{1.493f,W,h+3.67f},color.c);
        m.box(c-X*.027f-Z*.572f,{.112f,W,2.62f},j==0?indigo:cobalt);
        for(float z:{.791f,h-.28f,h-.078f}){
            ashlar(m,c-X*.082f+Z*z,{.191f,W+.001f,.135f},.017f,sandstone.dim(.846f));
        }
        Wall f(m,c,-Y);
        for(int k=0;k<(j==1?1:2);k++){
            float x=.316f,Z0=1.08f+2.808f*k;
            f.box(x,Z0+.851f,.034f,1.212f,1.79f,.083f,darkWood);
            for(int i=0;i<5;i++)for(int q=0;q<3;q++){
                float u=x+(q-1)*.375f,v=Z0+.193f+i*.337f;
                f.box(u,v,.083f,.341f,.305f,.021f,k?Mat(0xffc172,.841,Glass):Mat(0x32334e,.044,Glass));
            }
            f.frame(x,Z0-.093f,.081f,1.344f,1.896f,.0f,k?cobalt:sandstone,.11);
            for(float s:{-1.f,1.f}){
                f.box(x+s*.901f,Z0+.82f,.097,.42,1.81,.074,jade);
                for(int i=0;i<15;i++)f.box(x+s*.901f,Z0+i*.114f,.135,.37,.071,.069,jade.dim(i%2?.71f:.91f));
            }
            f.box(x,Z0-.191f,.181,1.62,.094,.358,arch);
            for(int i=0;i<=7;i++){
                V a=f.at(x-.735f+i*.21f,Z0-.139f,.292f);
                m.rod(a,a+Z*2.13,.018f,darkIron);
                m.ball(a+Z*.988f,.044f,rusty);
            }
            for(float d:{.113f,.931f,1.94f})m.beam(f.at(x-.773f,Z0+d,.287f),f.at(x+.773f,Z0+d,.287f),.035,darkIron);
        }
        V pipe=c+Y*(W*.48f)-X*.145f;
        m.rod(pipe-Z*1.642,pipe+Z*h,.0584,rusty,12);
        for(float z:{-.476f,1.37f,3.6f})m.cyl(pipe+Z*z,.072f,.061f,bronze,12);
        V near=c+Y*1.72f-X*.287f+Z*3.66;
        if(j==-1||j==1){
            sconce(m,near,-X,rgb(0xe7c1a1),2.03f,.742f);
        }
    }
}
void steps(Part& m){
    Rng r(2481);
    float len=.341f,rise=.431f*len;
    Estacion::pavement(m,{0,0,0},2*width+.11f,1.862f,arch,.606,.45);
    m.box({0,0,-.48f},{2.9f,2.13f,.881f},grout);
    for(int sign:{-1,1}){
        for(int j=0;j<18;j++){
            float y=(.93f+(j+.5f)*len)*sign;
            float z=(j+1.f)*rise*sign;
            ashlar(m,{0,y,z-.128f},{2.72f,len+.026f,.191f},.011f,grout);
            int N=r.i(2,4);
            float a=-1.32f;
            for(int i=0;i<N;i++){
                float b=i==N-1?1.32f:2.64f*(i+1.f)/N-1.32f+r.s(.191f);
                V c{(a+b)*.5f,y-.013f,z-.089f+r.s(.003f)};
                ashlar(m,c,{b-a-.005f,len+.038f,.177f},r(.011f,.027f),arch.dim(r(.65,1.07)),r.s(.007f));
                a=b;
            }
            for(int k=0;k<9;k++){
                float x=r.s(1.158f);
                if(fabsf(x)<.714f&&r.f()<.86)continue;
                V o{x,y+r.s(.151f),z+.012f};
                V u=polar(r.s(PI));
                petal(m,o,u*r(.018,.034f),cross(Z,u)*r(.027,.047f),Z*.009,Mat(r.pick(petals),.128f,0),!m.lod);
            }
        }
    }
    V s{0,-7.065f,level(-7.07f)},e{0,7.065f,level(7.07f)};
    m.beam(s-Z*.886,e-Z*.886,3.188f,.731f,sillar);
    m.box({0,0,-4.14f},{5.5f,15.f,2.487},sillar);
    m.box({0,-6.008f,-3.446f},{5.31f,3.52f,1.31f},grout);
    m.box({0,4.86f,-1.417f},{5.31f,5.28f,3.48f},grout);
    m.block({0,0,-4.004f},{5.39f,15.f,2.438},sillar.c);
}

void floreo(Part& p,V c,V u,V v,float scale,bool reverse=false){
    auto stem=[&](float s){
        float d=1.f-s*.814f;
        float angle=s*2.994f*PI;
        return c+(u*(cosf(angle)*d)+v*((reverse?-1.f:1.f)*sinf(angle)*d))*scale;
    };
    p.path(stem,p.lod?12:38,.0124,rusty,6);
    p.ball(stem(1),.024f,bronze,7,5);
}
void frame(Part& m){
    for(int s:{-1,1}){
        ashlar(m,{1.104f*s,0,1.28f},{.357f,.38f,2.59f},.034f,sillar);
        ashlar(m,{1.104f*s,0,.247f},{.46,.48,.521f},.017f,arch);
        ashlar(m,{1.104f*s,0,2.288f},{.484f,.482f,.126f},.011f,arch);
        m.cyl({s*.911f,0,1.117f},.038f,2.234f,rusty,10);
        for(float z:{.311f,1.243f,1.994f})m.cyl({s*.911f,0,z},.052f,.085f,bronze,8);
    }
    auto q=[](float a,float r,float y){return V{r*cosf(a),y,2.34f+r*sinf(a)};};
    int n=15;
    for(int j=0;j<n;j++){
        float x=(j+.017f)*PI/n,y=(j+.984f)*PI/n;
        float r=j==n/2?1.332f:1.234f;
        float d=j==n/2?.294f:.187f,inner=j==n/2?.837f:.914f;
        Mat stone=j==n/2?arch:sillar.dim(.82f+fract(j*.631f)*.38f);
        for(float k:{-d,d})m.quad(q(x,r,k),q(y,r,k),q(y,inner,k),q(x,inner,k),stone);
        for(float t:{x,y})m.quad(q(t,r,d),q(t,r,-d),q(t,inner,-d),q(t,inner,d),stone.dim(.941f));
        for(float t:{r,inner})m.quad(q(x,t,d),q(x,t,-d),q(y,t,-d),q(y,t,d),stone.dim(t==inner?.85f:1.32f));
    }
    V center{0,0,2.34f};
    m.beam(center-X*.98f,center+X*.98f,.062f,darkIron);
    for(float r:{.911f,.812f,.324f,.117f})m.ring(center,X*r,Z*r,.018f,r<.7?bronze:darkIron,48,6,0,PI);
    for(int k=-3;k<=3;k++){
        float a=PI*.5f+k*.4187f;
        V axis=X*cosf(a)+Z*sinf(a),side=cross(Y,axis),u=center+axis*.558f;
        m.beam(center+axis*.117f,center+axis*.881f,.02f,darkIron);
        for(float e:{1.f,-1.f}){
            floreo(m,u+side*(e*.104f),-side*e,axis,.091f,e<0);
            m.ring(center+axis*.664f+side*.031f*e,axis*.14f,side*.042f,.012f,rusty,11,5);
        }
    }
    m.ball(center,{.122,.043,.119},bronze,18,8);
    m.ball(center-Y*.031f,{.058,.03,.058},gilt,12,6);
}
void puerta(Part& m,int n){
    V across=X*float(n);
    for(int j=0;j<=5;j++){
        V at=across*(.041f+j*.169f);
        m.beam(at+Z*.039f,at+Z*2.266f,j==0||j==5?.036f:.024f,darkIron);
        for(float height:{.258f,.821f,1.667f,2.154f})m.ball(at+Z*height,{.021,.024,.046},bronze);
        if(j==5)continue;
        V v=at+across*.0845f;
        for(float sign:{-1.f,1.f}){
            for(float z:{.401f,1.956f}){
                V o=v+Z*z;
                floreo(m,o,across*sign,Z,.074f,sign<0);
            }
            m.ring(v+Z*1.198f+across*sign*.037f,Z*.29f,X*.047f,.009f,rusty,16,5);
        }
        for(float z:{.144f,2.167f})m.ring(v+Z*z,X*.0711f,Z*.074f,.011f,bronze,13,5);
    }
    for(float z:{.036f,.251f,.834f,1.614f,2.062f,2.263f})m.beam(Z*z,Z*z+across*.91f,.038,darkIron);
    for(int i=0;i<4;i++){
        V o=across*(.124f+.218f*i)+Z*1.194f-Y*.0144f;
        m.ball(o,{.032f,.017f,.041f},bronze);
    }
    V hardware=across*.813f+Z*1.094f;
    ashlar(m,hardware,{.164f,.091f,.318f},.009f,rusty);
    for(float sign:{1.f,-1.f}){
        m.tube(hardware,hardware+Y*.086f*sign,.059f,.042f,bronze);
        m.ring(hardware+Y*.096f*sign-Z*.058f,X*.069f,Z*.074f,.012f,gilt,18,6);
    }
}
void plaza(Part& p){
    float h=level(7.07f);
    Estacion::pavement(p,{0,11.84f,h},15.f,9.55f,arch,.623f,.464f);
    p.box({0,11.84f,h-.451f},{15.23,9.691,.711},grout);
    p.block({0,11.84f,h-.45f},{15.23,9.691,.711},sillar.c);
    Estacion::balustrade(p,{-7.4,16.49,h},{7.4,16.49,h},true);
    for(int i:{-1,1}){
        V c{5.21f*i,15.99f,h};
        streetLamp(p,c,3.49f,.91,true,rgb(0xffbe64));
        Estacion::balustrade(p,{i*7.39f,12.12,h},{i*7.39f,16.47,h},true);
        ashlar(p,{i*3.892f,8.04f,h+.217f},{4.131f,.728f,.412f},.016,arch);
        ashlar(p,{i*3.892f,8.04f,h+.413f},{4.211f,.787f,.071f},.017,peach);
        for(int k=0;k<4;k++){
            V base{(2.47f+.996f*k)*i,8.04f,h+.47f};
            p.tube(base,base+Z*.383f,.18,.268,Mat(0x97482b,0,Tile));
            p.cyl(base+Z*.39f,.303,.138,Mat(0xc95f39,0,Tile),13);
            Rng r(701+27*k-i);
            for(int q=0;q<(p.lod?11:34);q++){
                V u=base+Z*.46f+r.around(.209f);
                V v=u+Z*r(.39f,1.573f)+r.around(.337f);
                p.rod(u,v,.011,Mat(0x4c6a42,0,Leaf),4);
                p.ball(v,V(.078f),Mat(r.pick({0xff6324u,0xff9633u,0xffab25u,0xd52c47u}),.291f,Leaf),8,4);
            }
        }
    }
}
void build(World& w,Barrio& b,Gente::Ensemble& crowd){
    auto f=[&](string name,auto fn){
        auto a=w.model(name,2,[&](Part& p,int){fn(p);});
        a->gates={.425f,.078f,.0054f};
        a->add(origin);
    };
    f("Pasadizo • velas",wall);
    f("Pasadizo • escalera",steps);
    f("Pasadizo • arco",frame);
    f("Pasadizo • el mirador",plaza);
    for(int i:{-1,1}){
        auto gate=w.model(i>0?"Reja izquierda":"Reja derecha",2,[&](Part& p,int){puerta(p,i);});
        gate->gates={.037f,.012f,.002f};
        w.motion.emplace_back([=](float t){
            float x=wrap(t-24.f,17.551f);
            float angle=(smooth(1.641f,3.696f,x)-smooth(13.782f,17.141f,x))*(1.399f+i*.123f);
            gate->move(origin*Pose({-.911f*i,0,.016f},angle*i));
        });
    }
    float h=level(7.07f);
    for(float y:{-3.51f,.31f,3.261f,6.584f}){
        w.light(origin({.181f,y,level(y)+4.56f}),rgb(0x859dfe)*3.114f,7.521f,1.517f);
        w.glow(origin({-.897f,y,level(y)+1.283f}),rgb(0xff6e23)*.476f,2.96f);
    }
    w.light(origin({0,6.047f,3.737f}),rgb(0x7992ff)*1.472f,5.817f,1.136f);
    w.light(origin({.78f,10.051f,h+2.881f}),rgb(0x6694ff)*4.97f,10.52f,2.32f);
    b.floor(origin({0,1,-4.82}),13.27f,PI*.5f,8,1.48f);
    b.pillar(origin({0,0,-35.3f}),origin({0,0,-5.31f}),2,1.062f);
    b.girder(origin({0,0,-17.8f}),origin({0,15.8f,h-.826f}),1,1.157f);
    b.girder(origin({0,0,-23.f}),{-117.8,431.,198.2},2,1.76f);
    b.girder(origin({0,0,-35.3f}),{-109.46,485.41,172.76},1,1.32f);
    b.girder(origin({0,0,-35.3f}),{-26.425,436.94,179.7},1,1.32f);
    b.stair(origin({0,-6.821f,-2.76f}),origin({0,-13.373f,-4.82f}),0);
    Rng g(6191);
    for(int side:{-1,1}){
        for(int j=0;j<3;j++){
            V loc=origin({5.84f*side,(j-1)*6.657f,-4.82f});
            b.house(loc,PI*.5f*side,2,g,{.744f,.794f,.762f},.729f);
        }
        crowd.gathering(origin({3.74f*side,15.63f,h+.018f}),2,.493f,g.bits(),true,-.099f*side);
        V c=origin({side*6.812f,10.588f,h});
        V d=side>0?V{-112.984,375.58,226.61}:V{-26.43,436.94,180.67};
        V v1=origin.dir(X)*float(side);
        Route path(c,d,(v1-unit(d-c))*11.56f,2.167f);
        w.model("Escalera del barrio alto",2,[&](Part& p,int){
            int n=ceilf(fabsf(c.z-d.z)/.19f);
            for(int i=0;i<n;i++){
                float t=(i+.5f)/n;
                V a=path.point(t);
                p.prism(a-Z*.086f,path.tangent(t).xy()*(path.length/n+.153f),path.side(t)*2.27f,Z*.174f,wood);
            }
            for(float sign:{-1.f,1.f}){
                for(float height:{-.312f,1.119f})p.path([&](float t){return path.at(t,1.088f*sign,height);},n,height<0?.213f:.047f,bronze,5);
                for(int i=0;i<n;i+=3){
                    V q=path.at(i/float(n),sign*1.087f);
                    p.rod(q-Z*.257f,q+Z*1.108f,.029f,iron,5);
                    p.bulb(q+Z*1.114f,.074f,rgb(0xffb262),5.85f);
                }
            }
        })->add({});
    }
}
}
