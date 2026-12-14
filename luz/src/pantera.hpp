#pragma once
// Inside Bestia. A single continuous skin runs from the occiput to the
// rounded chin. Its transverse sections also carry the inset eyes, mouth,
// whisker pads and paint so that none float clear in a three-quarter view.
namespace Felina {
const Mat hoja(0x288826,.43,58),helecho(0x4a8b20,.49,58),musgo(0x225824,.32,58),
    uva(0x401430,.137,58),nube(0x2144ba,.622,58),cielo(0x174aa5,.76,58),negro(0x190e24,.21,60),
    amarillo(0xffc939,.886,58),sol(0xffdb36,1.034,58),nariz(0x123aa6,.688,58),
    naranja(0xde4720,.537,58),canela(0x8c2820,.416,58),brasa(0xe51b55,.634,58),
    hierba(0xd4fc4e,1.43,58),tallo(0x94ef3a,1.093,58),plata(0x255b92,.386,58),
    verdeazul(0x07494c,.317,58),sombra(0x092437,.245,58),turquesa(0x046775,.377,58);

int detail(const Part& p,int high,int mid,int low){return p.lod==0?high:(p.lod==1?mid:low);}
float sqr(float v){return v*v;}
float soft(float v){return expf(-v*v);}

// Tensor patches share vertices and central difference normals all the way
// to the edges. reverse selects which face of a mirrored patch faces out.
template<class F,class H> void field(Part& p,int n,int m,F position,H paint,bool reverse=false){
    U base=p.v.size();
    for(int i=0;i<=m;i++){
        float v=float(i)/m;
        for(int j=0;j<=n;j++){
            float u=float(j)/n;
            V x=position(u,v);
            V du=position(sat(u+.0007f),v)-position(sat(u-.0007f),v);
            V dv=position(u,sat(v+.0007f))-position(u,sat(v-.0007f));
            // Tips of vanes and eyelids close to a pole. Transport the
            // limiting edge direction instead of normalising a zero vector.
            if(len2(du)<1.e-15f){
                float q=std::clamp(v,.017f,.983f);
                du=position(sat(u+.0007f),q)-position(sat(u-.0007f),q);
            }
            if(len2(dv)<1.e-15f){
                float q=std::clamp(u,.017f,.983f);
                dv=position(q,sat(v+.0007f))-position(q,sat(v-.0007f));
            }
            V normal=unit(reverse?cross(du,dv):cross(dv,du));
            p.v.emplace_back(x,normal,paint(u,v,x),u,v);
            U h=base+i*(n+1)+j;
            if(i&&j){
                if(reverse)p.four(h-n-2,h-n-1,h,h-1);
                else p.four(h-n-2,h-1,h,h-n-1);
            }
        }
    }
}

// Triangulated poles in the common sphere and sweep primitives contribute
// duplicate triangles of zero area. Cull those and remap the unused points
// before both Metal and Blender generate their articulated copies.
void compact(Part& p){
    vector<U> map(p.v.size(),U(-1));
    U write=0;
    for(U i=0;i<p.i.size();i+=3){
        U a=p.i[i],b=p.i[i+1],c=p.i[i+2];
        V n=cross(p.v[b].p-p.v[a].p,p.v[c].p-p.v[a].p);
        if(len2(n)<4.e-20f)continue;
        for(U k:{a,b,c}){
            if(!p.v[k].norm)p.v[k].norm=normpack(unit(n));
            map[k]=0;p.i[write++]=k;
        }
    }
    p.i.resize(write);write=0;
    for(U j=0;j<p.v.size();j++)if(map[j]==0){
        map[j]=write;
        p.v[write++]=p.v[j];
    }
    p.v.erase(p.v.begin()+write,p.v.end());
    for(U& j:p.i)j=map[j];
}

// w = zygomatic width, c = side depth, f/b = front/back of the head,
// m = maxillary arch, n = nasal ridge. All values in metres at rest.
struct Profile{
    float w,c,f,b,m,n;
    Profile operator*(float s)const{return {w*s,c*s,f*s,b*s,m*s,n*s};}
    Profile operator+(Profile a)const{return {w+a.w,c+a.c,f+a.f,b+a.b,m+a.m,n+a.n};}
};
constexpr float chin=-.748f,top=.752f;
Profile section(float z){
    static const vector<Profile> key={
        {.021,2.718,2.755,2.618,0,0},     // chin
        {.261,2.615,2.981,2.164,.011,.001},
        {.294,2.536,2.954,1.828,.013,.006},
        {.393,2.429,2.953,1.615,.057,.029},
        {.442,2.328,2.952,1.441,.066,.058},
        {.461,2.242,2.829,1.39,.104,.101},
        {.567,2.181,2.724,1.376,.184,.119},
        {.681,2.13,2.673,1.387,.166,.114}, // cheek
        {.712,2.112,2.646,1.392,.13,.103},
        {.704,2.117,2.647,1.408,.092,.107},
        {.688,2.117,2.668,1.406,.035,.094},
        {.673,2.112,2.679,1.402,.008,.082}, // lid
        {.663,2.112,2.703,1.405,.003,.064},
        {.657,2.096,2.711,1.416,.001,.047},
        {.647,2.086,2.697,1.451,0,.031},
        {.614,2.073,2.659,1.488,0,.016},
        {.571,2.062,2.609,1.531,0,.004},
        {.504,2.058,2.541,1.598,0,0},
        {.426,2.052,2.444,1.664,0,0},
        {.282,2.042,2.305,1.778,0,0},
        {.064,2.026,2.106,1.951,0,0}};
    return pathAt(key,(z-chin)/(top-chin));
}
float lip(float a){
    return -.555f-.027f*soft((a-.153f)*13.6f)+.023f*smooth(.219f,.346f,a);
}
float eyeLine(float x){return .016f+.528f*(x-.153f)+.008f*sinf(11.14f*(x-.153f));}
float browLine(float x){return eyeLine(x)+.021f+.094f*powf(sat(sinf(PI*(x-.124f)/.464f)),.766f);}
float tearLine(float z){return .132f+.038f*smooth(-.442f,.049f,z);}
float yAt(float a,float z,const Profile& f){
    float c=sqrtf(max(0.f,1.f-sqr(a/f.w)));
    float depth=f.c+(f.f-f.c)*c;
    float x=a/f.w;
    float muzzle=1.f-smooth(.161f,.477f,a);
    float bridge=1.f-smooth(.081f,.211f,a);
    float cheek=.075f*soft((a-.549f)*8.f)*soft((z+.115f)*7.81f)-.067f*soft((a-.427f)*14.f)*soft((z+.191f)*13.2f);
    float malar=.043f*soft((a-.378f)*10.3f)*soft((z+.048f)*22.f);
    float orbit=-.036f*soft((a-.338f)*6.32f)*soft((z-eyeLine(a))*9.8f);
    float brow=.065f*soft((a-.341f)*5.13f)*soft((z-browLine(a))*12.3f);
    float pad=.111f*soft((a-.251f)*7.681f)*soft((z+.448f)*8.26f)+.029f*soft((a-.271f)*12.f)*soft((z+.302f)*6.f);
    float philtrum=.039f*soft(a*32.f)*soft((z+.535f)*14.f);
    float fold=.033f*soft((z-lip(a))*43.f)*(1.f-smooth(.233f,.347f,a));
    return depth+(f.n*bridge+f.m*muzzle+cheek+malar+orbit+brow+pad-philtrum-fold)*(1.f-smooth(.848f,1.f,x));
}
V point(float x,float z,float dy=0.f){return {x,yAt(fabsf(x),z,section(z))+dy,z};}
V headSurface(float u,float v){
    float a=(u-.5f)*tau,z=lerp(chin,top,v);
    Profile f=section(z);
    float x=sinf(a)*f.w;
    float y=cosf(a)<0?f.c+(f.c-f.b)*cosf(a):yAt(fabsf(x),z,f);
    return {x,y,z};
}
Mat mask(float u,float v,V pt){
    float x=fabsf(pt.x),z=pt.z,y=pt.y;
    float cheek=smooth(-.187f,.056f,z);
    float rim=.411f+.151f*cheek-.033f*soft((z+.033f)*23.f)+.021f*soft((z+.318f)*9.f);
    float edge=smooth(.018f,-.011f,x-rim)*smooth(2.301f,2.435f,y);
    float lipColor=smooth(-.303f,-.368f,z-.021f*soft((x-.187f)*13.f))*(1.f-smooth(.149f,.106f,x)*smooth(-.45f,-.372f,z));
    Mat base=mix(helecho,verdeazul,smooth(.147f,.733f,z)*smooth(2.681f,1.694f,y));
    base=mix(base,musgo,.661f*smooth(-.039f,-.27f,z));
    Mat nose=mix(amarillo,sol,.934f*(1.f-smooth(.084f,.188f,x)));
    Mat jaw=mix(naranja,canela,.321f+.663f*smooth(-.382f,-.667f,z));
    Mat gold=mix(nose,jaw,lipColor);
    float arch=smooth(.129f,.081f,z-eyeLine(x)-.018f*sinf(x*5.1f));
    float center=smooth(.18f,.088f,x)*smooth(.223f,.086f,z);
    Mat m=mix(base,gold,edge*max(arch,center));
    float under=-.113f+.142f*smooth(.148f,.574f,x);
    float w=smooth(.137f,.163f,x)*smooth(.552f,.527f,x)*smooth(under-.011f,under+.013f,z)*smooth(.121f,.075f,z-eyeLine(x));
    m=mix(m,mix(azul,nube,.591f+.351f*smooth(.17f,.48f,x)),w*smooth(2.37f,2.421f,y));
    float tear=smooth(-.527f,-.409f,z)*smooth(.146f,.066f,z)*smooth(2.514f,2.671f,y);
    m=mix(m,mix(uva,brasa,.297f+.441f*smooth(-.466f,.023f,z)),tear*smooth(.036f,.016f,fabsf(x-tearLine(z))));
    float lipShadow=(.601f*soft((z-lip(x))*28.f)+.311f*soft(x*19.f)*smooth(-.427f,-.506f,z));
    float shadow=smooth(2.31f,2.681f,y)*(1.f-smooth(.236f,.366f,x));
    return m.dim(1.f-.816f*shadow*sat(lipShadow));
}

V iris(float s,float u,float v,float dy=.0f){
    float x=.169f+.325f*u;
    // The tear duct is narrow, the outer canthus has the squared droop
    // of a big cat. Let the lower lid cut across the weak end of the iris.
    float h=powf(smooth(0.f,.387f,u),.466f)*powf(smooth(1.f,.758f,u),.491f);
    float z=eyeLine(x)+h*(.057f*v-.012f-.039f*u)-.002f;
    float y=(.019f+.035f*h*(1.f-.724f*v*v))+dy;
    return point(s*x,z,y);
}
void eye(Part& p,float s){
    // Two nested, convex almond patches. The iris follows the scleral
    // curvature, giving the pupils a consistent depth from a side angle.
    auto lens=[&](float u,float v){
        return iris(s,u,2.0f*v-1.f);
    };
    auto black=[&](float u,float v){
        V q=iris(s,lerp(-.049f,1.046f,u),(2.f*v-1.f));
        float h=powf(sat(sinf(PI*u)),.518f);
        return point(q.x,q.z+(.028f*(2.f*v-1.f)-.002f)*h,.014f+.023f*h*(1.f-sqr(v*2.f-1.f)));
    };
    field(p,detail(p,36,22,12),detail(p,11,7,4),black,[](float,float,V){return negro;},s<0);
    field(p,detail(p,48,28,16),detail(p,15,9,5),lens,[](float u,float v,V){
        float q=smooth(.0,.059f,min(min(u,1-u),min(v,1-v)));
        float streak=.051f*cosf(29.6f*atan2f(v-.526f,1.96f*(u-.366f)));
        float warmth=smooth(.27f,.99f,v);
        return Mat(0xffd822,1.773f,60).tint({1,.97f-.43f*warmth+streak,.64f}).dim(.45f+.55f*q);
    },s<0);
    float g=.394f+s*.008f;
    field(p,detail(p,9,7,5),detail(p,19,12,7),[&](float u,float v){
        float a=.079f*powf(sat(sinf(PI*v)),.441f);
        float z=lerp(-.967f,.928f,v);
        float f=g+(2.f*u-1.f)*a-.004f*z;
        return iris(s,f,z,.005f+.004f*sat(sinf(PI*u)));
    },[](float,float,V){return negro;},s<0);
    V shine=iris(s,g+.049f*s,.384f,.013f);
    p.ball(shine,.0087f,Mat(0xfff8cf,3.97,60),10,7);
    if(!p.lod)p.ball(iris(s,g+.057f,.073f,.009f),.0033f,Mat(0xffdc74,3.1,60),8,6);
    field(p,detail(p,40,25,12),detail(p,12,8,6),[&](float u,float v){
        float x=.123f+.475f*u;
        float t=browLine(x)-.024f;
        float f=powf(sat(sinf(u*PI)),.43f);
        float z=t+(.153f-.041f*u)*(v-.428f)*f;
        return point(s*x,z,-.006f+.052f*sinf(PI*v)*f);
    },[](float u,float v,V){
        float r=.68f+.311f*sat(.55f+.41f*sin(179.f*u+7.f*v)+.094f*cosf(391.f*u+21.f*v));
        Mat brow=mix(mix(uva,brasa,smooth(.084f,.589f,v)),naranja,smooth(.451f,.973f,v)*smooth(.381f,.841f,u));
        return mix(brow,uva,.571f*smooth(.332f,.08f,v)).dim(r);
    },s<0);
}
// Projecting nasal planum with two oblique recessed nares. A narrow
// return rolls the upper leather into the short hairs of the nose bridge.
struct Planum {
    float t,a,h,well,arch;
    Planum(float u,float v){
        t=u*2.f-1.f;
        a=fabsf(t);
        h=v-.655f-(a-.633f)*.514f;
        float d=(a-.633f)*4.61f;
        float f=h*(7.31f+3.21f*(a-.57f));
        well=soft(d)*soft(f);
        arch=soft((a-.619f)*3.57f)*soft((h-.192f)*9.5f);
    }
    V skin(float v)const{
        float x=.148f*t*(.176f+.824f*powf(v,.629f));
        float upper=-.397f+.019f*a+.009f*soft((a-.713f)*6.9f)-.008f*soft(a*7.3f);
        float z=lerp(-.529f+.011f*t*t,upper,v);
        float flare=powf(sat(1.f-t*t),.451f);
        float thickness=.019f+.081f*powf(sat(sinf(2.815f*v)),.558f);
        float lobe=.011f*soft((a-.371f)*6.2f)-.012f*soft(t*9.42f);
        float groove=.044f*well+.009f*soft(h*23.f)*smooth(.691f,.946f,a);
        return point(x,z,-.006f+flare*(thickness+lobe+.024f*arch-groove));
    }
    Mat leather(float v)const{
        float lip=.491f*arch+.243f*soft(h*9.18f)*smooth(.212f,.481f,a);
        Mat hide=mix(Mat(0x102178,.373,60),Mat(0x2552bf,.638,60),smooth(.137f,.824f,v));
        Mat ridge=mix(hide,Mat(0x5ca1e5,.864,60),lip);
        float cavity=max(smooth(.115f,.743f,well),.68f*soft(h*29.72f)*smooth(.726f,.91f,a));
        float grain=1.f+.061f*sinf(78.f*v+16.71f*t)*cosf(68.f*t-11.82f*v);
        float cleft=.137f*soft(t*16.19f);
        return mix(ridge,Mat(0x050c2c,.09,60),cavity).dim((grain-cleft)*(.738f+.268f*sqrtf(1.f-a)));
    }
};
void nose(Part& p){
    int m=detail(p,72,42,23);
    field(p,m,detail(p,35,21,11),[](float u,float v){return Planum(u,v).skin(v);},
        [](float u,float v,V){return Planum(u,v).leather(v);});
    for(int j:{0,1}){
        field(p,m,detail(p,9,6,3),[&](float u,float v){
            V q=Planum(u,j).skin(j);
            float w=powf(sat(sinf(PI*u)),.46f);
            V r=point(q.x,q.z+w*(j?.029f:-.013f),-.014f);
            float a=j?.9875f:.0125f;
            V m=(q-Planum(u,a).skin(a))*(w*(j?16.f:3.57f));
            V b=r-q-Y*.021f;
            float d=1.f-v;
            return lerp(q,r,v*v*(3.f-2.f*v))+m*(v*d*d)-b*(v*v*d);
        },[&](float u,float v,V){
            Mat tone=Planum(u,j).leather(j);
            return mix(tone,Mat(0x101448,.24,60),v*v).dim(1.f+.316f*sinf(PI*v));
        },j==0);
    }
    for(float s:{-1.f,1.f}){
        field(p,detail(p,47,27,14),6,[&](float u,float v){
            float x=u*.342f,f=sqrtf(1.f-u*u*u);
            return point(x*s,lip(x)+(v-.46f)*.026f*f,.009f*f-.003f*smooth(.914f,1.f,u));
        },[](float u,float v,V){
            return mix(negro,canela,sat(sqr(v*2-1)*.657f+.461f*smooth(.648f,.954f,u)));
        },s<0);
    }
}
V cranial(V q);
void whiskers(Part& p){
    if(p.lod>1)return;
    for(float s:{-1.f,1.f}){
        Rng r(s>0?937:1449);
        for(int i=0;i<8;i++){
            float u=float(i)/7;
            float x=.232f+.047f*(i%2)+r.s(.014f),z=-.38f-.121f*u+r.s(.006f);
            V o=cranial(point(s*x,z,.003f));
            p.ball(o,.0069f,mix(canela,uva,.584f),7,5);
            V a=o+V{s*r(.153f,.194f),r(.114f,.163f),.078f-.126f*u};
            V c={s*r(.662f,.762f),2.916f+r.s(.071f),o.z+.087f-.241f*u+r.s(.033f)};
            V e={s*(1.117f-.226f*u+r.s(.057f)),2.691f-.138f*u+r.s(.087f),o.z+.041f-.367f*u+r.s(.041f)};
            Mat tint=i%3?Mat(0xffe0ac,.934,60):Mat(0xa8d7d5,.856,60);
            float thick=r(.856f,1.123f);
            field(p,detail(p,6,4,3),detail(p,22,12,7),[&](float angle,float t){
                float d=1.f-t;
                V m=(o*d+a*t)*d*d+2.f*((a*d+c*t)*d*t)+(c*d+e*t)*t*t;
                V n=unit((a-o)*d*d+(c-a)*2.f*d*t+(e-c)*t*t);
                V b=unit(cross(n,Z)),h=cross(b,n);
                float radius=.000457f+.00239f*d*(1.f+.237f*t)*thick;
                return m+radius*(h*cosf(tau*angle)+b*sinf(tau*angle));
            },[&](float angle,float t,V){
                float shine=soft((t-.573f+.026f*i)*12.3f);
                return tint.dim(.459f+.357f*sinf(PI*t)+.631f*shine);
            },true);
        }
    }
}
#include "pelaje.hpp"
void horn(Part& p,float s){
    Sweep corn{{{s*.238f,2.379,.421,.137,.14},{s*.294f,2.378,.586,.171,.173},
        {s*.392f,2.312,.679,.175,.175},{s*.561f,2.287,.714,.166,.166},
        {s*.715f,2.244,.661,.145,.145},{s*.812f,2.217,.564,.139,.139},
        {s*.871f,2.188,.481,.123,.119},{s*.921f,2.146,.392,.106,.102},
        {s*1.009f,2.103,.367,.091,.083},{s*1.093f,2.031,.412,.068,.057},
        {s*1.129f,1.961,.489,.034,.034},{s*1.143f,1.908,.572,.003,.003}},Y};
    field(p,detail(p,26,17,11),detail(p,115,68,37),[&](float u,float v){
        float t=tau*u;
        float ring=12.75f*v+.113f*sinf(2.44f*v-2*t);
        float bump=(.0144f*sqrtf(sat(.5f-.5f*cosf(tau*ring))))*(1.f-v*v);
        return corn.surface(v,t,bump+.0032f*sinf(10*t+14*v)+.0013f*cosf(19.f*t+24*v));
    },[&](float u,float v,V q){
        float t=tau*u;
        float ring=12.75f*v+.113f*sinf(2.44f*v-2*t);
        float groove=powf(sat(.50f+.50f*cosf(tau*ring)),4.1f);
        float bevel=powf(sat(.50f-.50f*sinf(tau*ring)),1.96f);
        float arc=.54f+.28f*cosf(9.f*t+26.f*v)+.18f*sinf(17.f*t+35.f*v);
        Mat m=mix(sombra,plata,.303f+arc*.422f);
        m=mix(m,verdeazul,smooth(.434f,.674f,v));
        Mat ridge=mix(Mat(0x4195ad,.51,58),jade,smooth(.412f,.681f,v));
        return mix(m,ridge,sat(.019f+.124f*arc+.429f*bevel)).dim(.787f+.664f*arc-.763f*groove);
    },true);
}
void ear(Part& p,float s){
    // A folded, swept-back ear sits in front of each ram horn.
    auto surface=[s](float u,float v){
        float h=powf(sat(sinf(PI*u)),.651f);
        float x=.397f+.437f*u;
        float z=.362f+.134f*u+.031f*sinf(PI*u)+.197f*h*(v-.452f);
        float y=2.355f+.172f*sinf(PI*(.02f+.83f*u))+.058f*h*sqr(2.f*v-1.f)-.074f*smooth(.644f,1.f,u)+.028f*h*soft((v-.761f)*13.71f);
        return V{s*x,y,z};
    };
    field(p,detail(p,24,14,10),detail(p,20,13,7),surface,[](float u,float v,V){
        Mat a=mix(cielo,brasa,smooth(.428f,.731f,v+.029f*sinf(87.1f*u)));
        a=mix(a,mix(naranja,sol,.331f),smooth(.689f,.919f,v));
        float fold=.337f*soft((v-.549f)*6.36f)*(1.f-smooth(.283f,.872f,u));
        return mix(a,azul,smooth(.187f,.991f,u)*smooth(.919f,.761f,v)*.476f).dim(1.f-fold+.191f*sinf(39.f*u+12.f*v));
    },s<0);
    field(p,detail(p,24,14,10),detail(p,10,6,4),[&](float u,float v){
        V x=surface(u,v);
        return x-Y*(.094f*sinf(PI*u)*sinf(v*PI));
    },[](float u,float v,V){return mix(azul,pino,v);},s>0);
    vector<V> helix;
    for(int i=0;i<=16;i++)helix.push_back(surface(i/16.f,1.f));
    line(p,helix,.018f,.005f,mix(naranja,sol,.287f),21);
}
// The frontal plane of a jaguar is blunt. Broaden both whisker pads,
// bring the lower jaw straight beneath them and shorten the bridge.
// All secondary fibres, lids and laid-in paint use the same mapping.
V cranial(V q){
    float jaw=smooth(.076f,-.383f,q.z);
    float mask=smooth(1.751f,2.614f,q.y);
    float nasal=smooth(2.686f,3.112f,q.y);
    float mid=1.f-smooth(.179f,.441f,fabsf(q.x));
    float pad=soft((fabsf(q.x)-.311f)*8.f)*soft((q.z+.438f)*8.3f);
    float h=1.f-smooth(.461f,.91f,fabsf(q.x));
    q.x*=1.f+.164f*jaw*mask*h+.032f*mask*mid;
    q.y-=jaw*(.125f*nasal+.016f*mid*mask-.018f*pad*mask);
    q.z+=h*(.098f*jaw+.012f*(1.f-mid)*mask)*smooth(1.422f,2.619f,q.y);
    return q;
}
void shape(Part& p,U begin){
    for(U i=begin;i<p.v.size();++i){
        Vert& v=p.v[i];
        V n=unit(normunpack(v.norm)),q=v.p;
        V a=unit(cross(n,fabsf(n.z)>.834f?Y:Z)),b=cross(n,a);
        v.p=cranial(q);
        V x=cranial(q+.002f*a)-cranial(q-.002f*a);
        V y=cranial(q+.002f*b)-cranial(q-.002f*b);
        v.norm=normpack(unit(cross(x,y)));
    }
}
} // Felina
void felineEye(Part& p,float s){Felina::eye(p,s);}
void cabeza(Part& p){
    U j=p.v.size();
    using namespace Felina;
    field(p,detail(p,236,126,67),detail(p,137,70,36),headSurface,mask);
    // Seal the two small pole rings left by the skin loft.
    int k=detail(p,236,126,67);
    for(float v:{0.f,1.f}){
        Profile f=section(lerp(chin,top,v));
        V o{0.f,f.c,lerp(chin,top,v)};
        for(int j=0;j<k;j++){
            V a=headSurface(j/float(k),v),b=headSurface((j+1)/float(k),v);
            if(v==0)p.tri(o,a,b,mask(0,v,o));
            else p.tri(o,b,a,mask(0,v,o));
        }
    }
    forehead(p);
    for(float side:{-1.f,1.f}){
        felineEye(p,side);horn(p,side);ear(p,side);
    }
    nose(p);
    shape(p,j);
    whiskers(p);
    tag(p,j,20);
}
