#pragma once
#include "aduana.hpp"
// Original character kit for the travellers. Local -Y is forward.
// Rig tags stay with vertices so a whole costume can be drawn in one instance.
namespace Gente {
const Mat bone(0xffebc8,.044f),porcelain(0xffefd6,.062f),ink(0x160f25),pearl(0xfff3d9,.26f),shoe(0x281724,0,Metal);
const U hair[]={0x20111b,0x3c1d18,0x38222d,0x210f20,0x84625a,0x9a857a,0x251724,0x191526,0x393342};
const U jacket[]={0x28204d,0x22416a,0x36524f,0x5a2050,0x311b35,0x543532,0x333554,0x692336,0x222238,0x233248,0x405181,0x592848};
const U ribbon[]={0xe83360,0xff9532,0x39cec1,0xf4a828,0xce2ba2,0xff6936,0x6d55cc,0xffce5d,0xd62670,0xd23345,0x64a2ba,0xfbb051};
const U dresses[]={0xed2566,0xe9521e,0xf2b52e,0x962777,0x9631a9,0x2262b6,0x4758b9,0x2e479d,0x0c949f,0x049483,0x5d277d,0xbe196a,0xaf2a31,0x7537ae,0xdc2b55};
Mat joint(Mat c,int n){c.type=c.type|(n<<8);return c;}
void tag(Part& m,size_t k,int n){for(;k<m.v.size();k++)m.v[k].type|=n<<8;}
void fest(Part& p,V c,float r,Mat petal,Mat center=Mat(0xffb825,.18f),V face=-Y,int sides=7){
    V x=unit(fabsf(face.z)<.9f?cross(Z,face):X),y=unit(cross(face,x));
    int n=p.lod==0?6:4;
    if(!p.lod)for(int i=0;i<sides;i++){
        float t=i*tau/sides;
        V side=x*cosf(t)+y*sinf(t);V tang=unit(cross(side,face));
        V base=c+side*r*.45f;
        p.ball(c+side*r*.51f,r*.444f,petal.dim(.89f+.057f*(i%4)),n,4);
    }
    p.ball(c+face*(r*.305f),r*(p.lod?.76f:.411f),p.lod?petal:center,n,4);
}
struct Dress {
    int id;
    bool skirt,hat,frills,heavy,bob,cargo,coat,uniform,blackTie;
    Mat main,lining,accent,band,pants,haircol,straw,eye,floral,suitcase;
    float hatwidth,flare,body,arms;
    bool expressive=false;
    int style;U seed;
    Dress(int id):id(id),seed(hash32(id+69814)){
        Rng g(seed);skirt=(id%2)==0;
        uniform=(id==38||id==39);
        heavy=g.yes(.21f);
        frills=g.yes(.83);hat=g.yes(skirt?.41f:.68f)||uniform;bob=g.yes(.54f);
        cargo=g.yes(skirt?.08f:.26f)&&!uniform;
        coat=g.yes(.69f);blackTie=g.yes(.38f);style=g.n(4);
        main={skirt?g.pick(dresses):g.pick(jacket),.009f,Plaster};
        if(uniform)main=Mat(0x418e9c,.012f);
        accent=Mat(g.pick(ribbon),.031f);
        band=Mat(g.pick(ribbon),.04f);floral=Mat(g.pick(ribbon),.09f);
        lining=g.yes(.28f)?Mat(0xffddaf,.05):main.dim(.5f);
        pants={g.yes(.68f)?g.pick(jacket):0x321e35u,.006f};
        haircol=Mat(g.pick(hair),0);
        straw=g.yes(.34f)?Mat(0xd89152,.012f):g.yes(.67)?main.dim(.59f):Mat(0x602940,0);
        if(uniform)straw=Mat(0x1c405a,.015f);
        eye=Mat(g.pick({0x54b5b1u,0xad5e2du,0xc5984eu,0x578eceu,0x995c54u,0x775ea9u}),.09f);
        hatwidth=uniform?.194f:skirt?g(.217,.331):g(.252f,.412f);
        flare=g(.306f,.526f);body=heavy?1.28f:g(.78f,1.11f);arms=g(.91f,1.13f);
        suitcase=Mat(g.pick({0x662b23u,0x94612cu,0x836449u,0x662d42u,0x214e56u}),0,Wood);
    }
    void skull(Part& p)const{
        int l=p.lod;Rng g(seed+184);
        V o{0,-.014,1.584};
        int seg=l==0?16:l==1?9:6;
        p.ball(o+Z*.042f,{.155,.123,.161},porcelain,seg,l==0?12:5);
        if(l>=2){
            p.ball(o-Z*.068f-Y*.046f,{.118,.116,.093},bone,6,4);
            if(l==2)for(float s:{1.f,-1.f})p.ball(o+V{.067f*s,-.125f,.016},{.043,.019,.051},ink,5,4);
        }else{
            p.ball(o+V{0,-.079,-.054},{.107,.079,.094},bone,seg,7);
            p.ball(o+V{0,-.08,-.104},{.101,.073,.062},bone,seg,7);
            for(float s:{1.f,-1.f}){
                V cheek=o+V{s*.104f,-.076f,-.039};
                p.ball(cheek,{.058,.048,.035},bone,seg,6);
                V socket=o+V{s*.066f,-.111f,.021};
                if(skirt)p.ball(socket+Y*.001f,{.072,.033,.071},main.dim(.52),seg,7);
                p.ball(socket-Y*.006f,{.061,.025,.063},ink,seg,8);
                size_t eyeTag=p.v.size();V b=socket+V{-.005f*s,-.022,.002};
                p.ball(b,V{.032,.018,.031},pearl,l==0?10:6,6);
                p.ball(b-Y*.016f,V{expressive?.024f:.022f,.007f,expressive?.025f:.024f},eye,l==0?10:6,5);
                p.ball(b-Y*.021f,V{expressive?.017f:.015f,.006f,expressive?.018f:.016f},ink,8,5);
                if(!l){
                    p.ball(b-Y*.027f+V{-.005,0,.009},.0043f,Mat(0xffffff,1.52f),6,4);
                    if(expressive)tag(p,eyeTag,4);
                    p.ring(socket+V{0,-.024,.043},X*.057f,Z*.036f,.0066f,haircol,9,4,.277f,2.75f);
                    if(skirt){
                        p.ring(socket-Y*.0225f,X*.0695f,Z*.066f,.0041f,accent,17,4,.05,PI-.05);
                        for(int i=0;i<5;i++){
                            float a=lerp(.14f,2.9f,i*.25f);
                            V v=socket+X*.073f*cosf(a)+Z*.071f*sinf(a)-Y*.023f;
                            p.ball(v,.0051f,accent,6,4);
                        }
                        p.rod(cheek+X*s*.026f,cheek+X*s*.036f-Z*.071f,.0054,gilt);
                        p.ball(cheek+X*s*.036f-Z*.078f,.018,accent,6,5);
                    }
                }
                p.ball(o+V{s*.013f,-.158f,-.046f},{.012,.008,.016},ink,6,4);
                p.tube(o+V{s*.009f,-.161f,-.047f},o-Y*.157f-Z*.019f,.012,.003,ink,6);
            }
            auto smile=[&](float a){return o+V{.093f*sinf(a),-.084f-.075f*cosf(a),-.096f+.029f*(1-cosf(a*1.41f))};};
            p.path([&](float u){return smile(lerp(-1.01,1.01,u));},l==0?14:6,.009f,ink);
            if(!l){
                for(int i=-4;i<=4;i++){
                    V v=smile(.201f*i);
                    p.ball(v-Y*.006f+Z*.004f,{.008f,.005,.008},porcelain,6,4);
                }
                if(skirt)fest(p,o+V{0,-.127,.104},.026,accent,gilt);
                if(!skirt&&style==2)for(float s:{-1.f,1.f}){
                    p.path([&](float f){return o+V{.089f*s*f,-.17f+.029f*f*f,-.071f+.016f*sinf(f*PI)-.01f*f};},8,.014,haircol);
                }
            }
        }
        p.ball(o+Y*.029f+Z*.099f,{.166f,.153f,.125f},haircol,seg,l==0?8:4);
        if(!l||l==1){
            for(int i=0;i<(l?6:12);i++){
                float a=lerp(-.294f,PI+.294f,i/(l?5.f:11.f));
                float r=g(.053,.078);
                p.ball(o+polar(a,.119)+Z*(.102f-.066f*sinf(a)),V{r,r,r*1.17f},haircol.dim(g(.7f,1.2f)),l?6:9,5);
            }
            if(skirt){
                if(bob)p.ball(o+Y*.162f+Z*.157f,{.129,.119,.126},haircol,seg,7);
                else for(int i=0;i<6;i++)p.ball(o+Y*.147f+Z*(.018f-i*.069f),.091f-i*.006f,haircol,l?7:11,6);
            }
        }
        if(hat){
            V c=o+Z*.183f;
            float r=hatwidth,h=uniform?.083f:.134f;
            p.revolve(c,{{.09,-.016f},{.172f,-.027f},{r*.882f,.006f},{r,.042},{r*.996f,.057f},{r*.905f,.021f},{.164,.003},{.138,h},{0,h+.004f}},straw,seg*2);
            if(l<2){
                p.tube(c+Z*.008f,c+Z*.05f,.166,.158,uniform?gilt:band,seg*2);
                p.ring(c+Z*.058f,X*r,Y*r,.007f,gilt,seg*2,5);
                if(uniform)p.ball(c+V{0,-.171,.068},.036,gilt,8,5);
            }
        }
        if(skirt&&!uniform&&l<2){
            int k=hat?4:6;
            for(int i=0;i<k;i++){
                float a=lerp(.03,hat?1.42f:3.028f,i/float(k-1));
                V c=o+polar(-a,hat?.171:.131)+Z*((hat?.273f:.16f)+.046f*sinf(a));
                fest(p,c,g(.034,.066),i%3?floral:accent,gilt,polar(-a),7);
            }
        }
    }
    void dress(Part& p)const{
        int l=p.lod;
        float r=flare;int n=l==0?32:l==1?18:9;
        auto pt=[&](float z,float extra,int i){
            float t=tau*i/n,f=sat((1.03f-z)/.88f);
            float x=.106*body+(r-.106*body)*powf(f,1.43f)+.055f*sinf(PI*f);
            x+=extra+f*(.027f*sinf(8*t)+.011f*cosf(5*t));
            return polar(t,x)+Z*(z+f*(.026f*sinf(t*3)+.021f*cosf(t*6)));
        };
        auto row=[&](float bottom,float top,float e1,float e2,Mat c){
            for(int i=0;i<n;i++)p.quad(pt(bottom,e1,i),pt(bottom,e1,i+1),pt(top,e2,i+1),pt(top,e2,i),c.dim((i%4==1)?.81f:1.f));
        };
        for(int j=0;j<5;j++)row(.118f+.184f*j,.125f+.184f*(j+1),0,0,main);
        int trims=frills?3:1;
        if(l<2)for(int i=0;i<trims;i++){
            float h=.131f+.124f*i;
            row(h,h+.124f,.051f,.009f,i==1?lining:main.dim(1.13f));
            row(h+.012f,h+.032f,.056f,.052f,accent);
            if(l==0)row(h+.059f,h+.069f,.042f,.039f,pearl);
        }
    }
    void build(Part& p)const{
        int l=p.lod;int n=l==0?12:l==1?8:5;
        size_t k=p.v.size();skull(p);tag(p,k,11);
        if(skirt){k=p.v.size();dress(p);tag(p,k,12);}
        k=p.v.size();
        p.cyl(Z*1.391f,.044f,.245f,bone,n);
        if(!l)for(int i=0;i<3;i++)p.cyl(Z*(1.388f+.034f*i),.057f,.022f,porcelain,10);
        if(!skirt&&!coat&&!l){
            for(int j=0;j<6;j++)p.ring(Z*(1.328f-j*.05f),X*((.16f-j*.014f)*body),Y*(.092f-j*.0043f),.012f,bone,14,4);
            p.cyl(Z*1.117f,.044f,.42f,bone);
            // The open waistcoats leave the ribs visible at the front.
            Mat chaleco=main.dim(1.43f);
            auto pt=[&](float angle,float h,float gap=0.f){
                float r=1.f-.213f*sinf(PI*(h-.941f)/.438f);
                return V{(.178f*body*r+gap)*sinf(angle),-(.131f*r+gap)*cosf(angle),h};
            };
            for(float sign:{-1.f,1.f}){
                for(int k=0;k<8;k++){
                    float a=k/8.f,b=(k+1.f)/8.f;
                    auto curve=[&](float u,float v,float g=0.f){
                        float d=.47f-.271f*sinf(PI*v)+.228f*v;
                        return pt(lerp(d,PI,u)*sign,.964f+.409f*v-.036f*u*u*v,g);
                    };
                    for(int j=0;j<11;j++){
                        float z=j/11.f,q=(j+1.f)/11.f;
                        p.quad(curve(z,a),curve(z,b),curve(q,b),curve(q,a),chaleco);
                        if(k==0||k==7)p.rod(curve(z,k?1:0,.003f),curve(q,k?1:0,.003f),.004f,accent,4);
                    }
                    p.rod(curve(0,a),curve(0,b),.0087f,band);
                    if(k%2==0)p.ball(curve(.057f,a,.003f),.0118f,gilt,6,4);
                    if(k==3||k==1||k==7){
                        for(int j=0;j<11;j++){
                            float z=(j+.5f)/11.f;
                            p.ball(curve(z,a,.003f),.0058f,k==7?gilt:accent,5,4);
                        }
                    }
                }
                p.tube({0,-.068f,1.361f},{sign*.081f,-.107f,1.359f},.015f,.039f,band,9);
            }
            p.cyl({0,0,.951f},.136f*body,.052f,accent,16);
            p.ball({0,-.081f,1.359f},{.026f,.025f,.025f},gilt);
            for(int s:{-1,1})p.rod(Z*1.359f,Z*1.351f+X*(.172f*s*body),.026,bone);
        }else{
            p.revolve({},{{.118f*body,.866f},{.153f*body,.92f},{.097f*body,1.056f},{.152f*body,1.234f},{.162f*body,1.31f},{.119f*body,1.362f},{.051f,1.387f}},main,n);
            p.cyl(Z*(skirt?1.016f:.937f),.127f*body,.084,skirt?accent:lining,n);
            if(l<2){
                if(skirt){
                    p.tube(Z*1.307f,Z*1.373f,.183f*body,.114f*body,lining,n*2);
                    p.ring(Z*1.322f,X*.176f*body,Y*.176f*body,.011f,accent,n*2,4);
                    if(l==0)for(int i=0;i<9;i++){
                        V a=polar(lerp(.33f,PI-.33f,i/8.f),.161f*body);
                        a.y=-a.y;p.ball(a+Z*(1.361f+a.y*.55f),.017f,gilt,5,4);}
                }else{
                    float w=.116f*body;
                    p.tri(V{-w,-.127f*body,1.353f},V{w,-.127f*body,1.353f},V{0,-.167f*body,1.119f},shell);
                    for(int s:{-1,1}){
                        p.tri({s*w,-.135f*body,1.351},{s*w,-.149f*body,1.241},{0,-.163f*body,1.146},lining);
                        p.tube({0,-.145f*body,1.323},{s*.093f,-.161f*body,1.325},.019,.044,blackTie?ink:band,n);
                    }
                    if(!l)for(int j=0;j<3;j++)p.ball(V{.016f,-(.14f-j*.011f)*body,1.174f-.061f*j},.011f,gilt,6,4);
                }
            }
        }
        if(!skirt)p.ball(Z*.894f,{.147f*body,.115f,.093f},pants,n,5);
        tag(p,k,13);
        for(int j=0;j<2;j++){
            float s=j?1.f:-1.f;
            V hip{s*.081f,0,.892f},knee{s*.095f,-.069f,.496f},ankle{s*.096f,0,.122f};
            if(!skirt||l==0){
                k=p.v.size();
                if(!skirt){
                    p.tube(hip,knee,.086f*body,.055f,pants,n);
                    p.ball(knee,.057f,pants,n,5);
                    if(l==0&&style==1)p.beam(hip+X*(s*.081f),knee+X*(s*.054f),.012f,gilt);
                }
                tag(p,k,1+j);k=p.v.size();
                if(!skirt&&style!=3){
                    p.tube(knee,ankle,.058f,blackTie?.082f:.056f,pants,n);
                    if(l==0&&style==1)p.beam(ankle+X*(s*.051f),knee+X*(s*.054f),.012f,gilt);
                }else{
                    p.tube(knee,ankle,.028f,.018f,bone,n);
                    if(!l)p.rod(knee+X*s*.024f,ankle+X*s*.018f,.009f,porcelain);
                }
                tag(p,k,3+j);k=p.v.size();
                p.ball(ankle+V{0,-.042,-.056},{.059,.123,.055},shoe,n,6);
                if(!l)p.ball(ankle+V{0,-.057,-.09},{.059,.126,.016},darkWood,10,4);
                tag(p,k,5+j);
            }
            V shoulder{s*.173f*body,0,1.314f},elbow=shoulder+V{s*.041f,0,-.302f},wrist=elbow+V{-.016f*s,-.096f,-.248f};
            k=p.v.size();
            if(skirt||coat||uniform){
                p.ball(shoulder,V(skirt?.091f:.073f),main,n,6);
                p.tube(shoulder,elbow,.064f,.042f,main,n);
                if(skirt)p.tube(lerp(shoulder,elbow,.23f),lerp(shoulder,elbow,.434f),.064,.079,lining,n);
            }else p.tube(shoulder,elbow,.024,.018,bone,n);
            p.ball(elbow,.034f,bone,n,4);
            if(skirt||!coat){
                p.rod(elbow,wrist,.017f,bone,n);
                if(l==0)p.rod(elbow+X*(s*.02f),wrist+X*(s*.012f),.011f,bone,6);
            }else{
                p.tube(elbow,wrist,.045,.041,main,n);
                if(!l)p.cyl(wrist+Z*.026f,.046f,.051,pearl,8);
            }
            if(l<2){
                p.ball(wrist-Z*.033f,{.032f,.046f,.052f},bone,n,5);
                if(!l)for(int i=0;i<4;i++){
                    V palm=wrist-Z*.059f+Y*((i-1.5f)*.016f);
                    p.rod(palm,palm+V{-.013f*s,-.012f,-.051f},.007f,porcelain,5);
                }
            }
            if(cargo&&j){
                V c=wrist+V{.046,-.013,-.282};
                p.box(c,{.159,.479,.32},suitcase);
                if(l<2){
                    p.ring(c+Z*.157f,X*.009f+Y*.079f,Z*.079f,.014f,darkWood,10,5,0,PI);
                    for(int k:{-1,1})p.box(c+Y*k*.127f,{.170,.029,.332},darkWood);
                }
            }
            tag(p,k,7+j);
        }
    }
};
struct Ensemble{
    World& w;vector<Asset*> people;
    Ensemble(World& w,bool formal=false):w(w){
        for(int id=0;id<40;id++){
            Dress d(id);
            if(formal&&!d.uniform){
                Rng g(id*833+13139);
                d.cargo=false;d.coat=true;d.blackTie=id%5!=0;d.style=id%3;
                if(d.skirt){
                    d.hat=id%10==0;d.bob=id%12!=0;d.frills=id%6==0;
                    d.flare=g(.234f,.406f);
                    d.main=Mat(g.pick({0x113e4bu,0x7c1036u,0x470d34u,0xc02e32u,0xd49c72u,0x472753u,0x134581u,0x2c686bu,0x5a3189u,0xb8154cu,0xb29d92u}),.018f);
                    d.lining=d.main.dim(1.731f);
                    d.accent=Mat(g.pick({0xffb05cu,0xf3d6a2u,0xeebf72u,0xa94843u,0x802c37u,0x794373u}),.04f,Gold);
                    d.floral=Mat(g.pick({0xd71139u,0xe44a18u,0xf51151u,0xce0081u,0xff6e29u}),.051f);
                }else{
                    d.hat=id%5==0||id%7==0;d.hatwidth=g(.201f,.329f);
                    d.main=Mat(g.pick({0x141524u,0x282033u,0x211635u,0x15202cu,0x1e2842u,0x381633u,0xf4d3a8u,0x352d4bu,0x381229u}),.012f);
                    d.lining=d.main.dim(.526f);
                    d.straw=Mat(0x23182d,.008f);
                    d.pants=d.main.dim(.89f);
                }
            }
            auto a=w.model(d.uniform?"Agente de aduana":formal?(d.skirt?"Invitada":"Invitado"):d.skirt?"Viajera":"Viajero",4,[&](Part& p,int l){
                if(l==3){
                    p.ball({0,0,1.591},{.167,.18,.213},bone,5,3);
                    if(d.hat)p.cyl({0,0,1.76},d.hatwidth,.081,d.straw,6);
                    p.tube({0,0,.02},{0,0,1.404},d.skirt?d.flare:.134f,.139f,d.main,5);
                    return;
                }
                d.build(p);
            });
            a->gates={.067f,.019f,.0064f};people.push_back(a);
        }
    }
    void local(int id,V center,float yaw,float height,float seed,V tint=white){
        people[id]->add(Pose(center,yaw,V(height)),tint,2.f+fract(seed));
    }
    void gathering(V c,int n,float radius,U seed,bool look=false,float face=0){
        Rng g(seed);
        for(int j=0;j<n;j++){
            float a=(j+g.s(.128f))*tau/n+(seed%9821u)*.09185f;
            V base=c+polar(a,radius+g.s(.074f));
            float yaw=look?face+g.s(.236f):a-PI*.5f+g.s(.261f);
            float size=g(.79f,1.077f);if(j>1&&g.yes(.24))size*=.71f;
            local(g.n(38),base,yaw,size,g.f(),white+g.in(.17f));
        }
    }
    void stroll(V a,V b,float distance,float speed,int id,float scale=1,U seed=121){
        Asset* actor=people[id];float len=dist(a,b);
        V n=(b-a)/len;float yaw=atan2f(n.x,-n.y);
        float phase=fract(seed*.813f);float stride=1.191f*scale;
        w.motion.emplace_back([=](float t){
            float d=distance+t*speed;
            float u=fract(d/len);
            float q=fract(phase+d/stride);
            actor->move(Pose(lerp(a,b,u),yaw,V(scale)),white,q);
        });
    }
    void cross(Flor f,int index){
        Rng r(7412+index*1479);
        int ways=index==0?4:2;
        float limit=index==0?615.f:608.f;
        for(int dir:{-1,1})for(int lane=0;lane<ways;lane++){
            int groups=index==0?21:index<=3?36:22;
            float pitch=(limit+(index?18.f:55.f))/groups;
            float streamSpeed=r(.951f,1.42f);
            for(int j=0;j<groups;j++){
                float phase=(j+r(.08,.87))*pitch;
                if(index&&r.yes(index<4?.171f:.31f))continue;
                int count=r.pick({1,1,1,2,2,2,3});
                float xBase=(index?1.84f+3.04f*lane:1.32f+1.95f*lane)+r.s(.249f);
                if(count>1&&index==0&&dir<0)count=1;
                if(count==3&&(!index||lane==1)&&r.yes(.42f))count=2;
                if(!index&&phase>208.f&&phase<303.f){
                    if(dir<0&&phase>239&&phase<265)continue;
                    if(dir>0&&phase>245&&phase<278)continue;
                }
                for(int k=0;k<count;k++){
                    float row=(k-(count-1)*.5f);
                    float size=k==2?r(.532f,.786f):r(.804f,1.081f);
                    float d0=phase+r.s(.44f);
                    // The main lane starts 55 m inside the gate. Set the gap
                    // around the travelling pair in bridge-distance units.
                    if(!index){
                        float inc=d0-55.f;
                        if(dir<0&&inc>229.f&&inc<247.f)d0-=12.47f;
                        if(dir>0&&inc>250.f&&inc<260.f)d0-=29.072f;
                        if(dir>0&&inc>260.f&&inc<280.f)d0+=24.88f;
                    }
                    float offset=row*.869f;
                    float walk=r.f();
                    int id=r.n(38);Asset* actor=people[id];
                    float target=index?xBase:(dir<0?(lane/2+.5f)*Estacion::stride+.72f+(lane%2-.5f)*1.39f:(.5f+lane)*Estacion::stride-.49f);
                    float c=r(0,5);
                    V tint=white+r.in(.217f);
                    w.motion.emplace_back([=](float t){
                        if(!index)t-=83.83f*smooth(28.f,65.f,t);
                        float start=index?18.f:55.f;
                        float dist=d0-t*(streamSpeed*dir);
                        float s=wrap(dist,limit+start)-start;
                        float easeToGate=smooth(.7f,14.97f,-s);
                        float x=(lerp(xBase,target,easeToGate)+offset*(1.f-.068f*easeToGate)+.051f*sinf(.371f*t+c))*dir;
                        V pos=f.at(max(s,0.f),x);
                        if(s<0){pos=f.at(s,x);pos.z=f.gate.z+.099f*(1.-smooth(0,3,-s));}
                        else pos.z+=.117f-.069f*sq(x/(f.width*.5f));
                        float yaw=atan2f(f.side(s).y,f.side(s).x)+(dir>0?PI:0.f);
                        if(s<0&&s>-14.97f)yaw+=atanf((target-xBase)*6.f*(-s/14.97f)*(1.f+s/14.97f)/14.97f)*dir;
                        float stride=1.189f*size;
                        actor->move(Pose(pos,yaw,V(size)),tint,fract(walk+t*streamSpeed/stride));
                    });
                }
            }
        }
    }
    void arrivals(const Flowers& f){
        for(int k=0;k<int(f.crossings.size());k++)cross(f.crossings[k],k);
        Rng g(27124);
        float ground=Estacion::arrivalZ;
        for(int j=-2;j<4;j++){
            float x=(j+.5f)*Estacion::stride;
            local(j%2?38:39,{x+1.38f,-131.24f,ground},-.738f,.946f,g.f());
            if(j<0)continue;
            for(int k=0;k<(j==0?2:j==1?5:j==2?3:6);k++){
                float x1=x+1.304f+g.s(.108f),y=-135.9f-k*1.57f;
                local(g.n(38),{x1,y,ground},PI+g.s(.37f),g(.72f,1.044f),g.f());
            }
        }
        for(auto spot:{V{-32.37,-153.2},V{-19.51,-152.1},V{-27.32,-149.42},V{-17.74,-148.56},V{-27.3,-141.4},V{-18.48,-141.35},V{-34.66,-140.04},V{-24.34,-145.63}}){
            gathering(spot+Z*ground,g.i(2,4),g(.74f,.96f),g.bits());
        }
        for(auto c:{V{12.44,-153},V{27.32,-148.5},V{-14.14,-147.6},V{31.46,-153.13},V{-8.2,-138.32},V{16.99,-120.22},V{-8.37,-116.92},V{26.04,-117.54},V{-17.33,-115.91}}){
            gathering(c+Z*ground,g.i(2,4),.687,g.bits());
        }
        for(int i=0;i<6;i++){
            float x=i<3?-20.94f:-30.11f;
            V a={x,-114.2f,ground},b={x+.49f,-129.1f,ground};
            if(i>=3)std::swap(a,b);
            stroll(a,b,dist(a,b)*((i%3+.57f)/3),1.04f,g.n(38),g(.69f,1.044f),g.bits());
        }
    }
};
} // namespace Gente
