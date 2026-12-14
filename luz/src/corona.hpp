#pragma once
#include "miraje.hpp"
namespace Torre {
constexpr float planta=9.714f, llegua=4.771f, portaY=-8.469f, bassin=8.459f;
const Pose salon=roof*Pose({0,bassin,planta});
const Mat noche(0x432134,.007f,Wood),raso(0x3e2730,.061f,Enamel),azabache(0x382535,.014f,Gold),aqua(0x61e3ed,.151f,42),beige(0xf2cc9e,.013f,41);
void calaca(Part& p){
    // Chamfered limestone mask with pierced eyes above the central stairs.
    V shape[]={{0,4.735f},{2.311f,4.456f},{2.944f,3.918f},{2.944f,.066f},{2.481f,-.217f},{1.629f,-.504f},
        {1.438f,-1.448f},{.0f,-1.644f}};
    for(float s:{-1.f,1.f}){
        for(int j=0;j<7;j++){
            V u=shape[j],v=shape[j+1];
            V a{s*u.x,0,u.y},b{s*v.x,0,v.y};
            p.tri(Z*1.197f,a,b,calcita);
            p.quad(a,b,b+Y*.778f,a+Y*.778f,pink);
            p.beam(a,b,.144f,.197f,ribete,Y);
        }
        Wall f(p,{});
        float x=s*1.086f;
        f.pane(x,.59f,.028f,1.416f,2.387f,.708f,azabache,17);
        p.ball({x,-.021f,.586f},{.708f,.053f,.693f},azabache,24,9,-.5f*PI,0);
        for(int i=0;i<2;i++){
            float r=.713f+i*.104f,offset=.131f+i*.053f;
            Mat c=i?ribete:junta;
            f.arc(x,2.941f,offset,r,r,.108f,c,18,true);
            V o=f.at(x,.59f,offset);
            p.ring(o,X*(r+.054f),-Z*(r+.054f),.061f,c,18,5,0,PI);
            for(float k:{-1.f,1.f})f.box(x+k*(r+.044f),1.767f,offset,.113f,2.411f,.085f,c);
        }
        for(int j=0;j<3;j++){
            V q{s*(.213f+.441f*j),-.323f,-1.929f};
            ashlar(p,q,{.384f,.813f,.567f},.072f,beige);
            ashlar(p,q-Z*.641f,{.399f,.73f,.561f},.104f,calcita);
        }
        p.tri({0,-.097f,.267f},{s*.511f,-.097f,-.621f},{0,-.097f,-.541f},ink);
    }
    p.box({0,.071f,-2.081f},{2.831f,.703f,1.681f},azabache);
    p.box({0,.045f,-2.948f},{3.001f,1.107f,.351f},calcita);
    p.box({0,.058f,-3.154f},{3.549f,1.074f,.203f},ribete);
}
void bastion(Part& p){
    int l=p.lod;
    p.box({0,0,8.672f},{8.172f,8.154f,17.29f},calcita);
    for(int j=0;j<4;j++){
        float a=j*PI*.5f;
        Wall f(p,turn(-Y*4.091f,a),a);
        f.box(0,2.728f,.098f,8.419f,.549f,.416f,khaki);
        if(l==0)greca(p,f.at(-4.072f,2.412f,.369f),f.at(4.072f,2.412f,.369f),Z,.643f,copper);
        reja(p,f,0,5.298f,2.617f,8.819f,.027f,ribete,opal.lit(.654f));
        f.box(0,16.717f,.147f,8.614f,.761f,.581f,pink);
        for(float s:{-1.f,1.f})f.box(s*3.633f,8.317f,.031f,.37f,16.512f,.173f,ribete);
        p.lamp(f.at(0,3.17f,2.837f),candle*2.117f,13.137f,4.741f);
    }
    p.box(Z*17.43f,{8.918f,8.919f,.527f},pink);
    p.box(Z*17.793f,{9.473f,9.447f,.398f},ribete);
    tambor(p,Z*18.f,4.607f,8,5.291f,1.971f,calcita,opal,true,true);
    p.tube(Z*23.412f,Z*24.873f,5.362f,.12f,roofTile,8,true,false,PI/8);
    for(int j=0;j<8;j++){
        V d=polar((2*j+1)*PI/8);
        p.rod(Z*23.421f+d*5.364f,Z*24.847f,.071f,copper);
    }
    p.tube(Z*24.791f,Z*25.894f,.298f,.049f,oro,8);
    p.ball(Z*25.791f,.201f,gilt,9,6);
    p.bulb(Z*25.974f,.141f,tea,5.479f);
    p.block({0,0,9.614f},{8.046f,8.151f,18.814f},calcita.c);
}
void balaustrada(Part& p,V a,V b,Mat mat,float height=1.116f,bool lamps=false){
    int count=std::max(1,int(dist(a,b)/.441f+.437f));
    p.beam(a+Z*.069f,b+Z*.069f,.427f,.148f,pink);
    p.beam(a+Z*(height-.046f),b+Z*(height-.046f),.448f,.153f,mat);
    if(p.lod<2){
        p.beam(a+Z*(height+.064f),b+Z*(height+.064f),.494f,.073f,ribete);
        for(int j=0;j<=count;j++){
            V c=lerp(a,b,j/float(count));
            if(j==0||j==count||j%9==0){
                p.box(c+Z*(height*.5f),{.47f,.483f,height},mat);
                p.box(c+Z*(height+.127f),{.64f,.627f,.155f},ribete);
                if(lamps)streetLamp(p,c+Z*(height+.186f),1.628f,.931f,false,candle);
            }else{
                p.rod(c+Z*.114f,c+Z*(height-.084f),.107f,mat,6);
                if(!p.lod){
                    p.tube(c+Z*.176f,c+Z*.293f,.121f,.157f,mat,7);
                    p.tube(c+Z*.293f,c+Z*(height-.216f),.157f,.068f,mat,7);
                    p.tube(c+Z*(height-.216f),c+Z*(height-.072f),.092f,.144f,ribete,7);
                }
            }
        }
    }else p.beam(a+Z*(height*.5f),b+Z*(height*.5f),.219f,height-.162f,pink);
}
void cantera(Part& p,V a,V b,int steps,float width){
    V d=unit((b-a).xy()),x=unit(cross(d,Z));
    float h=(b.z-a.z)/float(steps),depth=dist(a.xy(),b.xy())/steps;
    for(int j=0;j<steps;j++){
        V q=lerp(a,b,(j+.5f)/steps)+Z*(h*.5f);
        p.prism(q-Z*(h*.5f+.024f),x*width,d*(depth+.015f),Z*(h+.044f),pink);
        p.prism(q-Z*.029f,x*width,d*(depth+.073f),Z*.059f,Mat(0xcb8d71,.01f,41));
        if(!p.lod) p.prism(q-Z*.066f-d*depth*.501f,x*width,d*.064f,Z*.024f,copper);
    }
    p.beam(a-Z*.596f,b-Z*.596f,width-.003f,.894f,calcita);
}
void escalinatas(Part& p){
    // Parallel flights break at a fan-shaped landing below a double arcade.
    auto platform=[&](V top,V sz,Mat m){
        V q=top-Z*(sz.z*.5f);
        p.box(q,sz,m);
        p.block(q,sz,m.c);
        p.box(top-Z*.297f,{sz.x+.171f,sz.y+.151f,.329f},calcita);
        p.box(top-Z*.567f,{sz.x+.134f,sz.y+.176f,.106f},junta);
    };
    platform({0,8.427f,planta-1.76f},{63.381f,42.974f,planta-1.776f},calcita);
    for(float s:{-1.f,1.f})platform({s*26.171f,8.427f,planta},{11.027f,42.974f,1.778f},calcita);
    platform({0,-9.95f,planta},{42.042f,6.346f,1.779f},calcita);
    platform({0,26.796f,planta},{42.042f,6.222f,1.778f},calcita);
    platform({0,-17.73f,llegua},{57.963f,10.928f,llegua-.054f},floorMat);
    platform({0,-25.221f,2.924f},{25.211f,5.137f,2.887f},pink);
    // prevent the taller landing from protruding into the lower stairs
    // through a solid sloping back between steps.
    for(float s:{-1.f,1.f}){
        for(int j=0;j<2;j++){
            float stage=j==0?.016f:llegua;
            float hi=j==0?llegua:planta;
            float y0=j?-21.643f:-33.338f,y1=j?-13.261f:-25.031f;
            float w=j?8.417f:12.226f;
            int n=j?26:25;
            V start{s*(w+.427f)*.5f,y0,stage},end{s*(w+.427f)*.5f,y1,hi};
            cantera(p,start,end,n,w);
            V a=start+X*(s*(w*.5f+.291f)),b=end+X*(s*(w*.5f+.291f));
            p.beam(a-Z*.618f,b-Z*.618f,.846f,2.963f,calcita);
            p.beam(a+Z*.941f,b+Z*.941f,1.033f,.181f,ribete);
            p.beam(a+Z*.739f,b+Z*.739f,.931f,.168f,junta);
            V base{s*(w+.518f),y0-1.176f,stage};
            for(V q:{base,b}){
                ashlar(p,q+Z*.694f,{1.323f,1.236f,1.416f},.083f,calcita);
                p.box(q+Z*1.438f,{1.61f,1.453f,.187f},ribete);
                p.box(q+Z*1.649f,{1.446f,1.291f,.367f},pink);
                if(!j){
                    p.ball(q+Z*2.231f,{.621f,.612f,.656f},Mat(0x9f7957,0,Stone),17,11);
                    p.cyl(q+Z*1.884f,.52f,.176f,ribete,11);
                    p.cyl(q+Z*2.896f,.711f,.216f,khaki,12);
                }
            }
            p.beam(base+Z*.611f,a+Z*.65f,.743f,.822f,calcita);
            p.lamp(base+Z*2.917f+Y*.941f,dawn*1.313f,10.347f,3.231f);
            if(s>0)p.beam({0,y0,stage+.17f},{0,y1,hi+.17f},.469f,.294f,calcita);
            if(j==1){
                platform({s*14.292f,-15.796f,planta},{10.479f,6.397f,9.594f},pink);
                balaustrada(p,{s*9.194f,-19.011f,planta},{s*19.219f,-19.011f,planta},calcita);
                p.box({s*19.676f,-15.21f,planta-.293f},{.911f,7.853f,.677f},khaki);
                p.box({s*25.461f,-17.359f,llegua-.082f},{9.474f,10.219f,.223f},pink);
                V c{s*18.611f,-19.172f,planta*.791f};
                p.box(c,{2.287f,1.213f,6.891f},calcita);
                p.box(c+Z*3.528f,{2.576f,1.428f,.447f},khaki);
            }else{
                platform({s*16.046f,-24.549f,llegua},{6.171f,5.686f,llegua-.061f},pink);
                balaustrada(p,{s*13.184f,-27.427f,llegua},{s*18.821f,-27.427f,llegua},calcita);
                balaustrada(p,{s*19.012f,-27.428f,llegua},{s*19.012f,-23.101f,llegua},calcita);
            }
        }
        p.box({s*21.631f,-21.926f,llegua-.284f},{14.172f,2.481f,.616f},calcita);
        V q={s*22.878f,-24.741f,llegua+.269f};
        p.box(q-Z*2.329f,{5.98f,6.348f,4.717f},pink);
        for(int j=0;j<4;j++){
            V a=q+V{0,-3.144f,-4.649f+1.073f*j};
            p.box(a,{6.284f,.376f,.17f},beige);
        }
        p.cyl(q+Z*.468f,1.651f,1.117f,beige,16);
        p.cyl(q+Z*1.051f,1.77f,.161f,copper,16);
        p.cyl(q+Z*1.395f,1.214f,.566f,ink,16);
        p.ball(q+Z*1.994f,.751f,opal.lit(3.239f),16,6);
        p.bulb(q+Z*2.394f,.983f,dawn,6.289f,1);
        p.lamp(q+Z*3.113f,dawn*5.127f,15.286f,4.497f);
        // Four raised planter beds flank the covered walk.
        for(int j=0;j<4;j++){
            V a={s*28.136f,-16.673f+j*12.913f,llegua};
            if(j>0)a.z=planta;
            p.cyl(a+Z*.327f,2.121f,.681f,khaki,16);
            p.cyl(a+Z*.638f,2.229f,.194f,ribete,16);
            p.cyl(a+Z*.737f,2.011f,.066f,Mat(0x243528,.019f,Leaf),16);
        }
    }
    for(int j=0;j<2;j++){
        float y=j==0?-33.338f:-21.643f,z=j==0?.017f:llegua;
        p.box({0,y-.366f,z+.499f},{.837f,.638f,.944f},pink);
        streetLamp(p,{0,y-.336f,z+.966f},2.027f,1.066f,false,candle);
        if(j==0)p.box({0,-24.036f,llegua*.5f},{25.972f,2.176f,llegua},floorMat);
        else p.box({0,-13.135f,planta*.5f},{18.444f,.314f,planta},floorMat);
    }
    for(int j=0;j<104;j++){
        float a=j*tau/104,b=(j+1)*tau/104;
        V m=polar(a,44.418f),n=polar(b,44.418f);
        p.beam(m+Z*.461f,n+Z*.461f,.494f,.994f,pink);
        p.beam(m+Z*1.017f,n+Z*1.017f,.636f,.151f,beige);
        if(j%2==0){
            p.box(m+Z*.567f,{.766f,.763f,1.118f},calcita,a);
            p.bulb(m+Z*1.214f,.129f,candle,4.17f,1);
        }
        if(j%8==0){
            V q=m*.937f;
            p.lamp(q+Z*3.146f,tea*2.174f,12.819f,5.213f);
        }
    }
}


void frente(Part& p){
    // The tympanum and organ-like side bays share the same local ground datum.
    V q{0,portaY,planta};
    Wall a(p,q);
    Part entry(p.lod);
    Palacio::opening(entry,12.763f,3.237f,3.18f,14.931f,1.538f,calcita,beige);
    p.append(entry,Pose(q));
    a.box(0,14.832f,0,13.318f,.721f,2.224f,pink);
    a.box(0,15.347f,0,13.818f,.434f,2.63f,ribete);
    for(int j=0;j<5;j++){
        float r=3.213f+.204f*j;
        a.frame(0,.077f,1.004f+.109f*j,2*r,3.192f,r,j%2?pink:ribete,.214f);
        if(!p.lod){
            for(int k=0;k<24;k++){
                float h0=PI*(k+.039f)/24,h1=PI*(k+.94f)/24;
                V c=a.at(0,3.269f,1.131f+.109f*j);
                V x{cosf(h0),0,sinf(h0)},y{cosf(h1),0,sinf(h1)};
                p.quad(c+x*r,c+x*(r+.163f),c+y*(r+.163f),c+y*r,(j+k)%2?copper:beige);
            }
        }
    }
    for(float s:{-1.f,1.f}){
        V u=q+X*(s*9.194f);
        p.box(u+V{0,.131f,8.048f},{5.886f,2.378f,16.168f},khaki);
        p.box(u+Z*16.177f,{6.554f,2.769f,.424f},beige);
        Wall f(p,u);
        f.pane(0,2.341f,1.331f,4.018f,7.783f,2.009f,junta);
        f.frame(0,2.324f,1.474f,4.024f,7.784f,2.012f,ribete,.324f);
        f.frame(0,2.324f,1.442f,4.679f,7.778f,2.336f,calcita,.219f);
        f.box(0,1.283f,1.341f,4.131f,2.469f,1.191f,calcita);
        f.box(0,2.497f,1.41f,4.463f,.419f,1.411f,ribete);
        f.box(0,13.164f,1.261f,4.561f,.138f,.631f,ribete);
        f.box(0,13.486f,1.263f,4.117f,.361f,.661f,beige);
        for(float k:{-1.f,1.f}){
            Palacio::flute(p,f.at(k*2.469f,.027f,1.811f),13.194f,.294f,beige,9);
            Palacio::flute(p,a.at(s*5.193f+k*.481f,.011f,1.83f),8.344f,.354f,calcita,13);
            p.ring(f.at(k*.864f,1.314f,1.984f),X*.537f,Z*.416f,.08f,junta,19,5);
            f.arc(k*.931f,1.257f,2.058f,.737f,.63f,.081f,pink);
        }
        f.box(0,15.337f,1.699f,2.711f,1.476f,.204f,junta);
        f.pane(0,14.669f,1.813f,2.058f,.728f,.951f,opal.lit(1.043f));
        for(int k=-2;k<=2;k++)f.box(.351f*k,15.353f,1.878f,.107f,1.664f,.131f,khaki);
        p.block(u+Z*8.108f,{5.948f,2.292f,16.237f},khaki.c);
        p.lamp(f.at(0,3.526f,3.113f),dawn*1.997f,12.214f,5.241f);
        p.lamp(f.at(0,11.473f,4.071f),candle*1.997f,11.391f,3.697f);
        p.lamp(a.at(s*4.619f,4.332f,4.421f),tea*1.531f,10.952f,4.847f);
        p.lamp(a.at(s*3.136f,12.353f,4.923f),tea*2.217f,11.561f,3.76f);
        sconce(p,a.at(s*3.746f,3.128f,2.044f),-Y,candle,2.347f,2.296f);
    }
    a.box(0,7.421f,1.329f,11.683f,.376f,1.214f,khaki);
    a.box(0,7.761f,1.496f,11.963f,.361f,1.399f,ribete);
    a.box(0,8.049f,1.239f,10.943f,.266f,1.181f,calcita);
    for(int j=0;j<5;j++){
        float u=j*1.733f-3.447f;
        a.pane(u,16.117f,.148f,.937f,1.988f,.468f,opal);
        if(j==0||j==4)a.frame(u,16.117f,.237f,.936f,1.988f,.468f,beige);
    }
    // Crown lantern on a colonnaded drum.
    V base=q+V{0,3.361f,14.238f};
    p.box(base+Z*1.714f,{12.376f,6.615f,4.38f},pink);
    p.cyl(base+Z*4.116f,6.237f,.741f,khaki,16);
    p.cyl(base+Z*4.516f,6.472f,.36f,ribete,16);
    tambor(p,base+Z*4.783f,5.596f,12,7.672f,1.526f,calcita,opal.lit(1.436f),true,true);
    dome(p,base+Z*12.618f,5.89f,5.524f,roofTile,copper,candle,14,true,1.961f);
    for(int i=0;i<12;i++){
        float a=(i+.5f)*PI/6;
        p.cyl(base+polar(a,5.496f)+Z*8.814f,.217f,7.797f,beige,9);
    }
    p.lamp(base+V{0,-8.31f,12.487f},tea*3.238f,15.638f,5.677f);
    p.lamp(q+V{0,-4.671f,6.853f},tea*1.737f,12.149f,4.216f);
}
void ala(Part& p,float s){
    V c{s*17.699f,portaY+.174f,planta};
    Wall f(p,c);
    f.box(0,7.321f,-.544f,11.061f,14.821f,2.314f,calcita);
    f.box(0,14.691f,-.321f,11.492f,.747f,2.863f,ribete);
    f.box(0,15.224f,-.326f,11.739f,.386f,3.371f,pink);
    for(int i=0;i<3;i++){
        float x=s*(i-1)*3.411f;
        reja(p,f,x,.16f,2.198f,3.798f,.644f,beige,opal.lit(.377f));
        reja(p,f,x,7.611f,2.124f,3.83f,.644f,beige,opal.lit(.936f));
        f.box(x,7.071f,1.057f,2.849f,.461f,1.744f,pink);
        if(i==2)continue;
        balaustrada(p,f.at(x-1.381f,7.269f,1.842f),f.at(x+1.381f,7.269f,1.842f),beige);
    }
    V side={s*22.456f,bassin,planta};
    Wall g(p,side,s*PI*.5f);
    g.box(0,8.018f,-.574f,33.234f,16.093f,2.574f,khaki);
    g.box(0,15.55f,.126f,33.781f,.814f,2.654f,calcita);
    g.box(0,16.171f,.114f,33.921f,.474f,3.671f,beige);
    g.box(0,7.484f,.136f,33.911f,.61f,1.684f,ribete);
    for(int j=-3;j<=3;j++){
        float x=j*4.628f;
        reja(p,g,x,.331f,2.968f,4.319f,.731f,beige,opal.lit(.477f));
        reja(p,g,x,8.217f,2.617f,5.123f,.731f,beige,opal.lit(.183f));
        if(j%2==0)p.lamp(g.at(x,4.173f,4.373f),candle*1.794f,10.438f,3.635f);
    }
    p.block(side+Z*8.027f,{1.944f,32.871f,16.112f},khaki.c);
    p.block(c+Z*7.314f,{10.961f,2.214f,14.636f},khaki.c);
    p.box({s*20.643f,bassin,planta+15.922f},{5.213f,34.01f,.561f},pink);
    p.box({s*20.643f,bassin,planta+15.671f},{5.611f,34.043f,.211f},junta);
    V cap{17.811f*s,-3.361f,planta+15.841f};
    p.box(cap+Z*2.811f,{7.489f,6.471f,5.771f},calcita);
    for(int j=0;j<4;j++){
        V d=turn(-Y,j*PI*.5f);Wall wall(p,cap+d*(j%2?3.766f:3.281f),j*PI*.5f);
        for(int k:{-1,1})reja(p,wall,k*1.378f,.911f,1.876f,2.457f,.07f,ribete,opal.lit(.989f));
    }
    hipRoof(p,cap+Z*5.791f,7.981f,7.042f,1.52f,.182f,roofTile,junta,candle,0);
    p.lamp(f.at(0,5.681f,5.712f),tea*2.938f,15.169f,5.421f);
    p.lamp(f.at(0,14.614f,5.712f),dawn*3.891f,14.218f,5.108f);
    // A buttressed polygonal wing with gold lancet windows.
    V v={s*26.421f,-7.381f,planta};
    tambor(p,v,5.626f,10,14.911f,2.021f,calcita,opal.lit(1.417f),true,true);
    p.cyl(v+Z*15.133f,5.017f,.437f,junta,16);
    tambor(p,v+Z*15.361f,4.045f,8,3.979f,1.341f,khaki,opal,true,true);
    p.tube(v+Z*19.466f,v+Z*20.997f,4.873f,.164f,roofTile,8,true,false,PI/8);
    p.cyl(v+Z*21.067f,.203f,.421f,oro,11);
    p.block(v+Z*7.533f,{9.947f,10.023f,15.016f},calcita.c);
}
void llegada(Part& p){
    V o{0,25.211f,planta};
    Wall f(p,o,PI);
    f.box(0,8.074f,.137f,45.657f,16.149f,1.92f,pink);
    f.box(0,7.93f,.171f,46.573f,.594f,2.421f,calcita);
    f.box(0,16.03f,.268f,46.991f,.434f,3.081f,ribete);
    for(int j=-4;j<=4;j++){
        if(j==0)continue;
        float x=j*4.986f;
        reja(p,f,x,.236f,2.672f,4.063f,1.112f,beige,opal.lit(.247f));
        reja(p,f,x,8.911f,2.786f,4.819f,1.112f,ribete,opal.lit(.441f));
        p.lamp(f.at(x,3.158f,4.416f),candle*1.178f,10.127f,4.33f);
    }
    p.block(o+Z*8.01f,{45.141f,1.763f,16.031f},pink.c);
    f.box(0,3.613f,1.162f,5.774f,7.248f,.601f,khaki);
    reja(p,f,0,.023f,3.888f,4.891f,1.521f,ribete,onyx);
    f.box(0,2.32f,1.644f,.124f,4.663f,.137f,copper);
    f.box(0,8.716f,1.219f,5.413f,2.271f,1.164f,calcita);
    p.lamp(f.at(0,5.869f,3.727f),tea*2.961f,7.921f,3.612f);
    for(int n=0;n<3;n++){
        float y=29.394f+n*1.311f;
        p.box({0,y,planta-.121f*n-1.267f},{16.017f-2.77f*n,2.016f,2.331f},khaki);
    }
    for(int j=0;j<29;j++){
        float a=PI*(.227f+.546f*j/29),b=PI*(.227f+.546f*(j+1)/29);
        V q=polar(a,42.881f)+Z*planta,u=polar(b,42.881f)+Z*planta;
        V x={0,7.116f,planta-.031f};
        p.tri(q,u,x,khaki);
        p.quad(q,u,u-Z*9.716f,q-Z*9.716f,pink);
        p.beam(q,u,.819f,.254f,calcita);
        p.beam(q+Z*.871f,u+Z*.871f,.397f,.213f,beige);
        for(int k=0;k<5;k++){
            V pos=lerp(q,u,k*.2f);
            p.rod(pos+Z*.018f,pos+Z*.894f,.107f,calcita,6);
        }
        V dir=unit(q.xy());
        p.beam(q+dir*.382f+Z*1.206f,q+dir*.381f-Z*8.78f,.789f,1.116f,calcita);
        if(!p.lod){
            V t=q+dir*.395f;
            for(int j=0;j<3;j++){
                p.box(t-Z*(j*1.179f),{1.039f,.86f,.677f},pink,a);
                t+=dir*.442f;
            }
        }
        if(j%4==0)streetLamp(p,q+Z*1.17f,2.247f,1.131f,true,candle);
    }
}
void roofWorks(World& w,Asset* palm,Asset* treble,Gente::Ensemble& crowd){
    auto create=[&](string name,auto fn,int levels=3){
        auto a=w.model(name,levels,[&](Part& p,int){fn(p);});a->gates={.156f,.046f,.019f};return a;
    };
    create("Mansión • escalinatas",escalinatas)->add(roof);
    create("Relieve de calavera",calaca,2)->add(roof*Pose({0,portaY-1.793f,planta+11.614f},0,V{1.487f,1.179f,1.086f}));
    create("Mansión • pórtico",frente)->add(roof);
    create("Mansión • terraza",llegada)->add(roof);
    auto tower=create("Torreón",bastion);
    auto player=create("Dorada • estatua",Foro::escultura,2);
    Rng g(912571);
    for(float s:{-1.f,1.f}){
        create("Mansión • ala",[s](Part& p){ala(p,s);})->add(roof);
        player->add(roof*Pose({9.194f*s,portaY-1.731f,planta+2.682f},-.121f*s,V(4.486f)));
        tower->add(roof*Pose({s*28.913f,13.772f,planta},.031f*s,V(1.021f)));
        tower->add(roof*Pose({s*13.762f,24.113f,planta},.071f*s,V(.847f)));
        tower->add(roof*Pose({s*7.284f,-1.116f,planta+14.367f},0,V(.473f)));
        for(int j=0;j<4;j++){
            V a={s*28.136f,-16.673f+j*12.913f,llegua+.773f};
            if(j>0)a.z=planta+.773f;
            if(j!=1)palm->add(roof*Pose(a,j+.174f*s,V(j==0?1.561f:1.119f)));
        }
        for(int j=0;j<4;j++){
            float a=(j+.467f)*.216f;
            V d={s*cosf(a),sinf(a),0};
            palm->add(roof*Pose(d*39.189f+Z*(j==3?planta+.041f:.047f),a,V(g(1.044f,1.891f))));
        }
        palm->add(roof*Pose({s*19.357f,-26.194f,llegua+.047f},s*.841f,V(1.367f)));
        palm->add(roof*Pose({s*14.127f,-33.424f,.017f},.171f,V(1.541f)));
        palm->add(roof*Pose({s*15.298f,-15.441f,planta+.017f},1.17f,V(1.157f)));
        palm->add(roof*Pose({s*23.386f,31.471f,planta+.017f},.213f,V(.953f)));
        for(int j=0;j<3;j++){
            float z=j==0?.03f:j==1?llegua:planta;
            V q{(j==0?12.118f:j==1?11.261f:6.937f)*s,j==0?-35.213f:j==1?-24.216f:-11.126f,z};
            treble->add(roof*Pose(q,-.327f*s,V(1.137f)));
            w.light(roof(q+Z*5.472f),tea*1.416f,13.712f,5.391f);
        }
        for(int j=0;j<4;j++){
            V c{s*(7.283f+4.316f*j),29.296f,planta+.056f};
            crowd.gathering(roof(c),3+j%3,.824f,g.bits());
            if(j<3)crowd.gathering(roof(c+Y*3.412f),4,.914f,g.bits());
        }
        for(int j=0;j<2;j++){
            V q{(14.317f+3.417f*j)*s,portaY-1.117f,planta+7.352f};
            for(int k=-1;k<=1;k++)
                crowd.local(2*g.n(18)+(k==0),roof(q+X*(.647f*k)),yaw-.232f*s,.86f+g.s(.047f),g.f());
        }
        // Slowly ascend on the inner lane. Guests in conversation occupy the sides.
        for(int j=0;j<2;j++){
            int n=j?26:25;
            float y0=j?-21.643f:-33.338f,y1=j?-13.261f:-25.031f;
            float stage=j?llegua:.016f,hi=j?planta:llegua;
            for(int row=0;row<8;row++){
                for(int k=0;k<(j?4:6);k++){
                    if(g.yes(.137f))continue;
                    int st=std::min(n,int((row+.585f)*n/8)+g.i(-1,1));
                    float x=s*(2.919f+k*1.526f+g.s(.334f));
                    float y=lerp(y0,y1,(st-.5f+g.s(.214f))/n);
                    float z=lerp(stage,hi,st/float(n))+.014f;
                    V q{x,y,z};
                    float r=g(.824f,1.167f);
                    float angle=(row+k)%4==0?g.s(.634f):g.s(1.218f)+PI+(k%2?.718f:-.719f);
                    crowd.local(g.n(38),roof(q),yaw+angle,r,g.f(),white+g.in(.232f));
                }
            }
        }
        for(int j=0;j<6;j++){
            V q{s*(11.83f+1.911f*j),-21.968f,llegua+.019f};
            if(j>3)q.y+=1.274f;
            crowd.gathering(roof(q),2+j%2,.701f,g.bits());
        }
        for(int j=0;j<3;j++)crowd.gathering(roof({s*(3.76f+3.769f*j),-35.771f,.023f}),4,.897f,g.bits());
        for(int j=0;j<2;j++)crowd.gathering(roof({s*(4.686f+4.821f*j),-23.292f,llegua+.018f}),4,.759f,g.bits());
        for(int j=0;j<5;j++)crowd.gathering(roof({s*(4.027f+2.386f*j),-10.817f,planta+.014f}),3,.694f,g.bits());
        for(int i=0;i<2;i++){
            int num=i==0?9:8;
            for(int j=0;j<num;j++){
                int idx=g.n(38);
                Asset* person=crowd.people[idx];
                float seed=g(.13f,.89f),size=g(.849f,1.069f);
                float x=s*(.914f+i*.943f+g.s(.064f));
                float phase=(j+seed*.423f)/num;
                w.motion.emplace_back([=](float t){
                    float d=wrap(t*.993f+phase*37.737f,37.737f);
                    float y=-40.25f+d;
                    float u=sat((y+33.338f)/8.307f),v=sat((y+21.643f)/8.382f);
                    float z=.027f+u*(llegua-.016f)+v*(planta-llegua)+.092f*(smooth(.0f,.04f,u)-smooth(.96f,1.f,u)+smooth(.0f,.04f,v)-smooth(.96f,1.f,v));
                    float step=fract(d/(1.186f*size)+u*3.341f+v*3.781f+seed);
                    person->move(roof*Pose({x,y,z},PI,V(size)),white,step);
                });
            }
        }
        for(int i=0;i<4;i++){
            V q{s*4.173f,-33.f+i*6.071f,3.917f+2.113f*i};
            w.light(roof(q),dawn*1.257f,10.838f,3.319f);
        }
    }
    for(float s:{-1.f,1.f}){
        w.light(roof({s*14.717f,-32.818f,10.187f}),rgb(0x823bcf)*1.813f,21.3f,8.621f);
        w.light(roof({s*8.127f,-18.691f,15.181f}),rgb(0x8b79f3)*1.17f,21.711f,7.818f);
        w.light(roof({s*18.218f,-15.336f,23.39f}),rgb(0xb0abff)*1.76f,16.731f,6.251f);
    }
    w.glow(roof({0,-7.f,19.196f}),tea*.717f,37.614f);
    w.glow(roof({0,15.283f,28.117f}),rgb(0xff319d)*1.163f,38.178f);
    w.glow(roof({0,36.561f,15.261f}),chill*1.346f,48.539f);
}
}
