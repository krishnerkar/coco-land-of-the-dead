#pragma once
#include "duet.hpp"
namespace Viajero {
// A small traveller. Cloth is cut on successive elliptical sections, with a
// continuous tangent frame to keep a soft, hand-sculpted profile at the folds.
struct Slice { float z,w,h,y=0,x=0; };
void loft(Part& m, const vector<Slice>& cuts, Mat a, int rings=32,float wrinkle=0){
    if(m.lod)rings=max(8,rings/2);
    int n=cuts.size();
    auto at=[&](int i,float t){
        auto [z,w,h,y,x]=cuts[std::clamp(i,0,n-1)];
        float r=1.f+wrinkle*(.71f*sinf(6*t+.46f*i)+.36f*sinf(13*t-.4f*i)+.17f*sinf(19*t+.34f*i));
        return V{x+r*w*cosf(t),y+r*h*sinf(t),z+wrinkle*.039f*sinf(8*t+1.27f*i)};
    };
    U start=m.v.size();
    for(int i=0;i<n;i++)for(int j=0;j<rings;j++){
        float t=tau*j/rings;
        V pos=at(i,t),nr=unit(cross(at(i,t+.015f)-at(i,t-.015f),at(i+1,t)-at(i-1,t)));
        m.v.emplace_back(pos,nr,a,float(j)/rings,float(i)/n);
        if(i){
            int k=start+(i-1)*rings+j,l=start+(i-1)*rings+(j+1)%rings;
            m.four(k,l,l+rings,k+rings);
        }
    }
    for(int j=0;j<rings;j++){
        float p=tau*j/rings,q=tau*(j+1)/rings;
        for(int i:{0,n-1}){
            V mid=V(cuts[i].x,cuts[i].y,cuts[i].z);
            if(i)m.tri(mid,at(i,p),at(i,q),a);else m.tri(mid,at(i,q),at(i,p),a);
        }
    }
}
const Mat cotton(0xac1021,.011,45),trim(0xa80c24,.014,45),fold(0xd91c31,.031,45),jean(0x26345b,.017,45),seam(0x676488,.034,45),cuff(0x424974,.028,45),boot(0x63293a,.025,Enamel),sole(0x291a31,.017),skin(0xd47552,.106),hair(0x1c0c19,.006,61);
void zapatillas(Part& p,float s){
    auto f=V{.082f*s,s*.084f,.0f};Part m(p.lod);
    loft(m,{{.0,.046,.092,.038},{.006,.054,.099,.04},{.018,.057,.104,.041},{.032,.058,.103,.039}},sole,28);
    loft(m,{{.026,.056,.101,.04},{.048,.054,.1,.041},{.062,.053,.087,.029},{.075,.049,.062,.006},{.103,.047,.05,.0003},{.129,.045,.048}},boot,26);
    loft(m,{{.105,.049,.053},{.114,.051,.054},{.135,.047,.053},{.14,.039,.044}},boot.dim(.73f),24);
    if(!p.lod){
        m.ring({0,.04,.025},X*.056f,Y*.104f,.0026f,Mat(0xb47556),36);
        for(int j=0;j<4;j++){
            V u{.023f,.074f-j*.007f,.071f+j*.0115f},b{-.023f,.074f-j*.007f,.071f+j*.0115f};
            m.rod(u,b,.0026f,Mat(0xb07d62),6);
            m.ball(u,.0046,bronze);m.ball(b,.0046,bronze);
        }
        m.rod({0,-.049,.042},{0,-.057,.107},.003f,bronze);
    }
    p.append(m,Pose(f,-.164f*s));
}
void piernas(Part& m){
    for(float s:{1.f,-1.f}){
        zapatillas(m,s);
        Part p(m.lod);
        loft(p,{{.127,.044,.046},{.174,.048,.047},{.185,.049,.052},{.193,.052,.05,-.004},{.214,.043,.046,.002},{.24,.052,.049,.003},{.286,.052,.054,.009},{.339,.048,.056,.017},{.359,.051,.061,.016},{.38,.049,.056,.009},{.438,.05,.057,-.003,-.012f*s},{.508,.043,.055,-.002,-.036f*s},{.601,.041,.057,-.002,-.043f*s}},jean,26,.048f);
        loft(p,{{.131,.044,.047},{.133,.052,.054},{.142,.051,.055},{.182,.054,.057},{.187,.046,.047}},cuff,22,.021f);
        if(!p.lod){
            p.ring({0,0,.137},X*.051f,Y*.054f,.0019,seam,30);
            p.path([s](float t){return V{(.048f+.004f*sinf(t*PI))*s,.01f*sinf(t*PI)-.024f*t*t,.186f+.337f*t};},15,.00178f,cuff,5);
        }
        V a{.082f*s,s*.084f,0};
        m.append(p,Pose(a,X,unit(Y+Z*(s*.14f)),unit(Z-Y*(s*.14f))));
    }
    m.ball({.0,0,.57},{.097,.076,.066},jean,24,13);
}
void mano(Part& p,V pos,float s){
    p.ball(pos,{.023,.036,.052},skin,17,11);
    p.ball(pos+Z*.031,{.024,.024,.03},skin,12,9);
    V t=pos+V{-.01f*s,.021f,-.001f};
    p.tube(t,t+V{-.012f*s,.031f,-.033f},.013,.0102,skin);
    p.ball(t+V{-.012f*s,.031f,-.033f},.0104,skin);
    for(int j=0;j<4;j++){
        float d=j/3.f;
        V u=pos+V{.004f*s,d*.048f-.023f,-.029f},a=u+V{.002f*s,.009f*d,-.019f-.008f*sin(d*PI)};
        V b=a+V{-.013f*s,.003f,-.012f-.012f*sinf(d*2.2f)};
        p.tube(u,a,.009f,.0086f,skin);
        p.tube(a,b,.0087f,.0071f,skin);p.ball(b,.0072f,skin,9,5);
    }
}
void sleeve(Part& m,float s){
    vector<Slice> v={{.545,.033,.036,.005,.19f*s},{.573,.045,.042,.002,.194f*s},{.594,.041,.043,-.004,.191f*s},{.614,.052,.048,-.008,.189f*s},{.632,.043,.046,-.008,.188f*s},{.661,.048,.05,-.014,.184f*s},{.712,.049,.047,-.026,.172f*s},{.727,.046,.05,-.025,.168f*s},{.754,.054,.048,-.021,.162f*s},{.801,.05,.055,-.016,.151f*s},{.869,.052,.059,-.006,.14f*s},{.931,.053,.05,-.004,.128f*s},{.954,.04,.041,-.004,.116f*s},{.968,.016,.017,.001,.109f*s}};
    loft(m,v,cotton,28,.038f);
    loft(m,{{.515,.031,.033,.012,.194f*s},{.519,.035,.035,.012,.194f*s},{.57,.038,.041,0,.19f*s},{.572,.034,.038,0,.19f*s}},trim,26,.036f);
    if(!m.lod){
        for(int j=1;j<v.size()-2;j++){
            auto at=[&](Slice q){return V{q.x+q.w*s*.931f,q.y-.32f*q.h,q.z};};
            m.rod(at(v[j-1]),at(v[j]),.0046f,Mat(0xf2bac5,.053),6);
        }
    }
    mano(m,{.198f*s,.018,.492},s);
}
void sudadera(Part& p){
    loft(p,{{.474,.113,.099,-.011},{.491,.125,.114,-.008},{.542,.128,.116,-.009},{.564,.126,.118,-.009},{.623,.121,.111,-.004},{.721,.116,.102},{.801,.128,.112,.002},{.878,.142,.112},{.922,.139,.103},{.953,.116,.093},{.968,.087,.077},{.982,.052,.051}},cotton,54,.024f);
    loft(p,{{.468,.119,.108,-.01},{.48,.122,.112,-.011},{.513,.126,.116,-.01},{.524,.125,.112,-.01}},trim,44,.02f);
    p.cyl({0,0,.984f},.06f,.125f,skin,21);
    p.tube({0,.117,.478},{0,.107,.955},.006,.004,Mat(0xee7b69),7);
    for(float s:{-1.f,1.f}){
        V a{s*.044f,.102f,.95f},b{s*.035f,.117f,.739f};
        p.rod(a,b,.0032f,Mat(0xffd272),6);p.ball(b,.007f,gilt);
    }
    loft(p,{{.885,.086,.067,-.041},{.893,.11,.092,-.042},{.916,.138,.126,-.042},{.954,.145,.14,-.036},{.969,.146,.148,-.022},{.996,.132,.136,-.014},{1.031,.149,.123,-.016}},trim,46,.036f);
}
void cara(Part& p,bool hood){
    V h{0,.032f,1.116};
    p.ball(h,{.139,.138,.162},skin,32,21);
    p.ball(h+V{0,.14,-.018},{.022,.02,.022},skin,14,9);
    p.ball(h+V{0,-.042,.034},V{.161,.154,.166}*(hood?.815f:1.f),hair,32,15);
    for(float s:{-1.f,1.f}){
        V e=h+V{.052f*s,.127f,.003};
        p.ball(e,{.033,.013,.025},Mat(0xffe8d9),24,13);
        p.ball(e+V{.001f*s,.009,.002},{.021,.01,.022},Mat(0x532833),24,13);
        p.ball(e+V{.001f*s,.016,.003},{.014,.006,.016},hair,18,11);
        p.ball(e+V{.006f,.021,.011},.0049f,Mat(0xfff2de,.83));
        p.path([&](float t){return h+V{(.019f+.066f*t)*s,.132f-.029f*t,.036f+.014f*sinf(PI*t)};},10,.0061,hair,6);
        p.ball(h+V{.14f*s,.018,-.026},{.024,.02,.031},skin,12,9);
    }
    p.path([&](float u){float t=u*2-1;return h+V{.034f*t,.121f-.001f*t*t,-.069f+.009f*t*t};},14,.0028,Mat(0x663031),6);
    Rng r(55);
    for(int i=-5;i<=5;i++){
        float f=i*.174f;
        V b=h+V{f*.14f,.124f*sqrtf(1.f-f*f),.103f};
        p.tube(b,b+V{-.052f,-.004,-r(.027,.053)},.023,.002,hair,11);
    }
    if(!hood){
        for(int j=0;j<39;j++){
            V q=polar(j*tau/39);
            V b=h+q*.125f+V{0,-.02f,.081f};
            p.ball(b,{.032,.039,.055},hair,15,11);
            p.tube(b,b+q*.031f-Y*.011f-Z*r(.042,.109),.028,.002,hair,11);
        }
        return;
    }
    // Hood with an open front edge and flat-felled rear seam.
    int n=p.lod?20:46,m=p.lod?16:32;
    auto form=[&](float a,float b){
        float v=sinf(b),f=.5f+.5f*v;
        float am=(v<-.1f?1.f-.13f*(-v-.1f):1.f);
        float t=a*(1.947f+.38f*sq(v));
        return V{.168f*sinf(t)*cosf(b)*am, .031f-.185f*cosf(t)*cosf(b)-.015f*(1-f),1.122f+.206f*sinf(b)};
    };
    int start=p.v.size();
    for(int i=0;i<=m;i++){
        float b=lerp(-1.33f,1.564f,float(i)/m);
        for(int j=0;j<=n;j++){
            float a=2.f*j/n-1;
            V v=form(a,b);
            V norm=unit(cross(form(a+.002f,b)-v,form(a,b+.002f)-v));
            int pt=p.v.size();p.v.emplace_back(v,norm,cotton,a,b);
            if(j&&i)p.four(pt-n-2,pt-n-1,pt,pt-1);
        }
    }
    for(float t:{-1.f,0.f,1.f})p.path([&](float u){return form(t,lerp(-1.33f,1.566f,u));},m,t?.008f:.0021f,t?fold:trim,7);
}
Pose hinge(V pivot,float tilt,float sway,float yaw){
    V x=polar(yaw)*cosf(sway)-Z*sinf(sway);
    V e=cross(Z,polar(yaw)),v=cross(x,e);
    V y=e*cosf(tilt)+v*sinf(tilt),z=cross(x,y);
    Pose p({},x,y,z);p.p=pivot-p.dir(pivot);
    return p;
}
void actor(World& w,Pose at,bool hood=true,float phase=0){
    auto body=w.model("Viajero • sudadera",2,[&](Part& m,int){
        sudadera(m);
        if(!hood){
            loft(m,{{.731,.026,.023,-.117},{.757,.068,.056,-.12},{.826,.11,.084,-.101},{.88,.139,.111,-.081},{.947,.152,.124,-.063},{.974,.138,.114,-.061},{.992,.129,.116,-.053}},cotton,51,.0412f);
            for(float s:{1.f,-1.f}){
                m.path([&](float f){return V{s*(.124f+.012f*sinf(PI*f)-.067f*f),-.101f-.07f*f,.974f-.201f*f};},17,.0036f,fold,6);
                m.path([&](float f){return V{.138f*cosf(PI*f),-.071f-.132f*sinf(PI*f),.967f-.023f*sinf(PI*f)+s*.003f};},28,.0061f,fold,6);
            }
        }
    });
    auto feet=w.model("Viajero • botas",2,[](Part& m,int){piernas(m);});feet->add(at);
    auto head=w.model("Viajero • mirada",2,[&](Part& m,int){cara(m,hood);});
    auto left=w.model("Viajero • izquierdo",2,[](Part& m,int){sleeve(m,-1.f);});
    auto right=w.model("Viajero • derecho",2,[](Part& m,int){sleeve(m,1.f);});
    w.motion.emplace_back([=](float time){
        float t=time+phase;
        float breath=sinf(t*2.11f),wind=cosf(.7f*t-.9f);
        Pose trunk=at*hinge(Z*.558f,.011f+.011f*breath,.024f*wind,-.036f+.028f*sinf(.91f*t));
        trunk.z*=1.f+.005f*breath;
        bool byWater=abs(phase-.7f)<.001f;
        float receive=(time+.88671994f)*(4.f/6.71237989f);
        if(byWater){
            trunk=trunk*hinge(Z*.555f,-.054f*smooth(.331f,1.672f,receive)+.147f*smooth(2.773f,3.323f,receive),
                -.03f*sinf(receive*3.7f),-.207f+.212f*smooth(1.41f,2.413f,receive));
        }
        if(hood){
            // At the studio window. The shoulders follow the turn of the head
            // by a little over a quarter of a second. The hips stay planted.
            float listen=smooth(4.477f,5.963f,t);
            trunk=trunk*hinge(Z*.587f,.022f*listen,.053f*listen,-.879f*listen);
        }
        body->move(trunk);
        float turn=.19f*smooth(.425,2.762,t)-.054f*smooth(4.912,6.96,t);
        float lift=.048f+.172f*smooth(.379,3.968,t)+.013f*wind;
        if(!hood){
            lift+=.231f*smooth(3.261f,5.677f,t);
            turn-=.276f*(1.-smooth(1.029f,4.407f,t));
            float answer=(smooth(.605f,1.642f,t)-smooth(1.993f,3.638f,t));
            lift-=.488f*answer;
            turn-=.768f*answer;
            float thanks=smooth(85.371f,86.936f,t)-smooth(87.462f,89.838f,t);
            lift-=.914f*thanks;
            turn-=1.063f*thanks;
        }
        if(byWater){
            // Track the blossom as it drops to arm level and then catches the updraft.
            float c=receive;
            turn=.298f-.179f*smooth(.583f,1.231f,c)+.17f*smooth(1.89f,2.369f,c);
            lift=.285f+.161f*smooth(.71f,1.67f,c)-.528f*smooth(1.78f,2.664f,c)+.883f*smooth(2.721f,3.811f,c);
        }
        if(hood){
            turn+=1.278f*smooth(4.059f,5.697f,t)-.093f*smooth(5.893f,6.961f,t);
            lift-=.216f*smooth(3.611f,4.823f,t)+.188f*(smooth(4.357f,4.998f,t)-smooth(5.018f,5.864f,t));
            lift+=.11f*smooth(5.89f,6.72f,t);
        }
        head->move(trunk*hinge(Z*.963f,lift,.067f*wind,-turn));
        for(float s:{-1.f,1.f}){
            auto arm=s<0?left:right;
            float sway=hood?smooth(4.478f,6.396f,t):0;
            float reach=byWater?(s>0?1.763f:.41f)*(smooth(.909f,2.355f,receive)-.31f*smooth(3.117f,4.f,receive)):0.f;
            arm->move(trunk*hinge({s*.132f,0,.908f},.054f*s*sinf(1.14f*t+s)-.067f*s+(s>0?.341f:-.116f)*sway+reach,
                 -.101f*s-.025f*wind,-.032f+(s>0?.128f:-.04f)*reach));
        }
    });
}
} // namespace Viajero
