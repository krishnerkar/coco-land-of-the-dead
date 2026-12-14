#pragma once
#include "puente_joven.hpp"
namespace Viaje::Chico {
const V pickElbow{-.197f,-.133f,.764f},nutHand{.173f,-.225f,1.08f};
const float alpha=.383f;
const V neckAxis{-sinf(alpha),0,-cosf(alpha)};
const Pose stick({.051f,-.131f,.912f},neckAxis*.916f,cross(-Y,neckAxis)*.916f,-Y*.916f);
void laúd(Part& p) {
    Carta::guitarra(p);
    for(int n=0;n<6;n++){
        V a(Carta::x0,(n-2.5f)*.0088f,Carta::H+.0104f), b(Carta::x1,(n-2.5f)*.0114f,Carta::H+.013f);
        p.rod(a,b,.000853f+n*.000086f,n<3?frost:gold,7);
    }
}
const Mat cherry(0xb40f24,.029f,45),lining(0x661120,.024f,45),
    yarn(0xce2833,.036f,45),jersey(0xede2cc,.028f,45);
// The hood rolls toward the outside. Its rim is a folded annulus, narrower
// beside the throat than at the nape, with the seam following the fold.
void rolledHood(Part& p,bool cable){
    float cut=cable?.435f:0.f;
    auto rim=[&](float a,float b,float extra=0.f){
        float s=sinf(a),c=cosf(a),h=sinf(b),r=cosf(b);
        float rear=smooth(.46f,-.91f,c);
        float width=.024f+.0081f*rear+.0028f*sinf(4.f*a+.34f);
        float stretch=.029f+.0052f*rear-.0038f*sinf(3.f*a+.47f);
        float crease=.00286f*sinf(4.f*b+2.8f*s)*sinf(a-.38f)
                    +.00173f*sinf(8.f*a+2.f*b)+.00079f*cosf(14.f*a-b);
        float end=cable?smooth(cosf(.434f),cosf(.787f),c):1.f;
        float pinch=.34f+.66f*end;
        float d=(width+extra+crease)*r*pinch;
        float x=(.108f+.005f*rear+d)*s+.0047f*cosf(3.f*a+b);
        float y=-(.103f+.004f*rear+d)*c-.0083f*cosf(2.f*a-.17f);
        y+=.008f*h+.0041f*sinf(7.f*a+b);
        float z=(cable?1.043f:.957f)+(cable?.0123f:.0074f)*rear-.017f*bell((1.f-c)/.396f);
        z+=.0059f*sinf(3.f*a+.358f)+.00374f*cosf(5.f*a-.062f)
          +.00222f*sinf(9.f*a-.157f);
        z+=((stretch+extra+crease)*h-.0031f*sinf(b*3.f-3.f*a))*pinch-.047f*(1.f-end);
        y-=.0051f*(1.f-end);
        return V{x,y,z};
    };
    auto dye=[=](float u,float v){
        float a=lerp(cut,tau-cut,u),b=tau*v;
        float side=cosf(b),h=sinf(b);
        float t=.5f+.5f*cosf(5.f*b+2.1f*sinf(2.f*a));
        float fade=.734f+.142f*h+.019f*cosf(37.f*a+4.f*b)+.084f*t;
        Mat m=mix(lining,cherry,smooth(-.617f,.411f,side));
        return mix(m,yarn,.398f*sq(max(0.f,h))*smooth(-.33f,.632f,side)).dim(fade);
    };
    surface(p,[&](float u,float v){return rim(lerp(cut,tau-cut,u),tau*v);},dye,114,34);
    if(cable){
        for(float a:{cut,tau-cut}){
            V c=(rim(a,0)+rim(a,PI))*.5f;
            for(int i=0;i<32;i++){
                p.tri(c,rim(a,i*tau/32),rim(a,(i+1)*tau/32),cherry.dim(.81f));
            }
        }
    }
    auto seam=[&](float u,float d){return rim(lerp(cut,tau-cut,u),.943f+d,.00043f);};
    p.path([&](float t){return seam(t,0);},118,.00142f,cherry.dim(.46f),7);
    p.path([&](float t){return seam(t,.103f);},118,.00081f,yarn.dim(.78f),5);
    if(!p.lod)for(int i=0;i<164;i++){
        float t=i/164.f;p.rod(seam(t,.219f),seam(t+.0032f,.219f),.00034f,yarn.dim(.83f),4);
    }
}
void shoulder(Part& p,float s){
    // The shoulder slopes into the neck instead of ending in a flat disc.
    Sweep arm{{
        {s*.195f,.012f,.521f,.034f,.035f},{s*.195f,.009f,.556f,.035f,.037f},
        {s*.193f,.007f,.581f,.045f,.044f},{s*.192f,.005f,.607f,.051f,.047f},
        {s*.187f,.002f,.638f,.045f,.043f},{s*.18f,-.008f,.665f,.053f,.047f},
        {s*.175f,-.018f,.711f,.049f,.046f},{s*.169f,-.023f,.742f,.055f,.051f},
        {s*.164f,-.021f,.769f,.057f,.056f},{s*.157f,-.014f,.816f,.052f,.049f},
        {s*.146f,-.008f,.864f,.059f,.056f},{s*.131f,-.006f,.906f,.060f,.058f},
        {s*.113f,-.002f,.933f,.052f,.041f},{s*.089f,.005f,.949f,.038f,.027f},
        {s*.063f,.004f,.949f,.018f,.018f}},Y};
    auto seam=[&](float t){return -s*(PI*.5f-.16f+.102f*sinf(t*6.8f)+.081f*sinf(2.74f*t));};
    arm.skin(p,[&](float t,float a){
        float ridges=.699f+.111f*sinf(4.f*a+3.771f*t)+.113f*cosf(6.f*a-10.f*t);
        return mix(cherry,lining,.428f*(1.f-ridges)+.11f*bell((t-.62f)/.071f)).dim(.931f+.131f*ridges);
    },68,34,.00161f);
    for(float k:{-.151f,.166f}){
        auto stripe=[&](float u,float v){
            float t=lerp(.099f,.873f,u);
            float a=seam(t)+k+(v-.5f)*(k<0?.218f:.164f);
            return arm.surface(t,a,.000424f+.00161f*sinf(12.f*a+3.f*t)*sinf(PI*t));
        };
        cloth(p,stripe,jersey.dim(k<0?.819f:.698f),74,6,-1);
    }
    Viajero::loft(p,{{.509f,.034f,.034f,.014f,s*.196f},{.519f,.039f,.038f,.013f,s*.195f},
        {.558f,.039f,.037f,.009f,s*.195f},{.570f,.037f,.034f,.009f,s*.194f}},cherry.dim(.688f),29,.023f);
    Viajero::mano(p,{.198f*s,.018f,.492f},s);
}
void coat(Part& p){
    Viajero::loft(p,{{.55,.111,.082},{.582,.134,.098},{.648,.139,.104},{.754,.128,.093},
        {.861,.148,.117},{.945,.168,.104},{.988,.144,.098},{1.021,.113,.082},{1.038,.081,.071}},cherry,64,.032f);
    for(auto& v:p.v){
        float r=smooth(.881f,1.031f,v.p.z)*smooth(.018f,-.031f,v.p.y);
        v.p.z-=.0361f*r*bell(v.p.x/.074f);
    }
    Viajero::loft(p,{{.528,.12,.091},{.537,.131,.095},{.573,.135,.099},{.584,.126,.094}},cuff,52,.017f);
    Viajero::loft(p,{{.972,.055,.055},{1.042,.058,.057},{1.134,.053,.051},{1.191,.068,.063}},sienna.dim(.84f),42);
    p.ball({0,.073,.944},{.144,.104,.115},cherry.dim(.67f),36,28);
    rolledHood(p,true);
    auto vest=[&](float u,float v){
        float f=2.f*u-1.f;
        float z=.734f+.283f*v+.0357f*sq(f)*sq(v);
        float w=.00281f+.0637f*powf(sat(v),.914f);
        float y=-.1137f-.0184f*bell((v-.494f)/.317f)+.00871f*sq(v)*v
                 +.00388f*f*f+.00124f*sinf(12.f*f+v*3.77f);
        return V{f*w,y,z};
    };
    surface(p,vest,[&](float u,float v){
        float rib=.932f+.039f*sinf(u*143.f+v*.93f);
        return jersey.dim(rib*(.674f+.146f*smooth(1.f,.832f,v)));
    },71,26);
    p.path([&](float t){return vest(t,1.f);},49,.00317f,jersey.dim(.54f),7);
    for(float s:{1.f,-1.f}){
        float u=(s+1.f)*.5f;
        p.path([&](float t){return vest(u,t)-Y*.0029f;},46,.00591f,cherry.dim(.62f),9);
        p.path([&](float t){return vest(u,t)-Y*.0067f;},46,.00164f,jersey.dim(.67f),6);
        V hit{s*.091f,-.1062f,1.028f+s*.0051f};
        p.ring(hit,X*.0067f,Z*.0067f,.00166f,gold,17,6);
        V tail{s*.048f,-.127f,.862f+s*.014f};
        auto lace=Sweep{{{hit,.0027f,.0027f},{hit-Y*.018f-X*s*.011f-Z*.025f,.0026f,.0026f},
            {tail+X*.006f*s+Z*.048f,.0026f,.0026f},{tail,.00257f,.00257f}},X};
        lace.skin(p,yarn,21,7);
        p.tube(tail,tail-Z*.013f,.0038f,.0037f,gold,8);
    }
    Part legs;Viajero::piernas(legs);p.append(legs,Pose({},PI));
    p.ball({0,0,.529f},{.112f,.086f,.074f},navy,24,12);
}
void sleeve(Part& p, vector<Girth> knots,float side,V axis,bool end){
    Sweep roll{knots,axis};
    roll.skin(p,[=](float u,float a){
        float f=sin(14*a+u*4+.47f*cosf(3*u+a));
        float ankle=smooth(.666,.751,u)*(1-smooth(.822,.961,u));
        return mix(red,cuff,.31f+.09f*f+.42f*ankle);},32,27,.0023);
    float a=side<0?PI:0;
    for(int j=0;j<2;j++){
        float f=a+(j==0?-.205f:.131f);
        p.path([&](float u){return roll.surface(u,f-.216f*sinf(PI*u),.0017f);},33,j?.0042:.0063,cream,7);
    }
    if(end){
        auto b=knots.back();
        V h=unit(b.o-knots[knots.size()-2].o),a=b.o-h*.029f;
        p.tube(a,b.o+h*.006f,b.w*1.18,b.w*1.087,cuff,22);
        for(int j=0;j<3;j++)p.tube(a+h*(.008*j),a+h*(.008*j+.002f),b.w*1.21,b.w*1.19,red,21);
    }
}
void arms(Part& p){
    // Shoulders and upper sleeves.
    sleeve(p,{{-.111,-.008,.966,.054,.054},{-.157,-.021,.931,.056,.067},
              {-.178,-.051,.886,.053,.061},{-.195,-.075,.828,.057,.06},
              {-.204,-.108,.791,.051,.061},{pickElbow,.057,.055}},-1,X,false);
    p.ball(pickElbow,V(.057f),red,23,15);
    sleeve(p,{{.106,.009,.956,.054,.055},{.155,-.021,.957,.054,.061},
              {.201,-.088,.91,.052,.058},{.229,-.142,.878,.055,.059},
              {.221,-.171,.861,.059,.048}},1,X,false);
    V joint{.219f,-.156f,.879f};
    p.ball(joint,{.059f,.062f,.064f},cuff,21,13);
    sleeve(p,{{joint,.058,.059},{.208,-.169,.929,.059,.055},{.201,-.174,.957,.051,.051},
              {.19,-.181,.984,.054,.055},{.182,-.187,1.027,.042,.043},{.18,-.201,1.057,.036,.039}},1,X,true);
}
// Fingers are swept along the proximal, middle and distal phalanges. The
// same sections carry the knuckle creases, pads and short nail plates.
void digit(Part& p,vector<Girth> shape,V dorsal,float value=1.f,V axis=Z){
    Sweep finger{shape,axis};
    auto paint=[&](float t,float a){
        float rose=.52f*smooth(.46f,1.f,t)+.14f*bell((t-.273f)/.121f);
        float fold=.138f*bell((t-.324f)/.021f)+.091f*bell((t-.618f)/.017f);
        Mat c=mix(peach,Mat(0xd46445,.051f,74),rose);
        return c.dim(value*(1.f-fold)*(.95f+.047f*sinf(2.f*a)));
    };
    finger.skin(p,paint,37,17);
    float angle=0,high=-2.f;
    V center=pathAt(shape,.692f).o;
    for(int j=0;j<44;j++){
        float a=tau*j/44.f;
        float score=dot(unit(finger.surface(.692f,a)-center),dorsal);
        if(score>high)high=score,angle=a;
    }
    auto nail=[&](float u,float v){
        float a=tau*u;
        float t=.694f+.097f*cosf(a)*v;
        float b=angle+.491f*sinf(a)*v;
        return finger.surface(t,b,.00041f+.00026f*(1.f-v*v));
    };
    surface(p,nail,[&](float u,float v){
        return mix(Mat(0xe18c6a,.041f,74),Mat(0xffbd8c,.063f,74),.444f*smooth(.061f,.957f,cosf(tau*u)*v)).dim(value);
    },24,6);
}
void fret(Part& p) {
    // The thumb finds the back of the neck. The little finger is poised
    // over the treble string as the other fingers change chord.
    Viajero::loft(p,{{1.027f,.018f,.016f,-.204f,.171f},
        {1.044f,.034f,.022f,-.211f,.166f},{1.066f,.036f,.024f,-.211f,.165f},
        {1.089f,.035f,.023f,-.211f,.167f},{1.108f,.031f,.021f,-.208f,.172f},
        {1.121f,.018f,.014f,-.207f,.171f},{1.126f,.006f,.006f,-.207f,.172f}},peach,31);
    constexpr float frets[]={-.150f,-.174f,-.202f,-.224f};
    constexpr float wires[]={.021f,-.012f,.013f,-.022f};
    for(int j=0;j<4;j++){
        float f=j-1.5f;
        float r=(j==0?.00824f:j==1?.00968f:.0101f);
        V tip=stick({frets[j],wires[j],j==0?.141f:.1322f});
        V start{.166f+.009f*f,-.212f,1.076f+.0218f*f};
        V root{.176f+.0098f*f,-.231f,1.072f+.0218f*f};
        V pip{.168f+.008f*f,-.253f,1.073f+.022f*f};
        V dip=lerp(pip,tip,.663f)-Y*(j==0?.0071f:.014f)+Z*.0018f;
        V edge=unit(tip-dip);
        digit(p,{{start,r*1.28f,r*1.21f},{root,r*1.17f,r*1.14f},
            {pip,r*.991f,r},{(pip+dip)*.5f,r*.917f,r*.953f},
            {dip,r*.952f,r*.936f},{tip,r*.854f,r*.915f},
            {tip+edge*(r*.521f),r*.633f,r*.678f},{tip+edge*(r*.842f),.0017f,.00161f}},
            {-.48f,-1.f,.067f},j==0?.846f:.95f);
    }
    digit(p,{{.159f,-.205f,1.09f,.019f,.017f},{.141f,-.193f,1.107f,.017f,.016f},
            {.122f,-.192f,1.12f,.0153f,.015f},{.105f,-.201f,1.126f,.014f,.0128f},
            {.096f,-.213f,1.125f,.012f,.011f},{.092f,-.222f,1.122f,.0097f,.0091f},
            {.09f,-.228f,1.119f,.002f,.002f}},{-.981f,-.321f,.571f},.923f);
}
void strum(Part& p){
    sleeve(p,{{pickElbow,.057,.057},{-.198,-.175,.749,.064,.063},
              {-.184,-.225,.742,.056,.06},{-.166,-.255,.752,.055,.054},
              {-.129,-.272,.776,.046,.052},{-.104,-.272,.789,.033,.038}},-1,Z,true);
    Sweep palm{{{-.112f,-.272f,.789f,.032f,.028f},
        {-.091f,-.273f,.795f,.038f,.026f},{-.073f,-.274f,.799f,.043f,.024f},
        {-.047f,-.273f,.801f,.039f,.019f},{-.031f,-.273f,.805f,.034f,.016f},
        {-.025f,-.271f,.805f,.016f,.009f}},Z};
    palm.skin(p,peach,32,27);
    for(int j=0;j<4;j++){
        float z=.775f+.0183f*j;
        float r=j==0?.0081f:.00938f;
        float reach=.008f*sinf(PI*j/3.f)+.003f*j;
        V start{-.057f,-.274f,z},root{-.034f+reach*.381f,-.286f,z+.0024f};
        V pip{-.013f+reach,-.279f,z+.0037f},dip{-.006f+reach,-.262f,z+.0062f};
        V tip{-.011f+reach,-.251f,z+.0061f},d=unit(tip-dip);
        digit(p,{{start,r*1.06f,r*1.17f},{root,r,r*1.16f},{pip,r*.986f,r*1.1f},
            {lerp(pip,dip,.487f),r*.884f,r*.932f},{dip,r*.878f,r*.949f},
            {tip,r*.851f,r*.936f},{tip+d*(r*.52f),r*.671f,r*.661f},
            {tip+d*(r*.867f),.0017f,.0019f}},{.918f,-.451f,.083f},.941f);
    }
    digit(p,{{-.087f,-.266f,.822f,.017f,.019f},{-.072f,-.265f,.838f,.016f,.018f},
        {-.056f,-.259f,.849f,.0141f,.0147f},{-.033f,-.255f,.852f,.012f,.0131f},
        {-.018f,-.252f,.849f,.0118f,.0114f},{-.009f,-.247f,.844f,.0085f,.0082f},
        {-.006f,-.242f,.84f,.00151f,.00151f}},{.079f,-.632f,.749f});
}
float playing(float t){
    // workshop() has already added 126 ms to the source clock. These
    // attacks are in film seconds, matching the guitar in recuerdo.py.
    static constexpr float strokes[]={18.908f,19.306f,20.060f,20.415f,21.109f,
                                      21.682f,22.028f,22.496f,22.939f,23.318f};
    float a=.031f*sinf(6.f*t);
    for(int j=0;j<10;j++){
        // Maximum angular speed occurs 4 ms before the pulse centre.
        float u=t-strokes[j]-.004f;
        float base=j==4?-.196f:j%2?.101f:-.137f;
        a+=base*(pulse(u,-.158f,-.072f,-.049f,.043f)-.641f*pulse(u,-.066f,.051f,.118f,.241f));
    }
    return a;
}
} // Chico
