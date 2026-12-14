#pragma once
#include "viajero.hpp"
// Painted spirit animals. All the markings follow the longitudinal sections of
// the skin so that paint, fur and anatomy move together.
namespace Bestia {
using Gente::tag;
const Mat verde(0x287533,.266,58), pino(0x12402c,.457,58),azul(0x10587e,.319,58),lima(0xc5f54c,.709,58),
    oro(0xffc33c,.591,58), coral(0xf5452a,.574,58),bermellon(0xbd1b41,.591,58),carmesi(0xc21264,.527,58),
    morado(0x66104d,.456,58), tinta(0x190e31,.283,58),oscuro(0x151532,.319,58), jade(0x0ca693,.664,58),
    yema(0xffe931,1.96,60), agua(0x1182dd,.907,58),menta(0x64efd3,.959,58),albaricoque(0xd86628,.514,58),
    chile(0xfa352a,1.437,59), limon(0xff9641,1.891,59), cobalto(0x225ea7,.523,59), lago(0x097e96,.493,59);
struct Girth{
    V o;
    float w,h;
    Girth(float x,float y,float z,float w,float h):o(x,y,z),w(w),h(h){}
    Girth(V q,float w,float h):o(q),w(w),h(h){}
    Girth operator*(float s)const{return {o*s,w*s,h*s};}
    Girth operator+(Girth a)const{return {o+a.o,w+a.w,h+a.h};}
};
template<class T> T cardinal(T a,T b,T c,T d,float f){
    float g=1.f-f;
    return b*(g*g*(1+2*f))+c*(f*f*(1+2*g))+(c+a*(-1.f))*(.5f*f*g*g)+(b+d*(-1.f))*(.5f*g*f*f);
}
template<class T>T pathAt(const vector<T>& v,float u){
    float a=sat(u)*(v.size()-1);
    int k=int(a);auto at=[&](int j){return v[std::clamp(k+j,0,int(v.size())-1)];};
    return cardinal(at(-1),at(0),at(1),at(2),a-k);
}
// A sweep with an explicit up axis prevents flips along almost-straight paths.
struct Sweep {
    vector<Girth> guides;
    V axis=X;
    V surface(float t,float a,float lift=0)const{
        Girth c=pathAt(guides,t);
        V d=unit(pathAt(guides,t+.0015f).o-pathAt(guides,t-.0015f).o);
        V b=unit(cross(d,axis)),n=cross(b,d);
        return c.o+n*((max(.001f,c.w)+lift)*cosf(a))+b*((max(.001f,c.h)+lift)*sinf(a));
    }
    using Color=std::function<Mat(float,float)>;
    void skin(Part& p,Color paint,int m=32,int k=32,float bump=0)const{
        if(p.lod>0)m=max(8,m/2),k=max(8,k/2);
        auto point=[&](float u,float a){return surface(u,a,bump*sinf(a*12+3*u)*sinf(PI*u));};
        U first=p.v.size();
        for(int i=0;i<=m;i++){
            float t=float(i)/m;
            for(int j=0;j<=k;j++){
                float a=tau*j/k;
                V n=unit(cross(point(t,a+.003f)-point(t,a-.003f),point(t+.0011f,a)-point(t-.0011f,a)));
                p.v.emplace_back(point(t,a),n,paint(t,a),a/tau,t);
                U v=first+i*(k+1)+j;
                if(i&&j)p.four(v-k-2,v-k-1,v,v-1);
            }
        }
        for(int j=0;j<k;j++)for(float t:{0.f,1.f}){
            float a=tau*j/k,b=tau*(j+1)/k;
            V q=pathAt(guides,t).o;
            if(t==0)p.tri(q,point(t,b),point(t,a),paint(t,a));else p.tri(q,point(t,a),point(t,b),paint(t,a));
        }
    }
    void skin(Part& p,Mat mat,int m=32,int k=32,float bump=0)const{
        skin(p,[=](float,float){return mat;},m,k,bump);
    }
    void mark(Part& p,float u,float a,float height,float width,Mat paint,float slant=0,float depth=.012f)const{
        float d=u-height*.53f,e=u+height*.5f;
        V top=surface(e,a+slant,depth*.68f),end=surface(d,a-slant,depth*.58f),peak=surface(u+.05f*height,a,depth*1.621f);
        V last;
        for(float s:{-1.f,1.f}){
            V a1=surface(u+height*.23f,a+slant*.43f+s*width*.73f,depth*.77f);
            V b1=surface(u-height*.143f,a-slant*.31f+s*width,depth);
            if(s<0){p.tri(top,peak,a1,paint);p.tri(a1,peak,b1,paint);p.tri(b1,peak,end,paint);}
            else {p.tri(a1,peak,top,paint);p.tri(b1,peak,a1,paint);p.tri(end,peak,b1,paint);}
        }
    }
    void spots(Part& p,int rows,int n,Mat ma,float lo,float hi,float r=1.f,int seed=897,float depth=.012f)const {
        if(p.lod>1)return;
        Rng g(seed);
        if(p.lod==0){
            Rng br(seed+911);
            for(int i=0;i<rows*128;i++){
                float u=br(lo,hi),a=br(0,tau);
                V root=surface(u,a,0);
                V end=surface(u-br(.022,.078),a+br.s(.031f),br(.003f,.023f));
                V corner=surface(u,a+.013f,.006f);
                p.tri(root,corner,end,br.yes(.161f)?ma.dim(.647f):verde.dim(br(.553f,.916f)));
            }
        }
        for(int i=0;i<rows;i++){
            float u=lerp(lo,hi,(i+.5f)/rows);
            for(int j=0;j<n;j++){
                float a=tau*(j+.5f*(i%2)+g.s(.174f))/n;
                if(g.yes(.134f))continue;
                float t=u+g.s(.14f)*(hi-lo)/rows;
                float size=r*g(.723f,1.112f);
                mark(p,t,a,size*(hi-lo)*1.062f/rows,PI*size*g(.181f,.561f)/n,ma.dim(g(.521f,1.11f)),.047f*sin(3*a)*size,depth);
            }
        }
    }
};
Mat mix(Mat a,Mat b,float f){return Mat(lerp(a.c,b.c,f),lerp(a.em,b.em,f),a.type);}
void line(Part& p,vector<V> v,float r1,float r2,Mat m,int k=19){
    int n=p.lod?max(4,k/2):k;
    V q=v.front();
    for(int i=0;i<n;i++){
        float a=float(i)/n,b=float(i+1)/n;V r=pathAt(v,b);
        p.tube(q,r,lerp(r1,r2,a),lerp(r1,r2,b),m,p.lod?5:8,false);
        if(i%2==1&&!p.lod)p.ball(r,lerp(r1,r2,b),m,7,4);
        q=r;
    }
}
void ellipsoid(Part& p,V q,V x,V y,V z,Mat m,int n=22){
    Part b(p.lod);b.ball({},1,m,p.lod?max(6,n/2):n,p.lod?max(4,n/3):n*2/3);
    p.append(b,Pose(q,x,y,z));
}
#include "pantera.hpp"

#include "guardia.hpp"

#include "primarias.hpp"

// Curvilinear flight with bank driven by lateral acceleration. The entire
// loop clears the crowns. Time zero is at the steepening descent.
const vector<V> atlas={
    {24,210,498},{98,259,469},{239,328,448},{238,398,346},
    {270,477,336},{271,544,349},{274,625,334},{345,687,315},
    {415,682,296},{453,606,343},{482,506,467},{461,406,541},
    {409,300,624},{319,238,643},{183,205,604},{79,173,552},
    {-24,132,533},{-113,177,507},{-90,225,469},{-41,220,488}
};
V ruta(float t){
    float u=wrap(t/4.332f+5.0f,float(atlas.size()));
    int k=int(u),n=int(atlas.size());
    auto get=[=](int i){return atlas[(k+i+n)%n];};
    return cardinal(get(-1),get(0),get(1),get(2),u-k);
}
float wingbeat(float t){return 2.828f*t+.27f*sinf(1.461f*t)+.371f;}
Pose vuelo(float t,bool relaxed=false){
    V c=ruta(t),v=unit(ruta(t+.162f)-ruta(t-.162f));
    V x=unit(cross(v,Z)),z=cross(x,v);
    V acc=(ruta(t+1.097f)+ruta(t-1.097f)-c*2.f)/sq(1.097f);
    float a=-atan2f(dot(acc,x),12.64f);
    float b=wingbeat(t);
    if(!relaxed){
        float lift=1.f-.615f*smooth(.74f,.99f,sinf(.822f*t));
        c.z-=lift*(.239f*cosf(b-.642f)-.059f*cosf(b*2.f));
        c+=x*(.113f*sinf(b*.47f));
        v=unit(v+Z*(.029f*lift*sinf(b-.44f)));
        x=unit(cross(v,Z));z=cross(x,v);
        a+=.081f*sinf(.814f*t)+.036f*cosf(b*.619f);
    }
    return Pose(c,x*cosf(a)+z*sinf(a),v,z*cosf(a)-x*sinf(a));
}

// Small floral hummingbirds. The wing pattern is shared with the large
// alebrije, at a faster beat with a longer hold at the top of the stroke.
void colibri(Part& p,int variant){
    int l=p.lod;
    Mat a=variant?Mat(0xf82a8d,1.364f,58):Mat(0x25d7ac,1.531,58);
    Mat b=variant?Mat(0x7621bf,.822,58):Mat(0x286ef7,.852,58);
    Mat hot=variant?Mat(0xffda47,2.193f,58):Mat(0xd2fe46,1.891,58);
    Sweep breast{{{0,-3.721,-.211,.119,.091},{0,-2.288,-.148,.44,.37},{0,-1.332,.163,.794,.77},{0,.621,.031,.876,.983},{0,1.296,.223,.722,.79},{0,1.968,.271,.323,.36}}};
    breast.skin(p,[&](float t,float a1){return mix(b,a,smooth(.11,.99,t+.493*sinf(a1)));},18,16);
    if(!l)breast.spots(p,8,19,hot,.37,.89,.964f,579,.018f);
    p.ball({0,1.711,.745},{.884,.921,.877},a,17,13);
    p.tube({0,2.379,.769},{0,4.972,.599},.187,.043,hot,9);
    for(float s:{-1.f,1.f}){
        V eye{s*.622f,2.236f,.831};
        p.ball(eye,.292f,hot);
        p.ball(eye+V{s*.087f,.091f,.02f},.231,tinta);
        p.ball(eye+V{s*.183f,.203f,.151f},.086,Mat(0xffffe8,3.8f,60));
        for(int j=0;j<3;j++){
            V o{s*(.361f+.073f*j),-.812f,.173f},end{s*(.624f+j*.571f),-6.841f+.892f*j,.127f-.211f*j};
            p.tube(o,end,.169f,.084f,j%2?a:b,9);
            p.ball(end,{.16,.44,.149},hot,10,6);
            p.tube({s*(.421f-.132f*j),1.84f,1.261f},{s*(.868f-.367f*j),.581f,1.654f+.191f*j},.211f,.02f,j%2?hot:b,8);
        }
        int k=p.v.size();
        for(int i=0;i<13;i++){
            float r=float(i)/12;
            V o{s*(.148f+3.681f*r),.298f+.481f*r,.234f+.176f*r};
            V tip{s*(1.911f+6.277f*r),-1.878f+2.397f*r,.411f+.261f*sinf(PI*r)};
            V m=lerp(o,tip,.747f);
            p.tube(o,m,.292,.224,i%3?b:a,7);
            p.tube(m,tip,.222,.069,r<.34f?a:hot,7);
            p.ball(tip,.142f,hot,7,5);
        }
        p.tube({s*.189f,.21f,.276f},{s*4.391f,.792f,.43f},.384f,.177f,a,9);
        tag(p,k,27);
    }
}
void bandada(World& w){
    Asset* ave[2];
    for(int i=0;i<2;i++){
        ave[i]=w.model(i?"Colibrí • rosa":"Colibrí • jade",2,[&](Part& p,int){colibri(p,i);});
        ave[i]->mask=0;
    }
    for(int i=0;i<4;i++){
        auto f=ave[i%2];float s=i%2?-1:1;
        w.motion.emplace_back([=](float time){
            float t=time+20.9125f;
            auto path=[=](float u){
                Pose r=vuelo(u,true);V x=unit(cross(r.y,Z));
                float ph=i*3.21f;
                float a=u*.875f+ph;
                float d=s*(8.332f+.829f*cosf(a*2.31f)+1.813f*sinf(a*.643f)+1.117f*(i/2));
                return r.p+x*d+Z*(1.188f+2.78f*cosf(a+.83f)+1.114f*sinf(a*2.66f))+r.y*(1.237f+4.277f*sinf(.611f*u+ph)+4.861f*(i/2));
            };
            V dir=unit(path(t+.022f)-path(t-.022f)),right=unit(cross(dir,Z)),up=cross(right,dir);
            float a=.383f*sinf(t*1.892f+i*2.f),m=.081f-.006f*i;
            V eye=path(t)+Z*(.068f*sinf(11.41f*t+i*2.728f));
            f->move(Pose(eye,(right*cosf(a)+up*sinf(a))*m,dir*m,(up*cosf(a)-right*sinf(a))*m),white,i*.443f,1.23f);
        });
    }
}


void guardian(World& w){
    bandada(w);
    Asset* animal=w.model("Alebrije • Guardiana",3,[](Part& p,int){
        cuerpo(p);cabeza(p);
        for(float s:{-1.f,1.f})alas(p,s);
        Felina::compact(p);
        p.lamp({.391,3.953,2.513},rgb(0xffd687)*.847f,5.841f,2.174);
        p.lamp({-2.77,.642,2.418},rgb(0x57bcfa)*.959f,5.317f,2.1f);
        p.lamp({1.783,1.253,-1.917},rgb(0xe85589)*.383f,5.387f,2.417f);
        p.lamp({-.132,-.341,-1.731},rgb(0xeb415a)*.417f,4.387f,1.983f);
    });
    animal->gates={.221f,.079f,0};animal->mask=0;
    w.motion.push_back([animal](float t){animal->move(vuelo(t+20.9125f));});
}
}
