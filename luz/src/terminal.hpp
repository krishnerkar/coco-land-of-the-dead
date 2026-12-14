#pragma once
#include "folk.hpp"
namespace Termino {
using namespace Estacion;
using namespace Gente;
using Oficio::ashlar;
using Oficio::letras;
constexpr float lengthHall=102,levelH=4.76f,halfHall=19.1f;
constexpr V floorO{0,-94,34.2f};
constexpr float spring=19.36f;
const Mat truss(0x2b2431,.0f,Metal),redIron(0x432730,.004f,Metal),copper(0x835046,0,Gold),jade(0x29615f,.0f,Metal),brick(0x542339,.0f,Brick),enamel(0x15263b,.022f,Metal);
const Mat lead(0x211f35,.0f,Metal);
const V lantern=rgb(0xff9052),cool=rgb(0x7abff9),pink=rgb(0xf54993);
void filigree(Part& p,V center,V x,V y,float r,Mat metal,int direction=1){
    p.path([&](float q){
        float f=.26+q*1.29;
        return center+(x*cosf2(f)*direction+y*sinf2(f))*(1.f-.93f*q);
    },p.lod==0?28:12,r,metal,5);
}
// Negative space within the wrought iron forms a calavera.
void lace(Part& m,V o,V axis,float width,float h,Mat a){
    V x=axis*width,y=Z*h;
    auto at=[&](float u,float v){return o+x*u+y*v;};
    auto line=[&](float u,float v,float t,float s,float r){m.rod(at(u,v),at(t,s),r,a,5);};
    auto ellipse=[&](float u,float v,float r,float s,float weight,float a0=0,float a1=tau){
        m.ring(at(u,v),x*r,y*s,weight,a,m.lod?12:23,5,a0,a1);
    };
    line(-.5,0,.5,0,.025);line(.502,0,.502,.974,.028);line(-.5,.02,-.5,.97,.028);
    ellipse(0,.793,.46,.173,.023,.0f,PI);
    ellipse(0,.606,.35,.324,.019,-.673,PI+.673);
    for(int side:{-1,1}){
        ellipse(.142f*side,.616f,.086f,.105f,.018);
        if(m.lod==0){
            for(int j=0;j<9;j++){
                float phi=j*tau/9.f;
                V c=at(side*.142f+.108f*cosf(phi),.616f+.132f*sinf(phi));
                m.ring(c,x*.034f,y*.041f,.0105f,a,8,4);
            }
            filigree(m,at(side*.354,.227),x*.132,y*.148,.016,a,side);
            filigree(m,at(side*.407,.703),x*.075,y*.132,.016,a,-side);
            filigree(m,at(side*.073,.81),x*.048,y*.063,.014,a,side);
            line(side*.17,.39,side*.17,.14,.016);
            for(int j=0;j<3;j++)ellipse(side*(.033+.062*j),.257,.03,.083,.012);
        }
        line(0,.569,side*.051,.466,.014);line(side*.051,.466,0,.482,.014);
    }
    ellipse(0,.34f,.189,.224,.019,PI,2*PI);
}
void ironPanel(Part& m){
    lace(m,{},X,1.14f,.973f,truss);
    m.beam({-.584,0,1.02},{.584,0,1.02},.083,darkWood);
    m.beam({-.587,0,.009},{.587,0,.009},.063,bronze);
}
void dial(Part& m,V o,V x,V front,float r){
    auto at=[&](float a,float d,float z){return o+(x*sinf(a)+Z*cosf(a))*(r*d)+front*(r*z);};
    auto cylinder=[&](float depth1,float depth2,float radius,Mat c){m.tube(o+front*(r*depth1),o+front*(r*depth2),r*radius,r*radius,c,m.lod?24:56);};
    cylinder(-.24,.011,1.09,truss);cylinder(0,.064,1.012,copper);
    cylinder(.065,.085,.893,Mat(0xff8c33,.291,Glass));cylinder(.085,.123,.635,redIron);
    cylinder(.124,.135,.589,Mat(0xeb5730,.42,Glass));cylinder(.138,.14,.41,Mat(0x9e3c45,.39,Gold));
    for(float d:{.386f,.574f,.676f,.921f,1.045f})m.ring(o+front*(r*.149f),x*(r*d),Z*(r*d),r*.024f,d>.7f?bronze:gilt,44,6);
    for(int j=0;j<60;j++){
        float t=j*tau/60;
        if(!m.lod||j%5==0)m.rod(at(t,j%5==0?.713f:.823f,.11f),at(t,.88f,.11f),r*(j%5==0?.032f:.0095f),ink,5);
        if(j%5==0){
            m.ball(at(t,.795,.143),.029*r,sun,6,4);
            m.rod(at(t,.26,.144),at(t,.56,.144),.018*r,bronze,5);
        }
        if(j%2==0)m.bulb(at(t,1.017,.114),.039*r,lantern,1.12f);
    }
    for(int j=0;j<2;j++){
        float a=j?.872f:-.816f;
        m.rod(at(a,-.14,.222),at(a,j?.765f:.576f,.222),r*.041f,blackIron,8);
        m.rod(at(a,.09,.266),at(a,j?.712f:.478f,.266),r*.008f,shell,6);
    }
    m.ball(o+front*(.262f*r),.088f*r,gilt,9,6);
    V plaque=o-Z*1.238f*r;
    m.prism(plaque,x*(r*1.164f),Z*(.315f*r),front*.098f,gilt);
    m.prism(plaque+front*.056f,x*(r*1.11f),Z*(.274f*r),front*.032f,redIron);
    for(float s:{-1.f,1.f})m.rod(plaque+x*(s*.381f*r),plaque+x*(s*.381f*r)+Z*.37f,.038f,bronze);
    letras(m,plaque+front*.082f,x,Z,"CENTRAL",.955f*r,.158f*r,Mat(0xffca77,.718,Glass),true,0,false,.083f);
    if(!m.lod)for(int i=0;i<12;i++){
        V v=at(i*PI/6,.435f,.143f);
        float a=i*PI/6;
        V d=x*sinf(a)+Z*cosf(a);
        V e=cross(front,d);
        m.ring(v,d*.134f*r,e*.059f*r,.012f,bronze,12,5);
    }
    m.lamp(o+front*1.37f,rgb(0xff7432)*.56f,6.16f,1.58f);
}
void floralWindow(Part& m,V c,V x,V front,float r,bool pane){
    auto at=[&](float u,float a){return c+(cosf(a)*x+Z*sinf(a))*(u*r);};
    auto sideMat=[&](float a){return Mat(lerp(rgb(0xe2639a),rgb(0x507fd7),.5f+.46f*sinf(a*7.)),.247,Glass);};
    if(pane){
        for(int i=0;i<36;i++){
            float a=i*tau/36,b=(i+1)*tau/36;
            m.tri(c,at(.43,a),at(.43,b),Mat(0xdb4470,.35,Glass));
            m.quad(at(.43,a),at(.429,b),at(.79,b),at(.79,a),sideMat(a));
            m.quad(at(.79,a),at(.79,b),at(1,b),at(1,a),Mat(0x89b5ee,.33,Glass));
        }
        return;
    }
    for(float u:{.195f,.37f,.46f,.747f,.84f,.983f,1.f})m.ring(c,x*(u*r),Z*(u*r),r*(u>.978f?.022f:.009f),u>.9f?truss:lead,64,5);
    for(int j=0;j<12;j++){
        float a=j*tau/12;
        V v=x*cosf(a)+Z*sinf(a),side=cross(front,v);
        m.ring(c+v*(.556f*r),v*(.342f*r),side*(.108f*r),.0088f*r,lead,24,5);
        m.rod(at(.14f,a),at(1,a),.012f*r,lead,6);
        m.rod(at(.845f,a+.2617f),at(1,a+.2617f),.016f*r,lead,6);
        m.ring(at(.819f,a+.2617f),x*(.077f*r),Z*(.077f*r),.0091f*r,bronze,15,4);
        m.ball(at(.912f,a+.2617f)+front*.05f,r*.0219f,Mat(0xffb280,1.21,Glass),8,5);
    }
}
V roofpoint(float a,float y){return {halfHall*cosf(a),y,spring+10.9f*sinf(a)};}
void vault(Part& m,bool glazing){
    int l=m.lod;int n=l<2?46:30;float len=lengthHall;
    if(glazing)m.glass=true;
    for(int j=0;j<n;j++){
        float a=PI*j/n,b=PI*(j+1)/n;
        V A=roofpoint(a,0),B=roofpoint(b,0);
        if(glazing){
            Mat pane(j%7==0?0x47658b:0x6181bf,j%4?.138f:.16f,Glass);
            for(int k=0;k<17;k++){
                V u=Y*(k*6.f);
                m.quad(u+A,u+B,u+B+Y*6,u+A+Y*6,pane);
            }
        }else {
            float r=(j%6==0?.119f:.052f);
            m.rod(A,A+Y*len,r,truss,5);
            for(int k=0;k<=(l?34:51);k++){
                V u=Y*(len*k/(l?34.f:51.f));
                m.rod(A+u,B+u,.062,lead,5);
            }
        }
    }
    if(!glazing){
        for(int i=0;i<=17;i++){
            float y=i*6.f;V last1,last2;
            int seg=l<2?39:22;
            for(int j=0;j<=seg;j++){
                float a=PI*j/seg;
                V q=roofpoint(a,y);V t=q-V{cosf(a)*.497f,0,sinf(a)*.714f};
                if(j>0){
                    m.beam(last1,q,.181f,.292f,truss,Y);m.beam(last2,t,.142f,.149f,truss,Y);
                    if(l<2){
                        m.rod(j%2?last1:last2,j%2?t:q,.044f,iron,4);
                        m.rod(q,t,.039,redIron,4);
                    }
                    if(i%3==0&&j%2==0)m.bulb(t-Z*.104f,.057,goldLight,3.9f);
                }
                last1=q;last2=t;
            }
            if(i%3==0){
                V a{-18.89f,y,spring+1.2f},b{18.89f,y,spring+1.2f};
                m.beam(a,b,.207f,.267f,iron);m.beam(a+Z*.814f,b+Z*.814f,.127f,.156f,redIron);
                for(int j=0;j<32;j++){
                    V v=lerp(a,b,j/32.f),u=lerp(a,b,(j+1)/32.f);
                    m.beam(v,u+Z*.829f,.078,truss);m.beam(u,v+Z*.829f,.069,truss);
                }
                bulbs(m,a-Z*.19f,b-Z*.19f,.672f,.071f,lantern,5.71);
                m.rod(a+X*9.f+Z*.8f,roofpoint(PI*.667f,y),.066f,redIron);
                m.rod(b-X*9.f+Z*.8f,roofpoint(PI*.333f,y),.066f,redIron);
            }
        }
    }
    for(int end:{0,1}){
        V front=end?Y:-Y;V axis=end?-X:X;
        float y=end?len:0;
        V face=Y*y;
        if(!glazing){
            for(int s:{-1,1}){
                float x=s*8.f;
                m.box({x,y,9.f},{.72,.84,18.f},redIron);
                m.box({x,y,4.f},{.86,1.11,8.f},truss);
                for(int i=1;i<=4;i++)m.box({x,y,i*4.5f},{1.21,1.34,.251},bronze);
                for(int k=0;k<4;k++){
                    float d=s*(9.7f+k*2.65f);
                    m.beam({d,y,0},{d,y,spring},.307,.389,truss);
                    for(int j=0;j<3;j++){
                        float h=6.1f*j+3.91f;
                        Wall wall(m,{d-s*1.272f,y,h},0.f);
                        wall.arc(0,0,.26,1.213f,1.518f,.174f,redIron,12,!l);
                        wall.box(0,-.51,0,.056,3.964,.152,lead);
                    }
                }
            }
            m.ring({0,y,17.52},X*8.f,Z*8.f,.489,truss,48,6,0,PI);
            m.ring({0,y,17.52},X*7.4f,Z*7.42f,.152,bronze,48,6,0,PI);
            for(float x=-18.45f;x<18.6f;x+=1.12f){
                V c{x,y,end?5.6f:6.9f};
                float h=spring+10.86f*sqrtf(1.f-sq(x/halfHall));
                float lo=c.z;
                if(fabsf(x)<6.71f){
                    float dy=sqrtf(sq(6.76f)-sq(x));
                    m.beam(c,{x,y,17.44f-dy},.066f,truss);
                    lo=17.44f+dy;
                }
                m.beam({x,y,lo},{x,y,h},.056f,truss);
            }
            for(int j=0;j<17;j++){
                float z=7.12f+1.3625f*j;
                float x=z>spring?halfHall*sqrtf(max(0.f,1.f-sq((z-spring)/10.9f))):halfHall;
                float off=fabsf(z-17.44f)<6.72?sqrtf(max(0.f,sq(6.71f)-sq(z-17.44f))):0.f;
                for(float s:{-1.f,1.f})m.beam({s*off,y,z},{s*x,y,z},j%5==0?.141f:.061f,truss);
            }
            for(int side:{-1,1}){
                V b=face+axis*(side*20.93f)+front*.149f;
                Wall panel(m,b,end?PI:0.f);
                for(int j=0;j<4;j++){
                    float z=j*levelH;
                    for(int k:{-1,1})panel.box(1.654f*k,z+2.32f,.14f,.412f,4.81f,.504f,truss);
                    panel.box(0,z+.125f,.181f,4.02f,.362f,.456f,redIron);
                    panel.pane(0,z+.724f,.09f,2.21f,1.82f,1.05f,Mat(j<2?0xe8823b:0x7a6dce,.41f,Glass));
                    panel.frame(0,z+.724f,.155f,2.21f,1.82f,1.05f,truss,.126f);
                    panel.arc(0,z+2.55f,.154f,1.208f,1.19f,.132f,copper,9,!l);
                    for(int bar=-1;bar<2;bar++)panel.box(.53f*bar,z+2.02f,.219f,.054f,2.54f,.09f,bronze);
                    panel.box(0,z+2.49f,.196f,2.29f,.157f,.131f,truss);
                    if(l==0)lace(m,panel.at(0,z+.458f,.67f),axis,2.76f,.989f,truss);
                    panel.box(0,z+.42f,.41f,3.207f,.189f,.779f,copper);
                    bulbs(m,panel.at(-1.56f,z+.229f,.479f),panel.at(1.56f,z+.229f,.479f),.33f,.052f,lantern,2.91f);
                    m.lamp(panel.at(0,z+2.27f,.934f),j<2?lantern:cool,4.73f,1.56f);
                }
                m.box(b+Z*19.37f,{4.52f,1.442f,.57f},truss);
                m.box(b+Z*19.73f,{4.65f,1.312f,.17f},bronze);
            }
            m.box({0,y,6.55},{39.8f,1.172f,.68f},truss);
            m.box({0,y,7.01},{39.83f,1.21f,.168f},copper);
            if(!end){
                V p=face+front*.922f+Z*8.53f;
                m.box(p,{22.9f,.36f,3.09f},jade.dim(.28f));m.box(p+front*.19f,{22.f,.19f,2.58f},enamel);
                letras(m,p+front*.33f,axis,Z,"ESTACIoN CENTRAL",20.41f,1.437f,Mat(0xffcf87,1.96f,Glass),true,.116,false,.081f);
                for(float z:{-1.39f,1.37f})bulbs(m,p+front*.401-X*11.35f+Z*z,p+front*.401+X*11.35f+Z*z,.32,.059,pink,6);
                for(int j=-2;j<=2;j++)m.lamp(p+axis*(j*4.476f)+front*.82f,pink*1.61f,8.41,2.1);
            }
        }else{
            for(int j=0;j<24;j++){
                float x0=(j/12.f-1)*halfHall,x1=((j+1)/12.f-1)*halfHall;
                auto top=[&](float x){return V{x,y,spring+10.9f*sqrtf(max(0.f,1-sq(x/halfHall)))};};
                m.quad({x0,y,6.85},{x1,y,6.85},top(x1),top(x0),Mat(j%4==1?0x806aba:0x545194,.21,Glass));
            }
        }
        floralWindow(m,{0,y-(end?.38f:-.38f),17.44f},X,-front,6.64f,glazing);
    }
}
void colonnade(Part& m,int style){
    int l=m.lod;Rng g(381+style*7521);
    // A six-metre bay. Visitors see the -Y face.
    m.box({0,1.94,9.8},{6.f,3.81f,19.6f},brick.dim(g(.78,1.28)));
    m.block({0,1.9,9.8},{6,3.8,19.6},brick.c);
    m.box({0,1.72,19.71},{6.07,4.62,.456},truss);
    m.box({0,1.72,19.94},{6.16,4.76,.154},redIron);
    Wall f(m,{});
    for(int j=0;j<4;j++){
        float z=j*levelH;bool upper=j==3;
        for(float x:{-1.46f,1.46f}){
            bool shop=!upper&&(j==0||g.yes(.614));
            bool lit=g.yes(.77f);
            float h=shop?2.57f:1.81f;
            float b=z+(shop?.075f:.776f);
            float r=shop?.98f:1.084f;
            V color=rgb(upper?g.pick({0x226db1u,0x70499eu,0x506e9eu,0x9a548fu}):g.pick({0xe98233u,0xf49242u,0xef6428u,0xff9326u,0xffb563u}));
            Mat mat(color,lit?(upper?.092f:g(.031f,.176f)/(1.f+j*.413f)):.017f,Glass);
            if(l<2){
                f.pane(x,b,.072f,r*1.92f,h,r,mat);
                f.frame(x,b,.119f,r*1.93f,h,r,j==3?iron:darkWood,.139f);
                f.arc(x,b+h,.207f,r+ .137f,r+.14f,.118f,upper?truss:cantera.dim(.66f),10,!l);
                f.box(x,b+h,.21f,r*2,.147,.128,iron);
                f.box(x,b+h*.5f,.196,.081f,h,.153,darkWood);
                if(!l){
                    for(float t:{.283f,.52f,.74f})f.box(x,b+h*t,.16f,1.92f*r,.052,.102f,bronze.dim(.45f));
                    for(int j=0;j<5;j++){
                        float a=PI*j/5;
                        V pt=f.at(x,b+h,.191);
                        m.rod(pt,pt+(X*cosf(a)+Z*sinf(a))*r,.027f,darkWood,5);
                    }
                    if(shop){
                        for(float s:{-1.f,1.f}){
                            float u=x+s*r*.496f;
                            f.box(u,z+.434f,.198f,r*.811f,.747f,.17f,wood.dim(.66));
                            f.box(u,z+.442f,.291f,r*.57f,.52f,.064f,redIron);
                            f.box(u,z+1.68f,.134f,.042f,1.67f,.073f,wood);
                            m.ball(f.at(x+s*.091f,z+1.13f,.26f),.062f,gilt,7,4);
                        }
                    }
                }
            }else f.plane(x,b+h*.57f,.164,r*2,h+r,mat);
            if(lit&&!upper){
                if(j==0)m.lamp(f.at(x,z+1.69f,1.18f),color*.835f,5.94f,1.49f);
                else m.lamp(f.at(x,z+1.76f,.84),color*.42f,4.61f,1.14f);
            }
        }
        if(j>0){
            f.box(0,z-.186,1.228f,6.02,.372f,2.83f,redIron);
            f.box(0,z-.348,2.61f,6.02,.188,.23f,bronze);
            f.box(0,z-.047,2.63,6.02,.148,.22f,wood);
            f.box(0,z-.37,1.23,6.02,.171,2.88,darkWood);
            if(l<2){
                rail(m,f.at(-3,z,2.573f),f.at(3,z,2.573f),1.036,truss,!l);
                m.rod(f.at(-3,z+1.067f,2.573f),f.at(3,z+1.067f,2.573f),.041f,copper);
                for(float x:{-2.76f,0.f,2.76f}){
                    m.beam(f.at(x,z-.413f,.11f),f.at(x,z-.413f,2.64f),.129,truss);
                    m.beam(f.at(x,z-1.26f,.12f),f.at(x,z-.486f,1.14f),.097f,iron);
                }
            }
        }
        V col=f.at(-2.99f,z,2.471f);
        m.cyl(col+Z*2.39f,.141,4.79,truss,9);
        if(l<2){
            m.revolve(col,{{.204,0},{.204,.19},{.158,.34},{.17,.72},{.124,.821},{.127,3.976},{.22,4.179},{.256,4.31}},truss,12);
            for(float h:{.17f,.79f,4.11f,4.32f})m.cyl(col+Z*h,.2,.092f,bronze);
            f.box(-2.99,z+2.25,.101,.31,4.62,.395,redIron);
        }
        if(!upper||style%2){
            V loc=col+Z*(upper?2.99f:3.34f)-Y*.214f;
            sconce(m,loc,-Y,j==3?cool:lantern,.986f,.794f);
            if(j==0)m.lamp(loc-Y*1.72f,lantern*.63f,6.82f,2.27f);
        }
    }
    Wall outer(m,{0,3.91,0},PI);
    for(int j=0;j<4;j++){
        float z=j*levelH;
        outer.box(0,z+.251f,.021f,6.07f,.571,.31f,cantera.dim(.72f));
        for(float x:{-1.51f,1.51f}){
            Mat col(g.yes()?0x87b4f7:0xff973c,g(.31f,1.13f),Glass);
            if(l<=1)niche(m,outer,x,z+.89f,1.71f,1.84f,.864f,cantera,col,iron,j<3,false,g);
            else outer.plane(x,z+1.94f,.09f,1.71f,2.31f,col);
        }
    }
    bulbs(m,{-3.f,4.21f,19.87f},{3.f,4.21f,19.87f},.42f,.083f,blue,7.6);
}
void overpass(Part& m){
    int l=m.lod;
    auto at=[&](float u){float x=2*u-1;return V{x*17.14f,0,.767f*(1.f-x*x)};};
    int n=l==0?36:18;
    for(int j=0;j<n;j++){
        V a=at(j/float(n)),b=at((j+1)/float(n));
        m.beam(a-Z*.312f,b-Z*.312f,3.43f,.611f,wood);
        m.beam(a-Z*.66f,b-Z*.66f,3.58f,.256f,truss);
        m.beam(a-Z*.84f,b-Z*.84f,3.67f,.144f,redIron);
        for(float side:{-1.f,1.f}){
            V c=a+Y*side*1.73f,d=b+Y*side*1.73f;
            m.beam(c-Z*.292f,d-Z*.292f,.21f,.596f,copper);
            for(float h:{.008f,-.117f,-.501f})m.beam(c+Z*h,d+Z*h,.287f,.065f,bronze);
            V q=lerp(c,d,.5f)+Y*side*.139f-Z*.321f;
            m.bulb(q,.043f,lantern,1.61f);
            if(!l){
                m.ball(q,.064f,Mat(0xffad5b,1.46f,Glass),8,4);
                m.box(c-Z*.311f,{.211,.282,.229},redIron);
                m.ball(c+Y*.179f*side-Z*.311f,.081,gilt,8,4);
            }
            if(l) m.rod(c+Z*1.07,d+Z*1.07,.064f,iron,5);
            if(!l){
                auto p0=at(j/float(n))+Y*1.639f*side,p1=at((j+1)/float(n))+Y*1.639f*side;
                lace(m,(p0+p1)*.5f,unit(p1-p0),.976f,.996f,truss);
                m.beam(p0+Z*1.043f,p1+Z*1.043f,.084f,darkWood);
                m.beam(p0+Z*.021f,p1+Z*.021f,.073f,bronze);
                if(j%4==0){
                    m.cyl(p0+Z*.59f,.066f,1.18f,truss,8);
                    m.ball(p0+Z*1.212f,.089f,gilt,7,5);
                }
            }
        }
        if(j%3==0){
            V c=a-Z*.892f;m.beam(c-Y*1.736f,c+Y*1.736f,.154f,truss);
        }
    }
    for(float sign:{-1.f,1.f}){
        V p{15.31f*sign,0};
        for(float side:{-1.f,1.f}){
            V q=p+Y*side*1.38f;
            m.cyl(q-Z*4.92,.176,9.27,truss);
            m.cyl(q-Z*9.13,.315f,.82,truss);
            m.path([&](float u){return q-X*sign*4.37f*(1-cosf(PI*.5f*u))+Z*(-4.51f+3.84f*sinf(PI*.5f*u));},14,.138f,iron);
        }
        m.lamp(p-Z*2.68f,lantern*.64f,8.77f,2.651f);
    }
    for(int i=-3;i<=3;i++)m.lamp(V{i*4.06f,0,-1.141f},lantern*.74f,7.62f,1.72f);
}
void kiosk(Part& m,int id){
    int l=m.lod;
    Mat trim=id?jade:bronze.dim(.539f),paint=id?Mat(0x943231,0,Metal):Mat(0xa55027,0,Metal);
    auto slab=[&](float z,float w,float h,Mat c){m.tube(Z*z,Z*(z+h),w,w,c,8,true,false,PI/8);};
    slab(0,1.856,.12,truss);slab(.12,1.802,1.041f,trim);slab(1.103,1.959,.145,darkWood);
    slab(2.62,1.802,.762,paint);slab(2.591,1.931,.126,bronze);
    slab(3.351,2.051,.175,trim);m.tube(Z*3.499f,Z*4.009f,2.109,.69,truss,8,true,false,PI/8);
    m.ball(Z*4.078f,{.676,.676,.169},bronze);m.cyl(Z*4.34f,.049f,.49f,gilt);
    for(int j=0;j<8;j++){
        float a=j*PI*.25f;V dir=turn(-Y,a),edge=polar(a);Wall f(m,dir*1.688f,a);
        f.box(0,.646,.047,1.136,.76,.143,darkWood);
        f.box(0,.646,.109,.922,.527,.096,paint);
        V pillar=polar(a+PI/8,1.723);
        m.rod(pillar+Z*.19f,pillar+Z*3.394f,.099f,trim,6);
        f.box(0,3.022,.065,1.337,.614,.127,trim);
        f.plane(0,3.02,.151,1.201,.46,Mat(0x80361c,.105,Wood));
        if(!l){
            f.box(0,2.544,.036,1.432,.074,.218,gilt);
            letras(m,f.at(0,3.033f,.169f),edge,Z,id?"BOLETOS":"CORREO",1.14f,.209f,Mat(0xffad5b,.97,Glass),false);
            for(int k=0;k<4;k++){
                auto q=f.at(-.47f+.306f*k,1.43f+.007f*j,-.461f);
                m.box(q,{.239f,.26,.39f},Mat(ribbon[(id+j+k)%14],0),a);
                m.box(q+Z*.08f+dir*.132f,{.132f,.021,.066f},shell,a);
            }
        }
        bulbs(m,f.at(-.61,3.431,.24),f.at(.61,3.431,.24),.24,.048,honey,5.83);
        if(j%2==0)m.lamp(f.at(0,2.11,.56f),honey*1.36f,6.17f,1.65f);
    }
    m.lamp(Z*2.276f,lantern*2.14f,5.4f,1.9f);
    m.cyl(Z*2.488f,.28,.137f,Mat(0xffbd63,2.7,Glass));
}
void flights(Part& m){
    int l=m.lod;
    auto flight=[&](V q,float direction,float width){
        V next=q+Y*direction*4.39f+Z*(levelH*.5f);
        for(int s:{-1,1}){
            V a=q+X*(s*width*.5f),b=next+X*(s*width*.5f);
            m.beam(a-Z*.172f,b-Z*.172f,.143,.279,truss);
            m.beam(a+Z*1.09f,b+Z*1.09f,.091,darkWood);
            m.beam(a+Z*1.133f,b+Z*1.133f,.055,copper);
            if(l<2){
                for(int i=0;i<16;i++){
                    V v=lerp(a,b,i/15.f);
                    m.rod(v-Z*.041f,v+Z*1.09f,i%5==0?.041f:.018f,truss,5);
                    if(i%3==1)m.bulb(v,.043,lantern,4.19);
                }
            }
        }
        if(l==0)for(int j=0;j<16;j++){
            V c=lerp(q,next,(j+.5f)/16);
            m.box(c,{width,.288f,.116f},wood.dim(1.41f));
            m.box(c-Y*(direction*.142f),{width,.052,.056},bronze);
        }else m.beam(q,next,width,.123f,darkWood);
        return next;
    };
    for(int level=0;level<3;level++){
        float h=level*levelH;
        V end=flight({.988f,0,h},1,1.877f);
        m.box({0,5.31f,h+.5f*levelH-.139f},{3.98,1.941,.286},redIron);
        V a=end-X*1.976f;
        flight(a,-1,1.88f);
        m.box({0,-.887f,h+levelH-.15f},{3.98,1.941,.296},redIron);
        for(int s:{-1,1}){
            V c{1.939f*s,6.237f,h+levelH*.5f};rail(m,c,c-Y*1.87f,1.096,truss);
        }
        rail(m,{1.939f,6.27f,h+levelH*.5f},{-1.939f,6.27f,h+levelH*.5f},1.096,truss);
        m.lamp(end+V{.6f,.24f,1.68f},lantern*.91f,5.42f,1.31f);
    }
    for(int s:{-1,1})for(float y:{-1.86f,6.198f}){
        V a{1.89f*s,y,0};m.cyl(a+Z*7.09f,.116f,14.6f,truss,8);
        for(int j=0;j<3;j++)m.cyl(a+Z*(levelH*(j+.31f)),.168,.29f,bronze);
    }
}
void fixture(Part& p,bool tall){
    float h=tall?6.376f:4.576f;
    p.revolve({},{{.396,0},{.384,.235},{.277,.39},{.244,1.03},{.193,1.24},{.085,h-.51f},{.182,h-.48f},{.144,h}},truss,12);
    for(float z:{.24f,1.028f,1.199f,h-.46f})p.cyl(Z*z,z>1.1?.216:.297,.071,bronze);
    if(tall){
        for(float sign:{-1.f,1.f}){
            p.beam(Z*h,Z*h+X*sign*4.3f,.163f,.179f,truss);
            p.path([&](float t){return Z*(h-1.92f+1.88f*sinf(t*PI*.5f))+X*(sign*3.63f*(1-cosf(t*PI*.5f)));},18,.092f,truss);
            p.ring(Z*(h-.6f)+X*(sign*.633f),X*.414f,Z*.48f,.036f,bronze,18);
            p.rod(Z*(h-.88f),Z*(h-.1f)+X*sign*1.58f,.064f,truss);
            p.cyl(Z*(h-.329f)+X*sign*2.638f,.074f,.61f,shell,8);
        }
        p.cyl(Z*(h+.326f),.064,.74f,bronze);
        p.ball(Z*(h+.716f),.119,gilt,8,4);
        p.bulb(Z*(h+.757f),.056f,lantern,1.58f);
        for(int s:{1,-1}){
            V a=V{.316f*s,0,h-.235f};
            filigree(p,a,X*.28*s,Z*.231,.0232f,bronze,s);
            filigree(p,a+X*s*.87f-Z*.261f,X*.446*s,Z*.347,.025f,truss,-s);
            p.ring(a+X*s*3.42f,Z*.207,X*.314,.024,bronze);
        }
    }else{
        for(int i=0;i<5;i++){
            V q=i==4?Z*(h+.286f):polar(i*PI*.5f,.49f)+Z*(h-.059f);
            p.rod(Z*(h-.426f),q,.053f,truss,6);
            p.ball(q,.195f,Mat(0xffbd65,1.67f,Opal),12,7);
            p.bulb(q+Z*.08f,.106f,goldLight,1.61f,1);
            p.tube(q-Z*.275f,q-Z*.154f,.084f,.202f,bronze,8);
        }
        p.lamp(Z*h,goldLight*3.37f,10.81f,2.37f);
    }
}
void platform(Part& m){
    auto put=[&](float x,float w){pavement(m,{x,lengthHall*.5f,0},w,lengthHall,Mat(0xbd8d6a,0,Cobble),1.25f,1.04f,1657+int(x));};
    put(0,1.78);
    for(float s:{-1.f,1.f}){
        put(11.7075*s,14.785f);
        V end{s*4.341f,0,0};
        m.box(end+V{.018f*s,51,-.316f},{.296f,lengthHall,.643f},cantera);
        m.box(end+V{.118f*s,51,.019f},{.225f,lengthHall,.048},bronze);
        V center{2.63f*s,51.f,-.48f};
        m.box(center-Z*.364f,{3.442,lengthHall,.64f},Estacion::shadow);
        for(float u:{-1.f,1.f}){
            m.box(center+X*u*.851f+Z*.127f,{.14,lengthHall,.22},railMetal);
            m.box(center+X*u*.851f+Z*.243f,{.154,lengthHall,.049},bronze);
        }
        if(m.lod<2)for(int i=0;i<141;i++)
            m.box(center+V{0,.72f*(i-70),.019f},{2.653f,.181f,.14},darkWood);
        V top{2.63f*s,0.f,5.726f};
        m.rod(top,top+Y*lengthHall,.018,iron);
        for(int j=0;j<17;j++){
            V a{4.84f*s,j*6.f+3,.066f};
            for(int i=-2;i<=2;i++)m.bulb(a+Y*1.12f*i,.035f,lantern,2.1f);
            m.lamp(a+V{s*1.53f,0,3.88f},rgb(0xffcf91)*3.17f,7.95f,3.01f);
        }
    }
    m.box({0,51,-1.31f},{48.4f,102.16f,1.37f},basalt);
    m.block({0,51,-.91f},{48.41f,102.11f,1.356f},basalt.c);
    for(int i=0;i<6;i++){
        float y=i*18.f+6.f;
        for(int s:{-1,1}){
            V c{12.f*s,y,-1.453f};
            m.tube(c-Z*48,c-Z*4.f,1.841f,1.362f,basalt,8,true,false);
            m.tube(c-Z*6.f,c,1.531f,5.761f,cantera.dim(.72),8,true,false);
            m.cyl(c-Z*1.67f,4.72f,.281f,bronze,8);
            m.beam(c,c+X*(s*10.f),1.37f,1.3f,iron);
            bulbs(m,c+X*9.2f,c-X*9.2f,1.41f,.141f,goldLight,6.f);
        }
    }
    for(int level:{0,1,2})for(float s:{-1.f,1.f}){
        float y=level*34.4f+14.6f;
        for(int i=0;i<3;i++){
            V c{s*10.96f,y+3.811f*i};
            for(int k=0;k<4;k++){
                m.box(c+V{.114f*(k-1.5f),0,.45},{.098f,2.57,.073f},wood);
                m.box(c+V{.26f*s,0,.601f+.129f*k},{.081,2.57,.102},wood);
            }
            for(int d:{-1,1}){V a=c+Y*1.04f*d;m.beam(a,a+V{.06f*s,0,.469f},.082,iron);
                m.beam(a+X*.21f*s,a+V{.256f*s,0,1.04f},.074,iron);}
        }
    }
}
void approaches(Part& m) {
    pavement(m,{0,-100.52,34.2},45.3f,13.13f,Mat(0xac8371,0,Cobble));
    for(int s:{1,-1}) {
        V edge{s*22.7f,-107,34.2f};
        balustrade(m,edge,edge+Y*13.2f,true);
        for(int i=0;i<4;i++)streetLamp(m,edge+Y*(3.76f*i+1.19f),4.46f,.94f,false);
        m.beam(edge-Z*1.02f,edge+Y*13.4f-Z*1.02f,2.2f,2.04f,cantera);
        V a{2.63f*s,-93.87f,34.03f};
        for(float k:{-1.f,1.f}){
            V b=a+X*.871f*k;
            m.beam(b,b+Y*.512f+Z*.83f,.186f,truss);m.beam(b+Y*1.31f,b+Y*.512f+Z*.83f,.186f,truss);
        }
        m.box(a+Y*.49f+Z*.73f,{2.78,.28,.31},Mat(0xbe3d27,0,Metal));
        m.bulb(a+Y*.421f+Z*.972f,.096f,rgb(0xff190f),3.4f);
        m.rod(a+Y*.48f+Z*.69f,a+Y*.48f+Z*.96f,.043,iron,6);
        m.lamp(a+Y*.37f+Z*1.19f,rgb(0xff4735)*1.28f,4.12f,1.11f);
    }
    m.box({0,-100.52f,33.24f},{44.99f,13.1f,1.7345},basalt);
    // Ramps and smaller bridges link the passenger levels to the surrounding districts.
    for(int side:{1,-1}){
        V a=floorO+V{2.63f*side,102.f,-.48f},b=side>0?V{96,117,48}:V{-64,83,40};
        V bow{-(b.x-a.x)*.231f,23.66f,1.48f};
        Route r(a,b,bow,4.87f);
        buildViaduct(m,r,3,22.f,false,false);
        V c=floorO+V{16.f*side,102.f},e=side>0?V{101,28,32}:V{-52,66,30};
        buildViaduct(m,Route(c,e,{0,-2,1.3f},9.6f),2,16.45f,true,false);
    }
}
void scene(World& w,Network& network,Ensemble& people){
    auto model=[&](string label,auto callback,int lod=3){
        auto a=w.model(label,lod,[&](Part& m,int){callback(m);});a->gates={.259f,.086f,.024f};return a;};
    model("Acera de llegada",approaches)->add({});
    model("Estación • andenes",platform)->add(Pose(floorO));
    model("Galería de hierro",[](Part& p){vault(p,false);})->add(Pose(floorO));
    auto glass=model("Bóveda de cristal",[](Part& p){vault(p,true);},2);glass->mask=0;glass->add(Pose(floorO));
    Asset* bays[6];
    for(int i=0;i<6;i++){
        bays[i]=model("Arquería de los comercios",[&](Part& p){colonnade(p,i);});bays[i]->gates={.142f,.051f,.014f};
    }
    Asset* cross=model("Pasarela del reloj",overpass);cross->gates={.16f,.055f,.019f};
    auto clocks=model("Reloj de la estación",[](Part& m){for(int i:{-1})dial(m,{0,1.964f*i,.225f},X*float(-i),Y*float(i),1.18f);},2);
    clocks->gates={.037f,.012f,.003f};
    auto stairs=model("Escalera de hierro",flights);stairs->gates={.135f,.051f,.017f};
    Asset* booths[]={model("Correos",[](Part& m){kiosk(m,0);},2),model("Boletos",[](Part& m){kiosk(m,1);},2)};
    Asset* fixtures[]={model("Farolas del andén",[](Part& p){fixture(p,false);},2),model("Tendido",[](Part& p){fixture(p,true);},2)};
    Rng rng(5531);
    for(float s:{-1.f,1.f}){
        for(int bay=0;bay<17;bay++){
            float y=6.f*bay+3;
            V c=floorO+V{halfHall*s,y};
            bays[rng.n(6)]->add(Pose(c,-s*PI*.5f));
            if(bay%3==0)w.glow(c-X*(3.78f*s)+Z*4.3f,rgb(0xce5252)*.574f,20.1f);
            for(int level=1;level<4;level++){
                if(rng.yes(.31f)){
                    V loc=c-X*(1.23f*s)+Z*(level*levelH);
                    people.local(rng.n(38),loc,-s*PI*.5f,rng(.82,.98),rng.f());
                }
            }
        }
        for(int i=0;i<3;i++){
            float y=i*34.f+6.1f;
            stairs->add(Pose(floorO+V{s*14.41f,y},0));
            booths[(i+(s>0))%2]->add(Pose(floorO+V{s*10.01f,y+21.67f},0));
            V mark=floorO+V{s*8.25f,y+12.1f};
            w.glow(mark+Z*4.37f,rgb(0x4c67c1)*.947f,23.7f);
        }
        for(int i=0;i<9;i++){
            float y=4.5f+11.55f*i;
            people.gathering(floorO+V{5.58f*s,y},rng.i(2,4),.722f,rng.bits());
            if(i%3!=2)people.gathering(floorO+V{10.46f*s,y+3.26f},rng.i(2,4),.711f,rng.bits());
        }
        for(int j=0;j<2;j++){
            int n=j==0?11:13;
            V c=floorO+X*(s*(7.32f+j*1.01f));
            V a=c+Y*1.4f,b=c+Y*99.f;
            if(j==0)std::swap(a,b);
            for(int i=0;i<n;i++)people.stroll(a,b,97.6f*(i+rng(.14,.844))/n,j==0?1.16f:1.24f,rng.n(38),rng(.754f,1.08f),rng.bits());
        }
    }
    for(int j=0;j<3;j++){
        V c=floorO+V{0,24.f+31.86f*j,levelH*2};
        cross->add(Pose(c));
        if(j==1||j==0)clocks->add(Pose(c));
        w.glow(c+Z*11,rgb(0x5467f9)*1.45f,25.7f);
        for(int i=0;i<22;i++){
            int side=i%2?1:-1;float phase=rng.s(.07f)+(i/2)/11.f;
            int id=rng.n(38);float height=rng(.76f,1.056f);
            Asset* person=people.people[id];
            w.motion.emplace_back([=](float t){
                float d=phase+t*.031f;float f=fract(d);
                float x=(f-.5f)*33.2f;
                V loc=c+V{x*side,side*.655f,.764f*(1-sq(x/17.14f))};
                person->move(Pose(loc,side*PI*.5f,V(height)),white,fract(d*33.2f/(height*1.191f)));
            });
        }
    }
    for(int i=0;i<4;i++){
        V c=floorO+V{0,i*24.f+21.f,10.43f};
        w.glow(c,rgb(0x3560fb)*2.15f,21.78f);
        w.light(c+Z*1.82f,rgb(0x4b7bd9)*.67f,16.88f,8.61f);
    }
    for(int j=0;j<16;j++){
        V center=floorO+Y*(j*6.48f+2.1f);
        if(j!=1&&j!=3)fixtures[j%2]->add(Pose(center));
        if(j%3==0){w.light(center+Z*17.67f,rgb(0x668ffd)*1.33f,20.31f,7.11f);w.glow(center+Z*22,rgb(0x456eef)*5.9f,25.f);}
    }
    for(int i=0;i<9;i++){
        int dir=i%2?1:-1;
        V a=floorO+V{(4.38f+(i%5)*3.06f)*dir,-24.f},b=a+Y*26.91f;
        if(i%3==1)std::swap(a,b);
        people.stroll(a,b,rng(0,25.f),rng(1.01f,1.32f),rng.n(38),rng(.74,1.059),rng.bits());
    }
    for(int s:{-1,1})for(int i=0;i<8;i++){
        float u=9.1+i*11.77;
        people.gathering(floorO+V{11.53f*s,u},rng.i(2,4),.746f,rng.bits());
    }
    for(int lane:{-1,1}){
        Asset* unit=network.trains[lane<0?3:2];
        V a=floorO+V{2.63f*lane,0,-.48f},end=a+Y*lengthHall;
        V b=lane>0?V{96,117,48}:V{-64,83,40};
        Route curve(end,b,{-(b.x-end.x)*.231f,23.66f,1.48f},4.87f);
        w.motion.emplace_back([=](float t){
            float f=wrap(t+(lane>0?4.1f:17.71f),56.f);
            float pos=f<26?lerp(171,12.4,ease(f/26.f)):lerp(12.4,171,ease((f-31.47f)/24.53f));
            for(int k=0;k<2;k++){
                float distance=pos+k*8.37f;
                Pose q=distance<=lengthHall?Pose(a+Y*distance,-PI*.5f):curve.matrix((distance-lengthHall)/curve.length,0,0,-1);
                unit->move(q);
            }
        });
    }
}
} // namespace Termino
