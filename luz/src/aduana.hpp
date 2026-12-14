#pragma once
#include "cempasuchil.hpp"
#include "oficio.hpp"
namespace Estacion {
using namespace Oficio;
constexpr float arrivalZ=34.2f;
constexpr float gateY=-132.f;
const Mat basalt(0x775047,.0f,Stone),cantera(0xaf8260,.0f,Stone),sun(0xffcf78,3.1f,Opal),shadow(0x3c2931,.0f,Stone);
const V honey=rgb(0xffc062),goldLight=rgb(0xffdd94),blue=rgb(0x58deff);
void border(Part& p,V c,float w,float h,float band,float deep,Mat a){
    for(float k:{-1.f,1.f}){
        ashlar(p,c+X*k*(w-band)*.5f,{band,deep,h},.03f,a);
        ashlar(p,c+Z*k*(h-band)*.5f,{w-band*2+.025f,deep,band},.03f,a);
    }
}
// stepped frets and square spiral in relief
void meander(Part& p,V c,float r,float width,Mat a,int sign=1){
    auto pt=[&](float x,float y){return c+X*((x-.5f)*r*sign)+Z*((y-.5f)*r);};
    V q=pt(0,0);
    for(V x:{V(0,1),V(1,1),V(1,0),V(.367,0),V(.367,.63),V(.645,.63),V(.645,.36)}){
        V t=pt(x.x,x.y);V s=unit(t-q)*width*.47f;
        p.beam(q-s,t+s,width,width*.855f,a,Y);
        // the raised edges catch the light
        if(!p.lod)p.beam(q-Y*.43f*width,t-Y*.43f*width,width*.8f,width*.14f,a.dim(1.19f),Y);
        q=t;
    }
}
void mask(Part& p,V base,float r,bool king){
    Mat mat=king?cantera.dim(1.08f):cantera, shade=shadow.dim(.66f), rim=cantera.dim(1.12f);
    auto q=[&](float x,float z,float y){return base+V{x*r,-y*r,z*r};};
    auto stone=[&](float x,float z,float y,float w,float h,float d,Mat c){ashlar(p,q(x,z,y),V{w,d,h}*r,.042f*r,c);};
    auto line=[&](float x,float z,float a,float b,float w,Mat c,float depth=.798){
        V X=q(x,z,depth),Y=q(a,b,depth),pad=unit(Y-X)*w*r*.31f;
        p.beam(X-pad,Y+pad,w*r,.162f*r,c,::Y);
    };
    stone(0,1.2,.17,3.75,2.24,.86,mat.dim(.74));
    stone(0,2.24,.39,3.97,.27,.98,rim);stone(0,2.45,.24,4.12,.16,.96,mat);
    stone(0,.26,.3,2.42,1.86,.69,mat);
    stone(0,-.59,.47,2.51,.82,.46,mat);
    for(int s:{-1,1}){
        stone(s*.926f,1.17,.632,1.42,1.63,.18,shade);
        border(p,q(.925f*s,1.17,.738),1.6*r,1.657*r,.14*r,.28*r,rim);
        stone(s*.926,1.17,.742,.857,.88,.22,mat.dim(1.05));
        stone(s*.926,1.17,.88,.598,.577,.098,shade.dim(1.47));
        stone(s*.926,1.17,.94,.257,.24,.147,mat);
        line(.716f*s,.37f,.716f*s,.092f,.153f,mat);
        line(.716f*s,.092f,1.157f*s,-.254,.145f,mat);
        line(1.157f*s,-.254,1.157f*s,-.81f,.18f,mat);
        line(.12f*s,1.846,.12f*s,.34f,.11f,mat,.85);
        line(.12f*s,.34f,.439f*s,.06f,.124f,rim,.85);
        line(.439f*s,.06f,.439f*s,-.23f,.132f,rim,.85);
        stone(s*.12f,-.06,.846,.15,.26,.041,shade);
        stone(s*1.54f,.136,.348,.51,.43,.51,cantera.dim(.91));
    }
    stone(0,-.62,.78,1.71,.654,.17,shade);
    for(int j=-3;j<=3;j++)stone(j*.22f,-.62f,.87,.096,.591,.148,mat);
    stone(0,-.291,.872,1.81,.105,.23,rim);
    stone(0,-.96,.671,2.13,.17,.4,mat);
    if(king){
        for(int i=-1;i<=1;i++)stone(.293*i,-1.337,.49,.26,.65,.488,mat);
        p.tube(q(0,2.132,.76),q(0,2.132,1.01),.41*r,.375*r,bronze,12);
        p.tube(q(0,2.132,1.02),q(0,2.132,1.14),.305*r,.234*r,gilt,12);
    }
}
void skylight(Part& m,V o,float r,float ratio){
    int s=m.lod==0?48:24;
    float h=r*ratio;
    m.cyl(o+Z*(.29f*r),r*.964f,.58f*r,Mat(0x3aaafc,.72,Glass),s);
    for(int i=0;i<24;i++){
        V d=polar(i*PI/12,r*.982);
        m.beam(o+d,o+d+Z*(.55*r),.092f,iron);
        m.bulb(o+d*1.07f+Z*(.54*r),.067,rgb(0xffefcb),6.72f);
    }
    V c=o+Z*(.61*r);
    m.cyl(c-Z*.13f,r*1.078,.18f,iron,s);
    m.cyl(c-Z*.04f,r*1.08,.078f,gilt,s);
    int rings=12;
    for(int j=0;j<rings;j++){
        float u=j*PI/(rings*2),v=(j+1)*PI/(2*rings);
        auto at=[&](float a,float b){return c+polar(a,r*cosf(b))+Z*(h*sinf(b));};
        for(int i=0;i<s;i++){
            float a=tau*i/s,b=tau*(i+1)/s;
            V col=lerp(rgb(0x2764bc),rgb(0x5edbff),std::clamp(.21f+float(j)/rings*1.03f,0.f,1.f));
            Mat glass{col,(i%5==0?1.21f:.845f)*(.92f+.24f*cosf(2.f*a)),Glass};
            m.quad(at(a,u),at(b,u),at(b,v),at(a,v),glass);
            if(i%(s/24)==0)m.rod(at(a,u),at(a,v),.050,iron,6);
        }
        if(j==4||j==8||j==10)m.ring(c+Z*(h*sinf(u)),X*(r*cosf(u)),Y*(r*cosf(u)),.035f,bronze,s,4);
    }
    V top=c+Z*h;
    m.revolve(top,{{r*.32f,-.17f},{r*.24f,0},{r*.17f,.083f},{r*.17f,.17f},{.093,.42},{.026,.94}},blackIron,18);
    m.ball(top+Z*.64f,.117f,gilt);m.bulb(top+Z*.936f,.0621f,goldLight,6.f);
    m.lamp(c-Y*(r+.95f),blue*2.21f,7,2.03f);
}
void tower(Part& p,int id){
    bool main=id==0;
    int l=p.lod;
    float top=main?10.21:5.91;
    ashlar(p,{0,0,top*.5f},{3.77,4.34,top},.091,basalt);
    p.block({0,0,top*.5f},{3.77,4.34,top},basalt.c);
    for(float a:{0.f,PI}){
        Part t(p.lod);
        for(int side:{-1,1}){
            V foot{1.67f*side,-2.27f,0};
            ashlar(t,foot+Z*2.212f,{.47,.35,4.43},.041f,cantera.dim(.82));
            for(int i=0;i<6;i++){
                ashlar(t,foot+Z*(.358f+.714f*i)-Y*.19f,{.44,.15,.668},.031f,cantera.dim(.96f));
            }
            ashlar(t,{1.07f*side,-2.28f,1.44},{.4,.323,1.73},.053,cantera);
            ashlar(t,{.88f*side,-2.37f,2.20},{.84,.37,.34},.035,cantera);
            ashlar(t,{.61f*side,-2.37f,2.69},{.34,.392,.99},.04,cantera);
        }
        ashlar(t,{0,-2.24,1.36},{1.76,.24,1.51},.042,shadow);
        border(t,{0,-2.44f,1.36f},1.61,1.46,.159,.189,cantera);
        ashlar(t,{0,-2.456f,1.31f},{.807,.32,.761},.056,cantera.dim(.84));
        ashlar(t,{0,-2.561f,.32f},{3.86,.91,.64},.04,basalt);
        ashlar(t,{0,-2.561f,.662f},{3.99,.953,.156},.048,cantera);
        t.lamp({0,-3.09f,.957},honey*4.79f,6.36f,1.26f);
        if(main){
            for(int s=0;s<3;s++)ashlar(t,{0,-2.31f,3.01f+s*.89f},{3.87,.26,.865},.036,basalt.dim(1.23f));
            mask(t,{0,-2.18,6.42},1.47,true);
            t.lamp({0,-4.36,5.81},rgb(0xff9565)*1.78f,7.5f,2.8f);
        }else mask(t,{0,-2.16f,3.49f},.965,false);
        p.append(t,Pose({},a));
    }
    ashlar(p,Z*(top+.09f),{4.32,5.16,.31},.059,cantera);
    ashlar(p,Z*(top+.31f),{4.39,5.27,.166},.053,basalt);
    if(abs(id)<2)skylight(p,Z*(top+.46f),main?2.53f:2.023f,main?.918f:1.f);
}
void balustrade(Part& p,V a,V b,bool ornament){
    float h=1.01f;float step=.216f;
    int n=int(dist(a,b)/step);V v=(b-a)/n;
    p.beam(a+Z*.17f,b+Z*.17f,.113,iron);
    p.beam(a+Z*.8f,b+Z*.8f,.042,iron);
    p.beam(a+Z*h,b+Z*h,.107,darkWood);
    p.beam(a+Z*(h+.034f),b+Z*(h+.034f),.046,bronze);
    if(p.lod>1)return;
    for(int i=0;i<=n;i++){
        V s=a+v*i;
        p.rod(s+Z*.166f,s+Z*h,.023f,iron,5);
        if(i%8==0||i==n){
            p.cyl(s+Z*.529,.073,1.086f,iron,8);
            p.ball(s+Z*1.102f,.105f,bronze,8,4);
        }
        if(!p.lod&&ornament&&i<n){
            p.ring(s+v*.5f+Z*.48f,v*.48f,Z*.287,.012,bronze,10,4);
            p.ring(s+v*.5f+Z*.907f,v*.48f,Z*.095,.017,iron,8,4);
        }
    }
}
constexpr float stride=8.65f;
constexpr float span=4*stride;
void passage(Part& p,int j){
    int l=p.lod;
    float x=(j+.5f)*stride;
    bool entrance=j>=0;
    float w=stride-3.69f;
    ashlar(p,{x,0,4.59f},{w,3.9,1.93},.063,basalt);
    p.block({x,0,4.59f},{w,3.9,1.93},basalt.c);
    for(float s:{1.f,-1.f}){
        V c{x,1.967f*s,4.229f};
        V side= X*(-s);
        ashlar(p,c,{w,.23f,.945f},.041,cantera.dim(.753f));ashlar(p,c+Z*.554,{w,.33,.153f},.035,cantera);
        ashlar(p,c-Z*.53,{w,.32,.132f},.026,cantera);
        ashlar(p,c+Z*1.28,{w,.37,.213f},.027,cantera);
        for(int i=-3;i<=3;i++){
            V pos=c+side*(i*.683f)+Z*.909f+Y*(s*.166f);
            ashlar(p,pos,{.65,.16,.52},.023,basalt);
            if(l==0)meander(p,pos+Y*s*.139,.368,.076,cantera,i%2==0?1:-1);
        }
        V name=c+Y*(s*.119f);
        p.plane(name,side*(w-.25f),Z*.678f,Mat(0x553224,.055f,Stone));
        if(l<2)letras(p,name+Y*s*.023f,side,Z,(entrance==(s<0))?"RE-ENTRY":"SALIDA",w*.722f,.326f,Mat(0xffde93,1.73,Opal),true,0,false,.088);
        for(int i=0;i<26;i++){
            float shift=((i+.5f)/26-.5f)*(w-.214f);
            for(float k:{-.332f,.332f})p.bulb(name+X*shift+Z*k+Y*s*.085f,.019f,goldLight,2.77f);
        }
        p.lamp(name+Y*(s*.49f),honey*1.81f,5.8f,1.32);
    }
    V c{x,0,0};
    for(int s:{-1,1}){
        V col=c+X*(s*(w*.5f-.19f));
        p.cyl(col+Z*1.838f,.113f,3.66f,blackIron,10);
        p.cyl(col+Z*.28f,.208f,.548f,bronze);
        p.cyl(col+Z*3.41f,.211,.27f,bronze);
        V start=col-Y*2.f,end=col-Y*(entrance?14.15f:6.51f);
        if(entrance){
            balustrade(p,start,end,true);
            balustrade(p,end,end-X*s*1.03f,false);
            balustrade(p,col+Y*2,col+Y*6,false);
        }else if(j>-3)balustrade(p,start,end,false);
    }
    if(j<=-3){
        for(int i=0;i<=24;i++){
            float q=(i/24.f-.5f)*(w-.23f);V o=c+X*q;
            p.rod(o,o+Z*3.57f,.024f,blackIron,4);
            if(l==0&&i%2)p.ring(o+Z*2.047f,X*.194f,Z*.708f,.032f,bronze,12,4);
        }
        for(float z:{.1f,1.24f,2.73f,3.51f})p.beam(c-X*(w*.5f)+Z*z,c+X*(w*.5f)+Z*z,.081f,iron);
    }else{
        V b=c+X*1.42f-Y*.6f;
        p.box(b+Z*.54f,{1.37,1.58,1.08},wood);
        for(float height:{.16f,.88f,1.06f})p.box(b+Z*height,{1.43,1.64,.064},bronze);
        p.box(b+Z*1.79f,{1.15,.47,1.05},bronze);
        p.box(b+Z*1.79f-Y*.25f,{1.04,.065,.91},iron);
        p.plane(b+Z*1.79f-Y*.29f,X*.961f,Z*.838f,Mat(0x0d654b,.34f,Glass));
        p.rod(b-Y*.31f+Z*1.78f-X*.32f,b-Y*.31f+Z*1.53f-X*.12f,.033f,Mat(0x94ffad,1.28),6);
        p.rod(b-Y*.31f+Z*1.53f-X*.12f,b-Y*.31f+Z*2.11f+X*.28f,.033f,Mat(0x94ffad,1.28),6);
        for(int s:{-1,1})p.cyl(b+Z*1.211+X*.45f*s,.046,.41f,iron);
        p.cyl(b+Z*2.386,.161,.15f,Mat(0x89ffc7,2.7,Glass));
        p.bulb(b+Z*2.474f,.141,rgb(0x62ff9f),2.54f);
        p.lamp(b+Z*2.489f-Y*.37f,rgb(0x27ffa1)*1.62f,3.6f,.88f);
    }
    p.lamp(c+Z*2.87f,goldLight*3.91f,6.31f,1.46f);
    p.cyl(c+Z*3.46f,.298f,.107f,Mat(0xffbf71,3.1f,Glass));
}
void facade(Part& m) {
    for(int i=-4;i<=4;i++){
        Part a(m.lod);tower(a,i);m.append(a,Pose({stride*i,0}));
    }
    for(int i=-4;i<4;i++)passage(m,i);
    for(float s:{-1.f,1.f}){
        for(int k=0;k<6;k++){
            float h=8.79f-k*1.35f;float x=(span+2.92f+k*1.93f)*s;
            ashlar(m,{x,0,h*.5f},{1.96f,3.54f,h},.059f,basalt);
            for(int j=0;j<int(h/1.61f);j++){
                V c{x,-1.91f,.826f+j*1.64f};
                ashlar(m,c,{1.82,.32,1.578},.051,cantera.dim(.85));
                meander(m,c-Y*.208f,1.137f,.219f,cantera.dim(1.21f),int(s));
            }
        }
        V pt{(span+4.2f)*s,-3.3f,1.32f};
        m.lamp(pt,goldLight*4.17f,11.71f,3.1f);
    }
    V sign{0,-2.96f,11.42f};
    for(float s:{-1.f,1.f}){
        for(int j=0;j<3;j++){
            float x=(2.52f+1.47f*j)*s;
            V pole{x,-2.81f,5.64f};
            m.beam(pole,pole+Z*(9.3f-.64f*j),.063f,blackIron);
            m.rod(pole+Z*(9.3f-.64f*j),pole+Y*4.56f,.031f,iron);
        }
    }
    m.path([&](float u){return sign+X*(14.57f*(u-.5f))+Y*.14f+Z*(1.89f*(1-sq(2*u-1)));},36,.046f,iron,6);
    letras(m,sign,X,Z,"BIENVENIDOS",14.31f,1.56f,Mat(0xff1974,1.47f,Glass),true,1.89,true,.128f);
    for(int k=-2;k<=2;k++)m.lamp(sign+X*(k*2.81f)-Y*.351f+Z*.76f,rgb(0xfc1875)*2.17f,8.1f,2.12f);
}
} // Estacion
namespace Estacion {
void brazier(Part& m,V o,float r,U seed) {
    Rng g(seed);
    for(int j=0;j<4;j++){
        float x=(1.69f-.197f*j);
        ashlar(m,o+Z*((j+.5f)*.284f*r),V{x,x,.295f}*r,.053f,cantera.dim(j%2==0?.87:1));
        if(!m.lod)for(int k=0;k<4;k++){
            V d=polar(k*PI/2.f);V a=cross(Z,d);
            for(float s:{-1.f,1.f})m.prism(o+(Z*((j+.5f)*.284f)+d*(x*.5f)+a*(s*.241f))*r,d*.07f*r,a*.178f*r,Z*.145f*r,basalt);
        }
    }
    V c=o+Z*(1.38*r);
    m.revolve(c,{{.227f*r,-.356f*r},{.661f*r,-.23f*r},{.826f*r,-.078f*r},{.854f*r,0},{.855f*r,.053f*r},{.767f*r,.067f*r},{.615f*r,-.166f*r}},bronze,28);
    m.ring(c+Z*.024f,X*(.849f*r),Y*(.849f*r),.039,gilt,30,6);
    m.cyl(c,.799f*r,.039f,Mat(0xff8127,3,Opal),22);
    for(int i=0;i<57;i++){
        V v=c+g.around(r*.68f);
        float h=g(.174f,.575f)*r;
        m.tube(v,v+Z*h+g.around(.084f),.141f*r,.001f,Mat(g.pick({0xff8116u,0xffb91fu,0xffdc53u,0xff7121u}),g(1.86f,4.28f),24),6,false);
        m.bulb(v+Z*h*.348f,.134f*r,honey,1.69f,1);
        if(i%2==0)m.bulb(v+Z*g(.2f,1.05f),g(.009f,.027f),goldLight,g(1.2f,6.8f),4);
    }
    m.lamp(c+Z*.291f,honey*6.87f,7.95*r,1.52*r);
}
void pavement(Part& m,V origin,float w,float len,Mat mat,float dx=.84f,float dy=.716f,U seed=23114){
    Rng g(seed);
    m.box(origin-Z*.124f,{w,len,.159},mat.dim(.33f));
    int nx=int(w/dx+.5f),ny=int(len/dy+.5f);
    dx=w/nx;dy=len/ny;
    if(m.lod>0){m.box(origin-Z*.073f,{w,len,.143},mat);return;}
    for(int i=0;i<ny;i++)for(int j=0;j<nx+(i%2);j++){
        float xl=max(0.f,j-(i%2)*.5f)*dx,xr=min(float(nx),j+1-(i%2)*.5f)*dx;
        V p=origin+V{(xl+xr)*.5f-w*.5f,dy*(i+.5f)-len*.5f,-.048f+g.s(.0045f)};
        V dims{xr-xl-.008f,dy-.008f,.096f};
        Mat tile=mat.dim(g(.827,1.19f)).tint(white+g.in(.077f));
        V a=X*(dims.x*.5f),b=Y*(dims.y*.5f),c=p+Z*.05f;
        float r=g(.012f,.029f);V ax=a-X*r,by=b-Y*r;
        m.plane(c,ax*2,by*2,tile);
        for(float s:{-1.f,1.f}){
            m.quad(c+ax*s-by,c+ax*s+by,c+a*s+b-Z*.028f,c+a*s-b-Z*.028f,tile.dim(.827f),unit(X*s+Z));
            m.quad(c+by*s-ax,c+by*s+ax,c+b*s+a-Z*.028f,c+b*s-a-Z*.028f,tile.dim(.812f),unit(Y*s+Z));
        }
    }
}
void forecourt(Part& m){
    int l=m.lod;
    V o{0,-134,arrivalZ};
    Mat mat(0x967680,0,Cobble);
    pavement(m,o,100,54,mat,1.19,.89);
    m.block(o-Z*.63,{100,54,1.26},mat.c);
    Rng g(541);
    for(int k=0;k<9;k++){
        V dims{100.9f+k*4.83f,54.54f+k*4.896f,5.84f};
        V a=o-Z*(k*5.814f+3.136f);
        m.box(a,dims,Mat(k%2?0x614458:0x654755,0,Stone));
        m.box(a+Z*2.55f,dims.xy()+V{.34f,.26f,.32f},cantera.dim(.72f));
        m.box(a+Z*2.91f,dims.xy()+V{.48f,.57f,.18f},shadow);
        if(l<2)for(float s:{-1.f,1.f}){
            V n=a+Y*(s*dims.y*.5f)+Z*2.98f;
            V v=a+X*(s*dims.x*.5f)+Z*2.98f;
            bulbs(m,n-X*dims.x*.5f,n+X*dims.x*.5f,.63f,.11f,goldLight,7.4f);
            bulbs(m,v-Y*dims.y*.5f,v+Y*dims.y*.5f,.63f,.11f,goldLight,7.4f);
            for(int j=-9;j<=9;j++){
                V c=n+X*(j*dims.x*.05f)-Z*2.78f;
                m.box(c,{4.36,.242f,2.48f},basalt.dim(.82f));
                if(!l){
                    for(float t:{-1.f,1.f})meander(m,c+X*t*1.06f+Y*s*.19f,1.35f,.26f,cantera.dim(.65),int(t));
                    if(j%4==0)m.lamp(c+Y*s*1.81f-Z*1.89f,honey*1.54f,9.4f,2.26f);
                }
            }
        }
    }
    for(int s:{-1,1}){
        V corner{49.91f*s,-160.91f,arrivalZ};
        V lip{9.7f*s,-160.91f,arrivalZ};
        m.beam(lip,corner,.29f,.29f,bronze);
        m.beam(corner,corner+Y*53.8f,.29f,.29f,bronze);
        bulbs(m,lip+Z*.18f,corner+Z*.18f,.65,.099f,goldLight,7,0,false,1);
        bulbs(m,corner+Z*.18f,corner+Y*53.8f+Z*.18f,.65,.10f,goldLight,7,0,false,1);
        brazier(m,{10.79f*s,-159.32f,arrivalZ},1.18f,53+s);
        brazier(m,{46.93f*s,-158.74f,arrivalZ},1.07f,663+s);
        for(float x:{11.21f,20.84f,30.32f,39.01f}){
            if(s<0&&x<12)continue;
            streetLamp(m,{x*s,-143.92f,arrivalZ},4.47f,1.04f,true,rgb(0xffd68b));
            streetLamp(m,{x*s,-120.28f,arrivalZ},4.37f,1.06f,true,rgb(0xffdfac));
        }
        for(float x:{16.f,24.f,33.f,41.f}){
            m.lamp({s*x,-153.f,arrivalZ+5.1f},rgb(0xa6b3ff)*1.54f,13.4f,4.22f);
        }
        for(float x:{9.3f,25.4f,44.f})m.lamp({s*x,-138.8f,arrivalZ+7.4f},rgb(0xffcf89)*1.89f,18.04f,4.62f);
        m.lamp({29.f*s,-118,arrivalZ+8.8f},rgb(0x7bcfff)*1.69f,24.68f,7.6f);
    }
    if(l<2){
        float ybase=-161.14f;
        int k=l?6590:41750;
        for(int i=0;i<k;i++){
            float u=g.f(),x=g.s(9.14f+u*6.1f),angle=g(0,tau);
            float edge=7.7f+1.56f*sinf(x*.761f)+1.41f*cosf(x*1.66f)+g.s(.66f);
            float y=u<.7f?sq(u/.7f)*edge:g(3,22.f);
            float h=sat(1.f-y/(edge*.55f))*.139f*(1.f-smooth(8.9f,10.f,fabsf(x)));
            if(y>edge){float xx=x+sin(y*.59f)*2.43f;
                if(xx<0&&g.yes(.88f))continue;
                if(fabsf(fract((xx+1.76f)/stride)-.51f)>.31f&&g.yes(.71f))continue;}
            V c{x,ybase+y,arrivalZ+h+g(.009,.034)};
            V a=polar(angle,g(.057,.114));V b=cross(Z,a)*g(.52,.87);
            petal(m,c,b,a,Z*.014f,Mat(g.pick(petals),.079f+.62f*sat(1-y/8.f),10),false);
        }
        for(int j=0;j<6;j++){
            V c{g.s(5.5f),-160.5f+g(0,2.9f),arrivalZ+.23f};m.lamp(c,rgb(0xff670e)*1.29f,5.4f,1.73f);
        }
    }
    // A pair of directions on an enameled post
    V s{.14,-145.81f,arrivalZ};
    m.cyl(s+Z*1.86f,.094f,3.77f,iron);m.cyl(s+Z*.43f,.211f,.86f,blackIron);
    m.cyl(s+Z*.075f,.36f,.144f,iron);
    ashlar(m,s+Z*3.51f,{1.21,.169,1.49},.05,bronze);
    ashlar(m,s-Y*.104f+Z*3.51f,{1.043,.08,1.32},.029,Mat(0x205455,0,Metal));
    m.ring(s+Z*3.51f-Y*.159f,.36f*X,.36f*Z,.036f,gilt,19);
    m.ball(s+Z*3.57f-Y*.16f,{.221,.06,.221},shell);
    m.box(s+Z*3.385f-Y*.16f,{.219,.074f,.163},shell);
    for(float k:{-1.f,1.f}){
        m.ball(s+Z*3.571f-Y*.217f+X*(k*.094f),.054f,blackIron);
        V center=s+Z*(2.35f+.174f*k)+X*.19f*k;
        m.box(center,{1.41,.106,.282f},wood);
        m.tri(center+V{.7f*k,-.053f,.267f},center+V{.969f*k,-.053f,0},center+V{.7f*k,-.053f,-.267f},wood);
        if(!l)letras(m,center-Y*.069f,X,Z,k>0?"ENTRADA":"SALIDA",1.14f,.157f,shell,false);
    }
    m.lamp(s+Z*3.92f-Y*1.83f,goldLight*.91f,4.96f,1.8f);
}
struct Interchange{
    World& w;Barrio& town;
    Interchange(World& a,Barrio& b):w(a),town(b){}
    void design(){
        auto a=w.model("Aduana • Bienvenidos",3,[&](Part& m,int){facade(m);});a->gates={.232f,.059f,.018f};
        a->add(Pose({0,gateY,arrivalZ}));
        auto b=w.model("Plaza de los viajeros",3,[&](Part& m,int){forecourt(m);});b->gates={.236f,.088f,.033f};b->add({});
        w.glow({0,gateY-5,arrivalZ+12.2},rgb(0xdf397d)*2.73f,23.f);
        for(int s:{-1,1}){
            w.glow({s*21.f,gateY-4.f,arrivalZ+4.17f},rgb(0xffb85f)*1.66f,31.f);
            w.glow({s*8.f,gateY,arrivalZ+9.3f},rgb(0x529dff)*1.77f,21.1f);
        }
    }
};
} // namespace Estacion
