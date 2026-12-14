#pragma once
// Inside Bestia. Measures in the same bind space as the flight controls,
// X across the shoulders, Y from haunch to muzzle, Z up.
namespace Felina {
const Mat selva(0x24742a,.461,58),bronce(0x7f260f,.452,58),cobre(0xbe4315,.528,58),
   aguamarina(0x087f84,.489,58),magia(0x09dfb7,.871,58),pata(0x075365,.433,58),
   fuego(0xf94e22,.549,58),ambar(0xffac37,.572,58),zarpa(0x042f37,.318,58);

// Break up the edge of each muscle with short hairs and group the brighter
// tufts along the natural longitudinal flow. Rows taper toward the joints.
template<class S,class F> void pelaje(Part& p,const S& s,float lo,float hi,int m,int k,
                             float width,U seed,F paint,bool reverse=false){
    if(p.lod>1)return;
    Rng g(seed),f(921+seed);
    float step=(hi-lo)/m;
    float dir=reverse?-1.f:1.f;
    for(int i=0;i<m;i++){
        float row=lerp(lo,hi,(i+.5f)/m);
        for(int j=0;j<k;j++){
            float u=row+step*(g.s(.195f)+.126f*sinf(1.397f*j+.096f*i));
            float a=(j+.413f*(i%2)+g.s(.149f))*tau/k+.079f*sinf(7.97f*u+2.f*j/k);
            Mat mark=paint(u,a);
            if(mark.em<.001f||g.yes(.052f))continue;
            float sz=g(.631f,1.267f);
            float angle=.058f*sin(2.7f*a+4.24f*u)+g.s(.028f);
            V q=s.surface(u-.557f*dir*sz*step,a-angle),e=s.surface(u+.611f*dir*sz*step,a+angle);
            V n=unit(s.surface(u,a,.018f)-s.surface(u,a));
            float r=width*sqrtf(sz)*g(.634f,1.216f);
            tuft(p,q,e,n,r,mark.dim(g(.634f,1.141f)),g,.008f);
        }
    }
    if(!p.lod){
        for(int i=0;i<m*k*4;i++){
            float t=f(lo,hi),a=f(0,tau);
            Mat mark=paint(t,a);
            if(mark.em<.001f)continue;
            V q=s.surface(t,a),e=s.surface(t+dir*step*f(.317f,1.062f),a+f.s(.069f),f(.009f,.036f));
            V n=unit(s.surface(t,a,.014f)-q);
            blade(p,q,e,n,unit(cross(e-q,n)),f(.001f,.0045f),mark.dim(f(.047f,.453f)),.0007f);
        }
    }
}

void spine(Part& p){
    // Raised scapula and a long tucked waist give the silhouette of a
    // leaping jaguar. The neck bridges the moving head as she banks.
    Sweep torso{{{0,-2.571,.124,.081,.117},{0,-2.464,.123,.331,.363},
        {0,-2.228,.123,.515,.551},{0,-1.868,.123,.61,.64},
        {0,-1.49,.132,.546,.549},{0,-1.127,.137,.481,.501},
        {0,-.697,.084,.532,.632},{0,-.172,.081,.651,.769},
        {0,.309,.095,.731,.849},{0,.841,.118,.764,.869},
        {0,1.234,.176,.725,.791},{0,1.512,.191,.649,.692},
        {0,1.736,.143,.535,.56},{0,1.928,.123,.393,.417},
        {0,2.037,.107,.187,.277}}};
    torso.skin(p,[](float u,float a){
        float b=sinf(a);
        Mat green=mix(helecho,selva,smooth(.08,.434f,u));
        green=mix(green,mix(verdeazul,azul,.311f),smooth(.373f,.884f,-b)*smooth(.331f,.649f,u));
        green=mix(green,musgo,.64f*smooth(.387f,.623f,b));
        return mix(green,mix(bronce,cobre,smooth(.394f,.713f,u)),smooth(.637f,.812f,b)*smooth(.177f,.416f,u)).dim(1.f-.29f*smooth(.724f,.859f,u));
    },67,61,.0085f);
    pelaje(p,torso,.074f,.922f,25,43,.023f,1725,[](float u,float a){
        float b=sinf(a);
        if(b>.648f&&u>.272f)return Mat(0,0);
        return mix(mix(hierba,tallo,.392f),magia,smooth(.491f,.917f,-b)*smooth(.467f,.718f,u))
            .dim((1.074f-.231f*smooth(.344f,.982f,-b))*(1.f-.671f*smooth(.719f,.861f,u)));
    },true);
    if(!p.lod)pelaje(p,torso,.501f,.911f,11,71,.008f,853,[](float u,float a){
        if(sinf(a)<.633f)return Mat(0,0);
        return mix(bronce,cobre,.541f+.377f*sinf(9.733f*a+13.93f*u));
    },true);
}

// A limb is neither a tube nor a stack of rigid joints. These angles
// spread the bend across the elbow and flatten into the heel. They keep
// the inner coat from folding through itself in the tightest poses.
struct Forearm {
    vector<Girth> muscle;
    V surface(float t,float a,float lift=0)const{
        static const vector<float> pivot={.103f,.054f,-.072f,-.262f,-.391f,-.336f,
            -.067f,.269f,.568f,.803f,.884f,.732f,.459f,.189f,.032f,-.101f,-.212f};
        Girth c=pathAt(muscle,t);
        float k=pathAt(pivot,t);
        V b={0,-cosf(k),-sinf(k)};
        float fibre=.0053f*sinf(8.0f*a-7.4f*t)*sinf(PI*t);
        float hollow=.056f*soft((t-.264f)*8.61f)*soft((cosf(a)-.177f)*4.7f)*smooth(-.09f,.68f,sinf(a));
        return c.o+X*((c.w+lift+fibre)*cosf(a))+b*((c.h+lift+fibre-hollow)*sinf(a));
    }
    template<class H> void skin(Part& p,H paint)const{
        field(p,detail(p,43,23,14),detail(p,73,39,21),
            [&](float a,float t){return surface(t,a*tau);},
            [&](float a,float t,V q){return paint(t,a*tau);},true);
        int n=detail(p,43,23,14);
        for(float t:{0.f,1.f}){
            V q=pathAt(muscle,t).o;
            for(int j=0;j<n;j++){
                float a=tau*j/n,b=tau*(j+1)/n;
                if(t==0)p.tri(q,surface(t,b),surface(t,a),paint(t,a));
                else p.tri(q,surface(t,a),surface(t,b),paint(t,a));
            }
        }
    }
};
void foreleg(Part& p,float s){
    U h=p.v.size();
    float reach=s>0?.178f:-.165f;
    float drop=s>0?-.129f:.132f;
    float tip=1.597f+reach;
    // The front paws lead one another. Keep a hint of bend at the wrist
    // even at full extension and let the toes curl back in the airstream.
    Forearm arm{{{s*.433f,1.022,.673,.187,.203},{s*.586f,1.092,.476,.314,.353},
        {s*.702f,1.141,.219,.384,.417},{s*.766f,1.092,-.081,.398,.401},
        {s*.799f,.972,-.32,.374,.361},{s*.799f,.864,-.533,.313,.313},
        {s*.773f,.813,-.736,.264,.261},{s*.74f,.878f+reach*.165f,-.912f+drop*.21f,.244,.236},
        {s*.706f,1.008f+reach*.367f,-1.039f+drop*.44f,.238,.218},
        {s*.684f,1.164f+reach*.633f,-1.129f+drop*.66f,.21,.189},
        {s*.665f,1.338f+reach*.847f,-1.211f+drop*.763f,.177,.162},
        {s*.664f,1.482f+reach,-1.289f+drop*.921f,.164,.15},
        {s*.661f,tip-.044f,-1.396f+drop,.186,.167},
        {s*.662f,tip-.016f,-1.492f+drop,.224,.189},
        {s*.662f,tip-.021f,-1.56f+drop,.241,.191},
        {s*.662f,tip-.046f,-1.629f+drop,.213,.155},
        {s*.662f,tip-.076f,-1.664f+drop,.157,.097}}};
    arm.skin(p,[&](float t,float a){
        Mat m=mix(verdeazul,selva,smooth(.011f,.317f,t));
        m=mix(m,musgo,smooth(.416f,.996f,-s*cosf(a))*.462f);
        m=mix(m,cobre.dim(.71f),smooth(.64f,1.f,-s*cosf(a))*smooth(.292f,.492f,t)*smooth(.747f,.417f,t));
        m=mix(m,helecho,.275f*smooth(.32,.534,t));
        float depth=1.f-.273f*(1.f-smooth(.021f,.214f,t));
        return mix(m,mix(pata,aguamarina,.62f+.136f*cosf(a)),smooth(.58,.732,t)).dim(depth);
    });
    pelaje(p,arm,.041f,.644f,17,27,.0155f,481,[](float t,float a){
        float shade=(.39f+.66f*smooth(.079f,.256f,t))*(1.f-.681f*smooth(.559f,.656f,t));
        return mix(tallo,hierba,smooth(.08,.637f,t)).dim(shade);
    });
    V o{s*.663f,tip-.013f,-1.508f+drop};
    for(int j=-1;j<=1;j++){
        V k=o+V{s*j*.151f,.066f-.029f*j*j,-.125f+.025f*j*j};
        Mat c=mix(pata,aguamarina,.666f-.138f*fabsf(float(j)));
        Sweep toe{{{k+V{-.04f*s*j,-.036f,.138f},.068,.086},
                    {k+V{-.02f*s*j,.011f,.061f},.097,.126},
                    {k+V{0,.014f,-.009f},.108,.141},
                    {k+V{.01f*s*j,-.004f,-.086f},.077,.111},
                    {k+V{.01f*s*j,-.024f,-.109f},.029,.059}}};
        toe.skin(p,[&](float u,float a){
            float accent=soft((a-PI*1.5f)*6.2f)*soft((u-.309f)*8.62f);
            return mix(c.dim(.773f+.255f*sinf(5.23f*a+.74f*j)),lima.dim(.844f),accent);
        },19,21,.003f);
        V base=k+V{s*j*.013f,.128f,-.023f};
        Sweep tipClaw{{{base,.042,.048},{base+V{0,.038f,-.015f},.039,.041},
                       {base+V{.006f*s,.071f,-.043f},.023,.027},
                       {base+V{.007f*s,.085f,-.076f},.011,.013},
                       {base+V{.008f*s,.082f,-.113f},.002,.003}}};
        tipClaw.skin(p,[](float u,float a){return mix(zarpa.dim(.644f),magia,smooth(.095f,.792f,u));},15,10);
        p.ball(k-Z*.092f,{.057f,.086f,.033f},zarpa,11,6);
    }
    p.ball(o+V{0,-.052f,-.163f},{.136f,.104f,.062f},zarpa,13,8);
    if(!p.lod){
        Rng r(4513);
        for(int j=0;j<363;j++){
            float u=r(.609f,.92f),a=r(0,tau);
            V q=arm.surface(u,a),e=arm.surface(u+r(.035f,.074f),a+r.s(.029f),r(.003f,.02f));
            V n=unit(arm.surface(u,a,.013f)-q);
            blade(p,q,e,n,unit(cross(e-q,n)),r(.001f,.005f),aguamarina.dim(r(.431f,1.235f)),.001f);
        }
    }
    tag(p,h,s>0?22:21);
}
void hindleg(Part& p,float s){
    U h=p.v.size();
    float reach=s>0?.137f:-.147f;
    float drop=s>0?-.136f:.13f;
    Sweep thigh{{{s*.281f,-1.469,.381,.213,.197},{s*.446f,-1.704,.267,.341,.357},
        {s*.573f,-1.838,.117,.387,.439},{s*.642f,-1.989,-.131,.387,.427},
        {s*.681f,-2.179,-.342,.327,.337},{s*.704f,-2.444,-.462,.266,.265},
        {s*.717f,-2.676f+reach*.251f,-.507f+drop*.113f,.211,.217},
        {s*.732f,-2.882f+reach*.312f,-.498f+drop*.176f,.18,.182},
        {s*.756f,-3.073f+reach*.461f,-.471f+drop*.288f,.132,.139},
        {s*.757f,-3.226f+reach*.591f,-.446f+drop*.411f,.106,.108},
        {s*.731f,-3.37f+reach*.689f,-.478f+drop*.588f,.094,.096},
        {s*.682f,-3.501f+reach*.818f,-.571f+drop*.692f,.093,.091},
        {s*.632f,-3.632f+reach*.946f,-.691f+drop*.871f,.094,.107},
        {s*.602f,-3.716f+reach,-.817f+drop,.116,.128}}};
    thigh.skin(p,[](float t,float a){
        Mat c=mix(selva,helecho,smooth(.096f,.5f,t));
        c=mix(c,mix(helecho,lima,.48f),smooth(.347f,.608f,t));
        return mix(c,mix(ambar,fuego,smooth(.631f,.988f,t)),smooth(.556f,.679f,t));
    },64,37,.0061f);
    pelaje(p,thigh,.027f,.575f,15,24,.0157f,161,[](float t,float a){
        return mix(hierba,sol,.427f*smooth(.331f,.588f,t));
    });
    if(!p.lod){
        Rng r(97);
        for(int j=0;j<10;j++)for(int i=0;i<12;i++){
            float t=.623f+.0348f*j,a=tau*(i+.5f*(j%2))/12;
            V q=thigh.surface(t,a,.002f);
            V end=thigh.surface(t+.035f,a,.002f);
            V n=unit(thigh.surface(t,a,.024f)-q);
            tuft(p,q,end,n,.017f,mix(ambar,naranja,j*.042f).dim(r(.681f,1.112f)),r,.003f);
        }
    }
    V o{s*.604f,-3.739f+reach,-.817f+drop};
    p.ball(o,{.153,.162,.13},fuego,18,14);
    for(int j=-1;j<=2;j++){
        bool back=j==2;
        float k=back?-.47f:j;
        float curl=.031f*s+.039f*k*k;
        V a=o+V{s*.109f*k,back?.056f:-.067f,-.021f};
        V b=o+V{s*.224f*k,back?.191f:-.204f+.027f*k*k,-.082f+.341f*curl};
        V c=o+V{s*.303f*k,back?.279f:-.349f+.071f*k*k,-.182f-curl};
        V d=unit(c-b);
        Sweep digit{{{a,.088,.092},{lerp(a,b,.619f),.074,.069},{b,.082,.091},
            {lerp(b,c,.477f)+.013f*Z,.069,.073},{c,.083,.084},{c+d*.064f,.052,.059}},back?X:unit(cross(d,Z))};
        digit.skin(p,[](float t,float a){
            float rib=smooth(.162f,.586f,cosf(33.1f*t));
            return mix(mix(fuego,ambar,.241f),coral,.513f*t).dim(.81f+.223f*rib+.177f*sinf(a));
        },24,15);
        V root=c+.039f*d;
        Sweep claw{{{root,.056,.052},{root+d*.057f-Z*.012f,.047,.045},
            {root+d*.097f-Z*.055f,.032,.032},{root+d*.107f-Z*.11f,.014,.016},
            {root+d*.089f-Z*.154f,.001,.002}},unit(cross(d,Z))};
        claw.skin(p,[](float t,float a){return mix(aguamarina,magia,.31f+.581f*smooth(.03,.884,t));},15,12);
        if(!p.lod){
            for(int i=0;i<4;i++){
                float t=.17f+.152f*i;
                p.path([&](float u){return digit.surface(t,u*tau,.001f);},10,.004f,cobre,4);
            }
        }
    }
    tag(p,h,s>0?24:23);
}

void plumeTail(Part& p){
    U h=p.v.size();
    // Bind to a straight caudal axis. The animated wave transports
    // both the skin and the fan with a shared arc length of 5.619 m.
    Sweep tail{{{0,-2.093,.213,.238,.243},{0,-2.481,.213,.216,.214},
        {0,-2.951,.213,.184,.178},{0,-3.497,.213,.153,.147},
        {0,-4.017,.213,.147,.132},{0,-4.582,.213,.14,.13},
        {0,-5.095,.213,.133,.117},{0,-5.662,.213,.119,.104},
        {0,-6.181,.213,.101,.092},{0,-6.639,.213,.084,.079},
        {0,-6.997,.213,.061,.059},{0,-7.203,.213,.032,.04},
        {0,-7.30825,.213,.004,.006}}};
    tail.skin(p,[](float t,float a){
        float b=smooth(-.17f,.166f,sin(52.173f*t-1.041f*cosf(a)+.277f));
        float sun=smooth(.11f,.748f,t);
        return mix(mix(helecho,selva,.714f),mix(mix(helecho,lima,sun*.439f),mix(lima,sol,.482f),
                   b+.439f*(1.f-b)*smooth(.571,.903,t)),smooth(.11,.27,t));
    },145,22,.0021f);
    if(!p.lod){
        Rng r(771);
        for(int j=0;j<1441;j++){
            float t=r(.063f,.988f),a=r(0,tau);
            V q=tail.surface(t,a),e=tail.surface(t+r(.012f,.035f),a+r.s(.043f),r(.006f,.015f));
            V n=unit(tail.surface(t,a,.003f)-q);
            blade(p,q,e,n,unit(cross(e-q,n)),r(.0007f,.0041f),lima.dim(r(.39f,1.117f)),.001f);
        }
    }
    // Blue eyespots rise from individual petals down the tail.
    for(int j=0;j<26;j++){
        float u=.209f+.725f*j/25.f;
        float f=smooth(.26f,.878f,u);
        V q=tail.surface(u,PI*.5,-.037f),n=unit(tail.surface(u,PI*.5,.013f)-q);
        V ax=unit(tail.surface(u+.001f,PI*.5)-tail.surface(u-.001f,PI*.5));
        V d=unit(n+ax*(.54f+.44f*f));
        V e=unit(cross(X,d));
        float len=.117f+.275f*f+.037f*sin(u*7.412f);
        float w=.058f+.038f*f;
        field(p,detail(p,10,8,5),detail(p,16,10,7),[&](float a,float t){
            float h=w*powf(sat(sinf(PI*t)),.451f);
            return q+d*len*t+e*(h*cosf(a*tau))+X*(h*.39f*sinf(a*tau));
        },[&](float a,float t,V o){
            float dot=soft((t-.794f)*11.25f)*soft(cosf(a*tau)*2.71f);
            Mat col=mix(sombra,mix(cielo,jade,.39f),smooth(.078,.886,t));
            return mix(col,limon,smooth(.148,.411,dot)*(.51f+.428f*f));
        },true);
    }
    tag(p,h,25);
}
}
void cuerpo(Part& p){
    Felina::spine(p);
    for(float s:{-1.f,1.f}){
        Felina::foreleg(p,s);
        Felina::hindleg(p,s);
    }
    Felina::plumeTail(p);
}
