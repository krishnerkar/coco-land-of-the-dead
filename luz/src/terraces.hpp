#pragma once
#include "monuments.hpp"
// Modular platforms use a ribbed cast-iron underside and a shallow paved coping.
void dais(Part& m,int flavor){
    int l=m.lod;Rng r(flavor*32+517);V glow=rgb(r.pick(strings));
    Mat rim=r.yes()?bronze:iron;
    int n=flavor%3==0?8:flavor%3==1?12:6;
    Mat cap(r.pick({0x928184u,0x755666u,0x8b7779u,0x7c5660u}),0,Cobble);
    float rot=PI/n;
    m.tube(-Z*.69f,{},9.97f,10.f,cap,n,true,false,rot);m.block(-Z*.35f,{16,16,.82f},cap.c);
    if(l<3)m.tube(-Z*1.16f,-Z*.56f,9.17f,10.12f,rim,n,true,false,rot);
    if(l<2){
        m.tube(-Z*1.48f,-Z*1.15f,7.91,9.31,iron,n,true,false,rot);
        m.tube(-Z*1.93f,-Z*1.42f,4.66,5.17,plinth,n,true,false,rot);
    }
    // Projecting service rooms and corbels break up the silhouette in an upward view.
    if(l<3){
        Rng details(3719+flavor*57);
        for(int i=0;i<6;i++){
            float a=tau*(i+details.s(.21f))/6;
            V q=polar(a);float h=details(1.15,3.9);V c=q*details(4.7f,8.16f)-Z*(.93f+.5f*h);
            Mat c1(details.pick(housePaint),.028f);
            V v{details(2.2f,4.7f),details(2.67f,6.12f),h};
            m.box(c,v,c1,a+.11f);
            if(l<2)m.box(c-Z*h*.5f,{v.x+.31f,v.y+.38f,.22f},iron,a+.11f);
            if(i%2==1){
                V under=c-Z*(h*.5f+.26f);m.bulb(under,.16f,glow,3.15f);
                if(l<1)m.lamp(under-Z*.62f,glow*1.7f,6.54f,1.62f);
            }
        }
    }
    for(int j=0;j<n;j++){
        V q=polar(rot+tau*j/n),t=polar(rot+tau*(j+1)/n);
        if(l<2){
            m.beam(q*9.95f-Z*.37f,t*9.95f-Z*.37f,.26f,rim);
            m.beam(q*9.74f-Z*.77f,q*4.45f-Z*2.13f,.27f,.37f,iron);
            if(!l){
                m.beam(q*4.7f-Z*2.f,t*4.7f-Z*2.f,.22f,rim);
                m.beam(q*8.f-Z*1.25f,t*4.5f-Z*1.92f,.12f,bronze);
                m.rod(q*9.94f+Z*.06f,t*9.94f+Z*.06f,.061f,shell,5);
                m.rod(q*9.88f-Z*.84f,t*9.88f-Z*.84f,.073f,bronze);
            }
        }
        if((flavor%5)<2)bulbs(m,q*10.17f-Z*.54f,t*10.17f-Z*.54f,l>2?2.7f:1.09f,.077f,glow,4.6f);
        if(flavor%3==0&&j%2==0)m.bulb(q*7.85f-Z*1.6f,.143f,rgb(0xffb15e),5.2);
    }
}
void forkPillar(Part& m,int variant){
    int l=m.lod;Rng r(1034+variant*41);
    bool masonry=variant==0||variant==3;
    Mat body=masonry?Mat(0x75606c,0,Stone):Mat(0x252032,0,Metal);
    Mat binding=masonry?Mat(0xab806b,0,Stone):bronze.dim(.46f);
    float radius=masonry?2.25f:1.20f,top=32.f;
    int sides=l==0?10:l==1?6:4;
    m.tube({},Z*top,radius*1.29f,radius*.83f,body,sides,true,false,PI/4);
    m.block(Z*(top*.5f),{radius*1.64f,radius*1.64f,top},body.c);
    if(l<=1){
        for(float h:{1.f,6.4f,21.f,22.1f,29.3f,31.6f})m.cyl(Z*h,radius*(1.37f-h*.009f),h>20?.44f:.52f,binding,sides);
        for(int j=0;j<4;j++){
            V q=polar(PI*.5f*j);
            m.beam(q*radius*1.22,q*(radius*.91f)+Z*top,radius*.28f,body.dim(1.2f));
        }
    }
    int legs=variant==2?3:4;
    for(int j=0;j<legs;j++){
        V q=polar(tau*j/legs);V u=cross(Z,q);
        int n=l==0?12:l==1?7:3;
        auto pt=[&](float f){float a=PI*.5f*f;return q*(radius*.35f+9.1f*(1.f-cosf(a)))+Z*(top-12+11.66f*sinf(a));};
        for(int k=0;k<n;k++){
            V a=pt(float(k)/n),b=pt(float(k+1)/n);
            if(masonry){
                V a2=a.xy()+Z*top,b2=b.xy()+Z*top;
                V side=u*radius*.55f;
                m.quad(a+side,b+side,b2+side,a2+side,body);m.quad(a-side,a2-side,b2-side,b-side,body);
                m.quad(a-side,b-side,b+side,a+side,body);
                if(!l)for(int i:{1,-1})m.beam(a+side*i,b+side*i,.28f,binding);
            }else{
                m.beam(a,b,.53f,.46f,body,u);
                if(l<2){
                    m.beam(a+Z*.96f,b+Z*.96f,.21,body);
                    m.beam(a,b+Z*.96f,.136f,binding);
                    if(k>1&&k<n-2&&k%2==0)m.beam(b,b.xy()+Z*top,.17f,body);
                }
            }
        }
    }
}
void strut(Part& m,int style){
    int l=m.lod;Mat material=style==2?plinth:iron;
    if(style==1){
        for(float sign:{1.f,-1.f}){
            V a=Y*sign*.43f;
            m.beam(a,a+X*10,.18f,.32f,material);m.beam(a-Z*.93f,a+X*10-Z*.93f,.154f,material);
            if(l<1)for(int j=0;j<8;j++)m.beam(a+X*(1.25f*j)-Z*(j%2?0:.93f),a+X*(1.25f*(j+1))-Z*(j%2?.93f:0),.105f,material);
        }
    }else m.beam({},X*10,style==0?.38f:.87f,material);
}
void stairs(Part& m,int style){
    Mat mat=style?Mat(0x6d4351,0,Stone):Mat(0x634537,0,Wood);
    V x=X*8+Z*4;int n=24;
    if(m.lod<1)for(int j=0;j<n;j++)m.box(x*((j+.5f)/n)-Z*.075,{8.01f/n,2.63f,.174f},mat);
    else m.beam({},x,2.73f,.21f,mat);
    for(int j:{-1,1}){
        V a=Y*(j*1.32f);
        m.beam(a-Z*.25f,a+x-Z*.25f,.23f,.52f,iron);
        bulbs(m,a+Z*.098f,a+x+Z*.098f,1.f,.072f,rgb(0xffb062),5.42f);
    }
}
struct Shelf{V c;float size;int tier;};
struct Stack {
    V base;float radius,high;U seed;int variant;
    vector<Shelf> levels;
    Stack(V b,float r,float h,U s,int style):base(b),radius(r),high(h),seed(s),variant(style){}
};
struct Barrio{
    World& w;
    vector<House> plans;
    vector<Asset*> houses;vector<Asset*> chapel,bell,platform,foundations,derricks,columns,bars,steps;
    vector<Stack> city;
    U homes=0;
    Barrio(World& world):w(world){
        for(int i=0;i<100;i++){
            House h(i,i/25);plans.push_back(h);
            Asset* a=w.model("Casa "+std::to_string(i+1),4,[&](Part& p,int l){h.build(p,l);});
            a->gates={.095f,.033f,.011f};houses.push_back(a);
        }
        for(int i=0;i<20;i++){
            Asset* a=w.model(i<10?"Campanario":"Cúpula",4,[&](Part& p,int){campanile(p,i+12881,i<10);});
            a->gates={.119f,.054f,.014f};(i<10?bell:chapel).push_back(a);
        }
        for(int j=0;j<14;j++){auto a=w.model("Terraza",4,[&](Part& m,int){dais(m,j);});
            a->gates={.14,.061,.022};platform.push_back(a);}
        for(int j=0;j<4;j++){
            auto a=w.model("Contrafuerte",3,[&](Part& m,int){forkPillar(m,j);});a->gates={.19,.086,.03};columns.push_back(a);
            a=w.model("Templo",3,[&](Part& m,int){pyramid(m,138+j);});a->gates={.29,.14,.04};foundations.push_back(a);
            a=w.model("Grúa",3,[&](Part& m,int){crane(m,837+j);});a->gates={.164,.062,.028};derricks.push_back(a);
        }
        for(int j=0;j<3;j++)bars.push_back(w.model("Viga",2,[&](Part& p,int){strut(p,j);}));
        for(int i=0;i<2;i++)steps.push_back(w.model("Escalera",2,[&](Part& p,int){stairs(p,i);}));
    }
    void girder(V a,V b,int style=0,float s=1){
        V side=unit(cross(Z,b-a));if(len2(side)<.1f)side=X;
        bars[style]->add({a,(b-a)*.1f,side*s,unit(cross(b-a,side))*s});
    }
    void stair(V a,V b,int style=0){
        if(a.z>b.z)std::swap(a,b);
        V x=(b-a).xy();if(length(x)<1||b.z-a.z<.65f)return;
        steps[style]->add({a,x*.125f,unit(cross(Z,x)),Z*((b.z-a.z)*.25f)});
    }
    void pillar(V a,V b,int style,float radius=1){
        if(b.z-a.z<.2)return;
        float az=atan2f(b.y-a.y,b.x-a.x);V x=polar(az,radius);
        columns[style]->add({a,x,cross(Z,x),(b-a)/32.f});
    }
    void floor(V o,float size,float angle,int id,float longSide=1){
        platform[id%platform.size()]->add(Pose(o,angle,{size*longSide*.1f,size*.1f,min(1.48f,size*.082f+.16f)}));
    }
    int house(V o,float yaw,int era,Rng& g,V scale=white,float bright=1){
        int i=std::clamp(era,0,3)*25+g.n(25);
        V tint=V(g(.7f,1.17f))*(white+g.in(.22f));
        houses[i]->add(Pose(o,yaw,scale),tint,g.f(),bright*g(.68,1.19));homes++;return i;
    }
    void temple(V o,float a,Rng& g,bool tall,float size=1){
        auto& lib=tall?bell:chapel;lib[g.n(lib.size())]->add(Pose(o,a,V(size)),white,g.f(),g(.62f,1.35));
    }
    void group(V center,float radius,float start,int age,bool special,Rng g,float brightness,bool high,float height=1){
        Rng extra(g.q+44117);
        float shape=g(.91,1.28);
        floor(center,radius,start,g.n(14),shape);
        int n=max(3,int(tau*(radius-3.5f)*(.5f+.5f*shape)/g(6.75,8.31)));
        int landmark=g.n(n);
        for(int i=0;i<n;i++){
            float a=start+i*tau/n+g.s(.049f);
            V x=turn(V{cosf(a-start)*shape,sinf(a-start),0},start);
            V base=center+x*(radius-g(3.1,4.65));
            float yaw=a+PI*.5f+g.s(.176);
            if(i==landmark&&special){
                temple(base,yaw,g,g.yes(.67f),g(.77,1.22)*height);continue;
            }
            float w=g(.71,1.23),t=g(.71,1.43)*height;
            int e=age==0?g.pick({0,0,1}):age==1?g.pick({0,1,1,2}):age==2?g.pick({1,2,2,3}):g.pick({1,2,3,3});
            int id=house(base,yaw,e,g,{w,g(.83,1.16),t},brightness);
            const auto& h=plans[id];
            if(extra.yes(.28)&&center.z>16){
                float down=extra(1.2f,6.43f);
                V pos=base+x*extra(.11f,2.48f)-Z*down;
                house(pos,yaw+extra.s(.22),e,extra,{w*.84f,.91f,.62f},brightness*.66f);
                if(extra.yes(.74))girder(pos-Z*.25f,center-Z*.67f,0,1.22);
            }
            if(high&&g.yes(.35f)){
                V pos=base+Z*(t*h.h+.02f)+g.around(1.5f);
                house(pos,yaw+g.s(.49f),e,g,{w*.87f,.84f,t*.85f},brightness*.87f);
            }
        }
        if(radius>11.3f){
            if(special&&g.yes(.64f))temple(center+g.around(1.46f),start,g,false,1.29f);
            else{
                int count=radius<14.7f?2:radius<19?4:6;
                for(int i=0;i<count;i++){
                    float a=tau*i/count+start;V pos=center+polar(a,radius*.33f);
                    house(pos,a+PI*.5f,age,g,{1.14f,1.23f,g(1.01,1.67)*height},brightness);
                }
            }
        }else if(g.yes(.67f))house(center,start+g.s(.31),age,g,{.86f,.91f,g(1.,1.41)*height},brightness);
        if(extra.yes(.82f)){
            float a=extra.s(PI);
            V pt=center+polar(a,radius+1.3f)+Z*extra(.52f,5.4f);
            V col=rgb(extra.yes(.62f)?extra.pick(jewel):extra.pick(filament));
            w.light(pt,col*(extra(4.2,16.7)*brightness),extra(10,21),extra(2.14f,4.23f));
            w.glow(pt,col*(extra(.11,.58)*brightness),extra(28,57),V{1,1,.76f});
        }
        if(g.yes(.78f)){
            V pt=center+polar(start+g.s(1.42),radius+.7f)+Z*g(1.12,6.8);
            V col=rgb(g.yes(.55f)?g.pick(jewel):g.pick(filament));
            w.light(pt,col*(g(4.3,13.2)*brightness),g(10,17),g(1.91f,3.66f));
            w.glow(pt,col*(g(.12,.56)*brightness),g(24,54),V{1,1,g(.76f,1.29f)});
        }
    }
    void makeTower(Stack& t);
    void design();
};
void Barrio::makeTower(Stack& t){
    Rng r(t.seed);
    V origin=t.base;float mean=t.radius,tall=t.high;
    bool outer=origin.y>835||fabsf(origin.x)>800;
    float rotation=r.s(PI),baseScale=mean*.026f;
    float baseTop=r(14.2,23.8);
    foundations[t.variant%4]->add(Pose({origin.x,origin.y,-16.f},rotation,{baseScale,baseScale,(baseTop+16)/24.8f}));
    V last=origin+Z*baseTop;V drift=r.around(mean*.14f);
    float head=baseTop+4;
    float spiral=r.s(PI),spin=r.yes()?1.f:-1.f;
    int tier=0;
    while(head<tall){
        float elevation=head/tall;
        V c=origin+drift+Z*head;
        float f=(.83f+.21f*sinf(spiral*.87f+t.seed*.38f))*r(.7,1.26)*lerp(1.15,.77,elevation);
        if(!tier)f=r(.62f,.91f);
        float size=std::clamp(mean*f,17.f,52.f);
        float baseRadius=std::clamp(size*r(.33f,.59f),9.6f,21.f);
        int count=std::clamp(int(size/r(6.8,10.9)+.81f),2,7);
        if(outer)count=max(2,count-1);
        int age=min(3,int(elevation*3.96f));
        float bright=r.yes(.18f)?r(.12,.37f):r(.44,1.21);
        if(tier==0)bright*=.65f;
        int style=tier<2?0:r.pick({1,1,2,3});
        pillar(last-Z*1.65f,c,style,baseRadius*r(.085f,.144f));
        group(c,baseRadius,spiral,age,tier<3||r.yes(.29f),r.bits(),bright,true,1.03f);
        if(tier>0){
            Rng extra(t.seed+861*tier);
            V ctr=lerp(last,c,extra(.39f,.68f));
            if(!outer&&extra.yes(.65f)){
                V off=extra.around(size*.53f);
                ctr+=off;
                float r2=extra(7.7f,13.34f);
                group(ctr,r2,spiral+.76f,age,extra.yes(.21f),extra.bits(),bright*.89f,true,.91f);
                pillar(last,ctr,1,.81f);
                girder(c,ctr,1,1.02);
            }
            for(int i=0;i<r.i(1,3);i++){
                V start=last+r.around(6.3),end=c+polar(spiral+i*3.12f,baseRadius*.74f);
                girder(start,end,0,r(1.4,2.2));
            }
        }
        t.levels.push_back({c,size,tier});
        float distMax=0;
        V prev{};
        for(int j=0;j<count;j++){
            float dir=spiral+(j+r.s(.135f))*tau/count;
            V d=polar(dir);
            float radius=std::clamp(size*r(.27f,.45f),8.2f,17.3f);
            float gap=std::clamp(r(.61f,.88f)*size,baseRadius*.88f+4.f,baseRadius+radius+6.f);
            float offset=r(-7.1,12.1f);
            if(j==0&&tier==0)offset=1.f;
            V q=c+d*gap+Z*offset;
            float yaw=r.s(PI);
            bool significant=r.yes(tier<2?.58f:.165f);
            bool upper=r.yes(.41f);
            group(q,radius,yaw,age,significant,r.bits(),bright*r(.44,1.21),upper,r(.77,1.21));
            V tang=cross(Z,d);
            girder(c-Z*.74f,q-Z*.86f,1,1.51f);
            girder(c-Z*1.1f+tang*2.76f,q-Z*1.07f+tang*2.76f,0,1.31);
            if(tier>0&&r.yes(.49f)){
                V foot=last+d*min(gap-1,baseRadius*1.08f);foot.z-=1.84f;
                pillar(foot,q,tier<2&&r.yes()?.0f:2,r(.57,.98));
            }else{
                V b=c+Z*min(-4.68f,offset-5.f);
                if(!tier)b=last-Z*5;
                girder(b,q-Z*1.31f,0,2.f);
                girder(b+tang*1.31f,q+tang*1.31f-Z*1.41f,0,.86);
            }
            if(j>0&&dist(prev,q)<25.f&&fabsf(prev.z-q.z)>2.3f)stair(prev,q,1);
            prev=q;
            if(!outer&&size>25.f&&r.yes(.36f)){
                V satCenter=q+polar(dir+r.s(.73),radius+r(1.7,7.1))+Z*r(-8.9,9.3f);
                float s=r(5.42,9.33);
                floor(satCenter,s,yaw,r.n(14));
                if(r.yes(.31f))temple(satCenter,yaw,r,true,r(.76,1.15));
                else house(satCenter,yaw,age,r,V(r(.91,1.28)),bright);
                girder(q-Z*.72f,satCenter-Z*.87f,1,1.35f);girder(q-Z*6.9f,satCenter-Z*.87f,0,1.2f);
                if(r.yes(.34f))stair(q,satCenter);
            }
            if(r.yes(.33f)){
                V down=q-Z*(radius*.42f+2.41f);
                house(down,yaw,age,r,{.79,.79,.93},bright*.52f);
                girder(down-Z*.04f,c-Z*2.3f,0,1.55f);
            }
            distMax=max(distMax,gap+radius);
        }
        if(r.yes(.57f)){
            V color=rgb(r.pick(jewel));V pos=c+polar(spiral,size*.77f)+Z*r(1.5,14.2);
            w.glow(pos,color*r(.114,.51),r(45,98),V{1,1,.67f});
        }
        if(c.z>last.z+25&&r.yes(.63f)){
            V satellite=lerp(last,c,r(.38,.72))+r.around(size*.44f);
            if(dist(satellite,c)>11){
                floor(satellite,7.32f,r.s(),r.n(14));
                house(satellite,r.s(PI),age,r,V(r(.81,1.08)),bright);
                girder(last,satellite,0,1.64);
                girder(c-Z*1.4f,satellite-Z*.91f,0,1.15);
            }
        }
        tier++;last=c;
        head+=r(24.f,41.f)*(outer?1.27f:1.f)*(t.variant==1?1.13f:1.f);
        spiral+=spin*r(.97f,2.43f);
        drift=drift*.52f+polar(spiral,r(.11f,.43f)*mean)+r.around(mean*.234f);
    }
    int cranes=r.yes(.33f)?2:1;
    for(int j=0;j<cranes;j++){
        V base=last+polar(spiral+j*PI,r(3.2,9.1));
        derricks[r.n(4)]->add(Pose(base,r.s(PI),V(r(.75,1.57))));
    }
}
void Barrio::design(){
    auto add=[&](float x,float y,float size,float tall,int type=0){
        city.emplace_back(V{x,y,0},size,tall,hash32(2701+U(city.size()))%100000,type);
    };
    // First ring composed against the view from the flower bridge.
    add(-151,-64,39,316,0);add(-66,78,35,280,1);add(96,38,36,306,1);add(185,-65,38,199,3);
    add(227,146,52,462,0);add(15,252,52,434,2);add(-238,100,50,426,3);add(-371,-4,53,375,1);
    add(373,0,48,341,0);add(-116,343,40,545,0);add(152,351,46,462,2);
    add(-312,292,49,416,0);add(330,308,51,565,0);add(435,171,43,482,0);
    add(-465,167,43,608,0);add(525,-66,40,286,0);
    Rng g(19085);
    for(int ring=0;ring<7;ring++){
        float rr=476+ring*185;
        int n=int(rr*PI*1.24/(ring<3?157:186));
        for(int i=0;i<n;i++){
            float a=lerp(-.20f,PI+.2f,(i+g.s(.23f))/(n-1));V c=polar(a,rr+g.s(61));
            if(c.y<-130)continue;
            float radius=g(31,61);bool fits=true;
            for(auto& st:city)if(dist(c,st.base)<st.radius+radius+33.f)fits=false;
            if(!fits)continue;
            add(c.x,c.y,radius,g(251,589)+ring*23,g.n(4));
        }
    }
    add(-182,225,33,484,2);add(-115,503,36,550,0);add(144,229,29,344,0);add(-312,403,37,573,3);
    add(41,710,41,724,1);add(362,96,31,282,0);
    for(auto& t:city)makeTower(t);
    w.glow({-80,260,135},{.20,.28,1.45},179,{1,1,1.15});
    w.glow({56,135,102},{.19,.24,1.66},111,{1,1,1.7});
    w.glow({-252,127,179},{.37,.36,1.78},163);
    w.glow({81,407,305},{.15,.18,1.4},251);
    w.glow({196,38,195},{.42,.18,1.6},172);
    w.glow({-172,-61,68},{1.96,.59,.23},69);
    w.glow({-109,22,132},{.18,.37,1.74},74);
    w.glow({258,32,99},{1.97,.48,2.55},127);
    w.glow({317,67,134},{.28,1.14,3.72},109);
    w.glow({242,-9,23},{.49,.69,2.81},149);
    w.glow({303,6,17},{1.06,.31,1.34},112);
    w.glow({190,303,271},{.11,.19,1.87},376);
    w.glow({32,150,14},{.27,.35,1.8},132,{1,1,1.36});
    Rng vapour(4812);
    for(int j=0;j<318;j++){
        V p{vapour.s(1000),vapour(125,1260),vapour(0,720)};
        V c=rgb(vapour.pick({0x2966ffu,0x754affu,0x724bffu,0x247afdu,0x9a5effu,0x41a1fbu,0x964bddu}));
        w.glow(p,c*vapour(.23f,1.14f),vapour(75,225),{1,1,vapour(1.1,2.1)});
    }
    for(int j=0;j<int(city.size());j++){
        Stack& t=city[j];
        float d=length(t.base);if(d>1050)continue;
        Rng g(13467+t.seed);
        for(int k=0;k<(d>700?4:9);k++){
            float a=(k+g.s(.13f))*tau/(d>700?4:9)+.17f*j;
            V pos=t.base+polar(a,g(.61f,1.14f)*t.radius)+Z*g(-4.7,11.2f);
            float r=g(9.3,19.1f);
            group(pos,r,a,0,g.yes(.41f),g.bits(),g(.31f,.82f),true,g(.77f,1.36f));
            pillar(pos.xy()-Z*15,pos,0,1.45);
            girder(pos-Z,t.base,2,2.);
        }
    }
    fprintf(stderr,"City: %lu towers, %u houses\n",city.size(),homes);
}
