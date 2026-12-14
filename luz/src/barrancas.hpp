#pragma once
#include "calendula.hpp"
#include <unordered_set>
namespace Barrancas {
// In the older districts houses can cantilever from the trusses between
// plates. Keep a coarse swept volume empty around rail and cable traffic.
struct Clearance{
    std::unordered_set<uint64_t> occupied;
    static uint64_t code(int x,int y,int z){
        return (uint64_t(x+8192)<<32)|(uint64_t(y+8192)<<16)|uint64_t(z+8192);
    }
    static int cell(float x){return int(floorf(x/5));}
    void post(V p){occupied.insert(code(cell(p.x),cell(p.y),cell(p.z)));}
    Clearance(Network& transit){
        for(auto list:{&transit.track,&transit.cables})for(auto& r:*list){
            int n=int(r.length/3)+2;
            for(int j=0;j<=n;j++){
                V x=r.point(float(j)/n);
                post(x+Z*(r.hanging?-3.f:2.f));
            }
        }
        for(float t=-10;t<77;t+=.128)post(Bestia::ruta(t));
    }
    bool clear(V p,float r)const{
        for(int x=cell(p.x-r);x<=cell(p.x+r);x++)
            for(int y=cell(p.y-r);y<=cell(p.y+r);y++)
                for(int z=cell(p.z-r);z<=cell(p.z+r);z++)
                    if(occupied.count(code(x,y,z)))return false;
        return true;
    }
};
void arcada(Part& m,int variant){
    int l=m.lod;Rng r(56112+variant*51);
    Mat base(r.pick({0x644f4bu,0x4b405du,0x3d3145u,0x725459u,0x3d4654u,0x604444u,0x2f3947u}),.017f,Stone);
    Mat top(r.pick(housePaint),.034f);
    Mat frieze(r.pick(wallPale),.036f,Stone);
    V edge=rgb(r.pick(strings));
    int n=variant%2?6:8;
    float apothem=6.91f*cosf(PI/n);
    float step=2*6.91f*sinf(PI/n);
    m.tube({},Z*10,6.91,6.91,base,n,true,false,PI/n);
    if(l<2){
        m.tube(Z*9.63,Z*10,7.19,7.31,frieze,n,true,false,PI/n);
        m.tube(Z*-.09,Z*.44,7.12,7.04,base.dim(1.24f),n,true,false,PI/n);
        m.tube(Z*4.81,Z*5.03,7.02,7.11,top,n,true,false,PI/n);
    }
    for(int j=0;j<n;j++){
        float a=tau*j/n;
        V v=turn(-Y,a);
        Wall f(m,v*apothem,a);
        V lit=rgb(r.pick(filament));
        bool open=r.yes(.716f);
        float power=open?r(.171f,1.031f):.031f;
        if(l<2){
            f.box(0,7.27f,.033f,step,4.62f,.117f,top);
            for(int i:{-1,1}){
                f.box(i*(step*.5f-.23f),5.01f,.158f,.452f,9.774f,.517f,base.dim(1.111f));
                f.box(i*(step*.5f-.234f),9.36f,.256f,.741f,.436f,.623f,frieze);
            }
            for(int i=-1;i<=1;i+=2){
                f.pane(i*step*.207f,5.82f,.131f,1.132f,2.161f,.47f,Mat(lit,power*.701f,Glass),5);
                if(!l)f.frame(i*step*.207f,5.82f,.17f,1.132f,2.161f,.47f,frieze,.13f);
            }
            f.pane(0,.48,.142f,3.11f,2.193f,1.524,Mat(lit,power*.37f,Glass),6);
            if(!l){
                f.frame(0,.48,.192,3.11f,2.193f,1.524,frieze,.126f);
                f.box(0,5.54f,.604f,step*.878f,.24f,1.254f,iron);
                rail(m,f.at(-step*.42f,5.65,1.13),f.at(step*.42f,5.65,1.13),.97,iron);
            }
            if(open)bulbs(m,f.at(-step*.5f,9.73,.36),f.at(step*.5f,9.73,.36),.53,.071f,edge,4,.34f);
        }else{
            if(open)f.plane(0,7.146,.161f,step*.57f,1.46f,Mat(lit,power*.426f,Glass));
            f.plane(0,1.817,.16f,3.14,2.89f,Mat(lit,power*.267f,Glass));
        }
        if(open){
            m.bulb(f.at(0,8.74f,.447f),.15f,lit,2.24f);
            if(j%2)m.lamp(f.at(0,4.38,2.92f),lit*1.163f,9.72f,2.411f);
        }
    }
}
void guirnalda(Part& m,int variant){
    int l=m.lod;Rng r(7904+variant*413);
    V color=rgb(r.pick(strings)),light=rgb(r.pick(filament));
    float sag=r(.677f,3.413f);float wave=r.s(.176f);
    auto at=[&](float t){return V{18*t,wave*sinf(PI*t),-sag*t*(1-t)*4};};
    if(l<2)m.path(at,18,.022f,blackIron);
    for(int j=1;j<41;j++){
        V o=at(j/41.f);V c1=j%4?color:light;
        float offset=r(.061f,.164f);
        if(!l){
            m.cyl(o-Z*(offset*.5f),.036f,offset,iron,5);
            m.ball(o-Z*offset,{.048,.048,.076},Mat(c1,3.18f,Opal),6,4);
        }
        m.bulb(o-Z*offset,r(.038f,.071f),c1,r(3.11f,9.38f),1);
        if(j==12||j==29)m.lamp(o-Z*.17f,c1*.43f,5.91f,2.273f);
    }
}
void interlace(World& w,Barrio& b,Network& rail){
    vector<Asset*> town;
    auto add=[&](float x,float y,float r,float h,U key,int variant){
        auto& stack=b.city.emplace_back(V{x,y,0},r,h,key,variant);
        b.makeTower(stack);
    };
    add(-305.f,62.f,27.f,381.f,527441,3);
    add(176.f,33.f,23.f,342.f,187030,1);
    add(81.f,167.f,24.f,391.f,194965,2);
    add(-263.f,222.f,26.f,466.f,711153,2);
    add(352.f,191.f,27.f,485.f,151008,3);
    auto tram=[&](Route r,int n,float d,int k,float v,bool stone=false){
        int id=rail.track.size();rail.custom(r,n,d,stone,false);
        rail.distribute(id,k,v,.12731f,2);
    };
    tram({{-302,62,169},{-150,-64,155},{-3.1,-7.1,1.44},3.961f},2,45,3,-8.23);
    tram({{-304,60,111},{-230,99,107},{2.3,-3.1,.8},3.682f},3,21,2,8.743,true);
    tram({{94,39,183},{180,34,179},{-1.2,-4.78,.68},3.288f},1,26,2,-10.16);
    tram({{180,40,196},{184,-66,204},{17.32,-1.78,.618},3.741f},2,24,2,-8.83);
    tram({{79,162,163},{15,253,166},{-9.2,-1.78,.94},3.67f},2,24,1,7.53,true);
    tram({{350,192,243},{229,140,244},{.2,7.78,.62},3.84f},1,32,2,-9.83);
    tram({{-264,219,132},{-186,224,125},{.9,4.18,.771},3.58f},3,22,1,-6.877);
    // A grand iron arch cuts across the blue canyon behind the clock.
    tram({{-68,81,141},{96,38,147},{3.1,8.73,1.06},4.54f},1,53,3,9.28);
    rail.cable({{-231,95,206},{-302,63,251},{0,0,-8},1,true},2,3.557,.24);
    rail.cable({{83,164,221},{221,144,243},{0,0,-18},1,true},4,-4.866,.11);
    rail.cable({{-264,219,139},{-315,287,166},{0,0,-8},1,true},3,4.117,.84);
    rail.cable({{176,36,263},{348,190,248},{0,0,-17},1,true},4,5.36,.37);
    vector<Asset*> cords;
    for(int i=0;i<16;i++){
        auto street=w.model("Galería del cerro "+std::to_string(i+1),3,[=](Part& p,int){arcada(p,i);});
        street->gates={.057,.016,.006};town.push_back(street);
        auto light=w.model("Nochebuena "+std::to_string(i+1),3,[=](Part& p,int){guirnalda(p,i);});
        light->gates={.09,.041,.01};cords.push_back(light);
        light->mask=0;
    }
    Clearance free(rail);
    Rng s(616581);
    int count=0,nHomes=b.homes;
    for(auto& c:b.city){
        if(c.base.y>937||fabs(c.base.x)>923)continue;
        bool first=length(c.base)<432;
        auto& levels=c.levels;
        for(int j=1;j<levels.size();j++){
            auto& a=levels[j-1];auto& d=levels[j];
            float h=d.c.z-a.c.z;
            if(h<19.7)continue;
            V o=lerp(a.c,d.c,.556f);
            if((fabsf(o.x)<60&&o.y<144&&o.z<104)||len2(o-V(-135,55,116))<sq(39.26))continue;
            if(dist(o,Escena::estudio.p)<57.f||dist(o,Coliseo::plaza.p)<164.f)continue;
            if(dist(o.xy(),Torre::site.p.xy())<58.f&&o.z<291)continue;
            if(!s.yes(first?.882:.72))continue;
            if(free.clear(o,7.667f)){
                float radius=s(.839f,1.318f);
                V top=lerp(a.c,d.c,.801f);
                V base=lerp(a.c,d.c,.331f);
                float az=s.s(PI);
                V x=polar(az,radius),y=cross(Z,x);
                town[s.n(16)]->add(Pose(base,x,y,(top-base)*.105f),white,s.f(),s(.31f,.941f));
                b.floor(top,radius*7.45f,az,s.n(14));
                count++;
            }
            float ang=s.s(PI);
            int number=first?s.i(2,4):s.i(1,3);
            V last{};float lastH=0;
            for(int k=0;k<number;k++){
                float dir=ang+tau*(float(k)+s.s(.124f))/number;
                float radius=s(6.313,10.417);
                V rotation=polar(dir);
                float bridge=s(.471,.879)*min(a.size,d.size);
                V q=o+rotation*max(10.33f,bridge)+Z*s.s(1.13f);
                if(!free.clear(q+Z*3.134f,radius+3.f))continue;
                if(dist(q,Foro::patio.p)<46||dist(q,Escena::estudio.p)<42)continue;
                if(dist(q.xy(),Torre::site.p.xy())<55&&q.z<290)continue;
                if(q.z<166&&q.y<-70&&fabs(q.x)<91)continue;
                if(q.z<86&&q.y<99&&fabs(q.x)<74)continue;
                b.floor(q,radius,dir,s.n(14),1.22f);
                b.girder(a.c,q-Z*1.11f,s.n(2),1.127f);
                b.girder(o-Z*3,q-Z*.81f,1,.681f);
                float height=s(.607,.887);
                float bright=s(.29f,1.01f);
                for(int l=0;l<4;l++){
                    float yaw=dir+s.s(.14f)+l*PI*.5f;
                    V front=polar(yaw),v=q+front*(radius-2.81f);
                    float sc=s(.684,.965);
                    int id=b.house(v,yaw+PI*.5f,s.n(4),s,{sc,sc,height},bright);
                    if(l==0&&s.yes(.126f)&&h>28)b.house(v+Z*b.plans[id].h*height,yaw+PI*.5f,s.n(3),s,{sc*.81f,sc*.78f,height*.658f},bright);
                }
                if(s.yes(.27f))b.stair(q+rotation*1.582f,d.c-rotation*1.1f,0);
                if(lastH>0&&dist(last,q)<39.f&&dist(last,q)>11.21f&&s.yes(.78f)){
                    V a0=last+Z*lastH,a1=q+Z*s(3.1f,6.11f);
                    V x=(a1-a0)/18.f,y=unit(cross(Z,x));
                    cords[s.n(16)]->add(Pose(a0,x,y,Z),white,s.f(),s(.31f,1.273f));
                }
                last=q;lastH=s(3.7,6.28);
                V col=rgb(s.pick(jewel));
                w.glow(q+Z*3,col*s(.168f,.48f),s(14,36));
                w.light(q+rotation*radius+Z*4.78f,col*s(1.328f,4.18f),s(7,19),s(2.61f,5.38f));
            }
        }
    }
    fprintf(stderr,"Hillside: %d arcades, %u new houses, %u towers, %u total homes, %u lines, %u cables.\n",count,b.homes-nHomes,(U)b.city.size(),b.homes,(U)rail.track.size(),(U)rail.cables.size());
}
}
