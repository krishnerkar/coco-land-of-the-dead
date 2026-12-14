#pragma once
#include "routes.hpp"
// Radiant suspension bridges. s is distance south from the arrival platform.
struct Flor {
    V gate;
    float height,wave,span,width,angle,bow,start;
    int count;
    Flor(V p,float height=34,float wave=452,float span=17.4,float width=18.4,float angle=0,float bow=0,int count=39):
      gate(p),height(height),wave(wave),span(span),width(width),angle(angle),bow(bow),start(0),count(count){}
    float rise(float s)const{
        float sink=smooth(.747f,1.f,s/(span*count));
        float drop=max(0.f,gate.z+17.91f+height*sinf(PI*(span*count)/wave));
        return height*sinf(PI*s/wave)-sink*drop;
    }
    float halfWidth(float s)const{return width*.5f+.21f*sinf(s*.361f)+.319f*sinf(s*.093f+gate.x);}
    V center(float s)const{return gate+turn({bow*sinf(PI*s/(span*count)),-s,rise(s)},angle);}
    V side(float s)const{return turn(unit({1,bow*PI/(span*count)*cosf(PI*s/(span*count)),0}),angle);}
    V at(float s,float x=0,float h=0)const{return center(s)+side(s)*x+Z*h;}
    V deck(float s,float x=0,float z=0)const{
        float h=.023f*sinf(.69f*s+1.12f*x)+.024f*sinf(x*3.41f-s*.47f)+.020f*sinf(s*2.77f+.61f*x)+.019f*cosf(x*5.1f-s*3.73f);
        return at(s,x,z+h-.084f*sq(x/(width*.5f)));
    }
    Pose stand(float s,float x,float z=0,float angle=0)const{return Pose(at(s,x,z),atan2f(side(s).y,side(s).x)+angle);}
};
Flor mainCrossing(){return Flor({0,-161,34.2f});}
const U petals[]={0xff6309,0xfd580a,0xe94604,0xff7709,0xff7502,0xfb5309,0xec4c02,0xff6903,0xff680b,0xee4506,0xe43d01,0xe35308,0xf85402,0xfa8302,0xf97419};
const U floatingC[]={0xff8522,0xf87a13,0xffad25,0xff8033,0xff4911,0xffb00d};
void petal(Part& m,V pos,V across,V along,V bend,Mat color,bool fine=true){
    V l=across*.5f,a=along*.5f;
    V tip=pos-a*.89f+bend*.25f,butt=pos+a+bend*.67f;
    if(!fine){m.quad(pos-l-a,pos+l-a,pos+l+a,pos-l+a,color);return;}
    V e=pos-a*.12f-bend*.39f; V spine=pos+a*.58f+bend*.05f;
    V A=pos-l*.55f-a*.31f+bend*.33f,B=pos+l*.51f-a*.31f+bend*.47f;
    V C=pos+l+a*.39f+bend*.95f,D=pos-l+a*.46f+bend*.84f;
    V F=pos+l*.66f+a*.88f+bend*1.13f,G=pos-l*.64f+a*.93f+bend*1.1f;
    m.tri(tip,B,e,color.dim(.76));m.tri(e,B,C,color);m.tri(e,C,spine,color.dim(.81));
    m.tri(e,spine,D,color.dim(.67));m.tri(e,D,A,color.dim(.8));m.tri(e,A,tip,color.dim(.62));
    m.tri(spine,C,F,color.dim(1.16));m.tri(spine,F,butt,color.dim(1.05));
    m.tri(spine,butt,G,color.dim(.94));m.tri(spine,G,D,color.dim(1.11));

}
void carpet(Part& m,U seed){
    int l=m.lod;
    Rng rng(seed);
    if(l>=3)return;
    const int n=l==0?2010:l==1?677:145;
    for(int i=0;i<n;i++){
        V o{rng.s(1.204f),rng.s(1.204f),rng(-.047f,.047f)};
        float a=rng(0,tau);V right=polar(a),forward=cross(Z,right);
        V across=right+Z*rng.s(.47f),along=forward+Z*rng.s(.57f);
        float size=rng(.057,.126)*(l==0?1:l==1?1.33f:1.59f);
        V bend=Z*rng(.008,.022);
        Mat col(rng.pick(petals),rng(.51f,1.29f),l==0?23:10);
        petal(m,o,across*size*rng(.42,.83),along*size,bend,col,l==0);
        if(i%301==0)m.bulb(o+Z*.051f,rng(.004f,.012f),rgb(rng.pick(floatingC)),rng(.39f,1.12f),1);
    }
}
void petalDrift(Part& m,U seed){
    Rng r(seed);
    int n=m.lod==0?33:m.lod==1?14:9;
    for(int i=0;i<n;i++){
        V q{r.s(2.57f),r.s(3.28f),r(.04,1.54)};
        if(i%5==0)q.z+=r(0,2.18);
        float angle=r.f()*tau,s=r(.035f,.112f);
        V a=polar(angle,s),b=unit(r.in(1))*s*.63f;
        Mat c(r.pick(floatingC),r(.71f,1.68f),11);petal(m,q,b,a,Z*.018f,c,true);
    }
}
void archFall(Part& p,U seed){
    int l=p.lod;
    int n=l==0?44:l==1?24:14, levels=l==0?44:l==1?22:13;
    Rng g(seed);
    const float H=69.f;
    float phase=g.s(2.4f);
    auto pnt=[&](float phi,float u,float jitter){
        float an=sinf(phi),ax=cosf(phi),height=H*u;
        float taper=(1.f-powf(u,2.75f))*(1.f-.23f*powf(u,.52f));
        float len=12.4f-7.42f*sqrtf(sat(1-sq(1-sat(u/.162f))))-4.91f*powf(u,1.723f);
        float ex=copysignf(powf(fabsf(ax),.40f),ax),ey=copysignf(powf(fabsf(an),.42f),an);
        float fray=(.20f+jitter+sinf(phase+phi*7+height*.551f)*.19f)*smooth(0,.19,u);
        V t{ex*(9.48f*taper+fray),ey*(len+fray),-height};
        return t+V{.95f*sinf(height*.29f+phase)*u,1.17f*sinf(phase+height*.26f)*u,.29f*fray};
    };
    for(int j=0;j<=levels;j++){
        float u=sq(float(j)/levels);
        U offset=p.v.size();
        for(int i=0;i<n;i++){
            float a=tau*i/n;V pt=pnt(a,u,g.s(.42f));
            V normal=unit(polar(a*1.f)-Z*.2f);
            float glow=(.899f*(1.f-smooth(.113,.883,u))+.108f)*g(.72,1.22);
            V color=lerp(rgb(0xf66112),rgb(0xc93322),smooth(.01,.45,u));
            p.v.emplace_back(pt,normal,Mat(color,glow,22),(float)i/n,u);
            if(j!=0){U k=offset+i,b=offset+(i+1)%n;p.four(k-n,b-n,b,k);}
        }
    }
    int count=l==0?15300:l==1?6400:2200;
    for(int i=0;i<count;i++){
        float u=powf(g.f(),1.8f),a=g(0,tau);
        V pt=pnt(a,u,g.s(.35f))+g.in(g(.28,2.8)*g.f());
        pt.z=min(pt.z,.081f-.23f*cosf(a*6.121f)*cosf(a*6.121f));
        V col=rgb(g.pick(petals));
        float b=g(.167f,1.13f)*(1.f-smooth(.093,.963,u));
        p.bulb(pt,g(.034,.133)*(l==2?1.47f:1.f),col,b,3);
        if(l==0&&i%4==0&&u<.8){
            V x=polar(g(0,tau),g(.052f,.177f));
            V y=unit(g.in(1))*g(.071f,.209f);
            p.quad(pt-x-y,pt+x-y,pt+x+y,pt-x+y,Mat(col,b*.57f,10));
        }
    }
}
void crossingDeck(Part& m,Flor f,U seed,float start,float end){
    int l=m.lod;
    Rng g(seed);
    int n=std::ceil((end-start)/(l==0?.38f:l==1?1.15f:3.f));
    int w=l==0?48:l==1?16:6;
    auto sideV=[&](float s,float sign,float z){return f.deck(s,sign*f.halfWidth(s),z);};
    for(int i=0;i<n;i++){
        float s0=lerp(start,end,i/float(n)),s1=lerp(start,end,(i+1.f)/n);
        for(int j=0;j<w;j++){
            float a=j*2.f/w-1,b=(j+1)*2.f/w-1;
            auto at=[&](float s,float u){return f.deck(s,u*f.halfWidth(s),-.018f);};
            m.quad(at(s0,a),at(s1,a),at(s1,b),at(s0,b),Mat(0xff6709,.91f,14));
        }
        for(float sign:{-1.f,1.f}){
            V a=sideV(s0,sign,-.01),b=sideV(s1,sign,-.01);
            V c=sideV(s0,sign,-1.5f),d=sideV(s1,sign,-1.5f);
            m.quad(a,b,d,c,Mat(0xfe5a09,.85f,14));
            m.quad(c,d,d-f.side(s1)*sign*f.halfWidth(s1),c-f.side(s0)*sign*f.halfWidth(s0),Mat(0xe83305,1.01f,14));
        }
    }
    int points=int((end-start)*(l==0?33.f:l==1?11.f:7.f));
    for(int i=0;i<points;i++){
        float s=g(start,end),u=g.s();
        float x=u*f.halfWidth(s);
        float push=g.f();
        if(push>.6f)x=copysignf(f.halfWidth(s)+g.s(.59f),x);
        V o=f.deck(s,x,g(-.21,.19));
        if(push>.85f)o.z+=g(0,2.4f)*sq(g.f());
        m.bulb(o,g(.006f,.029f),rgb(g.pick(floatingC)),g(.19f,1.26f),2);
    }
    for(float s=start+2;s<end;s+=5.6f){
        for(float x=-.4f*f.width;x<f.width*.55f;x+=5.f){
            m.lamp(f.at(s,x,.033f),rgb(0xff680b)*1.61f,7.63f,2.36f);
        }
    }
}
struct Flowers{
    World& w;Barrio& city;
    vector<Flor> crossings;
    Asset* lower[4];Asset* bed[5];Asset* flurry[4];
    Flowers(World& world,Barrio& town):w(world),city(town){
        for(int i=0;i<5;i++){
            bed[i]=w.model("Cempasúchil",4,[&](Part& p,int){carpet(p,12942+i);});
            bed[i]->mask=0;bed[i]->gates={.067f,.036f,.017f};
            if(i<4){
                lower[i]=w.model("Lluvia de pétalos",3,[&](Part& p,int){archFall(p,112+i);});lower[i]->mask=2;lower[i]->gates={.21f,.084f,.028f};
                flurry[i]=w.model("Pétalos al viento",3,[&](Part& p,int){petalDrift(p,11432+i);});flurry[i]->mask=0;flurry[i]->gates={.12f,.042f,.011f};
            }
        }
    }
    void plant(Flor f,int index){
        crossings.push_back(f);Rng g(3489+index);
        float end=f.count*f.span;int segments=ceilf(end/107.f);
        for(int j=0;j<segments;j++){
            auto deck=w.model("El puente de flores "+std::to_string(index+1),3,[&](Part& m,int){crossingDeck(m,f,index*181+j,lerp(0,end,j/float(segments)),lerp(0,end,(j+1.f)/segments));});
            deck->gates={.38f,.117f,.05f};deck->add({});
        }
        for(int j=0;j<f.count;j++){
            float s=f.span*(j+.5f);
            V o=f.at(s,0,-.66f),side=f.side(s);
            V a=f.center(s-f.span*.5f),b=f.center(s+f.span*.5f);
            float depth=max(9.f,o.z+16.f)*1.21f;
            lower[g.n(4)]->add({o,side*(f.halfWidth(s)/9.5f),(a-b)/24.f,Z*(depth/69.f)},white,g.f()*7,1);
            w.glow(o-Z*4,rgb(0xff560d)*.94f,29.f,{1,1,1.28});
            w.glow(o-Z*(.4f*depth),rgb(0xda4917)*1.347f,25.f,{1,1,2.04f});
            w.glow(o-Z*(.81f*depth),rgb(0x853283)*.36f,43.f);
            if(index<4){
                for(int i=0;i<6;i++){
                    float t=s+g.s(f.span*.5f);
                    flurry[g.n(4)]->add(f.stand(t,g.s(f.halfWidth(t)),0,g.s(PI)),white,g(0,17),g(.71f,1.26f));
                }
            }
        }
        if(index==0||index==1){
            int nx=std::ceil(f.width/2.4f),ny=std::ceil(end/2.4f);float dx=f.width/nx,dy=end/ny;
            for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
                float s=dy*(j+.5f),x=dx*(i+.5f)-f.width*.5f;
                V p=f.at(s,x,.057f),d=f.side(s)*dx/2.4f,u=(f.center(s-dy*.5f)-f.center(s+dy*.5f))/2.4f;
                bed[g.n(5)]->add({p,d,u,Z},white,g.f(),g(.92,1.09));
            }
        }
    }
    void design(){
        plant(mainCrossing(),0);
        int idx=1;
        for(int sign:{1,-1}){
            for(int j=1;j<=5;j++){
                float spacing=sign>0?126.f:145.f;
                constexpr float y[5]={-187,-161,-178,-219,-255},towerZ[5]={24,46,69,58,48};
                V q{spacing*j*sign,y[j-1],towerZ[j-1]};
                float yaw=sign*(.083f+.12f*j);
                Flor f{q,12.76f+j*5.91f,501.f+j*11.f,21.f+j*.31f,16.f,yaw,sign*j*4.6f,34};
                plant(f,idx++);
            }
        }
    }
};
