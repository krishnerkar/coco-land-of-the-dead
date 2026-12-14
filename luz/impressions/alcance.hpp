#pragma once
#include "cordoba.hpp"
// At the spring Miguel turns his empty palm upwards, following the one
// blossom. Work in the original arm space so the catch stays on its mark.
namespace Viaje::Chico {
constexpr V cupCentre{.198f,.018f,.492f};
void cup(Part& p,float side){
    bool open=side>0;
    // The forearm turns the palm upwards. At his other side the fingers
    // curl towards his leg, with the thumb relaxed in front of them.
    Part hand(p.lod);
    Sweep palm{{
        {0.f,-.008f,.058f,.024f,.024f},{0.f,-.006f,.035f,.023f,.021f},
        {-.0007f,-.0041f,.023f,.027f,.022f},{.0018f,-.002f,.0091f,.034f,.022f},
        {0,0,-.008f,.0388f,.0214f},{-.0011f,0,-.0178f,.039f,.0178f},
        {-.0004f,0,-.0261f,.0357f,.0137f},{-.00071f,0,-.031f,.0271f,.007f},
        {0,0,-.033f,.013f,.0031f}},X};
    auto cover=[&](float t,float a){
        float r=.837f+.143f*smooth(.061f,.329f,t);
        float pad=.063f+.267f*bell((t-.643f)/.31f)*smooth(.057f,.418f,-sinf(a));
        return mix(peach,cheekRose,pad).dim(r);
    };
    palm.skin(hand,cover,38,35);
    constexpr float tips[]={.018f,.028f,.038f,.046f};
    constexpr float lengths[]={.064f,.079f,.085f,.08f};
    for(int j=0;j<4;j++){
        float f=(j-1.5f)/1.5f;
        float r=.00884f+(j==0?-.00129f:j==1?-.00027f:.00017f);
        float y=open?tips[j]:.054f;
        float reach=lengths[j]-(open?.0f:.021f);
        float drift=.0041f*sq(f)+.0014f*f;
        V a{.0231f*f,-.002f+drift,-.0128f};
        V b{.0269f*f,.00048f+drift,-.0261f+.00281f*f*f};
        V c{.0293f*f,.00337f+drift+y*.178f,-reach*.614f};
        V d{.0328f*f,.00532f+drift+y*.521f,-reach*.873f};
        V e{.0347f*f,.00321f+drift+y,-reach};
        V tip=unit(e-d);
        digit(hand,{{a,r*1.19f,r*1.34f},{b,r*1.051f,r*1.13f},
            {c,r*.982f,r*1.072f},{lerp(c,d,.553f),r*.902f,r*.977f},
            {d,r*.983f,r*.973f},{e,r*.874f,r*.928f},
            {e+tip*r*.539f,r*.671f,r*.679f},{e+tip*r*.841f,.0013f,.0013f}},
            {0,-.657f,-.989f},.912f+.03f*j,X);
    }
    // The thenar eminence and the thumb join underneath the palm.
    digit(hand,{{.011f,.0031f,.014f,.019f,.019f},
        {.023f,.0082f,.011f,.0174f,.0187f},{.0319f,.0164f,.005f,.015f,.0164f},
        {.0377f,.0293f,-.002f,.0127f,.0138f},{.0424f,.0393f,-.0097f,.0112f,.0123f},
        {.0451f,.0471f,-.0184f,.0103f,.0108f},
        {.0444f,.0521f,-.0243f,.00721f,.00751f},
        {.0439f,.0532f,-.0271f,.0018f,.00171f}},{.969f,.233f,-.184f},.96f,X);
    if(!open){
        for(auto &v:hand.v){
            v.p.x*=-1.f;
            V n=normunpack(v.norm);
            v.norm=normpack({-n.x,n.y,n.z});
        }
        for(int i=0;i<hand.i.size();i+=3)std::swap(hand.i[i+1],hand.i[i+2]);
    }
    V c{side*cupCentre.x,cupCentre.y,cupCentre.z};
    p.append(hand,Pose(c,open?-.297f:-1.54f));
}
void reachingSleeve(Part& p,float s){
    // The additional bend is carried at the elbow. Cuff and palm stay
    // fixed in the travel space used by the old shoulder animation.
    float bend=s>0?1.f:.43f;
    Sweep arm{{
        {s*.084f,.008f,.918f,.033f,.031f},
        {s*.111f,.004f,.919f,.054f,.052f},
        {s*.136f,-.003f,.893f,.061f,.059f},
        {s*.156f,-.013f*bend,.856f,.058f,.058f},
        {s*.167f,-.026f*bend,.813f,.054f,.051f},
        {s*.184f,-.0391f*bend,.775f,.053f,.049f},
        {s*.189f,-.0437f*bend,.746f,.051f,.052f},
        {s*.189f,-.0458f*bend,.719f,.058f,.056f},
        {s*.193f,-.041f*bend,.696f,.053f,.054f},
        {s*.194f,-.032f*bend,.676f,.049f,.047f},
        {s*.196f,-.024f*bend,.649f,.051f,.048f},
        {s*.194f,-.016f*bend,.629f,.046f,.045f},
        {s*.195f,-.006f*bend,.608f,.048f,.044f},
        {s*.195f,.001f,.593f,.043f,.043f},
        {s*.196f,.006f,.573f,.041f,.041f},
        {s*.198f,.011f,.554f,.031f,.036f}},Y};
    auto crease=[](float t,float a){
        float ridge=.00123f*sinf(6.f*a+t*3.47f)+.00134f*sinf(8.f*a-4.f*t-.78f);
        float folds=bell((t-.658f)/.268f)*(.00168f*sinf(47.f*t+2.f*a)+.00089f*cosf(81.f*t-4*a));
        return ridge+folds;
    };
    auto at=[&](float t,float a,float extra=0.f){
        return arm.surface(t,a,crease(t,a)+extra);
    };
    surface(p,[&](float u,float v){return at(v,tau*u);},
        [&](float u,float v){
            float a=tau*u;
            float fold=.861f+.071f*sinf(a*4.f+v*5.38f)+19.f*crease(v,a);
            return mix(cherry,red,smooth(.48f,.81f,s*sinf(a))*.49f).dim(fold);
        },46,79);
    auto band=[&](float t){return s*(1.421f+.097f*cosf(3.8f*t)-.127f*sinf(5.42f*t));};
    for(float a:{-.143f,.162f}){
        auto stripe=[&](float u,float v){
            float t=lerp(.063f,.918f,v);
            return at(t,band(t)+a+(u-.5f)*(a<0?.202f:.153f),.00081f);
        };
        cloth(p,stripe,jersey.dim(a<0?.746f:.661f),7,84);
        p.path([&](float t){return stripe(.998f,t);},72,.00053f,jersey.dim(.447f),5);
    }
    // Fine ribbing wraps the knit cuff. It narrows into the wrist.
    Sweep cuff{{
        {s*.196f,.0057f,.573f,.0361f,.0359f},{s*.1963f,.0069f,.569f,.041f,.04f},
        {s*.197f,.0087f,.556f,.039f,.038f},{s*.198f,.0117f,.533f,.037f,.036f},
        {s*.198f,.0127f,.526f,.0358f,.0353f},{s*.198f,.013f,.521f,.029f,.028f},
        {s*.198f,.013f,.528f,.0244f,.0241f}},X};
    cuff.skin(p,[&](float t,float a){
        float rib=.808f+.093f*cosf(44.f*a)+.092f*sinf(PI*t);
        return mix(cherry,lining,.139f+.612f*smooth(.751f,.858f,t)).dim(rib);
    },29,96);
    for(float t:{.159f,.706f})
        p.path([&](float u){return cuff.surface(t,tau*u,.0006f);},49,.0011f,yarn.dim(.623f),5);
    cup(p,s);
}

void springCoat(Part& p){
    // The cropped ribs and lower hem draw in. The chest carries the pull
    // of the reaching sleeve, with a shallow diagonal fold under the arm.
    vector<Girth> cuts={
        {0,-.009f,.481f,.112f,.094f},{0,-.008f,.497f,.119f,.099f},
        {0,-.008f,.532f,.122f,.106f},{0,-.003f,.557f,.131f,.112f},
        {0,.001f,.589f,.132f,.116f},{0,.004f,.632f,.123f,.103f},
        {0,.008f,.689f,.117f,.098f},{0,.008f,.747f,.119f,.1f},
        {0,.007f,.802f,.125f,.106f},{0,.002f,.848f,.136f,.108f},
        {0,.000f,.883f,.145f,.099f},{0,-.004f,.917f,.141f,.091f},
        {0,-.005f,.943f,.119f,.081f},{0,-.003f,.958f,.091f,.064f},
        {0,.002f,.961f,.042f,.043f}};
    auto fold=[&](float a,float t){
        float rumple=.0028f*sinf(4*a-5.08f*t)+.0024f*cosf(8*a+3.7f*t)+.00173f*sinf(a*11+5.f*t);
        float hem=.00319f*sinf(51*t+2*a)+.00187f*cosf(84.f*t-5*a);
        float pull=.0084f*bell((t-.527f-.068f*sinf(a-.241f))/.047f)
                  -.0064f*bell((t-.581f-.068f*sinf(a-.271f))/.046f);
        return rumple+hem*bell((t-.223f)/.178f)+pull*sq(smooth(.157f,.811f,sinf(a)));
    };
    auto at=[&](float a,float t,float extra=0.f){
        Girth ring=pathAt(cuts,t);
        float b=fold(a,t)+extra;
        float h=.0053f*sinf(3*a+t*5.92f)+.0031f*sinf(a*5-.171f);
        h+=.011f*smooth(.436f,.884f,t)*sinf(a);
        return ring.o+V{(ring.w+b)*sinf(a),-(ring.h+b)*cosf(a),h};
    };
    surface(p,[&](float u,float v){return at(tau*u,v);},
        [&](float u,float v){
            float a=tau*u;
            float side=.863f+.037f*sinf(3.f*a+4.f*v)+.064f*cosf(7.f*a-2.71f*v);
            float shade=side+13.f*fold(a,v)-.112f*bell((v-.618f)/.189f)*sq(sinf(a));
            return mix(cherry,red,.183f+.109f*cosf(a*23.f+v*3.4f)).dim(shade);
        },92,81);
    auto lower=[&](float u,float v){
        float a=tau*u;
        V q=at(a,.112f*v,.0021f+.0031f*sinf(PI*v));
        q.z-=.0082f*(1.f-v);
        return q;
    };
    surface(p,lower,[&](float u,float v){
        float rib=.671f+.093f*sinf(tau*u*69.f)+.121f*sinf(v*PI);
        return cherry.dim(rib);
    },164,10);
    for(float v:{.084f,.94f})p.path([&](float u){return lower(u,v);},81,.00139f,yarn.dim(.461f),6);
    for(float s:{1.f,-1.f}){
        p.path([&](float t){return at(s*1.382f+.017f*sinf(13*t),.113f+.613f*t,.00047f);},
            39,.00112f,lining.dim(.816f),7);
        // The welt of the pouch curves forward towards the zipper.
        auto welt=[&](float t){
            return at(PI-s*(.42f+.569f*powf(t,1.167f)),.351f-.184f*t,.00261f);
        };
        p.path(welt,33,.0047f,lining.dim(.89f),9);
        p.path([&](float t){return welt(t)+Z*.0048f;},31,.00269f,yarn.dim(.72f),7);
    }
    auto centre=[&](float u,float v){
        float d=2.f*u-1.f;
        float a=PI-d*(.009f+.553f*sq(v));
        float t=.436f+.337f*v+.054f*d*d*v;
        return at(a,t,.0032f+.0019f*cosf(9.f*d+v));
    };
    surface(p,centre,[&](float u,float v){return jersey.dim(.642f+.054f*sin(u*91+v*17));},42,34,-1);
    p.path([&](float u){return centre(u,1.f);},39,.0037f,jersey.dim(.611f),8);
    p.path([&](float t){return at(PI,.029f+.409f*t,.0035f);},44,.0021f,jersey.dim(.519f),7);
    for(float s:{0.f,1.f}){
        p.path([&](float v){return centre(s,v)+Y*.0012f;},39,.0049f,lining.dim(.872f),7);
        p.path([&](float v){return centre(s,v)+Y*.0048f;},39,.00172f,jersey.dim(.647f),7);
        float f=2*s-1;
        V tie{.071f*f,.091f,.928f+.005f*f}, end{.057f*f,.133f,.768f-.026f*f};
        p.ring(tie,X*.0067f,Z*.0067f,.00169f,gold,23,9);
        Sweep cord{{{tie,.0037f,.0037f},{tie+V{.004f*f,.027f,-.029f},.0036f,.0036f},
           {end+V{-.011f*f,-.0051f,.063f},.0031f,.0031f},{end,.0033f,.0033f}},X};
        cord.skin(p,yarn.dim(.817f),27,8);
        p.tube(end,end-Z*.015f,.0048f,.0045f,gold,10);
    }
    // Crumpled outer hood and a broad folded tunnel returning into the neck.
    vector<Girth> sack={{-.014f,-.111f,.752f,.019f,.014f},{-.013f,-.131f,.763f,.066f,.029f},
        {-.006f,-.137f,.801f,.094f,.056f},{.001f,-.141f,.852f,.125f,.058f},
        {.006f,-.124f,.891f,.128f,.064f},{.008f,-.105f,.931f,.133f,.068f},
        {.004f,-.098f,.943f,.118f,.049f},{-.003f,-.089f,.927f,.108f,.043f}};
    auto bag=[&](float a,float t,float extra=0.f){
        Girth ring=pathAt(sack,t);
        float sag=.0047f*sinf(4.f*a+t*4.53f)+.0023f*cosf(7*a-2*t)+.0017f*sinf(11*a+3.1f*t);
        float fold=.021f*smooth(.331f,.949f,t)*cosf(a);
        float z=.0071f*sinf(a*3.f+1.3f*t)+.0049f*sinf(a*7+3.6f)+.0017f*cosf(a*12.f);
        return ring.o+V{(ring.w+sag+extra)*sinf(a),-(ring.h+sag+extra)*cosf(a),z-fold};
    };
    surface(p,[&](float u,float v){return bag(tau*u,v);},
        [&](float u,float v){
            float a=tau*u;
            float m=.731f+.111f*cosf(a*4.f+v*4.1f)+.076f*cosf(a*8.f-3.f*v);
            return mix(lining,cherry,.912f-.753f*smooth(.82f,.962f,v)).dim(m);
        },77,49);
    for(float d:{-.047f,.045f})p.path([&](float t){return bag(d+.097f*(.45f-t),.058f+.751f*t,.00061f);},
        47,.00151f,d<0?lining:yarn.dim(.58f),7);
    p.path([&](float t){return bag(tau*t,.805f,.0017f);},96,.0023f,yarn.dim(.71f),7);
    Part hood(p.lod);rolledHood(hood,true);
    p.append(hood,Pose({0,-.013f,-.084f},PI,V{1.f,1.043f,1.f}));
}
// In the well the close lens sees him at eye level. A more mature
// maxilla and mandible, flattened temples and a low wet crown. Work in
// native head space so the lips and locks follow the same planes.
void portrait(Part& head){
    auto age=[](V p){
        float x=fabsf(p.x),z=p.z;
        float front=smooth(.012f,-.078f,p.y);
        float arch=smooth(-.018f,-.127f,z);
        float jaw=smooth(.044f,.155f,x)*arch;
        p.x*=1.f-.067f*jaw-.016f*bell((z+.066f)/.044f)*smooth(.078f,.162f,x);
        p.x+=.159f*p.x*sqexp(x/.043f,(z+.059f)/.0133f)*front;
        float chin=smooth(-.071f,-.176f,z);
        p.z-=.0084f*arch+.0018f*chin;
        p.y+=.0064f*sqexp((x-.091f)/.056f,(z+.059f)/.034f)*front;
        p.y-=.0074f*chin*front;
        float nose=bell(x/.033f)*bell((z+.051f)/.025f);
        p.y-=front*(.0066f*nose+.0021f*sqexp(x/.021f,(z+.025f)/.026f)+.0027f*sqexp((x-.03f)/.0113f,(z+.057f)/.0141f));
        p.z-=front*.00188f*nose;
        float crown=smooth(.038f,.183f,z);
        p.z-=.0238f*crown;
        p.y+=.0048f*crown*front;
        return p;
    };
    for(auto &v:head.v){
        V q=v.p,n=normunpack(v.norm);
        // Recess the scalp under the furrows of the wet crown. The
        // eyebrows, ears, fringe and lashes all stay on their guides.
        if(v.type==74&&q.z>.083f){
            float cap=smooth(.083f,.154f,q.z);
            q.z-=.0184f*cap;
            q.x*=1.f-.079f*cap;
            q.y*=1.f-.079f*cap;
        }
        V a=unit(cross(n,fabsf(n.z)<.83f?Z:X)),b=cross(n,a);
        V da=age(q+a*.00013f)-age(q-a*.00013f);
        V db=age(q+b*.00013f)-age(q-b*.00013f);
        v.p=age(q);
        if(v.norm)v.norm=normpack(unit(cross(da,db)*1.e7f));
    }
}

void springGroom(Part& head){
    // Damp locks flick out across the nape and temple. The parting retains
    // the same root and sideburn line as the window portrait.
    int first=head.v.size();
    hair(head);
    for(int i=first;i<head.v.size();i++){
        V& q=head.v[i].p;
        float curl=smooth(.031f,.147f,q.y);
        float crown=smooth(.092f,.184f,q.z);
        float sweep=smooth(-.048f,-.117f,q.y)*smooth(.132f,.056f,q.z);
        q.z+=sweep*(.0135f+.0074f*sinf(q.x*83.f)+.0041f*sinf(142.f*q.x));
        q.x+=sweep*.0126f;
        q.y+=.0049f*sweep;
        q.z+=crown*(.0069f*sinf(q.x*72.f+q.y*37.f)+.0031f*cosf(q.x*93.f-q.y*57.f));
        q.x+=crown*.0087f*sinf(22.4f*q.y+2.311f);
        q.z+=.0047f*sweep*cosf(212.f*q.x+2.511f);
        q.y+=curl*(.0086f*bell((q.z-.086f)/.068f)-.0054f*bell((q.z+.091f)/.031f));
        q.y+=.0034f*curl*cosf(q.z*84.f+q.x*31.f);
    }
    Rng g(8236);
    // The fringe gathers into dark tapered clumps in the water. Let
    // narrow highlights follow their convex ridges into the hanging ends.
    struct Fringe {float root,bend,tip,bottom,width,depth;};
    const Fringe wet[]={
        {-.049f,-.114f,-.126f,-.0267f,.00701f,.0079f},
        {-.042f,-.094f,-.103f,-.0126f,.0062f,.0098f},
        {-.034f,-.059f,-.087f,.027f,.0051f,.0082f},
        {-.025f,-.041f,-.018f,.041f,.0051f,.0078f},
        {-.021f,-.037f,-.002f,.023f,.0039f,.0082f},
        {-.012f,-.004f,.017f,.027f,.0019f,.0074f},
        {.009f,.025f,.033f,.051f,.0049f,.0084f},
        {.023f,.038f,.061f,.056f,.0052f,.0082f},
        {.046f,.079f,.104f,.013f,.0051f,.0092f},
        {.065f,.107f,.132f,-.027f,.0092f,.0089f}
    };
    for(auto w:wet){
        auto tuft=[&](float t,float k,float h){
            float r=1.f-t;
            float width=w.width*(.68f+.42f*sinf(PI*t)-.64f*t*t);
            float x=w.root*r*r+2.f*r*t*w.bend+w.tip*t*t+width*k
                   +.0039f*t*sinf(PI*t)*sinf(w.root*104.f+t*5.31f);
            float z=.141f*r+w.bottom*t;
            float round=sqrtf(max(.011f,1.f-sq((x+.005f*r)/.177f)-sq((z-.014f)/.194f)));
            float crown=.009f-.195f*round-.0042f+.043f*sq(smooth(.41f,.0f,t));
            float skin=face(x,z)-w.depth-.0093f*bell((z-.012f)/.039f);
            float y=lerp(crown,skin,smooth(.346f,.831f,t))-.0053f*(1.f-k*k)*sinf(PI*t)-h;
            return V{x,y,z};
        };
        surface(head,[&](float u,float v){return tuft(1.f-v,2.f*u-1.f,0);},
            [&](float u,float v){return mix(Mat(0x0c0913,.023f,75),Mat(0x261929,.028f,75),
                .19f+.211f*bell((u-.41f)/.118f)+.122f*sinf(41.f*u));},14,39);
        for(int j=0;j<16;j++){
            float k=g(-1.2f,1.2f),lift=g(.00008f,.0014f),fly=g.s(.0099f),span=g(.854f,1.069f);
            auto thread=[&](float t){
                return tuft(t*span,k,lift)+V{fly,0,0}*(t*t*t);
            };
            V a=thread(0);
            Mat col=mix(Mat(0x0c0810,.014f,75),Mat(0x362238,.018f,75),g(.041f,.387f));
            for(int i=1;i<=22;i++){
                float t=i/22.f;
                V b=thread(t);
                float r=.000273f*(1.f-.944f*t*t);
                head.tube(a,b,r+.000013f,r,col,5,false);
                a=b;
            }
        }
    }

    for(int i=0;i<18;i++){
        float x=g(-.106f,.093f),fling=g.s(.024f),offset=g(.0046f,.0178f);
        float direction=x<-.024f?-.021f:.019f;
        auto fibre=[&](float t){
            float b=x*(1.f-.226f*sq(1.f-t))+direction*t+fling*t*t;
            float z=.156f-.083f*t-.037f*t*t-.013f*cosf(x*115.f)*t;
            float root=sqrtf(max(.047f,1.f-sq((b+.005f)/.176f)-sq((z-.015f)/.187f)));
            return V{b,.012f-root*.193f-offset*sinf(t*2.78f)+.037f*sq(smooth(.372f,.0f,t)),z};
        };
        V last=fibre(0);
        Mat m(0x100b18,.019f,75);
        for(int j=1;j<=18;j++){
            float t=j/18.f;
            V q=fibre(t);
            float r=.00062f*(1.f-.922f*t*t);
            head.tube(last,q,r+.000071f,r,m,5,false);last=q;
        }
    }
    g=Rng(9427);
    for(int i=0;i<72;i++){
        bool back=i<44;
        float side=g.s(1.f);
        float x=g(-.119f,.111f);
        float lift=g(.0024f,.0191f),sweep=g(.036f,.069f);
        float z=g(-.091f,.074f);
        auto path=[&](float t){
            if(back){
                float h=z-.064f*t+.023f;
                float r=sqrtf(max(.047f,1.f-sq((h-.016f)/.183f)-sq(x/.18f)));
                float y=.009f+r*.176f+lift*t*(1.21f+.137f*side)+.011f*t;
                return V{x+.0093f*side*t,y,h};
            }
            float a=x*.63f+.034f*side*t;
            float b=-.031f+t*sweep+.032f*side;
            float h=.018f+.178f*sqrtf(max(.043f,1.f-sq(a/.178f)-sq(b/.192f)));
            return V{a,b,h+lift*sinf(PI*t*.728f)+.003f*t};
        };
        Mat hue=mix(Mat(0x1c131c,.021f,75),Mat(0x47293b,.031f,75),g(.12f,.687f));
        float rad=g(.00029f,.00074f);
        V last=path(0);
        for(int k=1;k<=9;k++){
            float t=float(k)/9;
            V q=path(t);
            head.tube(last,q,rad*(1.03f-.85f*t*t),rad*(1.f-.93f*t*t),hue,4,false);
            last=q;
        }
    }
    for(int i=first;i<head.v.size();i++){
        auto& v=head.v[i];
        v.c[0]*=.526f;v.c[1]*=.607f;v.c[2]*=.674f;v.c[3]*=.508f;
    }
}
} // Viaje::Chico
