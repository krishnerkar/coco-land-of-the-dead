// LUZ DE CEMPASÚCHIL — geometry toolkit. World units metres, +Z up, +Y north.
#pragma once
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include <functional>
#include <fstream>
#include <numeric>
#include <array>
#include <chrono>
#include <sstream>
#include <map>
#include <random>
#include <stdexcept>
#include <cstring>
using std::vector; using std::string; using std::min;using std::max;
using U=uint32_t;
constexpr float PI=3.141592653589793238f, tau=2*PI;
float sinf2(float a){return sinf(tau*a);} float cosf2(float a){return cosf(tau*a);}
float rad(float deg){return PI/180*deg;}
float sq(float a){return a*a;}
float sat(float x){return std::clamp(x,0.f,1.f);}
float ease(float x){x=sat(x);return x*x*(3.f-2*x);}
float smooth(float a,float b,float x){return ease((x-a)/(b-a));}
float lerp(float a,float b,float f){return a+(b-a)*f;}
float fract(float a){return a-floorf(a);}
float wrap(float a,float val){return fract(a/val)*val;}
struct V {
    float x=0,y=0,z=0;
    constexpr V(){}
    explicit constexpr V(float q):x(q),y(q),z(q){}
    constexpr V(float a,float b,float c=0):x(a),y(b),z(c){}
    constexpr V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
    constexpr V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
    constexpr V operator-()const{return {-x,-y,-z};}
    constexpr V operator*(V v)const{return {x*v.x,y*v.y,z*v.z};}
    constexpr V operator*(float f)const{return {x*f,y*f,z*f};}
    constexpr V operator/(float f)const{return *this*(1/f);}
    V& operator+=(V v){*this=*this+v;return *this;}
    V& operator-=(V v){*this=*this-v;return *this;}
    V& operator*=(float f){*this=*this*f;return *this;}
    float& operator[](int i){return (&x)[i];}
    float operator[](int i)const{return (&x)[i];}
    V xy()const{return {x,y,0};}
};
constexpr V X{1,0,0}, Y{0,1,0}, Z{0,0,1}, white{1,1,1},zero{};
constexpr V operator*(float f,V a){return a*f;}
V lerp(V a,V b,float t){return a+(b-a)*t;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len2(V a){return dot(a,a);}
float length(V a){return sqrtf(dot(a,a));}
float dist(V a,V b){return length(a-b);}
V unit(V a){return a*(1.f/sqrtf(1e-24f+dot(a,a)));}
V turn(V a,float t){float c=cosf(t),s=sinf(t);return {a.x*c-a.y*s,a.x*s+a.y*c,a.z};}
V polar(float t,float r=1){return {cosf(t)*r,sinf(t)*r,0};}
V vmin(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
V absV(V a){return {fabsf(a.x),fabsf(a.y),fabsf(a.z)};}
float max3(V a){return max(a.x,max(a.y,a.z));}
float min3(V a){return min(a.x,min(a.y,a.z));}
V rgb(U hex){V a{float((hex>>16)&255),float((hex>>8)&255),float(hex&255)};a=a/255;return a*a;}
V hue(V col){return col/max(max3(col),.0001f);}
struct Q {V v; float w=0;Q(V a={},float b=0):v(a),w(b){} Q(float x,float y,float z,float w=0):v(x,y,z),w(w){}};
U hash32(U x){ x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x; }
struct Rng {
    U q;
    Rng(U k=1):q(hash32(k)){}
    U bits(){return hash32(q+=0x9e3779b9);}
    float f(){return (bits()>>8)*0x1p-24f;}
    float operator()(float a=0,float b=1){return lerp(a,b,f());}
    float s(float a=1){return (2*f()-1)*a;}
    bool yes(float p=.5f){return f()<p;}
    int n(int k){return (uint64_t(bits())*k)>>32;}
    int i(int a,int b){return n(b+1-a)+a;}
    template<class T> T pick(std::initializer_list<T> a){return a.begin()[n((int)a.size())];}
    template<class T,size_t N> T pick(const T(&a)[N]){return a[n(N)];}
    V around(float r){return polar(f()*tau,sqrtf(f())*r);}
    V in(float a){return {s(a),s(a),s(a)};}
};
struct Pose {
    V p{},x=X,y=Y,z=Z;
    Pose()=default;
    Pose(V p,float yaw=0,V scale=white):p(p),x(polar(yaw)*scale.x),y(cross(Z,polar(yaw))*scale.y),z(Z*scale.z){}
    Pose(V p,V x,V y,V z):p(p),x(x),y(y),z(z){}
    V dir(V v)const{return x*v.x+y*v.y+z*v.z;}
    V operator()(V v)const{return p+dir(v);}
    Pose operator*(const Pose& q)const{return {(*this)(q.p),dir(q.x),dir(q.y),dir(q.z)};}
    float radius()const{return sqrtf(max(len2(x),max(len2(y),len2(z))));}
};
struct Range {
    V lo{1e9},hi{-1e9};
    void add(V p){lo=vmin(lo,p);hi=vmax(hi,p);}
    V center()const{return (lo+hi)*.5f;}
    float r()const{return length(hi-lo)*.5f;}
};
struct Time {
    std::chrono::steady_clock::time_point start=std::chrono::steady_clock::now();
    double t()const{return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();}
    void log(const char *name){fprintf(stderr,"%s %.3fs\n",name,t());}
};
enum Kind:U { Plaster=0, Metal=1, Stone=2, Tile=3, Glass=4, Wood=5, Gold=6, Leaf=7, Cloth=8, Water=9, Petals=10, Fallout=11, Paper=12, Brick=13, Marigold=14, Walker=15, Banner=16, Pattern=17, Cobble=18, Canopy=19, Silhouette=20, Opal=21, Enamel=25 };
struct Mat{
    V c;float em=0;U type=0;
    Mat(U color=0xeec996,float e=0,U t=Plaster):c(rgb(color)),em(e),type(t){}
    Mat(V color,float e=0,U t=Plaster):c(color),em(e),type(t){}
    Mat dim(float f)const{return Mat(c*f,em,type);}
    Mat lit(float f)const{return Mat(c,f,type);}
    Mat tint(V a)const{return Mat(c*a,em,type);}
};
inline U normpack(V n){auto b=[](float x)->U{return U(int(x*511.f+(x>=0?.5f:-.5f)))&1023;};return b(n.x)|(b(n.y)<<10)|(b(n.z)<<20);}
inline V normunpack(U x){return {float(int(x<<22)>>22)/511,float(int(x<<12)>>22)/511,float(int(x<<2)>>22)/511};}
using F16=_Float16;
struct Vert{
    V p;U norm;
    F16 c[4];U type;F16 u,v;
    Vert(V a,V b,Mat m,float s=0,float t=0):p(a),norm(normpack(b)),c{F16(m.c.x),F16(m.c.y),F16(m.c.z),F16(m.em)},type(m.type),u(s),v(t){}
};
static_assert(sizeof(Vert)==32);
struct Dot { V p;float r;F16 c[4];Dot(V a,float b,V c,float kind):p(a),r(b),c{F16(c.x),F16(c.y),F16(c.z),F16(kind)}{}};
static_assert(sizeof(Dot)==24);
struct Light {Q center,flux;}; // location, radius, peak colour, falloff parameter
struct Block {Pose at;V half;V c;};
struct Part{
    vector<Vert> v;
    vector<U> i;
    vector<Dot> stars;
    vector<Light> lamps;
    vector<Block> solid;
    Range bounds;
    U offset=0,start=0,pointOff=0;
    bool glass=false;
    int lod; // 0 full, 1 architectural, 2 district, 3 skyline
    Part(int l=0):lod(l){}
    void bulb(V p,float radius,V c,float gain=1,float shape=0){stars.emplace_back(p,radius,c*gain,shape);}
    void lamp(V p,V c,float range,float core=1){lamps.push_back({{p,range},{c,1/sq(core)}});}
    void block(V p,V dims,V col,float a=0){solid.push_back({Pose(p,a),dims*.5f,col});}
    void index(U a,U b,U c){i.push_back(a);i.push_back(b);i.push_back(c);}
    void four(U a,U b,U c,U d){index(a,b,c);index(a,c,d);}
    void tri(V a,V b,V c,Mat m){V n=unit(cross(b-a,c-a));U k=v.size();v.emplace_back(a,n,m);v.emplace_back(b,n,m,1,0);v.emplace_back(c,n,m,0,1);index(k,k+1,k+2);}
    void quad(V a,V b,V c,V d,Mat m,V n={}){if(len2(n)<.001f)n=unit(cross(b-a,d-a));
        U k=v.size(); v.emplace_back(a,n,m);v.emplace_back(b,n,m,1,0);v.emplace_back(c,n,m,1,1);v.emplace_back(d,n,m,0,1);four(k,k+1,k+2,k+3);
    }
    void plane(V p,V dx,V dy,Mat m){
        dx*=.5f;dy*=.5f;quad(p-dx-dy,p+dx-dy,p+dx+dy,p-dx+dy,m);
    }
    void prism(V p,V x,V y,V z,Mat m,int mask=63){
        x*=.5f;y*=.5f;z*=.5f;
        V A=p-x-y-z,B=p+x-y-z,C=p+x+y-z,D=p-x+y-z;
        V E=p-x-y+z,F=p+x-y+z,G=p+x+y+z,H=p-x+y+z;
        if(mask&1)quad(A,B,F,E,m);
        if(mask&2)quad(B,C,G,F,m);
        if(mask&4)quad(C,D,H,G,m);
        if(mask&8)quad(D,A,E,H,m);
        if(mask&16)quad(E,F,G,H,m);
        if(mask&32)quad(D,C,B,A,m);
    }
    void box(V p,V d,Mat m,float rot=0,int mask=63){V x=polar(rot);prism(p,x*d.x,cross(Z,x)*d.y,Z*d.z,m,mask);}
    void beam(V a,V b,float w,float h,Mat m,V up=Z,int mask=63){
        V t=b-a;V v=cross(up,t);if(len2(v)<1e-8f)v=cross(Y,t);
        v=unit(v);V u=unit(cross(t,v)); prism((a+b)*.5f,t,w*v,h*u,m,mask);
    }
    void beam(V a,V b,float w,Mat m){beam(a,b,w,w,m);}
    void tube(V a,V b,float r1,float r2,Mat m,int n=10,bool caps=true,bool sm=true,float spin=0){
        V u=unit(b-a);if(len2(u)<.2f)return;V x=unit(cross(fabsf(u.y)>.98f?X:Y,u)),y=cross(u,x);
        V norm=u*((r1-r2)/max(.00001f,dist(a,b))); U k=v.size();
        if(sm){
            for(int j=0;j<n;j++){float t=tau*j/n+spin;V q=x*cosf(t)+y*sinf(t);V nor=unit(q+norm);
                v.emplace_back(a+r1*q,nor,m,float(j)/n,0);v.emplace_back(b+r2*q,nor,m,float(j)/n,1);}
            for(int j=0;j<n;j++){U l=k+2*j,r=k+2*((j+1)%n);four(l,r,r+1,l+1);}
        }
        if(!sm||caps){
            V prev=x*cosf(spin)+y*sinf(spin);
            for(int j=1;j<=n;j++){float t=tau*j/n+spin;V q=x*cosf(t)+y*sinf(t);
                if(!sm)quad(a+prev*r1,a+q*r1,b+q*r2,b+prev*r2,m);
                if(caps){if(r1>.0001f)tri(a,a+q*r1,a+prev*r1,m);if(r2>.0001f)tri(b,b+prev*r2,b+q*r2,m);}
                prev=q;}
        }
    }
    void rod(V a,V b,float r,Mat m,int n=6){tube(a,b,r,r,m,n,false);}
    void cyl(V p,float r,float h,Mat m,int n=12){tube(p-Z*(h*.5f),p+Z*(h*.5f),r,r,m,n);}
    void revolve(V p,vector<std::pair<float,float>> profile,Mat m,int n,bool smoothRings=true,float angle=0){
        for(int j=1;j<int(profile.size());j++){
            auto [r0,z0]=profile[j-1];auto [r1,z1]=profile[j];U k=v.size();
            for(int i=0;i<n;i++){V d=polar(angle+tau*i/n);V nn=unit(d*(z1-z0)-Z*(r1-r0));
                V a=p+Z*z0+d*r0,b=p+Z*z1+d*r1;
                if(smoothRings){v.emplace_back(a,nn,m,float(i)/n,z0);v.emplace_back(b,nn,m,float(i)/n,z1);}
                else {V e=polar(angle+tau*(i+1)/n);quad(a,p+Z*z0+e*r0,p+Z*z1+e*r1,b,m,unit((e+d)*(.5f*(z1-z0))-Z*(r1-r0)));}
            }
            if(smoothRings)for(int i=0;i<n;i++){U l=k+i*2,r=k+2*((i+1)%n);four(l,r,r+1,l+1);}
        }
    }
    void ball(V p,V r,Mat m,int n=10,int seg=6,float low=-PI/2,float high=PI/2){
        U k=v.size();
        for(int j=0;j<=seg;j++){float a=lerp(low,high,float(j)/seg);
            for(int l=0;l<n;l++){V q=polar(tau*l/n,cosf(a))+Z*sinf(a);
                V no=unit(q*V{1/r.x,1/r.y,1/r.z}); v.emplace_back(p+q*r,no,m,float(l)/n,float(j)/seg);
                if(j>0){U A=k+(j-1)*n+l,B=k+(j-1)*n+(l+1)%n;four(A,B,B+n,A+n);}
            }}
    }
    void ball(V p,float r,Mat m,int n=10,int seg=6){ball(p,V(r),m,n,seg);}
    template<class F>void path(F f,int n,float r,Mat m,int sides=5){
        V a=f(0);for(int i=1;i<=n;i++){V b=f(float(i)/n);rod(a,b,r,m,sides);a=b;}
    }
    void ring(V c,V x,V y,float r,Mat m,int n=18,int sides=5,float a=0,float b=tau){
        path([&](float f){float t=lerp(a,b,f);return c+x*cosf(t)+y*sinf(t);},n,r,m,sides);
    }
    void append(Part& part,Pose t){
        U k=v.size();for(auto a:part.v){a.p=t(a.p);a.norm=normpack(unit(t.dir(normunpack(a.norm))));v.push_back(a);}
        for(auto a:part.i)i.push_back(k+a);
        for(auto a:part.stars){a.p=t(a.p);stars.push_back(a);}
        for(auto a:part.lamps){a.center.v=t(a.center.v);lamps.push_back(a);}
        for(auto a:part.solid){a.at=t*a.at;solid.push_back(a);}
    }
    void finish(){
        for(auto& a:v)bounds.add(a.p);for(auto& a:stars)bounds.add(a.p);
        if(v.empty()&&stars.empty())bounds.add({});
    }
};
struct Instance {
    Q x,y,z,p,tint;
    Instance(Pose m={},V color=white,float seed=0,float bright=1):x(m.x,1/max(1e-9f,len2(m.x))),y(m.y,1/max(1e-9f,len2(m.y))),z(m.z,1/max(1e-9f,len2(m.z))),p(m.p,seed),tint(color,bright){}
    Pose pose()const{return {p.v,x.v,y.v,z.v};}
};
static_assert(sizeof(Instance)==80);
struct Asset{
    string name;
    U mask=1;bool dynamicTrace=true;
    vector<Part> parts;
    vector<Instance> fixed,animated;
    V center;float radius=0,weight=1;
    std::array<float,3> gates{.105f,.036f,.012f}; // ratio sphere diameter to frame
    void add(Pose p,V c=white,float seed=0,float bright=1){fixed.emplace_back(p,c,seed,bright);}
    void move(Pose p,V c=white,float seed=0,float bright=1){animated.emplace_back(p,c,seed,bright);}
    void finish(){
        Range bounds;
        for(auto& a:parts){a.finish();bounds.add(a.bounds.lo);bounds.add(a.bounds.hi);}
        radius=bounds.r();center=bounds.center();
    }
    void reset(){animated.clear();}
};
struct Cloud{Q pos,col;};
struct Camera {
    V eye,target;float fov=74,bank=0,focus=0,aperture=0,exp=1,haze=1,bloom=1,fade=1;
    Camera(V eye={},V target=Y,float fov=74,float bank=0,float focus=0,float aperture=0,float e=1,float haze=1):eye(eye),target(target),fov(fov),bank(bank),focus(focus),aperture(aperture),exp(e),haze(haze){}
};
struct World{
    std::deque<Asset> assets;
    vector<Light> lights;
    vector<Light> flashes;
    vector<Block> blocks;
    vector<Cloud> mist;
    vector<std::function<void(float)>> motion;
    template<class F> Asset* model(string name,int tiers,F make){
        Asset& a=assets.emplace_back();a.name=name;
        for(int l=0;l<tiers;l++){Part& p=a.parts.emplace_back(l);make(p,l);}
        a.finish();return &a;
    }
    template<class F> Asset* build(string name,F make){Asset* a=model(name,1,[&](Part& m,int){make(m);});a->add({});return a;}
    void glow(V p,V c,float r,V stretch=white){mist.push_back({{p,r},{c,stretch.z}});}
    void light(V p,V c,float range,float core=1){lights.push_back({{p,range},{c,1/sq(core)}});}
    void bake(){
        long total=0,dots=0,ins=0,v=0;
        for(auto& a:assets){
            Part& root=a.parts[0];ins+=a.fixed.size(); total+=root.i.size()/3*a.fixed.size();dots+=root.stars.size()*a.fixed.size();
            for(auto& m:a.parts)v+=m.v.size();
            if(root.lamps.empty()&&root.solid.empty())continue;
            for(auto& it:a.fixed){
                Pose t=it.pose();float size=t.radius();
                for(auto l:root.lamps){l.center.v=t(l.center.v);l.center.w*=size;l.flux.v=l.flux.v*it.tint.w;l.flux.w/=sq(size);lights.push_back(l);}
                for(auto b:root.solid){b.at=t*b.at;b.c=b.c*it.tint.v;blocks.push_back(b);}
            }
        }
        fprintf(stderr,"%lu assets, %ld instances, %.2fM unique vertices, %.1fM full triangles, %ld bulbs, %lu lights, %lu solids, %lu haze sources\n",assets.size(),ins,v/1e6,total/1e6,dots,lights.size(),blocks.size(),mist.size());
    }
    void animate(float time){flashes.clear();for(auto& a:assets)a.reset();for(auto& x:motion)x(time);}
};
