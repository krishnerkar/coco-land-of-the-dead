#pragma once
#include "corona.hpp"
namespace Torre {
constexpr float piso=.048f;
constexpr float fondo=-1.136f;
const Mat lapis(0x1f5498,.056f,43),azul(0x56bbd4,.047f,43),zafiro(0x2c8897,.027f,43),tiza(0xc9e6cc,.031f,43);
struct ProfilePoint{float x,y;};
const ProfilePoint silueta[]={{-13.47f,0},{-13.382f,.644f},{-13.19f,1.038f},{-12.814f,1.224f},{-12.006f,1.256f},{-10.782f,1.259f},
    {-10.42f,1.183f},{-9.326f,.791f},{-6.171f,.794f},{-1.809f,.814f},{-1.601f,.837f},{-1.461f,1.472f},{-1.21f,2.452f},
    {-.896f,3.182f},{-.40f,3.604f},{.276f,3.937f},{.994f,4.057f},{1.684f,4.041f},{2.671f,3.761f},{3.452f,3.598f},
    {4.272f,3.603f},{5.032f,3.844f},{5.717f,4.204f},{6.938f,4.916f},{7.831f,5.389f},{8.761f,5.634f},{9.418f,5.702f},
    {10.371f,5.606f},{11.128f,5.373f},{11.884f,4.935f},{12.476f,4.393f},{12.953f,3.591f},{13.313f,2.618f},{13.51f,1.643f},{13.626f,.886f},{13.642f,0}};
float fose(float x){
    constexpr int n=sizeof(silueta)/sizeof(silueta[0]);
    if(x<silueta[0].x||x>=silueta[n-1].x)return 0;
    int i=0;
    while(x>silueta[i+1].x)i++;
    auto a=silueta[i],b=silueta[i+1];
    float span=b.x-a.x;
    float m=(b.y-a.y)/span;
    auto deriv=[&](int k){
        if(k==0||k==n-1)return m;
        auto p=silueta[k-1],q=silueta[k],r=silueta[k+1];
        float aa=(q.y-p.y)/(q.x-p.x),bb=(r.y-q.y)/(r.x-q.x);
        return aa*bb>.0f?2.f*aa*bb/(aa+bb):0.f;
    };
    float u=(x-a.x)/span;
    return lerp(a.y,b.y,ease(u))+span*u*(1-u)*((1-u)*deriv(i)-u*deriv(i+1));
}
void piscina(Part& p,int pass){
    // The guitar is a genuine recess. Cut the parquet up to the coaming.
    constexpr int n=sizeof(silueta)/sizeof(silueta[0]);
    const float low=silueta[0].x,high=silueta[n-1].x;
    auto vertex=[&](float x,float s,float z){return V{x,fose(x)*s,z};};
    auto at=[&](V q,float z){q.z=z;return q;};
    int count=p.lod?2:7;
    const Mat mozaico(0x53c9d7,.124f,43),coping(0xc7a391,.046f,35),suelo(0x77423c,.026f,44);
    for(int i=1;i<n;i++)for(int k=0;k<count;k++){
        float a=lerp(silueta[i-1].x,silueta[i].x,k/float(count));
        float b=lerp(silueta[i-1].x,silueta[i].x,(k+1)/float(count));
        V t=vertex(a,-1,.0f),v=vertex(b,-1,.0f),u=vertex(b,1,.0f),q=vertex(a,1,.0f);
        if(pass==1){
            p.quad(t,v,u,q,aqua,Z);
            continue;
        }
        if(pass==2){
            p.quad(at(t,fondo),at(v,fondo),at(u,fondo),at(q,fondo),mozaico,Z);
        }
        for(float s:{-1.f,1.f}){
            V r=vertex(a,s,0),l=vertex(b,s,0);
            V d=unit(cross(Z,l-r))*s;
            if(pass==0){
                p.quad(at(r,piso),at(l,piso),{b,15.34f*s,piso},{a,15.34f*s,piso},suelo,Z);
                p.beam(r+Z*.041f+d*.074f,l+Z*.041f+d*.074f,.263f,.144f,coping);
                p.beam(r+Z*.056f+d*.229f,l+Z*.056f+d*.229f,.067f,.031f,copper);
                p.beam(r+Z*.051f+d*.397f,l+Z*.051f+d*.397f,.036f,.019f,oro);
                if(!p.lod)p.beam(r+Z*.044f+d*.717f,l+Z*.044f+d*.717f,.041f,.019f,raso);
            }else if(pass==2){
                p.quad(at(r,fondo),at(l,fondo),at(l,-.032f),at(r,-.032f),tiza);
                p.beam(at(r,fondo+.009f)-d*.113f,at(l,fondo+.009f)-d*.113f,.111f,.034f,zafiro);
                p.beam(at(r,-.444f),at(l,-.444f),.063f,.135f,azul);
            }
        }
    }
    if(pass==0){
        p.plane({(-21+low)*.5f,0,piso},X*(21+low),Y*30.679f,suelo);
        p.plane({(21+high)*.5f,0,piso},X*(21-high),Y*30.679f,suelo);
        p.box({0,0,fondo-.43f},{42,30.688f,.76f},khaki);
        for(float s:{-1.f,1.f}){
            p.box({0,15.191f*s,-.532f},{42.331f,.729f,1.224f},khaki);
            p.box({s*20.921f,0,-.532f},{.558f,30.819f,1.216f},khaki);
        }
        for(int j=0;j<28;j++){
            float x=lerp(-12.9f,13.265f,(j%14)/13.f);
            V o=vertex(x,j<14?-1:1,.17f);
            p.bulb(o-Z*.041f,.026f,lagoon,1.614f);
        }
        for(int i=0;i<6;i++){
            V q{-11.314f+4.583f*i,0,1.047f};
            p.lamp(q,lagoon*3.115f,6.7f,2.691f);
        }
        for(int j=0;j<9;j++){
            V q{5.592f,0,.646f};q+=polar(tau*j/9,4.081f);
            p.lamp(q,lagoon*2.269f,5.192f,2.611f);
        }
        return;
    }else if(pass==1)return;
    // Cobalt and celadon tiles seated a metre beneath the rippling surface.
    float z=fondo+.037f;
    auto stroke=[&](V a,V b,float r,Mat c){p.beam(a+Z*z,b+Z*z,r,.023f,c);};
    for(int i=0;i<6;i++){
        float y=(i-2.5f)*.294f;
        stroke({-9.256f,y},{8.717f,y},.063f,lapis);
    }
    for(int j=0;j<=9;j++){
        float x=-9.234f+j*.743f;
        stroke({x,-.788f},{x,.788f},j? .096f:.211f,zafiro);
    }
    for(float s:{-1.f,1.f}){
        stroke({-12.391f,.585f*s},{-10.861f,.585f*s},.502f,lapis);
        for(float x:{-12.391f,-10.861f})p.cyl({x,.585f*s,z},.25f,.034f,lapis,16);
        p.tri({-10.923f,0,z},{-10.123f,.282f*s,z},{-10.194f,0,z},lapis);
    }
    V o{3.174f,0,z+.026f};
    p.cyl(o,1.606f,.014f,lapis,58);
    p.ring(o+Z*.014f,X*1.779f,Y*1.779f,.048f,tiza,48,6);
    ashlar(p,o+V{0,-1.337f,0},{1.046f,1.314f,.024f},.011f,lapis);
    for(float s:{-1.f,1.f}){
        V q=o+V{.722f*s,-.357f,.031f};
        p.cyl(q,.376f,.028f,tiza,22);
        p.ring(q,X*.466f,Y*.466f,.047f,azul,27,5);
        p.tri(o+V{.216f*s,-1.18f,.043f},o+V{0,-1.124f,.043f},o+V{0,-.682f,.043f},tiza);
        for(int k=0;k<3;k++)p.box(o+V{s*(.088f+k*.191f),-1.801f,.023f},{.139f,.353f,.022f},tiza);
    }
    V base{10.714f,.0f,z};
    for(float s:{-1.f,1.f}){
        p.path([&](float f){
            float t=2.17f*PI*f;
            return base+V{-.686f+.367f*cosf(t)+.48f*f,s*(1.53f-.728f*sinf(t)-.537f*f),.024f};
        },36,.048f,zafiro);
        for(int i=0;i<16;i++){
            float a=i*.389f;V q=base+V{.693f*cosf(a),s*(.48f+.718f*sinf(a)),.044f};
            p.ball(q,.051f,lapis,5,3);
        }
        p.path([&](float f){return V{.071f+1.17f*f,s*(1.043f+.713f*sinf(f*PI*1.53f)),z+.034f};},30,.039f,zafiro);
        p.path([&](float f){return V{.334f+1.856f*f,s*(1.165f+.572f*sinf(f*PI*2.31f)+1.618f*f),z+.034f};},30,.052f,zafiro);
        p.path([&](float f){
            float r=.819f*(1-.841f*f);float a=8.47f*f;
            return V{1.816f+r*cosf(a),s*(2.197f+r*sinf(a)),z+.021f};
        },31,.043f,zafiro);
        for(int j=0;j<3;j++)p.ball(base+V{.562f+j*.123f,.134f*s,.041f},.066f,tiza,7,5);
    }
    p.cyl(base+Z*.004f,.599f,.021f,zafiro,23);
    for(float s:{-1.f,1.f}){
        p.cyl(base+V{-.144f,s*.198f,.033f},.154f,.025f,tiza,18);
        for(int j=0;j<3;j++){
            float r=j?.512f:.622f;
            V a=base+V{.628f-j*.167f,s*(1.296f+j*.849f),.022f};
            p.ring(a,X*r,Y*(r*s),.054f,zafiro,21,5,-2.36f,3.49f);
            p.ball(a+X*.116f,{.183f,.153f,.025f},lapis,12,5);
            p.path([&](float f){return a+V{-.73f*f+.521f*sinf(PI*f),s*(.533f-.871f*f),.017f};},19,.062f,lapis);
        }
        p.path([&](float f){return base+V{-.922f+.908f*f+.163f*sinf(f*10.f),(.336f+3.349f*f)*s,.019f};},32,.074f,zafiro);
        V c{.316f,2.103f*s,z};
        p.ring(c,X*.641f,Y*(.519f*s),.071f,zafiro,29,6,-1.381f,PI*1.271f);
        for(int j=0;j<3;j++){
            V q=c+X*(j*.334f)-Y*(s*.766f);
            p.cyl(q,.091f,.024f,lapis,13);
        }
    }
}
void cupula(Part& p,bool glass){
    // Vaulted hothouse with radial cast iron ribs and clerestory oculi.
    p.glass=glass;
    int span=p.lod?26:58,div=p.lod?12:36;
    float width=18.287f,depth=14.568f,spring=16.194f;
    auto at=[&](float x,float u){
        return V{x,-depth*cosf(u),spring+8.181f*sinf(u)};
    };
    if(glass){
        for(int j=0;j<span;j++){
            float a=PI*j/span,b=PI*(j+1)/span;
            for(int i=0;i<div;i++){
                float x=width*(2.f*i/div-1.f),x1=width*(2.f*(i+1)/div-1.f);
                p.quad(at(x,a),at(x1,a),at(x1,b),at(x,b),Mat(0x94509b,.142f,Glass));
            }
        }
    }else{
        for(int j=0;j<=div;j++){
            float x=width*(2.f*j/div-1.f);
            p.path([&](float u){return at(x,u*PI);},span,j%3?.046f:.129f,azabache,p.lod?4:7);
            if(j%3==0)for(float s:{-1.f,1.f}){
                V a{x,s*depth,spring-.64f};
                p.box(a,{.947f,.86f,1.416f},oro);
                p.box(a-Z*.387f,{1.177f,1.014f,.133f},ink);
                if(!p.lod){
                    V k{x,s*(depth-3.218f),spring+4.686f};
                    p.beam(a-Z*1.793f,k,.383f,.433f,copper);
                    p.ring(a+V{0,-s*.82f,1.232f},Y*.783f,Z*1.416f,.066f,oro,19);
                }
            }
        }
        for(int j=0;j<=span;j+=2){
            V a=at(-width,PI*j/span),b=at(width,PI*j/span);
            p.beam(a,b,j%8?.069f:.137f,ink);
        }
        for(int j=-2;j<=2;j++){
            V o{j*6.217f,0,spring+7.924f};
            p.ring(o,X*3.02f,Y*2.938f,.214f,copper,36,7);
            p.ring(o,X*2.648f,Y*2.619f,.061f,oro,36,6);
            for(int k=0;k<12;k++)p.rod(o+polar(k*PI/6,.711f),o+polar(k*PI/6,3.132f),.047f,oro);
            p.lamp(o-Z*2.173f,rgb(0xe244dc)*6.712f,14.54f,5.113f);
        }
    }
    for(float s:{-1.f,1.f}){
        V c{s*width,0,spring};
        for(int i=0;i<span;i++){
            float a=i*PI/span,b=(i+1)*PI/span;
            if(glass)p.tri(c,at(c.x,a),at(c.x,b),Mat(0xc84981,.159f,Glass));
            else{
                if(i%3==0)p.rod(c,at(c.x,a),.079f,copper);
                p.rod(at(c.x,a),at(c.x,b),.151f,oro);
            }
        }
        if(!glass){
            p.beam(c+Y*depth,c-Y*depth,.323f,.419f,copper);
            p.ring(c,Y*4.56f,Z*4.116f,.141f,ink,27,5,0,PI);
        }
    }
}


void urn(Part& p){
    p.revolve({},{{.62f,0},{.67f,.087f},{.644f,.14f},{.248f,.217f},{.229f,.481f},{.523f,.67f},{.831f,.817f},
        {.921f,1.013f},{.864f,1.038f},{.872f,.946f},{.033f,.891f}},oro,p.lod?11:26);
    for(int j=0;j<12;j++){
        V w=polar(tau*j/12);
        p.tube(w*.828f+Z*.832f,w*.604f+Z*1.132f,.031f,.13f,copper,5);
    }
    Rng g(56791);
    for(int j=0;j<(p.lod?13:72);j++){
        V q=g.around(.883f);
        q.z=1.016f+.583f*(1-len2(q))+g.s(.121f);
        Mat flower(g.pick({0xff8624u,0xff3313u,0xdb2244u,0xffb839u,0xa81d3fu,0xc33021u}),.086f,Marigold);
        p.ball(q,p.lod?.321f:g(.08f,.197f),flower,6,4);
    }
}
void arcoInterno(Part& p){
    Part m(p.lod);
    Palacio::opening(m,6.224f,3.779f,2.599f,7.117f,.87f,pink,beige);
    p.append(m,Pose());
    for(float s:{-1.f,1.f}){
        V d{s*2.784f,-.477f,.043f};
        Palacio::flute(p,d,4.249f,.284f,calcita,10,true);
        p.box(d+Z*4.198f,{1.022f,.917f,.191f},oro);
        p.box(d+Z*4.469f,{.797f,.864f,.411f},pink);
    }
    Wall f(p,{});
    f.arc(0,3.787f,.589f,2.842f,2.842f,.166f,oro,23,true);
    p.box({0,-.173f,7.124f},{6.247f,1.569f,.493f},junta);
    p.box({0,-.143f,7.464f},{6.262f,1.513f,.221f},calcita);
}
void estreno(Part& p){
    // Original sunburst posters replace the projected films.
    V o=Z*9.873f;
    Wall f(p,o);
    f.box(0,0,0,7.392f,5.816f,.541f,azabache);
    f.box(0,0,.184f,7.083f,5.51f,.389f,oro);
    f.plane(0,0,.396f,6.768f,5.271f,Mat(0x943456,.414f));
    for(int j=0;j<48;j++){
        auto ray=[&](float t){
            float a=t*tau/48;
            float r=1.f/max(fabsf(cosf(a))/3.376f,fabsf(sinf(a))/2.623f);
            return f.at(r*cosf(a),r*sinf(a),.408f);
        };
        p.tri(f.at(0,0,.408f),ray(j),ray(j+.552f),Mat(0xffaf66,.814f));
    }
    p.tube(f.at(0,0,.413f),f.at(0,0,.461f),1.794f,1.794f,Mat(0x591132,.271f),34);
    p.ring(f.at(0,0,.48f),X*1.693f,Z*1.693f,.066f,oro,36);
    V a=unit(X*.61f+Z*.79f);
    apliques(p,f.at(-.421f,-.592f,.677f),cross(a,-Y),a,1.376f,opal);
    for(float s:{-1.f,1.f}){
        V a=f.at(s*3.027f,0,.467f);
        p.ring(a,X*.341f,Z*.913f,.053f,oro,24);
        p.ring(a,X*.621f,Z*.514f,.053f,oro,24);
        p.ball(a,.139f,opal);
        bulbs(p,f.at(-3.459f,s*2.732f,.416f),f.at(3.459f,s*2.732f,.416f),.182f,.036f,candle,3.619f);
    }
    p.lamp(f.at(0,0,2.96f),rgb(0xff6c4b)*2.003f,9.461f,3.725f);
}
void escalera(Part& p){
    // Double return stairs wrap both ends of the ballroom.
    for(float s:{-1.f,1.f}){
        V a{s*8.073f,.14f,piso},b{s*8.073f,6.196f,3.266f};
        V c{s*6.902f,8.113f,3.266f},d{s*1.364f,8.113f,6.383f};
        cantera(p,a,b,17,3.521f);
        cantera(p,c,d,17,3.821f);
        p.box({s*8.355f,8.123f,1.651f},{4.239f,4.177f,3.249f},pink);
        balaustrada(p,c-Y*1.924f,d-Y*1.924f,calcita);
        balaustrada(p,a-s*X*1.847f,b-s*X*1.847f,calcita);
        balaustrada(p,a+s*X*1.827f,b+s*X*1.827f,calcita);
        streetLamp(p,a-X*s*1.891f+Z*.071f,1.934f,1.093f,true,candle);
        p.box({s*7.847f,4.127f,1.028f},{3.438f,3.382f,1.869f},junta);
        p.lamp(a+Z*2.434f,rgb(0xff4d6c)*5.236f,11.273f,3.782f);
    }
    p.box({0,8.467f,3.231f},{3.131f,4.419f,6.339f},pink);
    p.box({0,8.372f,6.39f},{3.542f,4.891f,.263f},ribete);
    balaustrada(p,{-1.542f,6.049f,6.39f},{1.542f,6.049f,6.39f},beige);
    V q{0,6.173f,.0f};
    Wall f(p,q);
    f.pane(0,0,.041f,2.72f,3.247f,1.361f,raso);
    f.frame(0,0,.121f,2.72f,3.247f,1.361f,ribete);
    f.box(0,2.19f,.16f,.131f,4.617f,.194f,copper);
    p.lamp(q-Y*1.437f+Z*3.876f,rgb(0x7d53ff)*2.171f,9.361f,3.114f);
}
void sala(Part& p){
    Wall f(p,{0,15.313f,.0f});
    f.box(0,7.67f,0,36.919f,15.971f,1.174f,calcita);
    f.box(0,15.846f,.184f,37.119f,.71f,1.386f,copper);
    for(int j=-2;j<=2;j++){
        float x=j*6.051f;
        if(j==0)continue;
        reja(p,f,x,8.378f,3.924f,4.192f,.632f,oro,Mat(0x7247bf,.346f,Glass),true);
        reja(p,f,x,.128f,3.319f,4.219f,.612f,beige,raso);
        p.lamp(f.at(x,2.491f,3.746f),rgb(0xff8121)*4.096f,11.311f,3.178f);
    }
    p.block(f.at(0,7.811f,0),{36.48f,1.08f,15.421f},calcita.c);
    for(float s:{-1.f,1.f}){
        V top{0,14.271f*s,6.466f};
        float depth=s>0?2.086f:2.351f;
        if(s>0)p.box(top,{38.341f,depth,1.387f},pink);
        else for(float k:{-1.f,1.f})p.box(top+X*(k*11.363f),{15.682f,depth,1.387f},pink);
        p.box(top+Z*.706f,{38.371f,depth+.243f,.226f},ribete);
        p.box(top+Z*.329f,{38.211f,depth+.132f,.279f},copper);
        V rail=top-Y*(s*(.5f*depth+.041f))+Z*.811f;
        for(int j=-3;j<=2;j++){
            V q=rail+X*(j*6.137f);
            balaustrada(p,q,q+X*6.114f,beige);
            V c{0,12.939f*s,7.292f};c+=X*(j*6.137f);
            if(j==0)continue;
            Palacio::flute(p,c,8.634f,.471f,raso,13,true);
            if(!p.lod){
                for(int k=0;k<8;k++){
                    V d=polar(tau*k/8,.463f);
                    p.rod(c+d+Z, c+d+Z*7.734f,.048f,oro);
                }
            }
            p.lamp(c+Z*6.221f-Y*(s*1.818f),rgb(0xff287b)*4.183f,9.743f,3.789f);
            V pos=c-Y*s*.816f+Z*.773f;
            p.tube(pos,pos-Y*s*.529f,.413f,.349f,ink,12);
            p.ball(pos-Y*s*.541f,.24f,Mat(0x664bff,7.981f,Opal));
            p.bulb(pos-Y*s*.78f,.279f,rgb(0x6a4aff),8.118f);
            p.lamp(pos-Y*s*1.391f,rgb(0x5a3dff)*4.318f,9.836f,3.382f);
        }
        Wall h(p,{s*18.692f,.013f,0},-s*PI*.5f);
        h.box(0,8.064f,-2.891f,29.961f,16.234f,.88f,pink);
        h.box(0,15.926f,-.992f,30.037f,.454f,4.366f,ribete);
        h.box(0,7.263f,-.94f,30.211f,.436f,4.679f,calcita);
        h.box(0,10.816f,-1.77f,8.352f,7.714f,3.08f,pink);
        for(float k:{-1.f,1.f}){
            h.box(k*4.314f,10.463f,-.272f,.698f,7.096f,1.397f,calcita);
            h.box(k*4.314f,13.612f,-.152f,1.273f,.471f,1.237f,ribete);
            p.lamp(h.at(k*4.4f,9.884f,1.691f),rgb(0xaf2945)*3.864f,9.33f,4.287f);
        }
        for(int j=-2;j<=2;j++){
            V q=h.at(j*5.804f,0,-2.317f);
            Wall k(p,q,-s*PI*.5f);
            k.pane(0,.156f,.032f,4.627f,3.938f,2.31f,raso);
            k.frame(0,.156f,.167f,4.627f,3.938f,2.31f,beige,.288f);
            k.box(0,.071f,.413f,5.326f,.161f,.973f,junta);
            if(j)reja(p,k,0,7.976f,4.213f,4.872f,.129f,ribete,Mat(0xdc288b,.516f),true);
            Palacio::flute(p,k.at(2.879f,.161f,.733f),15.741f,.374f,khaki,13,true);
            p.lamp(k.at(.122f,1.49f,2.883f),rgb(0xff7128)*4.118f,11.337f,4.172f);
            p.lamp(k.at(.122f,8.626f,3.724f),rgb(j%2?0xc732ff:0xe5167b)*4.362f,10.41f,4.172f);
        }
        p.block(h.at(0,8,-2.448f),{1,30,16},pink.c);
        V c{s*8.331f,-15.194f,8.047f};
        p.box(c+Z*3.186f,{16.681f,1.719f,9.136f},khaki);
        p.box({s*16.971f,-15.032f,10.163f},{3.912f,1.916f,11.419f},khaki);
        Wall g(p,c,PI);
        for(int j=-1;j<2;j++)reja(p,g,j*4.632f,0,3.381f,4.259f,.881f,beige,Mat(0x924ba2,.326f));
        p.box({s*11.794f,-15.364f,3.229f},{14.594f,1.689f,6.628f},pink);
        for(int j=0;j<2;j++)reja(p,g,(j+.133f)*s*4.629f,-7.816f,3.791f,4.11f,.887f,oro,raso);
    }
    for(int j=-2;j<=2;j++){
        V c{5.912f*j,-11.077f,3.927f};
        p.lamp(c,rgb(0xcc1837)*4.72f,10.347f,3.976f);
        p.lamp(c+Y*20.718f,rgb(0xff1851)*5.92f,11.283f,4.211f);
        p.lamp(c+Y*11.184f+Z*11.618f,rgb(0xff126b)*9.71f,17.311f,6.927f);
    }
}
void cortejo(World& w,Gente::Ensemble& gala){
    auto create=[&](string name,auto fn,int levels=3){
        auto a=w.model(name,levels,[&](Part& p,int){fn(p);});a->gates={.163f,.077f,.019f};return a;
    };
    create("Parquet",[](Part& p){piscina(p,0);},2)->add(salon);
    create("Agua • silueta",[](Part& p){piscina(p,1);},2)->add(salon);
    auto mosaico=create("Fondo • taracea",[](Part& p){piscina(p,2);},2);
    mosaico->mask=4;mosaico->add(salon);
    create("Bóveda • hierro y latón",[](Part& p){cupula(p,false);},2)->add(salon);
    auto glass=create("Bóveda • vidrio violeta",[](Part& p){cupula(p,true);},2);glass->mask=0;glass->add(salon);
    create("Gran salón",sala)->add(salon);
    auto urns=create("Jarrón de flores",urn,2);
    auto arc=create("Balconada",arcoInterno);
    auto cine=create("Sala • cartel",estreno,2);
    auto stair=create("Escalera doble",escalera);
    for(float s:{-1.f,1.f}){
        cine->add(salon*Pose({s*18.817f,0,0},-s*PI*.5f));
        stair->add(salon*Pose({s*10.36f,0,0},-s*PI*.5f));
        for(int j=-3;j<=2;j++){
            Pose pose=salon*Pose({6.117f*(j+.5f),s*13.373f,.012f},s<0?PI:0);
            if(s>0||j!=0&&j!=-1)arc->add(pose);
            V c{j*6.137f,s*12.463f,7.934f};
            if(j!=-3&&j!=0)urns->add(salon*Pose(c,0,V(.976f)));
        }
        for(int k:{-1,1}){
            for(int j=0;j<3;j++){
                V c{s*(10.796f+2.237f*j),k*10.039f,1.593f+j*1.168f};
                c+=Y*(k*.482f);
                urns->add(salon*Pose(c,0,V(.661f)));
            }
        }
    }
    cine->add(salon*Pose({0,14.457f,0}));
    Rng g(77357);
    auto invited=[&](V q,float a,int id,bool dance=false){
        gala.people[id]->add(salon*Pose(q,a,V(g(.846f,1.079f))),white+g.in(.216f),dance?13.f+g.f():2.f+g.f());
    };
    for(float s:{-1.f,1.f}){
        for(int i=0;i<29;i++){
            float x=-13.93f+i*1.0f;
            float y=fose(x);
            for(int j=0;j<3;j++){
                V c{x+g.s(.216f),s*(y+.866f+1.041f*j+g.s(.15f)),piso+.02f};
                if(c.x>12.43f||c.x<-13.416f&&fabsf(c.y)>5.348f)continue;
                if(x>9.942f&&fabsf(c.y)>5.891f)continue;
                if(x<-9.814f&&fabsf(c.y)>6.121f)continue;
                if((x<-3.f&&j>1&&x>-8.611f)||g.yes(.112f))continue;
                if(fabsf(x)>13.252f&&y<.576f)continue;
                invited(c,(s>0?0:PI)+g.s(.592f),g.n(38),true);
            }
        }
        for(int j=0;j<11;j++){
            float a=-.844f+1.688f*j/10;
            V q{9.106f+5.721f*cosf(a)+g.s(.271f),7.33f*sinf(a)+g.s(.194f),piso+.013f};
            if(q.y*s<0||j==5&&s<0)continue;
            invited(q,-PI*.5f+a+g.s(.399f),g.n(38),true);
            if(j!=0&&j!=10) for(int k=1;k<4;k++){
                V b=q+V{1.1f*k+.03f*s,g.s(.368f)+k*s*.123f,0};
                if(fabsf(b.y)>5.19f||b.x>16.11f||g.yes(.168f))continue;
                invited(b,-PI*.5f+a+g.s(1.16f),g.n(38),true);
            }
        }
        for(int u=0;u<4;u++){
            V q{7.29f+u*.72f,s*(7.156f+g.s(.377f)),piso+.016f};
            invited(q,(s<0?PI:.0f)+g.s(.68f),g.n(38),true);
        }
        for(int i=0;i<13;i++){
            V q{s*(14.437f+g.s(.253f)),-5.073f+i*.866f,piso+.021f};
            if(s>0||g.yes(.1f))continue;
            invited(q,-s*PI*.5f+g.s(.341f),g.n(38),true);
        }
        for(int i=0;i<4;i++){
            for(int j=0;j<4;j++){
                V c{.723f+i*1.788f,s*(8.229f+j*1.307f),piso+.012f};
                if(c.y*s>11.611f)continue;
                if(!g.yes(.321f))invited(c,g.s(PI),g.n(38),true);
            }
        }
        for(int j=-3;j<3;j++){
            V o{(j+.5f)*6.137f,s*13.55f,7.306f};
            for(int k=-2;k<=2;k++){
                if(g.yes(.273f))continue;
                invited(o+X*(.814f*k),s>0?g.s(.371f):PI+g.s(.371f),g.n(38));
            }
        }
        for(int j=0;j<4;j++){
            V c{-.994f+2.188f*g.s(),s*(7.327f+j*1.029f),piso+.026f};
            if(s<0)c.x-=3.841f;
            if(!g.yes(.186f))invited(c,g.s(PI),g.n(38),true);
        }
        for(int j=0;j<5;j++){
            V c{-5.477f-1.961f*(j%2),s*(4.346f+2.394f*(j/2)),piso+.016f};
            if(s<0&&j>2)c.y-=.43f;
            float sc=g(.861f,.979f);
            float phase=g.f(),speed=g(.817f,1.317f);
            auto a=gala.people[2*g.n(19)],b=gala.people[1+2*g.n(19)];
            w.motion.emplace_back([=](float t){
                float theta=t*speed+tau*phase;
                V dir=polar(theta);
                float radius=.397f+.067f*cosf(t*3.14159f+phase*6.283f);
                V delta=dir*radius;
                a->move(salon*Pose(c+delta,theta-PI*.5f,V(sc)),white,14.1f+phase*.726f);
                b->move(salon*Pose(c-delta,theta+PI*.5f,V(sc*1.012f)),white,14.22f+phase*.667f);
            });
        }
    }
    w.glow(salon({0,-1.311f,8.633f}),rgb(0xe51287)*2.391f,20.671f,{1,1,.716f});
    w.glow(salon({-3.84f,3.113f,1.24f}),rgb(0x3771f3)*1.174f,13.453f,{1,1,.411f});
    w.glow(salon({3.373f,.117f,19.121f}),rgb(0xff2486)*2.318f,18.217f,{1,1,.526f});
}
}
