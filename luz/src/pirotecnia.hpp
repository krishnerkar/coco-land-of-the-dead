#pragma once
#include "pasadizo.hpp"
namespace Chispa {
// A photographic exposure in three layers. The vector on every sample of
// a filament is identical. The vertex stage evaluates the complete arc at
// a fixed sub-frame delay and projects both ends of each luminous stroke.
enum Flor { SOL, ORQUIDEA, CEMPASUCHIL, SAUCE, CASCADA };
const V menta=rgb(0x50ffd1),aqua=rgb(0x3fcdff),coral=rgb(0xff375a),
        rosa=rgb(0xff487d),naranja=rgb(0xff6e18),oro=rgb(0xffae3a),
        perla=rgb(0xffedb4),plata=rgb(0xfff9ea),miel=rgb(0xff8a19),malva=rgb(0xd277ff);
struct Event{float at;V o;float size;V col,cores;Flor flower;float energy=1;float tilt=0;};
V esfera(float a,float h){return V{cosf(a),sinf(a),0}*sqrtf(max(0.f,1-h*h))+Z*h;}
void bloom(Part& m,Event e,int idx){
    Rng r(idx*73+8761);
    float R=e.size, relative=powf(R/34.f,.816f);
    bool royal=e.flower==CASCADA;
    bool longfall=e.flower==SAUCE||royal;
    bool flowers=e.flower==ORQUIDEA;
    bool flock=e.flower==CEMPASUCHIL;
    V base=e.col;
    float breadth=r(.85f,1.07f), offset=r.s(.104f), angle=r(0,tau);
    int arms=royal?r.i(63,89):longfall?r.i(34,49):flowers?r.i(15,24):flock?r.i(11,17):r.i(29,47);
    V shear{r.s(.105f),r.s(.09f),r(.021f,.139f)};
    for(int i=0;i<arms;i++){
        // Some neighbouring threads share the same drift. Leave actual gaps
        // between the families of threads, especially along the crown.
        float h=r(-.94f,.98f);
        if(longfall)h=r(-.556f,.983f);
        if(flock)h=r(-.315f,.993f);
        float az=angle+r(0,tau);
        float power=r(.67f,1.12f)+offset*h;
        int sisters=flock?r.i(3,6):r.yes(royal?.54f:.28f)?r.i(2,4):1;
        V axis=esfera(az,h);
        axis.z*=breadth;
        V tint=r.yes(flowers?.276f:.086f)?e.cores:lerp(base,perla,r(0,.094f));
        if(royal)tint=lerp(base,perla,r(0,.312f));
        for(int k=0;k<sisters;k++){
            bool outer=k==0;
            V v=axis+shear+(outer?zero:r.in(flock?.127f:.047f));
            V vec=v*(R*power*(outer?1.f:r(.83f,1.096f)));
            float s=relative*(outer?r(.892f,1.253f):r(.47f,.916f));
            float strength=r(8.9f,24.2f)*(outer?1.f:.758f);
            V hot=lerp(tint,plata,r(.018f,flowers?.16f:.372f));
            m.bulb(vec,.115f*s,hot,strength,(longfall?14.f:12.f));
            V warm=lerp(tint,oro,longfall?.28f:.074f);
            bool intact=outer&&(longfall||r.yes(.74f));
            // Consecutive fractional values survive fp16 quantisation.
            for(int j=0;j<60;j++){
                float d=(j+.5f)/60;
                float falloff=.83f-.45f*d;
                bool pearl=j>8&&r.yes(.143f+.059f*d);
                if(j>4&&!intact&&r.yes(.36f+d*.339f))continue;
                V shade=lerp(warm,royal?miel:oro,d*(longfall?.833f:.136f));
                float gain=pearl?r(3.4f,12.9f):r(1.77f,5.57f)*(outer?1.f:.79f);
                float radius=(pearl?.1f:r(.060f,.086f))*s*(1.06f-.186f*d);
                m.bulb(vec,radius,shade,gain*falloff,(longfall?16.f:11.f)+float(j)/64.f);
            }
            if(outer&&longfall){
                // Glitter from the outside of a trail lingers independently.
                for(int j=0;j<28;j++){
                    float z=r(.016f,.975f);
                    m.bulb(vec,r(.04f,.089f)*s,lerp(oro,miel,r(.08f,.91f)),r(2.48f,14.61f),17.f+z);
                }
            }
        }
    }
    int count=royal?1275:flowers?760:longfall?530:flock?316:416;
    for(int j=0;j<count;j++){
        int inner=r.yes(flowers?.25f:.481f);
        float radius=inner?r(.128f,.561f):r(.57f,1.067f);
        V v=esfera(r(0,tau),r(-.998f,.993f));
        v.z*=breadth;
        V color=inner?e.cores:r.yes(.761f)?base:perla;
        float s=(r.yes(.054f)?.145f:r(.033f,.097f))*relative;
        m.bulb((v+shear)*R*radius,s,color,r(1.84f,16.11f),13.f+r(.0f,.978f));
    }
    // Rising comets travel on individual, slightly canted paths.
    V v{r.s(R*.213f),r.s(3.12f),-R*r(1.471f,2.28f)};
    for(int i=0;i<276;i++){
        float age=r.f();
        V u=v+r.in((.073f+1.029f*age)*relative);
        m.bulb(u,r(.032f,.079f)*relative,lerp(perla,miel,age),r(.7f,5.7f),15.f+.954f*age);
    }
    m.bulb(v,relative*.178f,perla,27.82f,15.f);
    m.bulb({},relative*1.61f,lerp(base,perla,.732f),12.49f,10.f);
    m.bulb({},relative*4.837f,base,1.183f,10.f);
}
void score(World& w){
    vector<Event> list;
    auto arena=[&](float t,V pos,float radius,V a,V b,Flor f,float l=1){
        list.push_back({t,Coliseo::plaza(pos),radius*1.158f,a,b,f,l*1.42f,Coliseo::giro});
    };
    // A single gold crown. Two replies at the edges. Repeated in the valley.
    arena(62.27,{-25,-102,51},24.2,oro,perla,CASCADA,1.27);
    arena(62.96,{42,-105,53},16.88,coral,oro,ORQUIDEA,1.4);
    arena(63.23,{64,-93,48},10.52,miel,perla,CEMPASUCHIL,1.16);
    arena(63.60,{-65,-112,61},14.12,coral,perla,ORQUIDEA,1.33);
    arena(64.75,{62,-123,69},21.64,oro,perla,SAUCE);
    arena(64.90,{18,-104,66},24.76,perla,oro,SAUCE,1.25);
    arena(65.14,{-62,-116,56},22.7,miel,perla,SOL,1.18);
    arena(65.33,{-8,-119,47},11.49,menta,oro,ORQUIDEA,1.72);
    arena(65.97,{-46,-106,68},19.52,coral,oro,ORQUIDEA,1.28);
    arena(66.03,{50,-94,46},14.51,coral,perla,CEMPASUCHIL);
    arena(66.13,{75,-112,49},13.51,oro,perla,SOL,1.31);
    arena(66.32,{-7,-109,66},28.47,oro,perla,CASCADA,1.27);
    auto show=[&](float t,V pos,float R,V a,V b,Flor f,float l=1,float angle=0){
        list.push_back({t,pos,R,a,b,f,l*(f==CASCADA?1.37f:1.61f),angle});
    };
    // The first volley is already in flower as the camera clears the tiers.
    show(65.86,{97,-92,234},36.15,oro,perla,SAUCE,1.21);
    show(66.23,{124,-109,226},22.2,coral,oro,ORQUIDEA,1.51);
    show(66.49,{-121,-94,242},26.62,miel,perla,SOL);
    show(67.029,{-46,-104,241},46.26,oro,perla,CASCADA,1.39);
    show(67.21,{-98,-119,213},18.31,rosa,oro,ORQUIDEA,1.51);
    show(67.49,{57,-78,224},19.7,aqua,plata,ORQUIDEA,1.24);
    show(68.19,{130,-66,265},23.53,menta,oro,SOL,1.16);
    show(68.324,{86,-79,243},24.93,coral,perla,CEMPASUCHIL,1.34);
    show(68.63,{115,-127,212},27.23,perla,oro,SAUCE,1.19);
    show(69.792,{-134,-91,256},36.64,coral,oro,SOL,1.13);
    show(70.031,{-84,-88,232},19.73,oro,perla,CEMPASUCHIL,1.31);
    show(70.123,{99,-125,207},18.41,oro,perla,SOL);
    show(70.515,{34,-102,212},49.34,oro,miel,CASCADA,1.32);
    show(70.981,{-93,-104,182},19.38,malva,perla,ORQUIDEA,1.34);
    show(71.43,{143,-103,206},28.19,coral,perla,ORQUIDEA,1.25);
    show(71.54,{101,-74,238},26.7,coral,oro,SOL,1.18);
    show(71.96,{-116,-120,214},36.7,miel,perla,SAUCE,1.29);
    show(73.68,{-63,-129,184},29.12,aqua,plata,ORQUIDEA,1.56);
    show(73.89,{-140,-83,223},38.06,oro,perla,CASCADA,1.39);
    show(74.007,{127,-89,238},45.47,perla,oro,SAUCE,1.16);
    show(74.28,{159,-112,193},24.72,miel,perla,CEMPASUCHIL,1.32);
    show(74.69,{68,-143,176},18.12,menta,perla,ORQUIDEA,1.42);
    show(75.26,{-22,-139,191},34.2,miel,oro,SAUCE,1.27);
    show(75.46,{-54,-122,215},25.57,coral,perla,CEMPASUCHIL,1.23);
    show(76.99,{-161,-116,184},29.31,miel,perla,SAUCE);
    show(77.32,{155,-146,179},25.11,coral,oro,CEMPASUCHIL,1.22);
    show(77.47,{-108,-142,197},21.82,coral,oro,SOL,1.26);
    show(77.75,{82,-126,182},40.33,oro,perla,CASCADA,1.38);
    show(77.867,{-72,-98,176},30.65,oro,perla,SAUCE,1.18);
    show(78.293,{33,-146,156},18.23,perla,oro,ORQUIDEA);
    show(78.731,{-29,-116,194},28.14,perla,oro,SOL,1.08);
    show(79.92,{142,-131,154},30.82,miel,oro,CEMPASUCHIL);
    show(80.011,{-156,-123,164},34.38,oro,perla,SAUCE,1.11);
    show(80.38,{-106,-111,151},20.68,coral,oro,ORQUIDEA,1.16);
    show(80.593,{31,-78,171},42.32,oro,perla,CASCADA,1.16);
    show(80.873,{86,-118,164},19.6,coral,oro,SOL,1.17);
    show(81.134,{-56,-146,138},22.69,perla,miel,SAUCE);
    show(83.96,{110,-148,142},28.79,oro,miel,SAUCE);
    show(84.22,{-126,-144,141},26.23,miel,oro,SAUCE);
    show(84.91,{-38,-143,154},30.49,oro,perla,SAUCE,1.05);
    for(int j=0;j<int(list.size());j++){
        Event e=list[j];
        auto a=w.model("Fiesta • luces "+std::to_string(j+1),1,[&](Part& m,int){bloom(m,e,j);});
        a->mask=0;a->dynamicTrace=false;
        w.motion.emplace_back([a,e,&w](float t){
            float dt=t-e.at;
            if(dt< -1.57f||dt>4.374f)return;
            a->move(Pose(e.o,e.tilt),white,dt,e.energy);
            if(dt<-.08f)return;
            V color=lerp(e.col,e.cores,.266f)*e.energy;
            w.flashes.push_back({Q(e.o,e.size),Q(color,dt)});
        });
    }
}
} // namespace Chispa
