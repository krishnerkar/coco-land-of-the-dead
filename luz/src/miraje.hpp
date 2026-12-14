#pragma once
#include "cruz.hpp"
// A stacked set along a single plumb line, from the reflecting pools to the ballroom.
namespace Torre {
using Oficio::ashlar;
using Oficio::letras;
constexpr float yaw=1.334f, zbase=-5.01f, crown=249.62f;
const Pose site({-88.f,181.f,zbase},yaw);
const Pose roof=site*Pose({0,0,crown});
const V tea=rgb(0xffba65),candle=rgb(0xffda88),dawn=rgb(0xffeece),violet=rgb(0x9785ff),chill=rgb(0x738eff),lagoon=rgb(0x35e0ff);
const Mat calcita(0xcfaa82,.002f,41),pink(0xb18a6d,.002f,41),khaki(0xc69a6c,.003f,Stone),
    oro(0xd5a358,.036f,Gold),ribete(0xf6d29c,.014f,41),junta(0x805949,.012f,Stone),
    opal(0xffd17b,2.39f,Opal),floorMat(0xbd9275,.002f,37),copper(0x97622e,.003f,Gold),
    goldTrim(0xde993a,.048f,Gold),onyx(0x301c23,.002f,Enamel),ink(0x382c38,.0f,Metal),
    roofTile(0x8d392a,.01f,Tile),patina(0x416052,.01f,Metal),lago(0x42c5ef,.13f,42);
void palmera(Part& p){
    int n=p.lod?5:16;
    auto at=[](float u){return X*(.46f*u*u+.052f*sinf(PI*3*u))+Y*(.278f*u-.1f*u*u)+Z*(9.11f*u);};
    for(int j=0;j<n;j++){
        float a=j/float(n),b=(j+1.f)/n;
        float r=.229f-.071f*a+.066f*sq(1-a);
        Mat bark(j%3?0x715037:0x5d432e,.008f,Wood);
        p.tube(at(a),at(b)+Z*.028f,r,r*.918f,bark,p.lod?6:12,false);
        if(!p.lod)for(int k=0;k<4;k++){
            V c=at(lerp(a,b,.25f*k));p.tube(c,c+Z*.035f,r*.996f,r*1.037f,Mat(0xa88053,0,Wood),10,false);
        }
    }
    V c=at(1);Rng g(573);
    for(int j=0;j<21;j++){
        V d=polar(j*2.401f),w=cross(Z,d);
        float low=j/20.f,span=g(2.396f,3.615f)*(.923f+.107f*low-.484f*sq(low));
        float sag=lerp(4.235f,1.623f,low),up=lerp(2.719f,4.275f,low);
        auto frond=[&](float u){return c+d*(span*u)+Z*(up*u-sag*u*u)+w*(.299f*sinf(6.16f*u+j)*u);};
        Mat blade(g.pick({0x20442eu,0x344b25u,0x3b6325u,0x41642fu,0x44592bu,0x4d5f29u}),.044f,Leaf);
        int steps=p.lod==0?31:p.lod==1?11:6;
        for(int k=0;k<steps;k++){
            float a=k/float(steps),b=(k+1.f)/steps;
            V ca=frond(a),cb=frond(b);
            if(!p.lod)p.beam(ca,cb,.042f,.031f,Mat(0x8c8d4d,.012f,Leaf));
            auto tip=[&](float q,float s){
                float r=sqrtf(max(0.f,sinf(q*PI)));
                return frond(q)+(w*(s*.379f)+d*(q*.52f+.141f)-Z*(.54f*q+.064f))*r;
            };
            for(float s:{-1.f,1.f}){
                V a1=tip(a,s),b1=tip(b,s);
                if(!p.lod&&g.yes(.72f))b1=lerp(a1,b1,g(.336f,.919f))+d*g.s(.082f)-Z*g(.012f,.156f);
                p.quad(ca,cb,b1,a1,blade.dim(g(.718f,1.231f)));
            }
        }
        if(j%2==0)for(int k=1;k<=10;k++){
            V v=frond(k*.0971f)-Z*.071f;
            p.bulb(v,.047f,dawn,4.728f,1);
            if(!p.lod)p.ball(v,.038f,opal,5,3);
        }
        if(j%3==2)p.ball(c+d*.259f-Z*.147f,{.197f,.172f,.234f},Mat(0x714436),7,5);
    }
    p.lamp(c-Z*.727f,candle*1.819f,5.656f,1.877f);
}
void clave(Part& p){
    const Mat dark(0x40262c,.003f,Gold);
    p.revolve({},{{.211f,0},{.211f,.076f},{.162f,.11f},{.146f,.516f},{.108f,.611f},{.089f,1.521f},{.072f,3.814f},{.149f,3.884f},{.117f,3.991f},{.058f,4.161f}},dark,p.lod?6:12);
    p.ring({0,0,4.421f},X*.352f,Z*.343f,.054f,dark,20,6,.416f,5.38f);
    V last{0,0,3.992f};
    for(int j=0;j<=32;j++){
        float a=(j/32.f)*tau;
        V q{.171f*sinf(a)-.107f*cosf(a),-.015f,4.339f+1.027f*sinf(a*.53f)};
        p.rod(last,q,.037f,dark,6);last=q;
    }
    for(float side:{-1.f,1.f}){
        V o{side*.731f,0,3.184f};
        p.ring({side*.533f,0,3.814f},X*(side*.282f),Z*.276f,.039f,dark,16,6,-.981f,PI);
        p.rod({0,0,4.328f},{side*.586f,0,4.086f},.037f,dark,5);
        p.rod(o+Z*.19f,o+Z*.491f,.022f,dark,5);
        p.ball(o,{.237f,.237f,.311f},opal,10,7);
        p.tube(o+Z*.219f,o+Z*.326f,.21f,.069f,dark,9);
        if(!p.lod)for(int j=0;j<7;j++){
            p.ring(o,polar(tau*j/7,.249f),Z*.324f,.013f,copper,11,5,-PI*.5f,PI*.5f);
        }
        p.rod(o-Z*.334f,o-Z*.422f,.048f,dark);
        p.bulb(o,.243f,candle,3.413f,1);
    }
    p.lamp(Z*3.167f,candle*2.104f,9.633f,1.979f);
}
void apliques(Part& p,V c,V right,V up,float scale,Mat stone){
    // Raised guitar silhouettes for the niches flanking each portal.
    V normal=unit(cross(right,up));V r=right*scale,h=up*scale,b=normal*scale;
    int n=p.lod?18:54;
    auto contour=[&](float t){
        float x=cosf(t),y=sinf(t);
        float rad=(.47f-.067f*x-.21f*expf(-sq((x-.033f)*3.67f)));
        return c+r*(rad*y)+h*(.719f*x);
    };
    for(int j=0;j<n;j++){
        V a=contour(tau*j/n),d=contour(tau*(j+1)/n);
        p.quad(a-b*.079f,d-b*.079f,d+b*.052f,a+b*.052f,stone.dim(.73f));
        p.tri(c+b*.052f,a+b*.052f,d+b*.052f,stone);
        if(!p.lod)p.rod(a+b*.049f,d+b*.049f,.024f*scale,stone,6);
    }
    p.prism(c+h*1.227f,r*.162f,-b*.146f,h*1.866f,stone);
    p.prism(c+h*2.127f,r*.266f,-b*.166f,h*.437f,stone);
    p.prism(c-h*.298f+b*.091f,r*.359f,-b*.089f,h*.066f,stone.dim(.761f));
    p.tube(c+h*.048f+b*.054f,c+h*.048f+b*.068f,.133f*scale,.132f*scale,stone.dim(.22f),19);
    if(!p.lod)for(int j=0;j<4;j++){
        V o=c+b*.111f+r*((j-1.5f)*.032f);
        p.rod(o-h*.311f,o+h*2.247f,.006f*scale,copper);
    }
}
void reja(Part& p,Wall f,float u,float z,float w,float h,float out,Mat trim,Mat pane,bool hero=false){
    float r=w*.5f;int n=p.lod?9:20;
    f.pane(u,z,out,w,h,r,pane,n);f.frame(u,z,out+.032f,w,h,r,trim,hero?.28f:.149f);
    if(p.lod>=2)return;
    float dy=hero?.117f:.072f;
    if(hero||!p.lod){
        f.arc(u,z+h,out+.127f,r+.21f,r+.21f,hero?.242f:.081f,trim,n*2,true);
        f.arc(u,z+h,out+.142f,r*.947f,r*.947f,.047f,trim.dim(.672f),n);
        f.box(u,z+h,out+.107f,w,.062f,.064f,trim.dim(.657f));
    }
    int count=hero?9:3;
    for(int i=1;i<count;i++)f.box(u+(i/float(count)-.5f)*w,z+h*.5f,out+dy,.037f,h,.048f,copper);
    int rows=(int)(h/(w/count)*.9f);
    for(int j=1;j<rows;j++)f.box(u,z+h*(j/float(rows)),out+dy,w,.043f,.032f,copper);
    V c=f.at(u,z+h,out+dy);
    int fans=hero?12:6;
    if(hero||!p.lod){
        for(int i=1;i<fans;i++){
            V d=f.x*cosf(PI*i/fans)+Z*sinf(PI*i/fans);
            p.rod(c+d*(r*.196f),c+d*r,.033f,copper,6);
        }
        for(int i=1;i<=(hero?4:1);i++){
            float a=hero?r*(.24f*i):r*.611f;
            f.arc(u,z+h,out+dy+.035f,a,a,.054f,copper,n);
        }
    }
}
void greca(Part& p,V a,V b,V up,float height,Mat trim){
    if(p.lod)return;
    V x=unit(b-a);
    int n=max(1,int(dist(a,b)/height));V w=(b-a)/float(n);
    V d=up*height;
    p.beam(a,b,height*.061f,trim);p.beam(a+d,b+d,height*.061f,trim);
    for(int j=0;j<n;j++){
        V v=a+w*(float(j)+.064f)+d*.087f;
        V y=d*.822f,f=w*.848f;
        p.beam(v,v+f,height*.071f,trim);
        p.beam(v,v+y,height*.071f,trim);
        p.beam(v+y,v+y+f,height*.071f,trim);
        p.beam(v+y+f,v+y*.288f+f,height*.071f,trim);
        p.beam(v+y*.288f+f,v+y*.288f+f*.338f,height*.071f,trim);
        p.beam(v+y*.288f+f*.338f,v+y*.644f+f*.338f,height*.071f,trim);
        p.beam(v+y*.644f+f*.338f,v+y*.644f+f*.758f,height*.071f,trim);
    }
}
void tambor(Part& p,V o,float r,int n,float h,float width,Mat face,Mat pane,bool grille,bool illuminated){
    int l=p.lod;
    float d=r*cosf(PI/n);
    p.tube(o,o+Z*h,r,r,face,n,true,false,PI/n);
    p.cyl(o+Z*.051f,r*1.056f,.383f,ribete,n);
    p.cyl(o+Z*(h-.297f),r*1.051f,.516f,calcita,n);
    p.cyl(o+Z*h,r*1.073f,.161f,junta,n);
    for(int j=0;j<n;j++){
        float angle=j*tau/n;
        V off=turn(-Y,angle);
        Wall a(p,o+off*d,angle);
        float rise=h*(illuminated?.19f:.161f),v=(h-2*rise-width*.5f);
        if(grille)reja(p,a,0,rise,width,v,.032f,ribete,pane);
        else{
            a.pane(0,rise,.033f,width,v,width*.5f,pane);
            a.frame(0,rise,.11f,width,v,width*.5f,khaki,.219f);
        }
        if(l==0)for(float s:{-1.f,1.f})a.box(s*(width*.5f+.274f),h*.5f,.048f,.129f,h*.944f,.171f,junta);
        if(illuminated)p.lamp(a.at(0,rise+.246f,1.611f),tea*1.026f,7.653f,3.271f);
    }
}
constexpr float rise=54.467f;
float radius(float h){return 38.742f-7.483f*sat(h/167.43f);}
V elev(float u,float side,float inset=0.f){
    float h=5.136f+rise*u;
    float a=side*tau*u;
    return turn(-Y*(radius(h)+1.237f+inset),a)+Z*h;
}
Pose carriage(float u,float side){
    V o=elev(u,side);
    V e=unit(elev(u+.001f,side)-elev(u-.001f,side));
    V v=unit(cross(Z,e)),k=cross(e,v);
    return Pose(o,e,v,k);
}
void spiral(Part& p){
    // Two funicular lines cross inside paired transfer houses.
    for(float s:{-1.f,1.f}){
        int n=p.lod?196:520;
        for(int i=0;i<n;i++){
            float a=3.014f*i/n,b=3.014f*(i+1)/n;
            V c=elev(a,s),d=elev(b,s);
            V l=elev(a,s,-1.411f),r=elev(a,s,1.362f),t=elev(b,s,-1.411f),u=elev(b,s,1.362f);
            p.quad(l,r,u,t,ink);
            p.quad(l-Z*.379f,t-Z*.379f,u-Z*.379f,r-Z*.379f,junta);
            p.quad(r-Z*.387f,u-Z*.387f,u,r,ink);
            if(p.lod<2)p.beam(r-Z*.346f,u-Z*.346f,.167f,oro);
            if(p.lod==0){
                for(float off:{-.683f,.683f})p.beam(elev(a,s,off)+Z*.034f,elev(b,s,off)+Z*.034f,.091f,.123f,iron);
                if(i%2==0)p.beam(r+Z*.104f,l+Z*.131f,.096f,.26f,copper);
                p.beam(r+Z*.689f,u+Z*.689f,.061f,copper);
                p.beam(r+Z*.047f,r+Z*.695f,.045f,bronze);
            }
        }
        for(int j=0;j<102;j++){
            float u=(j+.437f)/34;
            V q=elev(u,s,1.351f);
            p.lamp(q+Z*.631f,tea*1.627f,9.636f,2.621f);
            if(!p.lod)p.bulb(q+Z*.302f,.043f,candle,2.411f,1);
        }
    }
    for(int j=1;j<=6;j++){
        float a=(j%2?PI:0);
        V q=elev(j*.5f,1);
        Wall f(p,q,a);

        f.box(0,.727f,0,4.377f,5.433f,4.138f,calcita);
        f.box(0,-1.796f,0,4.776f,.528f,4.435f,pink);
        f.box(0,3.573f,0,4.839f,.426f,4.484f,khaki);
        f.box(0,3.994f,0,4.514f,.346f,4.234f,ribete);
        reja(p,f,0,-.749f,1.449f,2.107f,2.119f,khaki,opal);
        p.lamp(f.at(0,-.713f,3.219f),tea*1.57f,6.777f,2.163f);
        if(j>1)p.beam(f.at(0,-2.f,.219f),elev(j*.5f-1.f,1),1.574f,2.917f,pink);
    }
}
void tren(Part& p,int idx){
    float w=2.087f,h=2.046f;
    Mat body(idx==0?0xb56a21:0x39596d,.022f,Enamel);
    p.box({0,0,.491f},{5.917f,w,.781f},body);
    p.box({0,0,h},{5.981f,2.172f,.227f},body);
    p.box({0,0,h+.118f},{5.774f,1.92f,.173f},copper);
    p.box({0,0,1.433f},{5.691f,w*.883f,1.151f},Mat(0xffdf87,.977f,Opal));
    if(!p.lod)for(float s:{-1.f,1.f}){
        for(int j=-4;j<=4;j++)p.box({.706f*j,s*.967f,1.386f},{.086f,.138f,1.26f},body);
        p.box({0,s*1.073f,.874f},{5.867f,.065f,.082f},oro);
        for(int k:{-1,1})p.tube({k*1.816f,s*.907f,.202f},{k*1.816f,s*1.097f,.202f},.256f,.256f,ink,9);
    }
    for(float s:{-1.f,1.f}){
        V o{2.958f,.71f*s,.602f};p.ball(o,.112f,opal);p.bulb(o+X*.141f,.213f,dawn,12,1);
        p.bulb({-3.f,s*.71f,.579f},.109f,rgb(0xff4532),6);
    }
    p.lamp({4.017f,0,1.382f},candle*4.997f,12.341f,3.43f);
}


void fuste(Part& p){
    Rng g(122149);
    int l=p.lod;
    float rb=radius(0),rt=radius(167.43f);
    float rx=rt*cosf(PI/12);
    int n=48;
    for(int j=0;j<n;j++){
        float a=(j-.5f)*tau/n,b=(j+.5f)*tau/n;
        V m=turn(-Y,a),t=turn(-Y,b);
        Mat stone=calcita.dim(g(.594f,.884f));
        for(int i=0;i<18;i++){
            float z0=i*167.43f/18,z1=(i+1)*167.43f/18;
            p.quad(m*radius(z0)+Z*z0,t*radius(z0)+Z*z0,t*radius(z1)+Z*z1,m*radius(z1)+Z*z1,stone.dim(g(.92f,1.039f)));
        }
        if(j%2==0){
            V d=turn(-Y,tau*j/n);
            p.lamp(d*(rb+2.788f)+Z*1.349f,candle*1.356f,20.36f,7.244f);
            for(int phase=0;phase<4;phase++){
                float h=(phase+.39f)*41.291f;
                V k=turn(d,.2f*sin(phase*1.26f));
                V q=k*(radius(h)+9.118f)+Z*h;
                p.lamp(q,(phase%2?chill:violet)*.372f,29.918f,14.636f);
            }
        }
    }
    p.cyl(-Z*6.675f,40.172f,13.29f,pink,80);
    p.cyl(-Z*.382f,41.776f,.849f,khaki,80);
    p.cyl(-Z*.165f,42.116f,.225f,ribete,80);
    p.cyl(-Z*6.523f,41.287f,11.792f,junta,80);
    for(int i=0;i<52;i++){
        float a=tau*(i+.5f)/52;
        V d=turn(-Y,a);
        Wall f(p,d*41.379f-Z*9.f,a);
        f.pane(0,0,.032f,4.299f,5.19f,2.1495f,Mat(0x7b4e45,.0f,Stone));
        f.frame(0,0,.068f,4.299f,5.19f,2.1495f,ribete,.255f);
        p.box(d*41.218f-Z*8.311f,{4.922f,.938f,2.116f},plinth,a);
    }
    for(int step=0;step<6;step++)p.block({0,0,(step+.5f)*37.2f},{48,48,37.2f},calcita.c,step*.427f);
    p.cyl(Z*159.f,30.933f,17.778f,pink,56);
    p.cyl(Z*192.1f,21.023f,77.44f,ink,40);
    for(int j=0;j<12;j++){
        float a=tau*j/12;
        V d=turn(-Y,a);float wide=2*(rt+.11f)*sinf(PI/12);
        V o=Z*167.429f+d*(rx-.67f);
        float zz=j%2?-1.976f:1.846f;
        Part lower(l),upper(l);
        Palacio::opening(lower,wide+.116f,19.111f+zz,4.968f,28.261f,1.797f,calcita,ribete);
        Palacio::opening(upper,wide+.191f,6.128f,5.586f,14.146f,2.194f,pink,calcita);
        p.append(lower,Pose(o,a));
        p.append(upper,Pose(o+Z*41.431f,a));
        Wall f(p,o,a);
        f.box(0,34.748f,0,wide+.866f,13.403f,1.983f,calcita);
        f.box(0,41.61f,0,wide+1.069f,.697f,2.378f,ribete);
        for(float s:{-1.f,1.f}){
            f.box(s*wide*.42f,26.918f,.886f,.853f,54.644f,.433f,ribete);
            f.box(s*wide*.423f,51.372f,.897f,1.683f,4.511f,.791f,calcita);
        }
        for(int k=-1;k<=1;k++)reja(p,f,k*3.156f,31.617f,1.791f,4.655f,1.006f,khaki,opal);
        f.box(0,1.914f,-4.57f+zz*.91f,wide-.12f,2.19f,10.28f,ink);
        f.box(0,41.091f,-4.376f,wide-.12f,.771f,10.28f,pink);
        p.lamp(f.at(0,33.142f,4.391f),tea*1.57f,16.71f,5.148f);
        p.lamp(f.at(5.864f,10.267f,4.33f),dawn*1.316f,17.986f,6.272f);
        p.lamp(f.at(-6.412f,44.061f,4.941f),dawn*1.86f,17.986f,7.824f);
        p.lamp(f.at(.0f,2.77f,-2.683f),tea*2.03f,10.736f,3.974f);
        p.lamp(f.at(.0f,47.779f,-4.681f),violet*.78f,10.736f,3.974f);
        p.box(f.at(0,19.61f+zz,-3.559f),{11.84f,.911f,1.273f},copper,a);
        if(l<2){
            for(float k:{-1.f,1.f}){
                p.rod(f.at(3.921f*k,1.411f,-4.181f),f.at(3.921f*k,20.671f,-4.181f),.156f,iron);
                p.rod(f.at(3.921f*k,1.411f,-3.477f),f.at(3.921f*k,17.411f,-3.477f),.094f,bronze);
                p.rod(f.at(3.921f*k,16.321f,-4.213f),f.at(.0f,24.411f+zz,-4.213f),.17f,ink);
            }
            bulbs(p,f.at(-4.731f,19.734f+zz,-2.991f),f.at(4.731f,19.734f+zz,-2.991f),.231f,.127f,dawn,3.18f,.0f,true,1);
            for(int k=-3;k<=3;k++)f.box(k*1.196f,3.721f+zz,-3.662f,1.061f,2.209f,.124f,opal.lit(1.17f));
        }
    }
    p.cyl(Z*168.371f,30.71f,2.101f,calcita,64);
    p.cyl(Z*221.846f,31.313f,2.073f,calcita,64);
    // Bell-shaped cornice, paneled drum and terraced crown.
    p.revolve({},{{30.918f,220.076f},{31.348f,220.573f},{31.24f,221.713f},{32.324f,223.713f},{34.177f,225.399f},
        {37.985f,227.591f},{44.281f,229.842f},{48.218f,230.411f},{48.384f,231.148f},{48.14f,231.861f},{48.286f,237.023f},
        {49.112f,237.953f},{49.619f,239.247f},{49.374f,239.76f}},pink,96);
    for(int j=0;j<64;j++){
        float a=tau*j/64;
        V d=turn(-Y,a),x=turn(X,a);
        V q=d*48.199f+Z*231.419f;
        p.box(q+Z*2.749f,{4.331f,.447f,5.246f},calcita,a);
        p.box(q+Z*2.749f+d*.244f,{3.791f,.224f,4.558f},junta,a);
        p.box(q+Z*2.796f+d*.317f,{3.418f,.147f,4.193f},khaki,a);
        p.box(q-x*2.338f+Z*2.891f,{.68f,.846f,5.642f},ribete,a);
        V a0=d*31.163f+Z*220.713f,a1=d*39.68f+Z*229.26f;
        p.beam(a0,d*34.728f+Z*225.967f,1.011f,1.411f,calcita);
        p.beam(d*34.69f+Z*225.724f,q-Z*1.198f,1.532f,1.523f,calcita);
        if(l<2){
            V c=q-Z*1.189f;
            p.rod(c,c-d*1.832f,.483f,khaki);
            p.ball(c,.523f,calcita,8,4);

            if(!l)greca(p,q-x*1.919f+Z*2.131f+d*.444f,q+x*1.919f+Z*2.131f+d*.444f,Z,1.873f,khaki.dim(.804f));
        }
        if(j%4==0){
            p.lamp(q+d*4.81f-Z*2.387f,violet*.976f,19.134f,11.18f);
            p.lamp(a0+d*3.987f-Z*.416f,tea*1.24f,13.12f,6.113f);
        }
    }
    p.cyl(Z*239.78f,49.98f,1.114f,ribete,96);
    p.tube(Z*240.186f,Z*248.987f,48.83f,43.62f,patina,96);
    p.cyl(Z*248.936f,44.732f,1.268f,khaki,96);
    p.cyl(Z*(crown-.229f),44.849f,.45f,floorMat,96);
    p.block(Z*239.466f,{68.582f,68.582f,17.847f},calcita.c);
    for(int j=0;j<112;j++){
        V d=polar(tau*j/112);
        p.beam(d*48.744f+Z*240.211f,d*43.619f+Z*248.817f,.128f,pink);
        p.bulb(d*49.966f+Z*240.11f,.082f,candle,3.413f,1);
    }
}
void portal(Part& p){
    // The niche, behind the arcade, is the end of the two sloping railways.
    float y=-49.473f;
    V o{0,y,0};
    Part arch(p.lod);
    Palacio::opening(arch,23.312f,8.132f,5.872f,16.912f,2.456f,calcita,ribete);
    p.append(arch,Pose(o));
    p.box(o+V{0,5.67f,16.877f},{23.47f,14.03f,.883f},calcita);
    p.box(o+V{0,5.41f,17.443f},{24.196f,14.253f,.48f},ribete);
    p.box(o+V{0,5.91f,17.843f},{23.76f,13.895f,.213f},junta);
    p.block(o+V{0,5.41f,16.397f},{23.74f,14.31f,2.156f},calcita.c);
    Wall a(p,o);
    for(int i=0;i<4;i++){
        float d=5.91f+i*.244f;
        a.frame(0,.01f,1.27f+i*.062f,d*2,8.121f,d,i%2?pink:ribete,.244f);
    }
    a.box(0,16.448f,1.631f,21.915f,2.626f,.851f,pink);
    a.box(0,16.859f,2.017f,22.33f,2.394f,.231f,ribete);
    a.box(0,16.828f,2.149f,21.784f,1.896f,.227f,khaki);
    a.box(0,16.817f,2.268f,21.142f,1.65f,.079f,Mat(0xffca71,.392f));
    if(p.lod<2)letras(p,a.at(0,16.807f,2.361f),X,Z,"SEIZE YOUR MOMENT",17.714f,1.104f,onyx,false,.0f,false,.073f);
    a.arc(0,8.132f,1.413f,5.483f,5.483f,.107f,oro,36,true);
    Wall inner(p,o+Y*8.146f);
    reja(p,inner,0,.35f,10.661f,7.991f,.176f,copper,Mat(0xffcc6c,1.136f,Opal),true);
    p.box(o+V{0,5.473f,.068f},{13.43f,11.897f,.183f},floorMat);
    p.box(o+V{0,4.347f,.187f},{4.633f,7.498f,.052f},Mat(0xb52b19,.036f,26));
    for(int j=-1;j<=1;j++)p.lamp(a.at(6.741f*j,15.897f,3.674f),candle*1.038f,7.986f,3.114f);
    if(!p.lod){
        // Fine tracery follows the fan at the head of the glass.
        for(int j=-18;j<=18;j++){
            float u=j*10.66f/37;
            float h=8.102f+sqrtf(5.328f*5.328f-u*u);
            inner.box(u,h*.5f,.282f,.013f,h,.021f,copper);
        }
        for(int j=3;j<48;j++){
            float h=j*13.403f/48;
            float w=2*sqrtf(5.328f*5.328f-sq(max(.0f,h-8.314f)));
            inner.box(0,h,.281f,w,.018f,.019f,junta);
        }
    }
    for(float s:{-1.f,1.f}){
        V a{o+V{-.487f*s,6.577f,.521f}},b{o+V{5.916f*s,6.577f,2.919f}};
        p.beam(a,b,1.031f,.244f,ribete);
        p.beam(a+Z*.261f,b+Z*.261f,1.137f,.178f,khaki);
        p.beam(a+Z*.588f-Y*.417f,b+Z*.588f-Y*.417f,.086f,bronze);
        for(int j=0;j<14;j++){
            float u=j/13.f;V d=lerp(a,b,u);
            p.rod(d-Y*.417f,d-Y*.417f+Z*.58f,.034f,copper);
            p.box({d.x,d.y,(d.z+.223f)*.5f},{.426f,1.108f,d.z},calcita);
        }
        V q=lerp(a,b,.791f)+Z*.513f;
        p.box(q+Z*.421f,{2.234f,.831f,.919f},patina);
        p.box(q+Z*1.053f,{2.123f,.784f,.632f},opal.lit(1.326f));
        p.box(q+Z*1.446f,{2.376f,.991f,.151f},oro);
        p.box(q+Z*1.648f,{2.103f,.918f,.261f},junta);
        for(int j=-3;j<=3;j++)p.box(q+V{.336f*j,-.396f,1.064f},{.046f,.082f,.747f},oro);
    }

    inner.box(0,.651f,.052f,10.316f,1.277f,.271f,khaki);
    p.lamp(o+V{0,6.63f,8.713f},tea*1.733f,15.329f,5.162f);
    p.lamp(o+V{0,-1.257f,5.717f},candle*1.363f,10.374f,3.772f);
    for(float s:{-1.f,1.f}){
        V o2=o+V{11.455f*s,0,0};
        float angle=-s*.731f;V f=polar(angle),e=cross(Z,f);
        V foot=o2+f*(s*4.644f);
        p.box(foot+Z*8.312f+e*2.133f,{9.46f,6.618f,16.831f},pink,angle);
        p.box(foot+Z*16.931f+e*2.133f,{9.786f,7.12f,.706f},calcita,angle);
        p.box(foot+Z*17.496f+e*2.133f,{10.116f,7.421f,.391f},ribete,angle);
        p.box(foot+Z*17.927f+e*2.133f,{9.914f,7.28f,.584f},junta,angle);
        Wall b(p,foot,angle);
        b.pane(0,.344f,1.286f,5.842f,9.811f,2.921f,junta);
        b.frame(0,.29f,1.344f,5.894f,9.826f,2.947f,ribete,.422f);
        for(int j=0;j<10;j++){
            float z=j*1.19f+1.714f;
            p.beam(b.at(1.721f,z,1.384f),b.at(4.071f,z+1.196f,1.384f),.258f,calcita);
            p.beam(b.at(-1.721f,z,1.384f),b.at(-4.071f,z+1.196f,1.384f),.258f,calcita);
        }
        b.box(0,.948f,1.711f,5.427f,1.931f,.996f,calcita);
        p.lamp(b.at(0,4.716f,4.183f),tea*2.874f,11.036f,4.169f);
        p.lamp(b.at(0,12.493f,4.041f),tea*1.256f,8.42f,4.018f);
        a.box(s*9.259f,7.977f,1.25f,3.727f,14.839f,.351f,khaki);
        apliques(p,a.at(s*9.259f,6.433f,1.744f),X,Z,2.764f,ribete);
        for(float dx:{7.011f,11.286f}){
            V c=a.at(s*dx,0,1.619f);
            Palacio::flute(p,c,15.638f,.398f,calcita,10);
        }
        p.lamp(a.at(s*8.258f,1.236f,4.629f),candle*2.93f,10.536f,4.38f);
        p.lamp(a.at(s*5.119f,5.36f,-3.112f),tea*1.718f,11.256f,4.621f);
        for(int i=0;i<6;i++){
            V base=o+V{s*(3.667f+i*.479f),5.684f,i*.163f+.226f};
            p.box(base,{.491f,4.573f,.267f},ribete);
        }
        V back=o+V{s*9.56f,6.462f,8.393f};
        p.box(back,{6.063f,12.811f,16.729f},calcita);
        V plaque=a.at(s*9.647f,18.036f,.011f);
        for(int i=0;i<6;i++)p.box(plaque+Z*(i*.193f),{1.315f-.153f*i,1.116f-.111f*i,.19f},ink);
        streetLamp(p,plaque,1.267f,.927f);
    }
    V c=o+Y*6.747f+Z*18.134f;
    tambor(p,c,7.451f,8,14.836f,2.437f,calcita,opal.lit(.788f),true,true);
    V t=c+Z*14.967f;
    p.cyl(t,6.186f,1.122f,pink,16);
    tambor(p,t+Z*.666f,5.442f,8,5.461f,1.532f,khaki,opal,true,true);
    dome(p,t+Z*6.22f,5.427f,4.877f,roofTile,junta,tea,12,true,0);
    if(!p.lod)greca(p,c+V{-3.119f,-7.069f,.11f},c+V{3.119f,-7.069f,.11f},Z,.57f,copper);
}


constexpr float bridgeY=-106.718f;
float street(float x){return bridgeY+5.283f*(1-cosf(x*.051f))-.039f*x;}
V road(float x,float lane=0){return {x,street(x)+lane,.094f};}
void escalinata(Part& p){
    p.box({0,-70.418f,-5.396f},{32.316f,65.816f,10.773f},calcita);
    p.box({0,-70.418f,-.441f},{33.138f,66.148f,.833f},floorMat);
    p.box({0,-45.131f,-4.694f},{55.441f,16.114f,9.36f},khaki);
    p.block({0,-70.418f,-6.396f},{32.333f,65.811f,11.928f},calcita.c);
    p.box({0,-75.169f,.03f},{5.591f,55.613f,.06f},Mat(0xc72a1e,.061f,26));
    for(float s:{-1.f,1.f}){
        p.box({s*2.711f,-75.06f,.068f},{.061f,55.383f,.017f},goldTrim);
        p.box({s*2.577f,-75.06f,.068f},{.031f,55.383f,.017f},goldTrim);
        V center{s*10.919f,-78.246f,.111f};
        p.box(center,{4.296f,38.371f,.179f},lago);
        for(int j=0;j<2;j++){
            float sign=j==0?1:-1;
            p.box(center+X*(sign*2.155f),{.39f,38.714f,.402f},ribete);
            p.box(center+X*(sign*2.155f)+Z*.268f,{.449f,38.751f,.162f},calcita);
            p.box(center+Y*(19.246f*sign),{4.314f,.404f,.417f},ribete);
            p.box(center+Y*(19.246f*sign)+Z*.264f,{4.364f,.454f,.163f},calcita);
        }
        for(int j=0;j<5;j++){
            V q=center+Y*(8.12f*(j-2));
            p.cyl(q,.819f,.776f,ribete,14);p.cyl(q+Z*.336f,.971f,.19f,khaki,14);
            p.lamp(q+Z*1.669f,lagoon*3.53f,6.941f,2.811f);
        }
        p.box({s*16.137f,-78.146f,.356f},{.578f,49.846f,.747f},calcita);
        p.box({s*16.137f,-78.146f,.751f},{.779f,49.959f,.116f},ribete);
        for(int j=0;j<8;j++){
            V q{s*16.146f,-55.268f-j*6.419f,0};
            p.box(q+Z*.571f,{.924f,.866f,1.154f},junta);
            p.box(q+Z*1.189f,{1.027f,1.012f,.286f},calcita);
            Wall a(p,q+Y*3.237f-Z*9.316f,s*PI*.5f);
            a.pane(0,0,.112f,5.721f,5.116f,2.831f,junta);
            a.frame(0,0,.231f,5.721f,5.116f,2.831f,ribete,.27f);
        }
        p.box({s*22.429f,-52.622f,.331f},{11.781f,.65f,.731f},ribete);
        p.box({s*27.486f,-45.397f,.358f},{.674f,14.76f,.728f},ribete);
        V q{s*22.473f,-49.679f,.431f};
        p.cyl(q,1.296f,.922f,ink,16);
        p.tube(q,q+V{.431f*s,.736f,.694f},.919f,.998f,bronze,16);
        p.ball(q+Z*.861f,.546f,opal);
        p.bulb(q+Z*1.213f,.69f,dawn,12.27f);
        p.lamp(q+Z*4.711f,dawn*3.893f,15.142f,6.131f);
    }
    for(int j=0;j<8;j++)p.lamp({0,-54.182f-6.378f*j,3.671f},tea*.817f,9.142f,3.34f);
    for(int j=0;j<30;j++){
        float x=-83.791f+5.627f*j,x1=x+5.627f;
        V a=road(x),b=road(x1);
        p.quad(a-Y*4.339f,b-Y*4.339f,b+Y*4.339f,a+Y*4.339f,Mat(0x8b685a,0,37));
        p.beam((a-Z*.976f),(b-Z*.976f),9.361f,1.721f,khaki);
        for(float side:{-1.f,1.f}){
            if(side>0&&fabsf(x)<18.816f)continue;
            V t=a+Y*4.279f*side,u=b+Y*4.279f*side;
            p.beam(t+Z*.31f,u+Z*.31f,.49f,.67f,pink);
            p.beam(t+Z*.687f,u+Z*.687f,.553f,.119f,ribete);
            if(j%2==0){
                p.box(t+Z*.479f,{.812f,.834f,1.077f},calcita);
                p.box(t+Z*1.031f,{.886f,.865f,.102f},ribete);
                if((j+int(side))%4==1||(side<0&&j%4==0))streetLamp(p,t+Z*1.094f,3.41f,.96f);
            }
        }
        if(j%2==0){
            V c=road(x1*1.0f)-Z*10.838f;
            Part piece(p.lod);
            Palacio::opening(piece,11.899f,4.097f,4.931f,9.789f,8.721f,khaki,ribete);
            p.append(piece,Pose(c,atan2f((b-a).y,5.627f)));
        }
    }
}
void coche(Part& p,int j){
    Mat paint(j==0?0x213345:j==1?0x692635:j==2?0x866a4a:j==3?0x324640:0x3f2733,.004f,Enamel);
    const Mat prism(0xffcc7c,.32f,Glass),chrome(0xc3b999,.069f,Metal),rubber(0x1c1821);
    ashlar(p,{0,0,.598f},{4.979f,1.793f,.612f},.161f,paint);
    ashlar(p,{-.521f,0,1.102f},{2.873f,1.619f,.99f},.279f,paint);
    ashlar(p,{1.576f,0,.793f},{1.708f,1.348f,.631f},.169f,paint);
    p.box({-.515f,0,1.597f},{2.647f,1.513f,.133f},ink);
    for(float s:{-1.f,1.f}){
        p.ball({-.515f,s*.692f,1.531f},{1.338f,.16f,.114f},ink,14,6);
        for(float k:{-1.f,1.f}){
            p.ball({1.633f*k,s*.737f,.698f},{.812f,.387f,.267f},paint,11,5,0,PI*.5f);
            p.rod({-.515f+1.397f*k,.736f*s,.941f},{-.515f+1.238f*k,.687f*s,1.587f},.071f,chrome);
        }
        p.rod({-1.853f,.861f*s,1.457f},{.69f,.861f*s,1.457f},.037f,chrome);
    }
    for(float s:{-1.f,1.f}){
        p.box({2.473f*s,0,.408f},{.129f,1.827f,.197f},chrome);
        for(float k:{-1.f,1.f}){
            V o{1.618f*k,.843f*s,.382f};
            p.tube(o-Y*s*.103f,o+Y*s*.179f,.392f,.392f,rubber,10);
            p.tube(o+Y*s*.172f,o+Y*s*.189f,.257f,.257f,ribete,14);
            p.tube(o+Y*s*.182f,o+Y*s*.224f,.19f,.166f,chrome,12);
            p.ring(o+Y*s*.094f,X*.416f,Z*.494f,.111f,paint,9,5,0,PI);
            p.box({-.479f+.513f*k,s*.822f,1.211f},{.914f,.049f,.431f},prism);
        }
        p.box({-.511f+1.456f*s,0,1.198f},{.054f,1.169f,.392f},prism);
        V t{2.362f,s*.68f,.87f};
        p.ball(t,.137f,opal);p.bulb(t+X*.147f,.144f,candle,9.96f,1);
        p.bulb({-2.48f,s*.734f,.71f},.087f,rgb(0xff2913),6);
        p.rod({-2.16f,s*.924f,.781f},{2.16f,s*.924f,.781f},.031f,chrome);
    }
    p.box({2.471f,0,.752f},{.103f,.763f,.44f},chrome);
    if(!p.lod)for(int j=-5;j<=5;j++)p.box({2.537f,j*.064f,.758f},{.034f,.031f,.397f},ink);
    for(float s:{-1.f,1.f}){
        V o{-1.717f,0,.849f};
        p.ball(o,{.827f,.821f,.321f},paint,14,6);
        p.rod(o+V{-.186f,.677f*s,.05f},o+V{.29f,.648f*s,.698f},.123f,paint);
        p.rod(o+V{2.899f,.68f*s,.052f},o+V{2.241f,.648f*s,.681f},.141f,paint);
        p.box({.631f,s*.85f,1.139f},{.057f,.091f,.573f},chrome);
        p.box({-1.311f,s*.85f,1.188f},{.058f,.091f,.546f},chrome);
    }
    p.ball({-.517f,0,1.56f},{1.337f,.766f,.211f},j==1?ribete:paint,16,6);
    if(j==0||j==4){
        p.ball({-.177f,0,1.711f},{1.084f,.666f,.115f},ink,13,5);
        p.box({.091f,0,1.908f},{.227f,.514f,.182f},opal.lit(.749f));
    }
    if(j==2){
        p.box({-1.571f,0,1.432f},{2.177f,1.748f,1.371f},Mat(0xc1ab75,.012f,Wood));
        for(float s:{-1.f,1.f})for(int n=0;n<3;n++)
            p.box({-1.581f,.887f*s,1.09f+n*.411f},{2.184f,.037f,.074f},wood);
    }
    if(j==3){
        p.tube({-2.481f,0,.732f},{-2.662f,0,.732f},.438f,.454f,ink,14);
        p.tube({-2.641f,0,.732f},{-2.689f,0,.732f},.314f,.309f,chrome,14);
    }
    p.lamp({3.847f,0,.911f},candle*2.21f,6.73f,2.491f);
}
void base(World& w,Gente::Ensemble& crowd,Asset* palm,Asset* treble){
    auto create=[&](string name,auto fn,int levels=3){
        auto a=w.model(name,levels,[&](Part& p,int){fn(p);});a->gates={.179f,.065f,.019f};return a;
    };
    create("Residencia • fuste",fuste)->add(site);
    create("Residencia • vía helicoidal",spiral)->add(site);
    create("Portal • seize your moment",portal)->add(site);
    create("Dársenas",escalinata)->add(site);
    auto st=create("Guardianes",Foro::escultura,2);
    for(float s:{-1.f,1.f}){
        V o{11.455f*s,-49.473f,0}; float angle=-s*.731f;
        V q=o+turn(V{s*4.644f,-1.718f,1.987f},angle);
        st->add(site*Pose(q,angle,V(5.877f)));
        auto truck=create("Funicular", [=](Part& p){tren(p,s>0?0:1);},2);
        w.motion.emplace_back([s,truck](float t){
            for(int j=0;j<6;j++){
                float u=wrap((s>0?.087f:.321f)+j*.5f+t*.0376f*s,3.f);
                truck->move(site*carriage(u,s)*Pose({},s>0?0:PI));
            }
        });
        for(int j=0;j<5;j++){
            V p{s*10.919f,-78.246f+8.12f*(j-2),.614f};
            palm->add(site*Pose(p,j*1.13f,V(.696f+.047f*(j%3))));
        }
        for(int j=0;j<6;j++)treble->add(site*Pose({s*5.198f,-59.617f-8.06f*j,.037f},-.42f*s,V(1.046f)));
        for(int j=0;j<8;j++){
            float x=s*(.681f+1.081f*(j%2))+.131f*cosf(3.214f*j+s*.621f);
            for(int k=0;k<3;k++){
                V a{x,-102.187f,.069f},b{x,-44.413f,.197f};
                float f=j/2*13.271f+3.171f*k+2.781f+((j%2)+(s+1.f)*.931f)*1.289f+.864f*cosf(j*11.21f+s*k*2.14f);
                if(j%3==0&&k%2==0)continue;
                crowd.stroll(site(a),site(b),max(4.978f,f),1.184f,(j*7+k*5+(s>0?13:0))%38,.829f+.123f*sinf(j*3.824f+k*1.41f),k+j*3);
            }
        }
        for(int i=0;i<6;i++){
            V o{s*7.236f,-56.871f-7.244f*i,.021f};
            crowd.gathering(site(o),3+i%3,.837f,7834+i*423+(s>0?29:71));
        }
        for(int i=0;i<4;i++)crowd.local(38+i%2,site({3.931f*s,-55.677f-i*2.482f,.031f}),yaw-1.314f*s,1.033f,.233f*i);
    }
    for(int i=0;i<5;i++){
        auto a=create("Automóvil de época",[&](Part& p){coche(p,i);},2);a->gates={.029f,.012f,.007f};a->dynamicTrace=false;
        w.motion.push_back([a,i](float t){
            for(float s:{-1.f,1.f})for(int j=0;j<3;j++){
                float x=-83.32f+wrap(t*4.271f*s+(j*5+i)*11.091f+s*6.816f+2.623f*sinf((j*5+i)*2.731f+s*1.167f),166.365f);
                V o=road(x,-s*1.853f);
                V d=road(x+.21f)-road(x-.21f);
                a->move(site*Pose(o,atan2f(d.y*s,d.x*s),V{.927f+(i%3)*.137f,.943f,.864f+(i%3)*.046f}));
            }
        });
    }
}
}
