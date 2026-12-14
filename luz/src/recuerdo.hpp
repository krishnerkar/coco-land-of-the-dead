// A private corner. A five-string instrument, a straw hat, a faded serape,
// a stack of shellac records. The lake is visible between the broken boards.
#pragma once
#include "ribera.hpp"
namespace Recuerdo {
using namespace Orillas;
const Pose room{bay+V{10.643f,-32.14f,4.239f},.315f};
const Mat tejido(0x886261,0,31),laton(0xb68352,0,Gold),sepia(0x654335,0),dark(0x17121e),barniz(0x4f231c,0,Enamel);
void serape(Part& m){
    bool cheap=m.lod>0;
    int n=cheap?32:94,d=cheap?20:66;
    auto at=[](float s,float v){
        float t=2.f*s-1.f,weight=1-t*t;
        float f=v*2.f-1.f,ang=1.56f*f;
        float z=.416f+1.616f*(coshf(t*1.387f)-1.f)*.8721f;
        float fold=.023f*sinf(17.57f*f+1.6f*t)+.009f*sinf(45.3f*f+.81f*t)+.0134f*cosf(32.f*f+1.3f*t);
        float width=powf(sat(weight),.828f);
        float r=.468f*width*(.99f+.074f*sinf(5.32f*t));
        float dr=fold*width+.051f*sinf(6.28f*t)*weight;
        float a=ang+.086f*sinf(3.2f*t+.2f);
        float x=t*1.823f+f*.062f*width;
        float y=(r+dr)*sinf(a)+.013f*sinf(7.f*t+1.71f*f)*weight;
        z+=(r*.876f+dr*.63f)*(1-cosf(a))+.032f*f*weight;
        return V{x,y,z};
    };
    Rng r(10897);
    for(int y=0;y<d;y++){
        float f=(y+.5f)/d;
        float pattern=fabsf(f-.5f)*2.f;
        U col=pattern>.952f?0xedd8aa:pattern>.917f?0x3f3b4d:pattern>.862f?0x7d4b49:
            pattern>.781f?0xb28a6c:pattern>.653f?0x8b5a54:pattern>.591f?0xb49066:pattern>.558f?0x585075:pattern>.436f?0x9b6955:pattern>.302f?0xb29281:
            pattern>.257f?0x744357:pattern>.209f?0xaf8a69:pattern>.112f?0x554053:0x916d61;
        Mat yarn=Mat(col,0,31).dim(r(.872f,1.1f));
        for(int x=0;x<n;x++){
            float a=float(x)/n,b=(x+1.f)/n,t=float(y)/d,u=(y+1.f)/d;
            auto normal=[&](float a,float t){
                float ti=std::clamp(a,.003f,.997f);
                return unit(cross(at(ti+.002f,t)-at(ti-.002f,t),at(ti,t+.002f)-at(ti,t-.002f)));
            };
            U k=m.v.size();
            for(auto [a0,b0]:{std::pair<float,float>(a,t),{b,t},{b,u},{a,u}})m.v.emplace_back(at(a0,b0),normal(a0,b0),yarn,a0,b0);
            m.four(k,k+1,k+2,k+3);
        }
    }
    for(float f:{0.f,1.f}){
        m.path([&](float t){return at(t,f);},n,.015f,rope,7);
        if(!cheap)for(int j=2;j<108;j++){
            V p=at(j/110.f,f),q=at((j+1)/110.f,f);
            V b=(p+q)*.5f+V{r.s(.009f),r.s(.016f),-r(.027f,.061f)};
            m.rod(p,b,.0042f,rope,4);m.rod(q,b,.0042f,rope,4);
            if(j%2==0){
                m.ball(b,.007f,rope,5,4);
                for(int i=0;i<4;i++)m.rod(b,b+V{r.s(.009f),r.s(.01f),-r(.017f,.037f)},.002f,rope,4);
            }
        }
        V tie=at(f,.5f);
        V post{(2*f-1.f)*2.033f,.0f,2.181f};
        for(int j=0;j<5;j++)m.rod(tie+V{0,r.s(.021f),-.013f},post+V{0,r.s(.084f),r.s(.041f)},.012f,rope);
        for(int j=0;j<7;j++)m.ring(post-Z*.014f*(j-2),X*.11f,Y*.113f,.013f,rope,14,5);
        m.path([&](float u){return post+V{.068f,.113f,.01f}+V{.013f*sinf(6*u),.045f*sinf(3*u),-.497f*u};},14,.014f,rope,5);
    }
}
void sombrero(Part& p){
    Mat palm(0xc58e4e,0,32),chile(0x881c23,.016f),dorado(0xffab42,.067f);
    int n=p.lod?28:88;
    auto at=[](float f,float u){
        float a=f*tau;
        float r=u*(.384f+.021f*sinf(a*2+.1f)+.004f*sinf(a*8+.73f));
        float z=-.042f+.017f*u+.085f*powf(u,5.581f)-.038f*u*u*cosf(2*a+.04f)+.01f*u*sinf(5.f*a);
        return V{r*cosf(a)*1.084f,r*sinf(a),z};
    };
    Rng r(8823);
    for(int i=0;i<n;i++){
        float a=i/float(n),b=(i+1)/float(n);
        for(int j=4;j<16;j++){
            float u=j/16.f,v=(j+1)/16.f;
            p.quad(at(a,u),at(a,v),at(b,v),at(b,u),j==14?chile:j==13?dorado:palm.dim(.85f+.159f*(i%3)));
            if(!p.lod&&j==15&&i%2==1){
                V o=at(a,1);
                p.rod(o,o+polar(tau*a,r(.007,.022))+Z*r.s(.015),.0024,palm,4);
            }
        }
        p.rod(at(a,1),at(b,1),.009f,palm,6);
    }
    p.revolve({},{{.104f,-.023f},{.176f,-.032f},{.164f,.075f},{.143f,.151f},{.104f,.203f},{.088f,.216f},{.061f,.205f},{.0,.187f}},palm,n);
    p.tube(Z*.009f,Z*.059f,.174f,.17f,chile,n);
    for(float z:{.003f,.061f})p.ring(Z*z,X*(.175f-z*.084f),Y*(.175f-z*.084f),.0065f,dorado,n,5);
    for(int i=0;i<27;i++){
        float a=i*tau/27;
        V q=polar(a,.174f)+Z*.03f;
        V x=cross(Z,polar(a))*.009f;
        p.quad(q-Z*.018f,q+x,q+Z*.018f,q-x,dorado);
    }
    if(!p.lod){
        for(int i=0;i<3;i++){
            V p0{.119f+i*.021f,-.119f+.012f*i,.069f+i*.021f};
            Dueto::blooms(p,p0,unit(V{1,-1,.42f}),.034f-i*.003f,Mat(i==1?0xdc311eu:0xf89824u,.058f));
        }
    }
}
void gramophone(Part& p,V base){
    p.box(base+Z*.126f,{.573f,.501f,.233f},barniz);
    p.box(base+Z*.024f,{.617f,.557f,.036f},pilote);
    for(int j:{-1,1}){
        p.box(base+Z*.136f+X*j*.242f,{.037f,.527f,.228f},laton);
        p.box(base+Z*.127f+Y*j*.254f,{.434f,.026f,.173f},wood);
        p.box(base+Z*.126f+Y*j*.261f,{.328f,.031f,.09f},laton);
    }
    p.box(base+Z*.247f,{.61,.568,.032},laton);
    p.cyl(base+Z*.283f,.205f,.052f,iron,34);
    p.cyl(base-Y*.036f+Z*.317f,.219f,.009f,dark,54);
    p.cyl(base-Y*.036f+Z*.329f,.071f,.013f,bronze,24);
    p.cyl(base-Y*.036f+Z*.346f,.011f,.047f,gilt,9);
    V h=base+V{.201,.219,.278};
    p.cyl(h+Z*.213f,.025f,.47f,laton,10);
    p.rod(h+Z*.171f,base+V{.187f,-.041f,.402f},.017f,bronze);
    p.tube(base+V{.181f,-.034f,.365f},base+V{.15f,-.063f,.331f},.031f,.004f,laton,9);
    p.rod(base+V{-.264f,0,.121f},base+V{-.358f,0,.121f},.012f,bronze);
    p.rod(base+V{-.358f,0,.121f},base+V{-.358f,.047f,.014f},.012f,bronze);
    p.tube(base+V{-.358f,.047f,.014f},base+V{-.423f,.047f,.014f},.012f,.023f,wood,7);
    V u=unit(V{-.839,-.429,.416}),v=unit(cross(Z,u)),z=cross(u,v);
    V center=h+Z*.476f;
    auto bell=[&](float x,float f){
        float t=tau*f;
        float r=(.031f+.281f*powf(x,3.041f))*(1+.061f*sinf(11*t));
        return center+u*(.681f*x)+r*(v*cosf(t)+z*sinf(t));
    };
    for(int i=0;i<55;i++){
        float a=i/55.f,b=(i+1)/55.f;
        for(int j=0;j<10;j++){
            float x=j*.1f;
            p.quad(bell(x,a),bell(x,b),bell(x+.1f,b),bell(x+.1f,a),laton.dim(.82f+.14f*(i%5)));
            if(!p.lod&&i%5==1)p.rod(bell(x,a),bell(x+.1f,a),.005f,gilt,5);
        }
        p.rod(bell(1,a),bell(1,b),.0087f,gilt);
    }
}
void candle(Part& m,V loc,float h,Rng r,bool live=true){
    Mat wax(r.pick({0xf0c88cu,0xfecf9du,0xe2a277u,0xe58966u}),live?.13f:0.f);
    float radius=r(.023f,.046f);
    V tip=loc+Z*h;
    m.cyl(loc+Z*.004f,radius*1.6f,.008f,bronze);
    m.tube(loc+Z*.007f,tip,radius,radius*.93f,wax,13);
    for(int i=0;i<9;i++){
        V d=polar(r.s(PI),radius*.982f);
        m.tube(tip+d-Z*r(.008f,.056f),tip+d,.0034f,.0082f,wax,6);
    }
    m.cyl(tip+Z*.011f,.003f,.026f,dark,7);
    if(live){
        m.ball(tip+Z*.031f,{.011f,.011f,.022f},Mat(0xff9226,3.15,33),8,6);
        m.ball(tip+Z*.015f,{.006f,.006f,.009f},Mat(0xffebbc,9,33),8,6);
        m.tube(tip+Z*.034f,tip+V{.006f,0,.073f},.011f,.0001f,{0xff8726,2.03f,33},9);
        m.bulb(tip+Z*.034f,.023f,{1,.541,.117},2.37f,1);
        m.lamp(tip+Z*.078f,{2.91f,.992f,.392f},1.79f,.197f);
    }
}
void bottle(Part& m,V o,Rng r,float size=1){
    Mat verde(r.pick({0x246354u,0x321e17u,0x124f51u,0x2c354fu}),.008f,Enamel);
    Part p;
    p.revolve({},{{.00,.01},{.043,.01},{.048,.021},{.048,.178},{.02,.218},{.018,.294},{.021,.294},{.021,.306},{.016,.306},{.016,.29}},verde,16);
    p.tube(Z*.065,Z*.139,.049,.049,{0xe0b773,0},16,false);
    p.tube(Z*.118,Z*.127,.051,.051,{0x9e231a},16,false);
    p.cyl(Z*.309,.014,.026,rope);
    m.append(p,Pose(o,r.s(PI),V(size)));
}
void petals(Part& p,V center,float rr,Rng r,int n,bool low=false){
    for(int j=0;j<n;j++){
        V d=r.around(rr);
        V o=center+d+Z*r(.0011f,.0043f);
        V a=polar(r.s(PI),r(.011f,.021f)),b=cross(Z,a)*r(.32f,.64f);
        float h=r(.001f,.014f);
        Mat mat(r.pick({0xffad39u,0xec681bu,0xff8e22u,0xf8ac2bu}),r(.14f,.51f));
        p.quad(o-a+Z*.001f,o-b,o+a+Z*h,o+b,mat);
    }
}
// Small framed tintype. Relief figures and gilt lines are real geometry.
void portrait(Part& p,V base,float yaw,float scale, int variation=0){
    Part m;
    V o=Z*.194f;
    Mat amber(0xdea25d,.081f),papel(0xfbdaa0,.112f),wine(0x6c3941,0),cocoa(0x4d3132,.038f);
    m.box(o,{.28,.037,.368},wood);
    m.box(o-Y*.02,{.273,.019,.365},gilt);
    m.box(o-Y*.029,{.256,.015,.346},barniz);
    m.box(o-Y*.037,{.238,.012,.324},papel);
    m.box(o-Y*.044,{.213,.005,.29},amber);
    m.ball(o-Y*.046,{.101f,.001f,.131f},sepia,48,20);
    Mat ink(0x2c1f29,.03f),rojo(0xb33827,.053f),light(0xf7e6bc,.052f);
    m.ring(o-Y*.047f,X*.103f,Z*.135f,.0016f,cocoa,53);
    for(int j=0;j<74;j++){
        float a=tau*j/74;
        m.ball(o-Y*.046f+.099f*X*cosf(a)+.128f*Z*sinf(a),.00111f,papel,7,5);
    }
    for(float sign:{-1.f,1.f}){
        float h=sign>0?.018f:-.008f;
        V head=o+V{sign*.041f,-.05f,.033f+h};
        Mat suit=sign>0?wine:cocoa;
        m.ball(head+Z*.012f,{.037f,.002f,.039f},papel,23,10);
        m.ball(head-Z*.019f-Y*.001f,{.0291f,.002f,.024f},papel,19,8);
        for(float i:{-1.f,1.f}){
            V e=head+V{i*.015f,-.003f,.006f};
            m.ball(e,{.0095f,.0007f,.012f},cocoa,13,7);
            m.ball(e-Y*.001f,{.0054f,.0007f,.0051f},papel,9,5);
            m.ball(e-Y*.002f+X*(-sign*.00145f),{.00382f,.0007f,.0041f},ink,11,6);
            m.ball(e-Y*.003f+V{-.001f,0,.0016f},.00129f,light,7,5);
            m.ring(e-Y*.003f+Z*.012f,X*.0096f,Z*.0048f,.00113f,cocoa,11,5,.29f,2.71f);
            m.ball(head+V{i*.026f,-.003f,-.008f},{.0104f,.001f,.004f},papel,12,6);
            if(sign<0){
                for(int k=0;k<9;k++){
                    float a=k*.51f-.61f;
                    m.ball(e-Y*.001f+V{i*.012f*cosf(a),0,.014f*sinf(a)},{.00161f,.00061f,.00159f},rojo,7,4);
                }
                V loc=head+V{i*.031f,-.004f,-.008f};
                m.rod(loc,loc-Z*.014f,.0012f,amber);
                m.ball(loc-Z*.016f,{.003f,.001f,.004f},rojo,8,6);
            }else {
                m.path([&](float u){return head+V{i*u*.0181f,-.005f,-.0163f+.00271f*sinf(u*PI)-.002f*u};},8,.0031f,cocoa,4);
            }
        }
        m.ball(head-Y*.004f-Z*.009f,{.005f,.0008f,.006f},cocoa,7,5);
        m.path([&](float u){return head+V{(u-.5f)*.043f,-.004f,-.029f+.018f*sq(u-.5f)};},9,.0017f,cocoa,5);
        for(int j=-3;j<=3;j++)m.rod(head+V{.0045f*j,-.0054f,-.032f+.000232f*sq(j)},head+V{.0045f*j,-.0054f,-.026f+.000232f*sq(j)},.00052f,ink,5);
        if(sign>0){
            m.ball(head-Y*.003f+Z*.061f,{.032f,.001f,.021f},cocoa,15,6);
            m.ball(head-Y*.004f+Z*.044f,{.057f,.001f,.008f},wine,22,6);
            m.box(head-Y*.004f+Z*.053f,{.064,.003,.006},amber);
        }else{
            m.ball(head-Y*.003f+Z*.041f,{.043f,.001f,.016f},cocoa,19,6);
            for(float s:{-1.f,1.f})for(int j=0;j<6;j++)m.ball(head+V{s*.034f,-.003f,.033f-.0047f*j},{.007f,.0012f,.009f},cocoa,12,5);
            for(int i=0;i<5;i++){
                V o=head+V{(i-2)*.014f,-.006f,.061f-.004f*abs(i-2)};
                for(int j=0;j<6;j++)m.ball(o+V{cosf2(j/6.f)*.0067f,0,sinf2(j/6.f)*.0067f},{.004f,.0007f,.004f},i%2?rojo:amber,9,4);
                m.ball(o-Y*.002f,.0031f,gilt,9,5);
            }
        }
        m.ball(head-Z*.087f-Y*.004f,{.057,.002f,.044},suit,16,8);
        m.tri(head+V{-.018f,-.007f,-.049f},head+V{.018f,-.007f,-.049f},head+V{0,-.007f,-.09f},papel);
        if(sign>0){
            V knot=head+V{0,-.009f,-.058f};
            m.ball(knot,.00381f,rojo,8,4);
            for(float side:{-1.f,1.f})m.tri(knot,knot+V{.012f*side,0,.006f},knot+V{.012f*side,0,-.006f},rojo);
            for(int j=0;j<3;j++)m.ball(knot-Z*(.032f+.011f*j),.0018f,light,9,6);
        }else{
            m.ring(head+V{0,-.009f,-.061f},X*.028f,Z*.017f,.0013f,light,16,5,PI,2*PI);
            for(int j=0;j<=12;j++){
                float a=PI+j*PI/12;
                m.ball(head+V{cosf(a)*.028f,-.009f,-.061f+.017f*sinf(a)},.0026f,rojo,7,4);
            }
        }
    }
    for(auto& v:m.v)if((v.type&255)==0)v.type=34;
    for(int u:{-1,1})for(int v:{-1,1}){
        V c=o+V{.122f*u,-.053f,.163f*v};
        m.ball(c,.009,gilt,9,4);
        m.ring(c+V{-.021f*u,0,-.021f*v},X*.013f,Z*.014f,.0026f,gilt,11);
    }
    m.beam(Z*.247f,{0,.126f,0},.046f,.009f,wood);
    V y=unit(V{0,1,-.139f}),z=cross(X,y);
    p.append(m,Pose(base,yaw)*Pose({},X*scale,y*scale,z*scale));
}

void marigold(Part& p,V c,V n,float radius,Mat mat){
    Rng r(int(123456*c.x)^int(19837*c.y));
    V x=unit(cross(n,X)),y=unit(cross(n,x));
    p.ball(c-n*(.19f*radius),radius*.603f,mat.dim(.43f),12,6);
    int k=76;
    for(int j=0;j<k;j++){
        float w=(j+.4f)/k;float h=1-1.117f*w;
        float a=j*2.39996f+r.s(.19f);
        V d=cosf(a)*x+sinf(a)*y,t=cross(n,d);
        V norm=d*sqrtf(1-h*h)+n*h;
        V base=c+n*.026f*radius+norm*radius*.379f;
        V run=norm*radius*r(.451f,.761f);
        V side=t*radius*r(.091f,.216f);
        V bend=cross(norm,t)*r(.074f,.182f)*radius;
        Mat shade=mat.tint({1,r(.39f,1.37f),r(.55f,1.12f)}).dim(r(.72f,1.17f));
        V b=base+run*.78f;
        V peak=base+run+bend;
        p.quad(base-.27f*side,base+.27f*side,b+side,b-side,shade.dim(.82f));
        p.quad(b-side,b+side,peak+.86f*side,peak-.86f*side,shade);
        for(int k=-1;k<2;k++)p.tri(peak+side*((k-.5f)*.567f),peak+side*((k+.5f)*.567f),peak+side*(k*.567f)+run*r(.051f,.154f),shade);
    }
}
void hamaca(Part& p){
    Rng r(7171);
    Part ham(p.lod);serape(ham);
    p.append(ham,{});
    // Vihuela nestled against the folds. Orient the neck towards the opening in the roof.
    Part guitar(p.lod);Dueto::vihuela(guitar);
    float a=.656f;
    V x=V{cosf(a),-.042f,sinf(a)},y=unit(V{.151f,.943f,-.171f}),z=unit(cross(x,y));y=cross(z,x);
    V o{.237f,.022f,.859f};
    Pose lean(o,x*1.251f,y*1.251f,z*1.251f);
    lean.p-=lean.dir({-.069f,-.276f,1.16f});
    p.append(guitar,lean);
    Part hat(p.lod);sombrero(hat);
    V axis=unit(V{.987f,.083f,-.429f}),transverse=unit(V{-.012f,1,.039f});
    p.append(hat,Pose({-.515f,-.018f,.819f},axis*.94f,transverse*.94f,unit(cross(axis,transverse))*.94f));
}
void interior(Part& p){
    Rng r(361237);
    // Crates of long-forgotten things.
    for(int j=0;j<6;j++){
        V c=-X*1.323f+Z*(.601f+.041f*j);
        V loc={-1.572f-.311f*(j%2),.631f+.486f*(j/2),0};
        timberBox(p,loc,{.489f,.432f,.421f},r,true);
        if(j%3==0)timberBox(p,loc+Z*.456f,{.413f,.396f,.347f},r,true);
    }
    V caja{1.65f,-.729f,.0f};
    timberBox(p,caja,{.923f,.711f,.688f},r,true);
    gramophone(p,caja+Z*.724f);
    timberBox(p,caja+V{.063f,-.695f,0},{.701f,.659f,.523f},r,true);
    if(!p.lod){
        for(int i=0;i<7;i++){
            V v=caja+V{r.s(.016f),-.674f+r.s(.031f),.561f+i*.017f};
            p.box(v,{.429f,.431f,.016f},Mat(r.pick(coats),0),r.s(.12f));
            p.cyl(v+Z*.0091f,.162f,.0039,blackIron,32);
            p.cyl(v+Z*.0113f,.053f,.0041f,gilt,18);
        }
        bottle(p,caja+V{.239f,-.896f,.567f},r,1.28f);
    }
    V table{-1.214f,-1.227f,.704f};
    p.box(table-Z*.053f,{1.237f,.619f,.091f},pilote);
    for(int j=-1;j<2;j++)p.box(table+Y*(j*.213f),{1.298f,.21f,.062f},timber(r,wet));
    for(int u:{-1,1})for(int v:{-1,1}){
        V a=table+V{u*.536f,v*.259f,-.014f};
        p.tube(a-Z*.721f,a,.027,.054,pilote,9);
        p.cyl(a-Z*.14,.063f,.029f,laton);
    }
    V o1=table+Z*.034f;
    if(p.lod<1){
        portrait(p,o1+V{-.049f,.064f,0},.223f,1.13f);
        candle(p,o1+V{.213f,-.091f,0},.187f,r.bits());
        candle(p,o1+V{.322f,-.131f,0},.101f,r.bits());
        candle(p,o1+V{.41f,.078f,0},.127f,r.bits(),false);
        petals(p,o1+V{.311f,-.068f,0},.211f,r.bits(),81);
        petals(p,o1+V{-.162f,-.093f,0},.208f,r.bits(),68);
        for(auto b:{V{.428f,-.071f},V{.351f,-.182f},V{-.258f,-.184f},V{-.183f,-.146f}})marigold(p,o1+b+Z*.04f,unit(V{0,-.671,1}),r(.041f,.068f),Mat(0xff7619,.176f));
        bottle(p,o1+V{-.45f,.169f,0},r,1.16f);
        bottle(p,o1+V{-.293f,.073f,0},r,.743f);
        p.cyl(o1+V{-.432f,-.163f,.054f},.056f,.107f,{0x547579,.022f,Enamel},16);
        p.ring(o1+V{-.489f,-.16f,.051f},X*.04f,Z*.038f,.01f,edge,12);
        p.cyl(o1+V{-.432f,-.163f,.107f},.052f,.005f,dark,16);
    }
    // Unravelled strands at the open edge of the back wall.
    if(p.lod==0){
        for(int i=0;i<5;i++){
            V pt{-1.861f+.079f*i,.03f,2.392f};
            float end=r(.45f,.974f);
            p.rod(pt,pt-Z*end,.005f,rope,4);
            for(float h=.056f;h<end-.1f;h+=.067f)p.ball(pt-Z*h,.014f,i%2?laton:wood,6,4);
            p.ring(pt-Z*end,X*.042f,Z*.05f,.008f,bronze,12);
            p.tube(pt-Z*(end+.107f),pt-Z*(end+.04f),.036f,.017f,laton,9);
        }
        for(int i=0;i<79;i++){
            V o{r.s(2),r(-1.64f,1.38f),r(.46f,2.72f)};
            p.bulb(o,r(.0012f,.0043f),r.yes(.34f)?fuego:luna,r(.59f,1.6f),7);
        }
    }
    luz(p,{1.671f,.11f,2.069f},.546f);
    luz(p,{-1.813f,-2.708f,1.873f},.351f);
}
void structure(Part& m){
    Rng r(1475);float height=room.p.z-bay.z;
    deck(m,{0,-1.63f,-height},5.316f,6.371f,height,r.bits(),true);
    for(int s:{-1,1}){
        float a=s*2.034f;
        auto beam=[&](V p,V q){m.beam(p,q,.151f,.166f,timber(r,sawn));};
        beam({a,0,-.163f},{a+.04f,.013f,2.627f});
        beam({a,0,1.956f},{a-s*.592f,.0f,2.508f});
        for(float y:{-4.28f,-2.01f,1.17f})beam({s*2.196f,y,-.141f},{s*2.208f,y,2.671f});
        for(int j=0;j<17;j++){
            float z=.08f+j*.156f;
            Mat mat=timber(r);
            V o{s*(2.158f+r.s(.03f)),r(.953f,1.361f),z};
            m.beam(o,o-Y*r(5.257,5.597),.039f,r(.137f,.152f),mat);
            if(j>1&&j<13&&j%5!=0){
                V q=o-X*r(.173f,.617f)*s;
                m.beam(o,q,.052f,.152f,timber(r));
                for(int k=0;k<4;k++){
                    V side=q+Z*r.s(.067f);
                    m.tri(side-Z*.021f,side+Z*.023f,side-X*(s*r(.039f,.331f))+Z*r.s(.031f),mat);
                }
            }
            if(j<2||j>=13)m.box({0,1.189f,z+r.s(.012f)},{4.474f,.071f,.146f},mat);
        }
        m.beam({a,1.113f,2.471f},{a,-4.671f,2.467f},.164f,.167f,edge);
        m.beam({a,1.161f,.011f},{a,-1.217f,1.971f},.091f,.123f,pilote);
        V ridge{.03f,-4.718f,3.496f};
        sheets(m,ridge,ridge+Y*(s>0?5.17f:4.39f),V{s*2.623f,0,-.833f},Mat(0x575260,0,Enamel),r.bits());
        m.beam({a,1.21f,2.438f},{.078f,1.012f,3.497f},.13f,pilote);
        // A reinforcement under the deck.
        m.beam({s*2.382f,-4.63f,-height},{s*2.478f,-1.296f,-.24f},.171f,pilote);
        m.beam({s*2.382f,-1.392f,-height},{s*2.478f,1.259f,-.24f},.171f,pilote);
        m.beam({s*2.382f,1.23f,-height},{-s*2.398f,1.289f,-.24f},.171f,pilote);
    }
    for(float y:{-4.18f,-2.f,0.f,1.29f})m.box({0,y,2.442f},{4.648f,.142f,.162f},edge);
    facade(m,Pose({0,-4.277f}),4.49f,2.492f,2,r.bits(),false);
    m.rod({1.671f,.11f,2.414f},{1.671f,.11f,2.181f},.011f,iron);
    m.rod({-1.813f,-2.708f,2.671f},{-1.813f,-2.708f,2.013f},.011f,iron);
    for(int j=0;j<13;j++){
        V center{-1.368f,-4.894f,-j*.264f};
        m.box(center+V{2.81f+.19f*j,0,0},{.327f,.701f,.076f},timber(r));
    }
    for(int s:{-1,1}){
        V a{1.392f,-4.874f+s*.257f,-.124f};
        m.beam(a,a+V{2.316f,0,-3.16f},.123f,pilote);
    }
}
void build(World& w){
    auto* ham=w.model("La última canción",2,[](Part& p,int l){hamaca(p);});
    ham->gates={.181f,.042f,.01f};
    w.motion.emplace_back([=](float t){
        float a=.024f*sinf(t*2.422f)+.004f*cosf(t*3.171f);
        V y{0,cosf(a),sinf(a)},z=cross(X,y);
        ham->move(room*Pose((Z-z)*2.157f,X,y,z));
    });
    auto* decor=w.model("Reliquias",2,[](Part& p,int l){interior(p);});decor->gates={.218f,.043f,.01f};
    decor->add(room);
    auto* roomShell=w.model("La hamaca",2,[](Part& p,int l){structure(p);});roomShell->gates={.136f,.032f,.007f};roomShell->add(room);
    w.light(room({-.25f,1.56f,2.612f}),{.549,.978,2.661},6.461f,1.682f);
    w.light(room({-.079f,-.488f,2.377f}),{.314,.601,1.494},4.838f,1.191f);
    w.light(room({-.499f,-.25f,1.741f}),{.163,.296,.764},2.851f,.674f);
    w.light(room({.451f,-.72f,1.46f}),{.327,.486,.924},2.337f,.441f);
    w.light(room({-.115f,.211f,1.823f}),{.127,.161,.242},3.45f,.681f);
    w.light(room({1.39f,-1.237f,1.761f}),{.591,.197,.091},3.68f,.663f);
}
}
