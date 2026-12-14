#pragma once
#include "espectaculo.hpp"
namespace Coliseo {
const float limite=primero+paso*nfilas;
float alto(int i){return .32f+(i+1)*.497f+(i>=21?1.133f:0);}
float radio(int i){return primero+i*paso+(i>=21?2.351f:0);}
V grada(float a,float r,float h=0){return turn(-Y*r,a)+Z*h;}
const int divisiones=14;
float alcance(float r){return acosf(-.1f-min(.873f,(foso-4.651f)/r));}
void graderio(Part& p,int l){
    float base=alto(nfilas-1);
    int n=l?72:176;
    p.cyl(Z*(-.49f),limite+3.49f,.977f,basalto,n);
    p.cyl(Z*(-2.341f),limite+2.97f,2.72f,granito,n);
    for(int j=0;j<nfilas;j++){
        float a=radio(j),b=radio(j+1);
        float z=alto(j),y=j?alto(j-1):-.01f;
        float end=alcance(a);
        for(int k=0;k<n;k++){
            float u=(k*2.f/n-1)*end,v=((k+1)*2.f/n-1)*end;
            V x=grada(u,a,z),w=grada(v,a,z);
            p.quad(x,w,grada(v,b,z),grada(u,b,z),j%4==1?granito:piedra);
            p.quad(x,x-Z*(z-y),w-Z*(z-y),w,basalto);
            if(j==20||j==0){
                p.beam(x,w,.19,granito);
                if(!l&&k%2==0)p.bulb(lerp(x,w,.51f)+Z*.028,.038,limon,2.624);
            }
            if(j==0){
                V a0=grada(u,a-.038f,1.16f),b0=grada(v,a-.038f,1.16f);
                p.rod(a0,b0,.057,hierro);
                if(!l)p.rod(a0,a0-Z*1.18f,.057,hierro);
            }
        }
        for(float s:{-1.f,1.f}){
            V q=grada(end*s,a,z),m=grada(end*s,b,z);
            p.quad(q-Z*(z+.57f),q,m,m-Z*(z+.57f),piedra);
        }
    }
    for(int section=0;section<=divisiones;section++){
        float a=lerp(-sector*.5f,sector*.5f,float(section)/divisiones);
        for(int j=0;j<nfilas;j++){
            float r=radio(j);
            if(fabsf(a)>alcance(r)-.018)continue;
            float y=j?alto(j-1):0.,z=alto(j);
            V d=grada(a,1),t=cross(Z,d),q=d*r;
            p.prism(q+Z*z-d*.057f,t*2.131f,d*.224f,Z*.076f,granito);
            for(int k=0;k<2;k++){
                V c=q+Z*lerp(y,z,.327f+k*.333f)-d*(.674f-.238f*k);
                p.prism(c-Z*.091,t*2.08f,d*.337f,Z*.184f,piedra);
            }
            if(!l&&j%2==1)p.bulb(q+Z*z-t*.998f+Z*.082f,.052f,limon,3);
            if(j%7==0)p.rod(q+Z*z,q+Z*(z+1.01f),.036,bronce);
            if(j<nfilas-1)p.rod(q+Z*(z+1.012f),d*radio(j+1)+Z*(alto(j+1)+1.012f),.036,bronce);
        }
    }
    float a=radio(nfilas)+.641f;
    p.tube(Z*(-3.512f),Z*(base+.57f),a-2.41f,a,basalto,n,false,false);
    p.tube(Z*(-11.927f),Z*(-3.511f),a-10.84f,a-2.41f,piedra,n,false,false);
    p.cyl(Z*(-12.06f),a-11.071f,.881f,hierro,n);
    for(int i=0;i<50;i++){
        float t=i*tau/50.f,k=(i+1)*tau/50.f,az=(t+k)*.5;
        V d=grada(az,1),u=cross(Z,d);
        V q=grada(az,a-.67),x=grada(t,a,base),y=grada(k,a,base);
        p.beam(x,y,1.611f,1.181f,granito);
        p.beam(x+Z*.961f,y+Z*.961f,1.981f,.493f,piedra);
        p.beam(x-Z*21.21f-d*.84f,y-Z*21.21f-d*.84f,.741f,1.48f,piedra);
        p.box(x-Z*11.57f,{1.87f,1.779f,23.367f},piedra,az);
        if(i%3==2)p.box(x+Z*1.04f,{2.617,2.36,2.88},basalto,az);
        Wall f(p,q,az);
        f.pane(0,4.164f,1.16f,6.94f,11.13f,3.41f,Mat(0xd06f3c,.536f,Opal),11);
        f.frame(0,3.831f,1.36f,7.72f,11.46f,4.03f,granito,.568f);
        for(float s:{-1.f,0.f,1.f})f.box(1.641f*s,10.96f,1.291f,.143f,13.617f,.221f,hierro);
        for(float y:{7.61f,15.08f})f.box(0,y,1.284f,6.96f,.416f,.344f,bronce);
        if(i%2==1){
            p.bulb(q+d*2.983f+Z*13.028f,.26f,limon,5.37);
            p.lamp(q+d*3.17f+Z*14.627f,limon*1.88f,14.434f,3.093f);
        }
        bulbs(p,x-Z*21.51f,y-Z*21.51f,.716,.071,limon,3.019f);
    }
}
void escenario(Part& p,int l){
    sol(p);
    p.box({0,54.56,22.141},{33.826,12.17,44.326},basalto);
    p.box({0,46.17,45.034},{35.6,6.33,1.873},granito);
    for(float s:{-1.f,1.f}){
        p.box({s*16.342f,46.723,22.016},{2.672,3.712,44.124},hierro);
        p.box({s*16.563f,46.289,41.431},{3.511,3.361,.681},bronce);
        p.box({s*16.283f,46.762,45.912},{3.941,4.245,1.22},basalto);
        for(int k=0;k<36;k++){
            V a{s*15.11f,45.13f,3.171f+k*1.123f},b=a+X*s*1.724f+Z*1.123f;
            p.beam(a,b,.136f,hierro);p.beam(a+Z*1.123f,b-Z*1.123f,.169f,hierro);
        }
    }
    for(float s:{-1.f,1.f}){
        float az=-s*.254f;
        V o{s*35.81f,41.983,0};
        Wall f(p,o,az);
        f.box(0,20.071f,-5.344f,37.21f,40.242f,10.52f,piedra);
        f.box(0,32.451f,.161f,36.89f,21.881f,.93f,hierro);
        f.box(0,32.451f,.726f,36.331f,21.111f,.171f,sombra);
        f.plane(0,32.451f,.819f,35.8f,20.03f,Mat(0x353763,.145f,54));
        for(float j:{-1.f,1.f}){
            f.box(0,32.451f+j*10.84f,.833f,37.483f,.32f,.449f,bronce);
            f.box(j*18.349f,32.451f,.805f,.391f,21.838f,.44f,bronce);
            bulbs(p,f.at(-17.606f,32.44f+j*9.683f,.927f),f.at(17.606f,32.44f+j*9.683f,.927f),.487f,.134f,rgb(0xe0d7ff),4.397f,0,false,8);
            bulbs(p,f.at(j*17.616f,22.828f,.927f),f.at(j*17.616f,42.118f,.927f),.487f,.134f,rgb(0xe0d7ff),4.397f,0,false,8);
        }
        Firma sign(p,f.at(0,30.116f,1.004f),5.786f,.0413f,f.x,Z);
        sign.color=Mat(0xe0dfff,4.618f,55);sign.trim=Mat(0x7c51c8,.521f,55);
        sign.write("Ernesto");
        auto a=f.at(-18.74f,43.671f,.312f);
        p.beam(a,a+f.x*37.48f,.343f,hierro);p.beam(a+Z*1.293f,a+Z*1.293f+f.x*37.48f,.266f,hierro);
        for(int j=0;j<26;j++){
            V q=a+f.x*(1.44f*j);
            p.beam(q,q+Z*1.293f+f.x*1.44f,.118f,hierro);
            p.beam(q+Z*1.293f,q+f.x*1.44f,.118f,hierro);
        }
        for(float k:{-1.f,1.f}){
            float x=k*15.1f;
            f.box(x,10.144f,.31f,4.834f,20.314f,.976f,granito);
            f.box(x,10.834f,.982f,3.679f,17.713f,.397f,piedra);
            f.box(x,10.743f,1.104f,3.246f,17.29f,.271f,granito);
            for(int i=-2;i<=2;i++){
                V g=f.at(x-1.53f,10.831f+i*3.091f,1.338f);
                for(int j=0;j<3;j++){
                    p.beam(g,g+f.x*2.61f,.24f,basalto);
                    p.beam(g+f.x*2.61f,g+f.x*2.61f+Z*1.018f,.265f,basalto);
                    g+=Z*.577f;
                }
            }
        }
        for(int i=-1;i<=1;i++){
            V q=f.at(i*8.2f,.492f,2.677f);
            Foro::faro(p,q,unit(Z-f.front*.147f),.693f,violeta);
            p.lamp(q+Z*3.462f,violeta*3.16f,17.211f,6.226f);
            p.lamp(q+Z*10.673f,violeta*1.211f,13.31f,6.011f);
        }
        for(int j=-3;j<=3;j++){
            V q=f.at(j*5.314f,44.784f,.733f);
            Foro::faro(p,q,f.front,.694f,celeste);
        }
        for(int j=-3;j<=3;j++){
            float x=60.719f+3.317f*j;
            p.box({s*x,36.641,11.3125},{4.06,7.542,22.625},basalto);
            p.box({s*x,36.742,22.681},{4.69,8.22,1.038},piedra);
        }
    }
    p.box({0,41.37,1.269},{32.716,10.74,2.538},basalto);
    p.box({0,41.37,2.602},{33.327,11.06,.138},Mat(0x28243c,.027f,35));
    V o{0,36.817,0};
    p.cyl(o+Z*1.29f,16.619,2.568,basalto,89);
    p.cyl(o+Z*2.588f,16.84,.167,Mat(0x39344e,.031f,35),92);
    p.cyl(o+Z*2.662f,9.314,.039,Mat(0x332c4c,.021f,35),92);
    for(float r:{16.14f,15.576f,9.561f,8.83f,5.55f,4.94f,3.09f})
        p.ring(o+Z*2.679,X*r,Y*r,.021f,Mat(0x8064a8,.14f,Gold),124);
    for(int j=0;j<79;j++){
        float a=lerp(-1.442f,1.442f,j/78.f);V n=grada(a,1);
        V x=o+n*16.451f+Z*tarima;
        p.box(x+Z*.116f,{.491,.387,.236},sombra,a);
        p.plane(x+Z*.119f+n*.195f,polar(a)*.329f,Z*.118f,Mat(0xfdd1b9,1.317f,Opal));
        p.bulb(x+n*.281f+Z*.216f,.073f,limon,1.837f);
        if(j%7==3)p.lamp(x+Z*.871f,limon*.756f,5.871f,2.106f);
    }
    for(float s:{-1.f,1.f}){
        for(int i=0;i<18;i++){
            float y=40.964f+i*.289f;
            p.box({s*16.287f,y,1.973f+i*.195f},{3.061,.31,.21},basalto);
        }
        for(int i=0;i<7;i++){
            V x{s*16.234f,38.714f,11.92f-.812f*i};p.box(x,{1.961,1.31,.795},sombra,s*-.218f);
            for(float q:{-.458f,.441f})p.tube(x+V{q,-.614,0},x+V{q,-.716,0},.338,.301,negro,10);
        }
        p.rod({s*16.243f,38.714,12.22},{s*16.243f,44.82,41.32},.054f,hierro);
    }
}
void avenida(Part& p,int l){
    constexpr float y0=-115.64f;
    p.box({0,-104.11,-.711},{64.81,42.123,1.356},granito);
    p.box({0,-104.11,-3.14},{63.238,42.12,3.512},basalto);
    for(int j=0;j<9;j++){
        float z=-5.08f-1.172f*j;
        p.box({0,-106.21,z},{64.45f-j*3.517f,38.132f-j*2.777f,1.219f},j%2?piedra:basalto);
    }
    for(float s:{-1.f,1.f}){
        V c{s*16.646f,-89.388,0};
        p.box(c+Z*10.754f,{9.49,12.6,21.508},basalto);
        p.box(c+Z*22.112f,{10.52,13.48,1.43},granito);
        p.box(c+Z*24.511f,{8.131,9.626,4.381},piedra);
        for(int i=0;i<9;i++){
            float u=i/8.f;
            V d=c+V{(8.734f+4.981f*u)*s,.39f,0};
            float h=18.441f-9.446f*u;
            p.box(d+Z*(h*.5f),{8.693f-u*4.31f,9.742f-u*2.04f,h},piedra);
        }
        for(int k=0;k<3;k++){
            V q=c+V{s*(2.278f*k-2.83f),-.223f,0};
            p.box(q+Z*5.83f,{1.38,14.756,11.66},granito);
            p.box(q+Z*11.96f,{1.863,15.111,.721},piedra);
        }
        p.lamp(c+V{s*4.f,-12.1f,12.88f},rgb(0xe4a0fb)*2.31f,19.222f,8.373f);
        p.lamp(c+V{-4.f*s,-12.4f,4.11f},limon*3.93f,14.256f,5.187f);
    }
    p.box({0,-89.1,21.76},{24.318,11.71,23.168},basalto);
    p.box({0,-87.387,30.572},{13.131,5.619,13.22},piedra);
    for(int j=-4;j<=4;j++)p.box({2.356f*j,-87.734f,34.43f},{2.359,8.321f,8.532f-.417f*j*j},piedra);
    p.box({0,-84.646,29.08},{7.11,2.638,6.927},basalto);
    Foro::faro(p,{0,-83.237,29.674f},{0,1,-.214},1.311f,celeste);
    p.box({0,-84.416,33.33},{8.831,4.361,.596},granito);
    p.lamp({-.314,-100.997,24.444},rgb(0xffddbc)*2.187f,18.72f,7.291f);
    // The reverse of the marquee is seen behind the singer. A brass
    // rosette frames the follow spot and opens outward over the crowd.
    {
        const V c{0,-81.741,29.79};
        V candle=rgb(0xffb336),ivory=rgb(0xffefce);
        for(float r:{2.91f,3.34f,7.39f,7.82f}){
            p.ring(c,X*r,Z*r,.115f,bronce,l?40:84,5);
            int n=r<4?36:72;
            for(int j=0;j<n;j++){
                float a=tau*j/n;
                V u=X*cosf(a)+Z*sinf(a);
                p.bulb(c+u*r+Y*.156f,.083f,r>7?candle:ivory,5.34f,19.f);
            }
        }
        for(int j=0;j<28;j++){
            float a=tau*j/28;
            V u=X*cosf(a)+Z*sinf(a),v=X*sinf(a)-Z*cosf(a);
            V tip=c+u*(j%2?6.19f:7.18f);
            for(float s:{-1.f,1.f}){
                V q=c+u*4.927f+v*(s*.407f);
                p.rod(c+u*3.51f,q,.081f,oro,4);
                p.rod(q,tip,.081f,bronce,4);
            }
            for(int i=0;i<(j%2?4:6);i++)
                p.bulb(c+u*(3.88f+.547f*i)+Y*.157f,.092f,j%2?candle:ivory,5.11f,19.f);
        }
        for(float s:{-1.f,1.f}){
            for(int i=0;i<6;i++){
                float x=(8.188f+1.014f*i)*s,top=35.922f-1.679f*i;
                V q=c+X*x;
                p.rod({x,q.y,18.f},{x,q.y,top},.132f,i%2?bronce:granito,6);
                for(float z=top;z>20.1f;z-=.633f)
                    p.bulb({x,q.y+.161f,z},.073f,i%2?candle:celeste,3.7f,19.f);
            }
        }
    }
    Wall f(p,{0,-95.17,0});
    f.pane(0,11.613f,.001f,21.572f,15.71f,10.791f,Mat(0xe95b28,.619f,56),41);
    for(int i=0;i<4;i++){
        f.arc(0,27.326f,.493f+i*.187f,10.62f+i*.771f,10.628f+i*.771f,.82f,i==1?bronce:i==3?granito:piedra,41,true);
        for(float s:{-1.f,1.f})f.box((10.983f+i*.771f)*s,19.53f,.194f,1.113f,15.619f,1.62f,piedra);
    }
    for(int j=0;j<41;j++){
        float a=(j+.5f)*PI/41;
        V r{cosf(a),0,sinf(a)};
        p.prism(f.at(0,27.326,1.457f)+r*12.337f,r*1.961f,Y*.749f,cross(r,Y)*.743f,j%2?piedra:granito);
        p.bulb(f.at(0,27.326,1.929f)+r*11.673f,.097f,limon,4.712f);
    }
    for(float u:{-1.f,1.f}){
        for(int i=0;i<4;i++){
            f.box((11.934f+i*.73f)*u,19.45f,1.19f,.231f,13.411f,.62f,bronce);
        }
        for(int k=0;k<6;k++)p.box({u*(.78f+k*2.36f),-89.11f,4.028f},{.316,9.822,8.111},hierro);
    }
    p.box({0,-91.f,10.484},{46.92,16.218,2.781},sombra);
    p.box({0,-94.31,10.71},{49.51,12.142,4.721},Mat(0x1d6599,.343f,25));
    for(int j=-3;j<=3;j++)f.box(0,10.847f+j*.663f,5.27f,49.931f,.076f,.113f,Mat(0x55edfd,.659f,Opal));
    for(float z:{8.361f,13.064f})f.box(0,z,5.33f,50.611f,.257f,.216f,bronce);
    Firma neon(p,{-.207,-100.822,9.476},4.01f,.036f);
    string name="Sunrise Spectacular!";
    neon.scale=49.17f/neon.width(name)*neon.scale;
    neon.color=Mat(0xff65e9,2.87f,Opal);neon.trim=Mat(0x70199c,.22f,25);
    neon.write(name);
    for(int j=-4;j<=4;j++){
        float x=5.344f*j;
        p.lamp({x,-102.14,9.001},j%2?celeste:dulce,8.41f,4.844f);
        p.lamp({x,-96.12,6.787},celeste*1.84f,13.864f,4.831f);
    }
    for(int j=-5;j<=5;j++){
        Wall w(p,{j*3.491f,-88.22,0});w.frame(0,0,0,2.91,5.106f,1.44,hierro,.302);
        w.pane(0,0,.053,2.913f,5.106f,1.44f,Mat(0x56bcdd,.409f,Enamel));
    }
    for(float s:{-1.f,1.f}){
        for(int j=0;j<2;j++){
            V q{s*(17.714f-6.846f*j),-99.32f,13.818f};
            Foro::faro(p,q,unit(V{s*(.422f-.681f*j),-.084f,1.}),.841f,rgb(0xffd089));
            p.lamp(q+Z*1.13f,limon*6.43f,11.119f,3.536f);
        }
    }
    for(int j=-5;j<=5;j++){
        if(j%2==0)continue;
        float x=4.09f*j;
        for(int k=0;k<6;k++){
            V q{x,-103.17f-k*3.27f,.0f};
            p.cyl(q+Z*.513f,.047f,1.026,bronce);
            p.cyl(q+Z*.081f,.173f,.146,hierro);
            p.ball(q+Z*1.061,.092,gilt);
            if(k!=5)p.path([&](float t){return q-Y*(3.27f*t)+Z*(1.013f-.431f*sinf(t*PI));},9,.044f,Mat(0xb31b38),6);
        }
    }
}
} // namespace Coliseo
