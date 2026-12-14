#pragma once
#include "terraces.hpp"
struct Route{
    V a,b,bow;
    float length=0,width=4;
    bool hanging=false;
    Route()=default;
    Route(V a,V b,V bow={},float width=4,bool hanging=false):a(a),b(b),bow(bow),width(width),hanging(hanging){
        for(int i=1;i<=32;i++)length+=dist(point(float(i-1)/32),point(float(i)/32));
    }
    V point(float t)const{return lerp(a,b,t)+bow*(4*t*(1-t));}
    V tangent(float t)const{return unit(b-a+bow*(4-8*t));}
    V side(float t)const{return unit(cross(Z,tangent(t)));}
    V at(float t,float y=0,float z=0)const{return point(t)+side(t)*y+Z*z;}
    Pose matrix(float t,float lane=0,float z=0,float direction=1)const{
        V s=side(t)*direction;V f=hanging?cross(s,Z):tangent(t)*direction;return Pose(at(t,lane,z),f,s,cross(f,s));
    }
};
const Mat viaduct(0x322b41,0,Metal),crimsonIron(0x753347,0,Metal),rust(0x6b4534,0,Metal),railMetal(0x998993,0,Metal);
void bridgeDeck(Part& m,const Route& way,int span,bool stone=false,float trackGap=.85f){
    int l=m.lod;
    float w=way.width,bow=length(way.bow),len=way.length;
    int count=max(span*2,int(len/(l==0?2.45f:l==1?7.8f:18.f)));
    if(bow<.01)count=1;
    for(int j=0;j<count;j++){
        float a=float(j)/count,b=float(j+1)/count;
        V c=way.point(a),d=way.point(b),u=way.side(a)*(.5f*w),v=way.side(b)*(.5f*w);
        V h=Z*(stone?1.38f:.68f);
        m.quad(c-u,d-v,d+v,c+u,stone?sandstone:iron);
        m.quad(c+u-h,d+v-h,d-v-h,c-u-h,stone?plinth:viaduct);
        for(float sign:{-1.f,1.f}){
            V a0=c+u*sign,b0=d+v*sign;
            m.quad(a0,b0,b0-h,a0-h,stone?Mat(0x926a58,0,Stone):rust);
            if(l<=1){
                m.beam(a0-h,b0-h,.22,.205,stone?sandstone:bronze);
                m.beam(a0+Z*.027f,b0+Z*.027f,.19,.16,stone?shell:bronze);
                if(l==0)m.beam(a0-.47f*h,b0-.47f*h,.19f,.13f,viaduct);
                if(!stone){
                    V r=c+way.side(a)*(trackGap*sign),s=d+way.side(b)*(trackGap*sign);
                    m.beam(r+Z*.135f,s+Z*.135f,.147f,.173f,railMetal);
                    if(!l)m.beam(r+Z*.25f,s+Z*.25f,.108f,.065f,{0xffcc95,.32,Gold});
                }
            }
        }
    }
    int rails=max(1,int(len/.84f));int lights=max(1,int(len/(stone?3.67f:4.33f)));
    if(!l&&!stone)for(int i=0;i<rails;i++){float t=(i+.53f)/rails;m.beam(way.at(t,-w*.36f,.062f),way.at(t,w*.36f,.062f),.215f,.119f,darkWood);}
    for(float side:{-1.f,1.f}){
        for(int i=0;i<lights;i++){
            float t=(i+.5f)/lights;V p=way.at(t,side*w*.47f,.18f);
            bool major=i%4==1;
            V col=rgb(major?0xffdaa3:0xffac55);
            m.bulb(p,major?.132f:.093f,col,major?11:6);
            if(major||!l)m.lamp(p+Z*.38f,col*(major?1.63f:.68f),6.6f,1.08f);
            if(!l)m.cyl(p-Z*.1f,.098f,.24f,bronze,6);
        }
    }
}
void viaductArch(Part& m,const Route& line,float ta,float tb,float drop,int sections,bool stone=false){
    int l=m.lod;float half=line.width*.5f;
    float span=(tb-ta)*line.length;
    float margin=stone?1.25f:1.95f;
    Mat ribs=stone?Mat(0x805d52,0,Stone):viaduct;
    Mat trim=stone?sandstone:rust;
    const float inner=half*(stone?.99f:.84f);
    auto curve=[&](float u,float side,float y=0.f){float t=lerp(ta,tb,u);return line.at(t,side,y-margin-drop*(1.f-sqrtf(max(0.f,4*u*(1-u)))));};
    int n=l==0?max(32,int(span*.50f)):l==1?20:10;
    float beam=std::clamp(span*.0101f,.29f,1.18f);
    for(int j=0;j<n;j++){
        float u=.5f-.5f*cosf(PI*j/n),v=.5f-.5f*cosf(PI*(j+1)/n);
        for(float sign:{-1.f,1.f}){
            float s=inner*sign;
            V a=curve(u,s),b=curve(v,s);
            m.beam(a,b,beam*.71f,beam,ribs);
            if(stone){
                V high=line.at(lerp(ta,tb,u),s,-.92f),high2=line.at(lerp(ta,tb,v),s,-.92f);
                m.quad(a,b,high2,high,ribs);
                m.quad(a,curve(u,-s),curve(v,-s),b,ribs);
                if(l<2)m.beam(a,b,beam*1.23f,.56f,trim);
                if(!l)m.beam(a+Z*.46f,b+Z*.46f,beam*1.29f,.14f,shell);
            }else if(l<2){
                float ribH=.98f+span*.0102f;
                V a2=a+Z*ribH,b2=b+Z*ribH;
                m.beam(a2,b2,beam*.52f,beam*.51f,viaduct);
                m.beam(a,b2,beam*.22f,trim);if(l==0){m.beam(b,a2,beam*.19f,iron);m.beam(a,a2,beam*.22f,rust);}
                if(j%3==0)m.beam(a,curve(u,-s),.27f,.33f,iron);
                if(!l){m.beam(a-Z*(beam*.5f),b-Z*(beam*.5f),beam*.81f,.079f,bronze);
                   m.bulb(a-line.side(lerp(ta,tb,u))*-.41f*sign,.043f,rgb(0xf18649),2);}
            }
        }
    }
    if(!stone&&sections){
        for(int k=0;k<=sections;k++){
            float u=float(k)/sections;
            for(float sign:{-1.f,1.f}){
                V foot=curve(u,inner*sign);
                V top=line.at(lerp(ta,tb,u),inner*sign,-.53f);
                m.beam(foot,top,.48f,.53f,ribs);
                if(l<2){
                    m.beam(foot+line.tangent(lerp(ta,tb,u))*.44f,top+line.tangent(lerp(ta,tb,u))*.44f,.17f,ribs);
                    if(l==0)for(float z=1.f;z<top.z-foot.z;z+=2.3f)m.box(foot+Z*z,{.72,.62,.17},rust);
                }
            }
        }
        if(l<2)for(int k=0;k<sections;k++){
            float height=min(drop*.39f,(span/sections)*.49f);
            int n=l==0?12:6;
            for(float sign:{-1.f,1.f}){
                auto at=[&](float a){
                    float u=(k+.5f-.5f*cosf(PI*a))/sections;
                    float y=height*(1.-sinf(a*PI))+.9f;
                    return line.at(lerp(ta,tb,u),inner*sign,-min(y,drop*(1.f-sqrtf(4*u*(1-u)))+margin*.61f));
                };
                for(int i=0;i<n;i++){
                    V a=at(float(i)/n),b=at(float(i+1)/n);
                    m.beam(a,b,.28f,.36f,ribs);
                    if(!l){
                        m.beam(a+Z*.63,b+Z*.63,.15f,trim);m.beam(a,b+Z*.63,.094f,viaduct);
                        if(i%2==0)m.beam(a,a+Z*.63,.095f,viaduct);
                    }
                }
            }
        }
    }
}
void girderLeg(Part& p,V pos,V f,float height,float w,bool stone=false){
    int l=p.lod;V right=unit(f.xy()),side=cross(Z,right);
    V low=pos-Z*height;
    if(stone){
        p.prism(pos-Z*(height*.5f),right*3.24f,side*w,Z*height,Mat(0x795251,0,Stone));
        if(l<2)for(float z:{0.f,.24f,.88f,1.f})p.prism(low+Z*(height*z),right*3.85f,side*(w+1.16f),Z*.71f,sandstone);
        return;
    }
    for(float i:{-1.f,1.f})for(float j:{-1.f,1.f}){
        V v=right*.95f*i+side*w*.39f*j;
        V a=low+v*1.37f,b=pos+v;
        p.beam(a,b,.51f,iron);
        if(l<2){
            V other=right*.95f*i-side*w*.39f*j;
            V c=low+other*1.37f,d=pos+other;
            int levels=max(1,int(height/4.75));
            for(int k=0;k<levels;k++){
                float f=float(k)/levels,t=float(k+1)/levels;
                V foot=lerp(a,b,f),heel=lerp(c,d,f);
                p.beam(foot,lerp(c,d,t),.139f,viaduct);
                if(j<0)p.beam(foot,heel,.214f,rust);
                if(l==0&&i>0){
                    V opp=-right*.95f*i+side*w*.39f*j;
                    p.beam(foot,lerp(low+opp*1.37f,pos+opp,t),.133f,iron);
                }
            }
            p.beam(a+v*.14f,b+v*.14f,.106f,bronze);
        }
    }
    if(l<2){
        int n=max(1,int(height/8));
        for(int k=0;k<=n;k++){
            V at=lerp(low,pos,k/float(n));p.prism(at,right*3.13f,side*(w+.53f),Z*.48f,iron);
            if(l==0)p.prism(at+Z*.21f,right*3.31f,side*(w+.66f),Z*.13f,bronze);
        }
    }
}
void buildViaduct(Part& p,const Route& r,int spans,float depth,bool stone,bool nested){
    bridgeDeck(p,r,spans,stone);
    if(!nested){
        for(int j=0;j<spans;j++)viaductArch(p,r,float(j)/spans,float(j+1)/spans,depth,4,stone);
        for(int j=1;j<spans;j++){
            float t=float(j)/spans;
            girderLeg(p,r.point(t),r.tangent(t),max(1.f,r.point(t).z+16.f),r.width,stone);
        }
    }else{
        // The principal arch carries a row of smaller spandrel arches.
        const int n=8;
        for(int i=0;i<n;i++){
            float l=i/float(n),h=(i+1)/float(n);
            viaductArch(p,r,l,h,10.02f,0,false);
        }
        float apex=12.86f;
        Route mainSpan(r.at(.25f,0,-apex),r.at(.75f,0,-apex),r.bow*.25f,r.width);
        viaductArch(p,mainSpan,0,1,depth,0,false);
        for(int i=1;i<n;i++){
            float u=i/float(n);
            float d=depth+apex+2;
            if(i==2||i==6){
                girderLeg(p,r.point(u),r.tangent(u),d+2.5f,r.width,false);
                continue;
            }
            if(i==1||i==7)d=24.f;else d=apex+1.68f+depth*(1.f-sqrtf(1.f-sq(4.f*(u-.5f))));
            girderLeg(p,r.point(u),r.tangent(u),d,r.width*.91f,false);
        }
        for(int i=0;i<2;i++){
            float a=i?.75f:0.f, b=a+.25f;
            Route side(r.at(a,0,-apex),r.at(b,0,-apex),r.bow*.0625f,r.width);
            viaductArch(p,side,0,1,22.f,0,false);
        }
    }
}
#include "cablecar.hpp"
Route panoramaRail(){return Route({185,-65,149},{373,0,152},{-6,24,6.5},4.98);}
Route cableOne(){return Route({169,-153,208},{405,-87,234},{0,0,-19.9f},1,true);}
Route crossStation(){return Route({-164.f,-55.f,61.f},{-64.f,74.f,65.f},{13.f,-21.f,2.5f},7.2f);}
struct Network{
    World& w;Barrio& town;
    vector<Asset*> trains,cabs,steel;
    vector<Route> track,cables;
    Asset* wire;
    Network(World& s,Barrio& b):w(s),town(b){
        for(int j=0;j<6;j++){
            auto a=w.model("Tranvía "+std::to_string(j+1),3,[&](Part& p,int){Taller::trolley(p,j);});
            a->gates={.04,.011,.004};trains.push_back(a);
            auto c=w.model("Teleférico "+std::to_string(j+1),3,[&](Part& p,int){Taller::gondola(p,j);});
            c->gates={.034,.008,.003};cabs.push_back(c);
        }
        for(int j=0;j<4;j++){
            auto a=w.model("Puente "+std::to_string(j+1),3,[&](Part& p,int l){
                Route shape({},{120,0,0},{},j==2?6.7f:4.06f);
                bridgeDeck(p,shape,1,j==2);
                int arches=j==2?3:j==0?2:1;
                for(int i=0;i<arches;i++){
                    viaductArch(p,shape,float(i)/arches,float(i+1)/arches,j==2?17:j==0?24:j==3?44:32,5,j==2);
                    if(i>0)girderLeg(p,shape.point(float(i)/arches),X,j==2?56:39,shape.width,j==2);
                }
                if(l==0&&j!=2)bulbs(p,{0,0,4.13},{120,0,4.13},6,.023,rgb(0xb59270),.56,0,true);
            });a->gates={.42f,.163f,.034f};steel.push_back(a);
        }
        wire=w.model("Cable",2,[&](Part& m,int l){m.rod({},X*16,l?.058f:.047f,iron,4);});
    }
    void custom(Route path,int count,float depth,bool stone=false,bool nest=false){
        track.push_back(path);
        auto a=w.model(stone?"Acueducto":"Viaducto",3,[&](Part& p,int l){
            buildViaduct(p,path,count,depth,stone,nest);
            if(!stone&&l<2){
                p.path([&](float t){return path.at(t,0,4.37f);},36,.026f,iron,4);
                for(int j=1;j<9;j++){
                    float t=j/9.f;V foot=path.at(t,path.width*.46f),top=foot+Z*5.1f;
                    p.rod(foot,top,.068f,iron,5);p.rod(top,path.at(t,-.2f,4.37f),.042f,bronze,5);p.rod(top-Z*1.45f,path.at(t,.0f,4.37f),.04f,bronze,5);
                    p.bulb(top,.082f,rgb(0xffbd72),5);
                }
            }
        });a->add({});a->gates={.33,.15,.02};
    }
    void straight(V a,V b,int kind,U seed){
        V across=unit(cross(Z,b-a));if(len2(across)<.2)return;
        Rng g(seed);
        float z=kind==2?1.f:g(.59,1.28);
        steel[kind]->add({a,(b-a)/120.f,across,Z*z});
        track.emplace_back(a,b,V{},kind==2?6.7f:4.06f);
        if(kind!=2){
            float reach=(kind==0?24.f:kind==1?32.f:44.f)*z;
            for(int i=0;i<2;i++){V post=i?b:a;
                town.girder(post-Z*(reach+2.1f),post,0,2.f);}
        }
        if(kind==2)for(int i=1;i<3;i++){
            V v=lerp(a,b,i/3.f);
            if(v.z>51)town.pillar(v.xy()-Z*13.f,v-Z*52,0,.83f);
        }
        if(kind==0){V v=lerp(a,b,.5f);if(v.z>38*z){
            V foot=g.yes(.65f)?lerp(a,b,g.yes()?.16:.83):v;foot.z-=z*39;
            if(fabsf(v.x)<575&&v.y<870&&v.z<131)town.pillar(v.xy()-Z*13.f,v-Z*(32*z),1,.97f);
            else {town.girder(v-Z*38*z,v-Z*(24*z),1,1.3f);town.girder(v-Z*38*z,a-Z*42*z,0,1.91f);town.girder(v-Z*38*z,b-Z*42*z,0,1.91f);}
        }}
    }
    void cable(Route r,int count,float speed,float offset, bool hero=false){
        r.hanging=true;cables.push_back(r);
        int n=24;for(int i=0;i<n;i++){
            V a=r.point(i/float(n)),b=r.point((i+1)/float(n));V y=unit(cross(Z,b-a));
            float sz=hero?.94f:1.13f;
            wire->add({a,(b-a)/16,y*sz,unit(cross(b-a,y))*sz});
        }
        for(int i=0;i<count;i++){
            float phase=fract((i+offset)/count);
            int index=hero&&i==0?0:1+(i+cables.size())%5;
            Asset* cab=cabs[index];
            w.motion.emplace_back([cab,r,phase,speed,index,hero](float time){
                if(hero)time-=26.674f; // The car meets the new single-take camera at the lower bend.
                float u=fract(time*speed/r.length+phase);
                Pose p=r.matrix(u,0,0,1);
                float angle=.018f*sinf(time*1.5f+phase*6.41f)+.009f*cosf(time*2.19f+phase);
                V y=p.y*cosf(angle)+p.z*sinf(angle),z=p.z*cosf(angle)-p.y*sinf(angle);
                p.y=y;p.z=z;
                cab->move(p);
            });
        }
    }
    void distribute(int idx,int n,float speed,float offset,int kind=0){
        auto r=track[idx];
        for(int i=0;i<n;i++){
            float phase=offset+i/float(n);auto a=trains[(i+kind)%6];int cars=(idx==0?2:1);
            w.motion.emplace_back([a,r,speed,phase,cars](float time){
                for(int k=0;k<cars;k++){
                    float u=fract(time*speed/r.length+phase-8.48f*k/r.length);
                    a->move(r.matrix(u,0,.004f,speed<0?-1:1));
                }
            });
        }
    }
    void lay(){
        custom(panoramaRail(),3,41.13f,false,true);
        for(int j=0;j<10;j++){
            float f=.05f+j*.1f; V c=panoramaRail().point(f);
            w.light(c+V{-2,-6,4},rgb(j%3?0xffbd87:0xb9b8ff)*1.47f,19.3f,6.5f);
            w.light(c+V{2,4,3},rgb(j%3?0xfecbb3:0x5ee9fa)*1.76f,16.61f,6.33f);
            w.glow(c+Z*1.3f,rgb(j%3?0x9865b3:0xfe9d81)*1.04f,26.3f);
            if(j%2==0){
                w.glow(c-Z*34.f,rgb(j%4?0x5789fe:0xff5e99)*2.22f,42.6f);
                w.light(c-Z*32.f,rgb(j%4?0x6197ef:0x941862)*1.537f,33.21f,12.75f);
            }
        }
        for(float t:{.25f,.75f}){
            Route r=panoramaRail();
            V joint=r.point(t)-Z*54.f;
            auto& c=town.city[t<.5f?3:8];
            town.floor(joint,11.8f,.26f,8);
            town.pillar(joint.xy()-Z*16.f,joint,2,.92f);
            town.girder(c.base+Z*(joint.z-6.f),joint,1,1.8f);
            Rng seed(int(t*100)+30);
            for(int i=0;i<4;i++)town.house(joint+polar(i*PI*.5f,7.65f),i*PI*.5f+1.7,2,seed,V(.83));
            Route lower(c.base+Z*(joint.z-11),joint-Z*1.16f, V{4,3,1},3);
            w.model("Escalones de hierro",2,[&](Part& p,int){buildViaduct(p,lower,1,15.f,false,false);})->add({});
        }
        custom(crossStation(),4,19.2f,true);


        custom({{183,-63,76},{113,45,72},{-28,-18,3},4.53f},3,17);

        custom({{-70,79,208},{18,248,203},{-16,17,4},3.45f},1,51);
        custom({{-240,110,82},{-155,-58,72},{21,11,2},4.9f},2,42);
        custom({{-64,76,99},{18,256,109},{-22,6,3},2.92f},1,32);

        custom({{-236,114,194},{-53,84,188},{-5,23,1.1f},3.4f},1,50);
        custom({{-151,-64,146},{-64,77,158},{3,4,2.1f},3.4f},1,42);
        custom({{100,38,159},{222,146,166},{-5,4,2},3.7f},1,42);
        custom({{96,42,215},{14,249,212},{21,3,2},3.1f},1,42);
        custom({{-74,79,73},{-179,222,70},{3,4,2},3.71f},1,43);
        custom({{108,32,96},{123,215,95},{21,-4,1},4.77f},1,46);
        custom({{197,-74,77},{228,146,89},{-12,8,6},3.57f},1,49);
        custom({{372,0,133},{222,144,125},{-15,-2,7},3.8f},1,51);
        cable({{187,-51,185},{231,153,164},{-11,3,-14}},5,5.7,.1);
        cable({{-236,116,261},{-64,78,258},{0,2,-9}},6,4.9,.85);
        cable({{100,39,184},{13,254,190},{2,1,-12}},5,5.3,.7);
        cable({{-141,-69,224},{-62,77,224},{-6,-2,-13}},5,-5.2,.6);

        cable(cableOne(),5,4.4f,2.52f,true);
        cable({{-158,-60,196},{-74,78,192},{8,1,-8}},4,-6.8,.67);
        cable({{-153,-65,101},{107,31,80},{-1,6,-11}},6,4.2,.27);
        cable({{94,38,211},{224,161,206},{0,-2,-9}},4,5.7,.5);
        cable({{180,-57,120},{96,46,166},{-6,3,-14.1f}},5,-4.81,.84);
        cable({{-64,72,153},{106,42,178},{4,4,-6.6f}},3,5.3,.92);
        Rng g(68150);
        for(int i=0;i<int(town.city.size());i++){
            auto& a=town.city[i];
            for(int j=i+1;j<int(town.city.size());j++){
                auto& b=town.city[j];float d=dist(a.base,b.base);
                if(d>256||d<63||g.yes(.46f))continue;
                if(i==3||i==2||i==1||i==0||j==3)continue;
                if(i==8&&j!=13)continue;
                if(i==138||j==138)continue;
                if((i<4&&j<7)||(i==3&&j==8))continue;
                auto endpoint=[](Stack& t,float h,V next){
                    const Shelf* nearest=&t.levels.front();
                    for(auto& l:t.levels)if(fabsf(l.c.z-h)<fabsf(nearest->c.z-h))nearest=&l;
                    V toward=unit(next.xy()-nearest->c.xy());
                    return nearest->c+toward*nearest->size*.25f+Z*.27f;
                };
                float maxH=min(a.high,b.high);
                int n=min(3,1+int(maxH/233));
                for(int k=0;k<n;k++){
                    float z=lerp(30,maxH-26,(k+g(.04f,.98f))/n);
                    V A=endpoint(a,z,b.base),B=endpoint(b,z,a.base);
                    if(fabsf(A.z-B.z)>d*.13)continue;
                    if(k==0&&z<90)straight(A,B,2,g.bits());else straight(A,B,g.pick({1,1,0,3}),g.bits());
                    if(g.yes(.42)){float ht=g(18,34);
                        cable({A+Z*ht,B+Z*ht,{0,0,-g(6.4,17.9)}},g.i(3,7),g.yes()?g(3,7):-g(3,7),g.f());}
                }
                if(g.yes(.61)){
                    float z=g(92,maxH);
                    cable({a.base+Z*z,b.base+Z*(z+g.s(39)),{0,0,-g(4,16)}},g.i(3,6),g.yes()?g(4,8):-g(4,8),g.f());
                }
            }
        }
        for(int idx=0;idx<int(track.size());idx++){
            if(idx==0)distribute(idx,3,8.5f,.434f,3);
            else distribute(idx,max(1,int(track[idx].length/g(44.5,109))),g.yes()?g(6.8f,12.7f):g(-11.3,-7.5),g.f(),g.n(6));
        }
        fprintf(stderr,"Network: %lu spans and %lu cable routes\n",track.size(),cables.size());
    }
};
