#pragma once
// The actor and the camera agree on a single point which the effect
// follows up to release. The times here use the four-second spring clock.
namespace Viaje::Lago {
constexpr float release=1.14f;
float clockAt(float s){return s*(6.71237989f/4.f)-.88671994f;}
constexpr V upperJoint{-.188f,-.006f,.479f};
const Pose wristTilt=hinge({},-.139f,.211f,-.212f);
V mark(float s){
    // A slight dip before the lift, then a breath before his arm lowers.
    struct Key {float t; V point;};
    const Key keys[]={
        {-.62f,{1.813f,1.114f,1.818f}},
        {0,{1.728f,1.098f,1.739f}},
        {.29f,{1.689f,1.071f,1.704f}},
        {.88f,{1.456f,1.003f,1.777f}},
        {release,{1.389f,.987f,1.823f}},
        {1.30f,{1.354f,.980f,1.841f}},
        {1.62f,{1.369f,.990f,1.812f}},
        {2.16f,{1.497f,1.038f,1.690f}},
        {2.95f,{1.716f,1.102f,1.588f}},
        {3.34f,{1.835f,1.115f,1.573f}},
        {4.f,{1.912f,1.13f,1.558f}},
        {4.5f,{1.923f,1.13f,1.554f}}
    };
    constexpr int last=sizeof(keys)/sizeof(Key)-1;
    int j=0;
    while(j+1<last&&s>keys[j+1].t)++j;
    auto tangent=[&](int i){
        auto a=keys[max(i-1,0)],b=keys[min(i+1,last)];
        return (b.point-a.point)/(b.t-a.t);
    };
    float dt=keys[j+1].t-keys[j].t,u=sat((s-keys[j].t)/dt);
    return lerp(keys[j].point,keys[j+1].point,ease(u))+
      (tangent(j)*(1.f-u)-tangent(j+1)*u)*(dt*u*(1.f-u));
}

constexpr float upperLength=.341f,lowerLength=.449f;
struct Offering {
    Pose humerus,forearm;
    explicit Offering(float t){
        float s=second(t);
        V a=lean(t)(upperJoint),c=Manantial::ojo+mark(s);
        V axis=unit(c-a);
        float lengthAC=length(c-a);
        V outward={.0f,.19f+.047f*sinf(2.518f*s),-1.f};
        V pole=Calaca::shaftAxis(axis,outward);
        float h=(sq(lengthAC)+sq(upperLength)-sq(lowerLength))/(2.f*lengthAC);
        V b=a+axis*h+pole*sqrtf(max(.0f,sq(upperLength)-sq(h)));
        V ax=unit(b-a),ay=unit(cross(pole,axis));
        humerus=Pose(a,ax,ay,cross(ax,ay));
        V x=unit(c-b),y=unit(cross(Z,x));
        float twist=.136f*(1-smooth(.37f,1.127f,s))-.07f*pulse(s,.862f,1.301f,1.562f,2.149f)
                       +.811f*smooth(2.14f,3.756f,s);
        forearm=Pose(c,x,y,cross(x,y))*hinge({},twist,0.f,0.f);
    }
};
Pose palm(float t){return Offering(t).forearm*wristTilt;}
Pose arm(float t,float s){
    Offering q(t);
    return s<0?q.forearm:q.humerus;
}
void sleeve(Part& p,float s){
    using namespace Calaca;
    FinishSurfaces finish(p);
    if(s>0){
        // Torn right sleeve. The full shoulder and humerus show through.
        armBone(p,{0,0,0},{upperLength,0,0},Y);
    }else{
        Part hand;offeringHand(hand);
        p.append(hand,wristTilt);
        V wrist=wristTilt(carpus),b{-lowerLength,0,0};
        V width=wristTilt.y;
        forearmPair(p,b,wrist,Y,width);
    }
}

// His other hand rests lightly against his chest, clear of the scarf.
void atHeart(Part& p){
    using namespace Calaca;
    FinishSurfaces finish(p);
    V a{.116f,-.011f,.49f},b{.246f,-.111f,.201f},c{-.001f,-.225f,.375f};
    armBone(p,a,b,X);
    V tangent=unit(c-b),cut=lerp(a,b,.287f);
    Sweep sleeve{{{cut,.069,.067},{lerp(cut,b,.145f),.072,.066},
        {lerp(cut,b,.682f),.056,.062},{lerp(cut,b,.891f),.056,.062},
        {b,.067,.066},{lerp(b,c,.089f),.066,.059},
        {lerp(b,c,.442f),.051,.054},{lerp(b,c,.833f),.041,.047}},Y};
    auto fabric=[](float v,float a){
        float seam=.5f+.213f*cosf(a*3+v*4.3f)+.14f*sinf(8.7f*a+v*4.5f);
        seam+=.08f*sinf(v*47+a*2.6f)*bell((v-.58f)/.34f);
        return mix(Mat(0x241b36,.021f,45),Mat(0x514171,.042f,45),sat(seam));
    };
    sleeve.skin(p,fabric,47,37,.0029f);
    p.path([&](float u){return sleeve.surface(.017f+.009f*cosf(u*31),u*tau,.0022f);},47,.004f,Mat(0x5e5172,.036f,45),8);
    p.path([&](float u){return sleeve.surface(.977f,u*tau,.001f);},37,.003f,Mat(0x4a405d,.033f,45),8);
    Rng g(1191);
    for(int i=0;i<28;i++){
        V v=sleeve.surface(.99f,tau*i/28.f),w=sleeve.surface(.99f,tau*(i+1)/28.f);
        p.tri(v,w,lerp(v,w,g.f())+tangent*g(.011f,.048f),fabric(.95f,tau*i/28.f));
    }
    for(float h:{-1.f,1.f})longBone(p,b+Y*(.013f*h),c+Y*(.012f*h),.0118f,Y,.79f);
    V d=unit(V{-.91f,.323f,.443f});
    V e=unit(cross(Y,d));
    heel(p,c-d*.012f,d,e,.919f);
    for(int j=0;j<4;j++){
        float v=(j-1.5f)/1.5f;
        V w=c+.019f*e*v+.014f*d;
        V k=w+d*(.051f-.011f*v*v+.0061f*v)+e*.018f*v-Y*.012f;
        V l=k+d*(.04f-.009f*v*v+.0016f*v)+e*.006f*v+Y*.011f;
        V m=l+d*(.026f-.004f*v*v)+Y*.019f;
        V n=m+d*.014f+Y*.013f;
        digit(p,w,k,.0108f,.0113f,Y);
        digit(p,k,l,.0107f,.0103f,Y);
        digit(p,l,m,.0098f,.0093f,Y);
        digit(p,m,n,.0091f,.0089f,Y,true);
    }
    V thumb=c+V{-.013f,.012f,.051f},tip=thumb+V{-.016f,.029f,.019f};
    digit(p,c+Z*.014f,thumb,.014f,.013f,Y);
    digit(p,thumb,tip,.013f,.012f,Y,true);
}

Pose petal(float t){
    float s=second(t);
    if(s<release)return palm(t);
    Pose launch=palm(clockAt(release));
    float f=smooth(2.744f,3.988f,s);
    float u=sat((s-release)/(2.593f-release));
    V stop=Manantial::ojo+V{-.194f,.729f,1.0655f};
    V path=lerp(launch.p,stop,ease(u));
    path+=V{-.287f*u*sq(1.f-u),.088f*sinf(PI*3*u)*sinf(PI*u)-.05f*u*sq(1.f-u),
        .21f*sinf(PI*u)+.068f*sq(sinf(PI*u))*sinf(PI*3.37f*u)};
    // An updraft clears the two raised fingertips as the petal turns.
    path.z+=.034f*sq(sinf(PI*sat((s-release)/.395f)));
    float roll=sat((s-2.593f)/.151f);
    path.z-=.0296f*roll*(1.13f-.13f*roll);
    path+=f*V{.353f,.043f,2.17f};
    // A second updraft, from Miguel's eye line to the opening above.
    float rise=smooth(2.933f,4.696f,s);
    path.z+=16.982f*rise*rise;
    path.y+=rise*(-1.013f+.351f*sinf(6.54f*s));
    path.x+=rise*(.845f*sinf(s*7.812f)-.221f);
    path+=V{.121f,.037f,.286f}*sinf(PI*rise)*sinf(6.f*PI*rise);
    float r=s-release;
    float go=smooth(0,.3f,r);
    Pose twist=hinge({},go*(.74f*sinf(r*7.17f)+.131f),go*(.68f*sinf(5.71f*r)+.207f),2.8f*r);
    launch.p=path;
    float spark=1.f+1.487f*smooth(2.967f,4.102f,s);
    return launch*twist*Pose({},0,V(spark));
}

void flower(Part& p){
    // Uneven scalloped edge, pressed channels and five visible veins.
    auto leaf=[](float u,float v) {
        u=sat(u);float y=2*v-1;
        float w=.0307f*powf(max(.0003f,sinf(PI*(.018f+.927f*u))),.526f)*(.384f+u);
        float a=.00091f*sinf(v*38.842f+.8f*u)+.00117f*sinf(75.f*v-.3f*u);
        float fray=.004f*cosf(16.42f*v)+.0025f*sinf(42.34f*v)+.0011f*sinf(83.6f*v);
        float x=.103f*(u-.496f)+fray*powf(u,4.f)-.008f*sq(y)*sq(u);
        float z=-.00452f+.0123f*sq(2.f*u-1.f)+.0108f*sq(y)*(u+.099f);
        z+=a*(.4f+u)+.009f*y*(u-.42f)+.0021f*sinf(5.71f*u+.371f*y);
        return V{x,y*w+.004f*sinf(PI*u),z};
    };
    auto color=[](float u,float v){
        float ridge=powf(fabsf(sinf(v*16.f+.81f*u)),10.f);
        float edge=smooth(.88f,.998f,u);
        float t=sat(.191f+.651f*sin(PI*u)+.304f*ridge+.119f*sinf(v*37.45f-.524f*u));
        Mat m=mix(Mat(0xff3910,.87f,62),Mat(0xff9414,2.173f,62),t);
        return mix(m,Mat(0xff7114,1.163f,62),edge);
    };
    surface(p,leaf,color,55,83);
    for(int j=0;j<5;j++){
        float v=.112f+j*.189f;
        p.path([&](float u){
            return leaf(.06f+.804f*u,v+.016f*sinf(u*5.3f+j))+Z*.00003f;
        },24,.00029f,Mat(0xffb329,2.153f,62),5);
    }
    p.bulb({},.0185f,rgb(0xff761c),.793f);
    // Seed at the position and tangent of the real moving surface. Store the
    // release tick in the additive sprite record. The cenote clock begins on
    // tick 20; 1/256 s is representable exactly over this interval.
    Rng drift(45372);
    for(int i=0;i<4341;i++){
        int tick=i<1153?drift.n(365)+235:i<1749?drift.n(186)+601:drift.n(249)+775;
        if(i>=2117)tick=drift.n(359)+852;
        float born=tick/256.f;
        float time=clockAt(born);
        Pose origin=petal(time);
        V loc=leaf(drift(.04f,.973f),drift.f());
        float g=drift.f();
        float size=drift(.000129f,.00036f)+powf(g,4.f)*.000343f;
        V c=lerp(rgb(0xff5b18),rgb(0xffde87),drift.f());
        V point=origin(loc)-Manantial::ojo;
        float wide=smooth(1.681f,2.311f,born);
        point+=drift.in(.0012f+.014f*wide);
        p.bulb(point,size*(1.f+wide*2.19f+15.82f*smooth(3.,4.243f,born)),c,drift(1.774f,6.748f),21.f+tick/64.f);
    }
    p.lamp(Z*.036f,rgb(0xff4f18)*2.13f,1.186f,.184f);
    p.lamp(-Z*.031f,rgb(0xff5716)*.82f,1.011f,.231f);
}
} // Viaje::Lago
