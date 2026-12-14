#pragma once
#include "fiesta.hpp"
namespace Foro {
using namespace Fiesta;
constexpr float giro=-.254f;
const Pose patio({-139.118f,57.412f,112.793f},giro);
constexpr float suelo=-1.247f,grada=.322f,altoForo=8.441f,boca=7.651f;
const Mat cochineal(0x9f2230,.013f,Wood),jeliz(0x521833,.014f,Enamel),cooper(0xb96028,.043f,Gold),
    vino(0x601132,.012f,Wood),canvas(0xa75b3e,.012f,Wood),rosewood(0x542435,.01f,Wood),fresa(0xd52d5d,.103f,Enamel),
    brass(0xe6a457,.098f,Gold),electric(0x84b6fc,.86f,Opal),linen(0xfbd5ab,.071f,Cloth);
const V foco=rgb(0xffd993),alba=rgb(0xdde5ff),noche=rgb(0x7379ff),lavanda=rgb(0xb675ff),humo=rgb(0x5262cd);
struct Mural {
    Part& p;
    const Mat turquesa=Mat(0x2088a5,.091f,38),teal=Mat(0x276483,.059f,38),sky=Mat(0x46c1d3,.149f,38),
        rose=Mat(0xef2080,.174f,38),cranberry=Mat(0x98205c,.113f,38),ivory=Mat(0xd4c6cb,.092f,38),
        yellow=Mat(0xffb51f,.222f,38),cobalt=Mat(0x4631c1,.16f,38),azul=Mat(0x24183b,.008f),ruby=Mat(0xcd2758,.122f,38),
        violet=Mat(0x8e3289,.182f,38),pearl=Mat(0xfafff2,.29f,38),minty=Mat(0x83fbd8,.383f,38);
    Mural(Part& p):p(p){}
    void ellipse(V c,float a,float b,Mat m,float phi=0,int n=28){
        if(p.lod)n=max(n/2,7);
        V u{cosf(phi)*a,0,sinf(phi)*a},v{-sinf(phi)*b,0,cosf(phi)*b};
        for(int j=0;j<n;j++){
            float t=j*tau/n,t1=(j+1)*tau/n;
            p.tri(c-Y*.008f,c+u*cosf(t)+v*sinf(t),c+u*cosf(t1)+v*sinf(t1),m);
        }
    }
    void petal(V c,float r,float a,Mat dye){
        V u{cosf(a),0,sinf(a)},v=cross(u,Y);
        ellipse(c+u*r*.63f,r*.52f,r*.281f,dye,a,15);
        if(!p.lod)ellipse(c+u*r*.732f-Y*.017f,r*.261f,r*.083f,pearl,a,13);
    }
    void rosette(V c,float r,int count,Mat m,Mat base){
        for(int j=0;j<count;j++)petal(c,r,(j+.17f)*tau/count,m);
        ellipse(c-Y*.028f,r*.319f,r*.319f,base);
        if(!p.lod)p.ring(c-Y*.043f,X*(r*.249f),Z*(r*.249f),.011f,pearl,14,4);
    }
    void stroke(V a,V b,V c,V d,float rr,Mat m){
        p.path([&](float t){float v=1-t;return a*v*v*v+b*3*v*v*t+c*3*v*t*t+d*t*t*t;},p.lod?10:23,rr,m,p.lod?4:8);
    }
    void sparkle(V o,float r,float rz,int n,Mat m,float angle=0){
        auto pt=[&](int j){float a=angle+j*PI/n;return V{cosf(a)*r,0,sinf(a)*rz}*(j%2?.378f:1.f);};
        for(int j=0;j<2*n;j++){
            V u=pt(j),v=pt(j+1);
            p.tri(o-Y*.048f,o+u,o+v,j%2?m.dim(.741f):m);
            p.quad(o+u,o+v,o+.676f*v-Y*.018f,o+.676f*u-Y*.018f,linen);
        }
        if(!p.lod){
            for(int j=0;j<2*n;j++){
                V u=pt(j),v=pt(j+1);
                p.rod(o+u-Y*.014f,o+v-Y*.014f,.016f,pearl,5);
                if(j%2==0)p.bulb(o+u-Y*.028f,.036f,m.c,2.011f,1);
            }
        }
    }
    void pintar(){
        int s5=p.lod?22:54;
        ellipse({0,.282f,4.643f},3.311f,2.553f,turquesa,0,89);
        ellipse({0,.186f,4.423f},3.022f,1.921f,sky,0,74);
        // Two halves of the sugar skull share the centre seam. Radial bands surround the eyes.
        vector<V> outline={{0,6.336f},{.566f,6.297f},{1.118f,6.18f},{1.739f,5.974f},{2.287f,5.699f},
          {2.59f,5.37f},{2.752f,4.986f},{2.811f,4.544f},{2.835f,4.143f},{2.771f,3.779f},
          {2.611f,3.462f},{2.394f,3.282f},{2.045f,3.163f},{1.632f,3.117f},{1.395f,3.121f},
          {1.23f,3.016f},{.907f,2.971f},{.466f,3.033f},{0,3.101f},{0,4.347f},{0,5.314f},{0,6.336f}};
        for(float s:{-1.f,1.f}){
            V u=X*s;
            auto at=[&](float x,float z,float d=0){return V{s*x,-d,z};};
            V eye=at(1.232f,4.681f);
            ellipse(eye+Y*.119f,.741f,.763f,azul,0,46);
            ellipse(eye+Y*.075f,.584f,.578f,Mat(0x170e2b),0,41);
            for(int i=1;i<outline.size();i++){
                auto A=outline[i-1],B=outline[i];V a=at(A.x,A.y),b=at(B.x,B.y);
                V n=unit(a-eye),m=unit(b-eye);
                p.quad(eye+n*.617f,eye+m*.617f,b,a,ivory);
                p.quad(a,b,b+Y*.151f,a+Y*.151f,teal);
                if(i<=18)p.rod(a-Y*.012f,b-Y*.012f,.048f,sky,6);
            }
            // Continuous radial applique over the polygonal edge of both eye openings.
            for(int j=0;j<s5;j++){
                V q=u*cosf2(j/float(s5))+Z*sinf2(j/float(s5)),z=u*cosf2((j+1.f)/s5)+Z*sinf2((j+1.f)/s5);
                V o=eye-Y*.018f;
                p.quad(o+q*.536f,o+z*.536f,o+z*.781f,o+q*.781f,j%4>=2?rose:Mat(0xfa95ab,.196f,38));
                p.quad(o+q*.536f,o+q*.536f+Y*.143f,o+z*.536f+Y*.143f,o+z*.536f,violet);
            }
            p.ring(eye-Y*.024f,X*.784f,Z*.784f,.037f,minty,s5,5);
            if(!p.lod)for(int j=0;j<26;j++){
                float a=tau*j/26;
                p.ball(eye+u*(.719f*cosf(a))+Z*(.719f*sinf(a))-Y*.049f,.031f,j%2?yellow:pearl,6,4);
            }
            for(int j=0;j<15;j++){
                float a=lerp(-.842f,1.849f,j/14.f)*PI*.5f;
                V o=eye+u*(1.315f*cosf(a))+Z*(1.071f*sinf(a))-Y*.055f;
                if(s*o.x<.445f||o.z>5.87f)continue;
                ellipse(o,.14f,.072f,j%3?cranberry:yellow,a*s);
            }
            stroke(at(.47f,5.065f,.076f),at(1.198f,5.871f,.076f),at(1.816f,5.027f,.076f),at(2.461f,5.218f,.076f),.066f,rose);
            stroke(at(1.038f,3.25f,.045f),at(1.375f,3.361f,.045f),at(2.688f,3.043f,.045f),at(2.632f,3.969f,.045f),.057f,rose);
            p.ring(at(2.517f,3.953f,.046f),u*.122f,Z*.122f,.044f,rose,19,5,-.47f,5.927f);
            stroke(at(.357f,4.038f,.074f),at(.224f,4.437f,.074f),at(.756f,4.443f,.074f),at(.47f,4.118f,.074f),.039f,brass);
            stroke(at(.339f,4.081f,.074f),at(.468f,3.601f,.074f),at(.978f,3.656f,.074f),at(.718f,3.934f,.074f),.043f,brass);
            p.ring(at(1.989f,3.647f,.079f),u*.133f,Z*.087f,.042f,cobalt,14,5);
            for(int i=0;i<5;i++){
                auto q=at(.397f+.326f*i,6.014f-.0321f*i*i,.076f);
                ellipse(q,.121f,.146f,i%2?cobalt:violet);
                p.ring(q,X*.148f,Z*.156f,.019f,minty,16,4);
            }
            ellipse(at(.179f,3.747f,.132f),.122f,.39f,rose,s*.384f);
            ellipse(at(.177f,3.687f,.162f),.083f,.24f,cranberry,s*.389f);
            p.tri(at(0,4.26f,.118f),at(.33f,3.704f,.12f),at(0,3.576f,.12f),rose);
            p.tri(at(0,4.124f,.157f),at(.219f,3.738f,.157f),at(0,3.658f,.157f),cranberry);
            // Curling hair and the enamel border below the open smile.
            stroke(at(1.561f,3.021f,-.071f),at(3.531f,2.121f,-.071f),at(.35f,2.693f,-.071f),at(1.812f,1.997f,-.071f),.193f,turquesa);
            stroke(at(1.812f,2.01f,-.066f),at(3.653f,1.34f,-.066f),at(.761f,1.546f,-.066f),at(1.858f,1.201f,-.066f),.134f,teal);
            stroke(at(1.85f,1.208f,-.044f),at(2.782f,1.039f,-.044f),at(1.396f,.856f,-.044f),at(1.426f,1.008f,-.044f),.068f,sky);
        }
        rosette({0,-.108f,5.609f},.492f,6,ruby,yellow);
        rosette({0,-.121f,4.651f},.173f,8,sky,rose);
        // Each tooth has its own curve and border, with an open door behind the panel.
        p.box({0,.021f,1.548f},{2.717f,.231f,3.097f},cranberry);
        p.box({0,-.11f,1.563f},{2.372f,.131f,2.883f},azul);
        for(int k=-2;k<=2;k++)for(int tier=0;tier<2;tier++){
            float x=k*.46f,base=.217f+.054f*k*k;
            float bottom=tier?1.693f:base,top=tier?3.013f-.054f*k*k:1.64f;
            V o={x,-.191f,(bottom+top)*.5f};
            ashlar(p,o,{.422f,.121f,top-bottom},.04f,Mat(0xc9b5a8,.069f,38));
        }
        for(float s:{-1.f,1.f}){
            p.rod({1.34f*s,-.093f,.038f},{1.289f*s,-.084f,3.08f},.062f,pearl);
            p.ring({1.141f*s,-.293f,.296f},X*.13f,Z*.189f,.029f,rose,19);
        }
        // A wave of turquoise hair outlined with sequins.
        for(int i=0;i<8;i++){
            float h=i*.193f;
            auto q=[&](float x,float z,float h){return V{x,-.025f,z+h};};
            stroke(q(-3.f,5.091f,h*.32f),q(-2.252f,6.912f,h*.92f),q(.472f,6.763f,h*1.1f),q(1.271f,6.291f,h),.126f,i%2?teal:turquesa);
            stroke(q(1.271f,6.291f,h),q(2.451f,5.797f,h*.873f),q(3.437f,5.871f,h*.354f),q(3.853f,6.553f,h*.047f),.141f,i%2?teal:turquesa);
        }
        for(int s:{-1,1})rosette({s*2.971f,-.248f,6.33f+(s>0?.522f:-.341f)},.737f,6,s<0?rose:violet,yellow);
    }
};

// A practical set built from tongue-and-groove planks, painted flats and folded velvet.
void cortina(Part& p){
    int n=p.lod?117:563,h=p.lod?5:19;
    for(int side:{-1,1}){
        auto at=[side](float u,float v){
            float x=(.004f+u*7.903f)*side;
            float f=x*(1.f+.041f*(1-v))+.025f*sinf(7*v+x*3.);
            float z=v*8.114f+.009f+.021f*sinf(f*13.f);
            float y=6.06f+.101f*sinf(15.1f*f)+.063f*sinf(8.27f*f)+.029f*sinf(25.64f*f+.471f);
            y-=.613f*expf(-v*34.f)*(.731f+.246f*cosf(17.719f*f));
            return V{x,y,z};
        };
        U base=p.v.size();
        for(int j=0;j<=h;j++)for(int i=0;i<=n;i++){
            float u=i/float(n),v=j/float(h);V a=at(u,v),t=at(u+.001f,v)-at(u-.001f,v),b=at(u,v+.001f)-at(u,v-.001f);
            V normal=unit(cross(t,b)*float(side));
            V color=lerp(rgb(0x742c7e),rgb(0x26295d),smooth(0,1,v+.43f*sinf(11.413f*u)));
            p.v.emplace_back(a,normal,Mat(color,.02f,39),u,v);
            if(i>0&&j>0){U k=base+j*(n+1)+i;p.four(k-n-2,k-n-1,k,k-1);}
        }
    }
    Mural dibujo(p);
    for(float s:{-1.f,1.f}){
        for(int j=0;j<4;j++){
            V o{(j==0?3.849f:j==1?5.37f:j==2?5.961f:4.792f)*s,5.347f-j*.067f,
                j==0?2.85f:j==1?5.496f:j==2?2.669f:4.621f};
            float r=j==3?.586f:j==2?.927f:.834f;
            dibujo.sparkle(o,r*(j%2?.791f:1),r*(j%2?1.3f:1.02f),j==2||j==1?5:4,
                j%2?(s<0?brass:dibujo.turquesa):(s>0?dibujo.rose:dibujo.cobalt),PI*.5f+s*(j%2?.218f:.118f));
            p.rod(o+Z*r*.471f,{o.x,o.y,7.984f},.011f,iron,4);
        }
    }
    for(int k=0;k<23;k++){
        V a{-7.657f+k*.689f,6.562f,4.041f};
        p.box(a,{.433f,.108f,7.97f},cochineal);
        p.box(a+Y*.068f,{.201f,.259f,7.981f},vino);
    }
    for(float h:{.891f,4.134f,7.247f}){
        p.box({0,6.777f,h},{15.675f,.249f,.147f},timber);
    }
    p.box({0,6.422f,4.113f},{15.571f,.193f,8.281f},vino);
    p.block({0,6.272f,4.187f},{15.728f,.512f,8.452f},vino.c);
    for(int j=-5;j<=5;j++){
        V q{1.457f*j,5.68f,.161f};
        p.lamp(q-Y*.298f,(j%2?noche:lavanda)*1.189f,5.833f,1.821f);
        p.lamp(q+V{0,-1.06f,7.436f},noche*1.157f,6.71f,1.673f);
    }
}
void faro(Part& p,V origin,V direction,float radius,V c){
    V x=unit(cross(direction,X)),y=unit(cross(direction,x));V d=unit(direction);
    V o=origin;float r=radius;
    p.tube(o-d*r*1.172f,o+d*r*.562f,r*.771f,r,negro,13);
    p.tube(o+d*r*.531f,o+d*r*.661f,r*1.192f,r*1.221f,bronze,13);
    p.tube(o+d*r*.646f,o+d*r*.739f,r*.956f,r*.841f,Mat(c,3.441f,Opal),16);
    p.bulb(o+d*r*.827f,r*1.206f,c,5.23f);
    if(!p.lod)for(float s:{-1.f,1.f}){
        p.beam(o+y*s*r*.923f,o-d*r*1.467f+y*s*r*.892f,r*.176f,iron);
        p.tube(o+y*s*r*.784f,o+y*s*r*1.17f,r*.21f,r*.21f,gilt,9);
        p.rod(o+y*s*r-d*r*1.367f,o-d*r*1.367f,r*.102f,iron);
    }
}
void lateral(Part& p){
    Mural m(p);
    V o{0,-.138f,3.84f};
    p.box(o,{1.326f,.589f,7.814f},vino);
    p.box(o-Y*.304f,{1.213f,.049f,7.771f},cochineal);
    p.block(o,{1.326f,.589f,7.814f},cochineal.c);
    for(float sign:{-1.f,1.f}){
        p.box(o+V{.591f*sign,-.367f,0},{.034f,.041f,7.716f},brass);
        p.box(o+V{.52f*sign,-.342f,0},{.011f,.027f,7.672f},brass);
    }
    for(int side:{-1,1}){
        V u=X*side;
        for(int s:{-1,1}){
            V z=Z*s;
            V o0=o-Y*.348f;
            p.rod(o0+u*.448f+z*.46f,o0+u*.448f+z*3.59f,.041f,cooper);
            p.rod(o0+u*.448f+z*3.59f,o0+z*3.59f,.041f,cooper);
            p.rod(o0+u*.448f+z*.46f,o0+z*.21f,.043f,cooper);
            m.stroke(o0+z*.384f,o0+z*1.16f+u*.82f,o0+z*1.288f-u*.36f,o0+z*1.758f+u*.113f,.049f,jeliz);
            m.stroke(o0+z*1.748f+u*.104f,o0+z*2.217f+u*.531f,o0+z*3.169f-u*.224f,o0+z*3.316f+u*.264f,.046f,jeliz);
            if(!p.lod)for(int j=0;j<9;j++){
                float h=.728f+j*.308f,r=.261f+.072f*sinf(4.72f*h);
                m.ellipse(o0+z*h+u*r-Y*.026f,.134f,.047f,cooper,1.077f*s*side,12);
            }
        }
    }
    m.ellipse(o-Y*.392f,.212f,.216f,jeliz);
    m.rosette(o-Y*.419f,.184f,6,brass,jeliz);
    for(int j=0;j<2;j++)p.box({0,-.117f,.071f+7.342f*j},{1.441f,.767f,.165f},cooper);
}
void altavoz(Part& p){
    for(int i=0;i<3;i++){
        float a=-.108f*i;
        V o{0,i*.038f,-.611f*i};
        V z=Z*cosf(a)+Y*sinf(a),y=cross(z,X);
        p.prism(o,X*.917f,y*.791f,z*.607f,negro);
        for(int j:{-1,1}){
            p.prism(o+z*(.28f*j),X*.937f,y*.813f,z*.054f,iron);
            if(!p.lod){
                V q=o-y*.408f+X*(j*.207f);
                p.tube(q,q-y*.018f,.176f,.182f,blackIron.dim(.407f),13);
                p.ring(q-y*.021f,X*.184f,z*.184f,.011f,plinth,18,4);
                p.tube(q-y*.039f,q-y*.087f,.082f,.042f,negro,11);
            }
        }
        if(!p.lod)for(int k=0;k<12;k++){
            V c=o+z*(.042f*(k-5.5f))-y*.456f;
            p.beam(c-X*.437f,c+X*.437f,.011f,iron);
        }
    }
    p.rod(Z*.327f,Z*1.039f,.061f,negro);
}
void madera(Part& p){
    V q{0,3.081f,-.782f};
    p.box(q,{17.811f,7.117f,1.388f},rosewood);
    p.block(q,{17.811f,7.117f,1.388f},rosewood.c);
    if(!p.lod){
        Rng g(2356);
        for(int i=0;i<89;i++){
            float x=(i-44)*.2f;
            float cut=g(.621f,5.666f);
            for(int j=0;j<2;j++){
                float a=j?cut:-.5f,b=j?6.641f:cut;
                p.box({x,.5f*(a+b),-.057f},{.197f,b-a-.004f,.114f},Mat(g.pick({0xce834a,0xac6337,0xcb8142,0xbd7442,0xc8814a,0xc97538}),.018f,40));
                for(float t:{a+.046f,b-.046f})p.cyl({x+.059f,t,.0f},.011f,.004f,iron,5);
            }
        }
        for(int j=-7;j<=7;j++){
            p.box({j*1.183f,-.486f,-.716f},{.171f,.082f,1.131f},timber);
            Mural m(p);m.ellipse({j*1.183f,-.532f,-.579f},.058f,.112f,cooper);
        }
    }else p.box({0,3.074f,-.057f},{17.776f,7.134f,.114f},Mat(0xbd7442,.037f,40));
    p.box({0,-.509f,-.073f},{18.041f,.134f,.168f},timber);
    p.box({0,-.594f,-.046f},{18.057f,.078f,.036f},cooper);
    p.box({0,-.514f,-.921f},{17.916f,.074f,.081f},cooper);
    for(int j=-4;j<=4;j++){
        V o{1.754f*j,-.314f,.178f};
        V dir{-.208f*j,1.f,.357f};
        faro(p,o,dir,.098f,foco);
        p.cyl(o-Z*.113f,.104f,.14f,bronze,9);
        p.lamp(o+Y*.477f+Z*.149f,miel*1.436f,5.64f,1.181f);
    }
    for(float side:{-1.f,1.f}){
        V a{side*8.951f,2.471f,0},b=a+X*side*2.63f+Z*suelo;
        escaleras(p,b,a,2.017f,7,false);
        for(float sign:{-1.f,1.f})rail(p,a+Y*sign*.954f,b+Y*sign*.954f,.91f,bronze);
        for(int k=0;k<3;k++){
            V q{8.294f*side,.691f+2.697f*k,0};
            if(k==1)continue;
            p.box(q+Z*3.937f,{.441f,.445f,7.913f},timber);
            p.box(q+Z*.217f,{.613f,.739f,.417f},cooper);
        }
        V a0{8.517f*side,-.366f,7.817f},a1=a0+Y*7.171f;
        p.beam(a0,a1,.576f,cochineal);
        bulbs(p,a0+X*.366f*side,a1+X*.366f*side,.381f,.082f,foco,4.17f);
        for(float y:{.294f,2.142f,4.677f,6.481f}){
            V l{0,y,8.041f};
            p.beam(l,l+X*side*8.26f,.117f,iron);
            V start=l+X*side*(y>4?6.81f:5.208f);
            p.rod(start-Z*.549f,start,.041f,negro);
            faro(p,start-Z*.412f,unit(V{side*(-.659f),.117f,-1}),.176f,alba);
        }
    }
    V b{0,3.197f,8.331f};
    p.box(b,{17.816f,7.811f,.316f},rosewood);
    p.block(b,{17.816f,7.811f,.316f},rosewood.c);
    for(float s:{1.f,-1.f}){
        V x=X*8.929f*s,u=-Y*4.007f,v=Y*4.007f,z=Z*2.282f;
        p.quad(b+x+u,b+x+v,b+z+v,b+z+u,Mat(0x392d42,.017f,Metal));
        p.tri(b+z+v,b+v,b+x+v,vino);
        for(int j=0;j<5;j++){
            V a=b+u+Y*j*2.004f;p.beam(a+x,a+z,.107f,negro);
        }
    }
}
void marquesina(Part& p){
    // The scroll follows a shallow bell curve that rises over the gilt sunburst.
    auto profile=[&](float t){
        float d=fabsf(t);
        return 8.379f+1.396f*sq(cosf(t*PI*.51f))+.421f*expf(-sq(t*8.42f))
            +.194f*expf(-sq((d-.468f)*13))-.153f*expf(-sq((d-.616f)*16))+.329f*expf(-sq((d-.978f)*38));
    };
    int n=p.lod?42:127;
    for(int j=0;j<n;j++){
        float a=2.f*j/n-1.f,b=2.f*(j+1)/n-1.f;
        V l{a*8.957f,-.654f,profile(a)},r{b*8.957f,-.654f,profile(b)},d=Y*.323f;
        V u{l.x,l.y,7.584f},v{r.x,r.y,7.584f};
        p.quad(u,v,r,l,Mat(0x9b4024,.011f,Wood));
        p.quad(u+d,l+d,r+d,v+d,timber);
        p.quad(l,r,r+d,l+d,cochineal);
        p.beam(l,r,.19f,.18f,vino);
        p.rod(l-Y*.081f-Z*.061f,r-Y*.081f-Z*.061f,.043f,cooper);
        if(!p.lod)p.rod(l-Y*.021f-Z*.261f,r-Y*.021f-Z*.261f,.016f,brass);
    }
    p.box({0,-.531f,7.583f},{17.984f,.419f,.196f},brass);
    p.box({0,-.627f,7.442f},{17.793f,.117f,.131f},cochineal);
    for(int k=-17;k<=17;k++){
        V u{k*.527f,-.831f,profile(k/17.f)-.071f};
        p.bulb(u,.061f,foco,6.681f,1);
        if(!p.lod)p.ball(u,.056f,Mat(foco,2.973f,Opal),8,5);
    }
    for(int k=-9;k<=9;k++){
        V o{k*.792f,-.439f,7.183f};
        faro(p,o,V{-.04f*k,.521f,-1},.139f,k%2?foco:alba);
        p.rod(o,o+Z*.42f,.04f,iron);
        p.lamp(o+Y*.431f-Z*.553f,(k%2?foco:alba)*.943f,8.441f,2.746f);
    }
    Mural m(p);
    for(int side:{-1,1}){
        auto at=[&](float x,float z){return V{x*side,-.719f,z};};
        m.stroke(at(1.231f,8.433f),at(1.92f,9.93f),at(2.82f,7.49f),at(3.564f,8.742f),.037f,brass);
        m.stroke(at(2.761f,8.249f),at(3.29f,7.922f),at(4.338f,7.527f),at(5.172f,8.081f),.029f,brass);
        for(int k=0;k<5;k++){
            V o=at(4.817f+.818f*k,7.768f);
            m.rosette(o,k%2?.186f:.241f,6,cooper,brass);
        }
    }
    m.rosette({0,-.773f,8.951f},.672f,9,cooper,brass);
    letras(p,{0,-.789f,7.777f},X,Z,"PLAZA DE LA CRUZ",5.163f,.436f,brass,true,.084f,false,.109f);
}

}
