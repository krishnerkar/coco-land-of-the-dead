#pragma once
#include "conjunto.hpp"
namespace Foro {
const Mat cuarzo(0xa18779,0,Stone),mosaico(0x704e4f,0,37),clay(0x77453b,.002f,Tile);
void balaustre(Part& p){
    p.box({0,0,.068f},{.293f,.287f,.136f},cuarzo);
    if(p.lod>0){p.tube(Z*.103f,Z*.942f,.101f,.073f,cuarzo,5);return;}
    p.revolve({},{{.136f,.126f},{.134f,.176f},{.077f,.209f},{.088f,.246f},{.11f,.251f},{.117f,.317f},{.069f,.546f},{.061f,.601f},
        {.063f,.749f},{.1f,.791f},{.101f,.821f},{.083f,.856f},{.113f,.877f},{.111f,.939f}},cuarzo,11);
}
void bordeAlto(Part& p,V a,V b){
    p.beam(a+Z*.081f,b+Z*.081f,.479f,.165f,granite);
    p.beam(a+Z*.966f,b+Z*.966f,.43f,.161f,cuarzo);
    p.beam(a+Z*1.052f,b+Z*1.052f,.456f,.054f,borde);
}
void cordon(World& w,Pose site,Asset* post,Asset* column,vector<V> paths,bool lights=true){
    auto rail=w.model("Balaustrada del foro",2,[&](Part& p,int l){
        for(int i=1;i<paths.size();i++)bordeAlto(p,paths[i-1],paths[i]);
        for(int i=0;i<paths.size();i++)if(i==0||i==paths.size()-1||i%7==0){
            V q=paths[i];
            ashlar(p,q+Z*.503f,{.532f,.529f,1.083f},.039f,cuarzo);
            ashlar(p,q+Z*1.086f,{.634f,.664f,.171f},.034f,borde);
        }
    });
    rail->add(site);
    float height=0;
    for(int j=1;j<paths.size();j++){
        V a=paths[j-1],b=paths[j];
        int count=max(1,int(length(b-a)/.395f+.51f));
        for(int k=0;k<count;k++){
            V q=lerp(a,b,(k+.5f)/count);
            column->add(site*Pose(q,atan2f((b-a).y,(b-a).x)));
        }
        if(lights&&(j%7==0||j==paths.size()-1))post->add(site*Pose(b+Z*1.13f,0,V(.737f)));
    }
}
void voluta(Part& p,float r,V center,int dir){
    V o=center;
    for(int j=0;j<32;j++){
        float l=PI*j/32,b=PI*(j+1.f)/32;
        float a=dir>0?l+PI:l,t=dir>0?b+PI:b;
        V x=polar(a),y=polar(t);
        V q=o+x*r,k=o+y*r;
        V u=q-Z*.951f,v=k-Z*.951f;
        p.quad(u,v,k,q,granite);
        p.quad(q,k,o+y*(r+.36f),o+x*(r+.36f),cuarzo);
    }
}
void layout(Part& p){
    auto slab=[&](V center,float w,float d,float h,Mat stone){
        V o=center-Z*h*.5f;V v{w,d,h};
        p.box(o,v,stone);p.block(o,v,stone.c);
        p.box(center-Z*h,V{w+.164f,d+.141f,.215f},negro);
    };
    slab({0,-5.279f,suelo},19.831f,9.732f,2.67f,mosaico);
    slab({0,6.827f,suelo-.004f},26.741f,14.614f,2.817f,mosaico);
    slab({0,-7.119f,suelo-4.867f},53.584f,22.683f,1.657f,mosaico);
    slab({0,-21.67f,grada},33.92f,17.111f,4.218f,mosaico);
    slab({0,-37.772f,grada-.095f},34.47f,15.116f,4.187f,granite);
    slab({0,-26.54f,grada-.028f},60.661f,24.439f,3.681f,mosaico);
    slab({0,17.185f,suelo-.024f},47.468f,6.63f,2.556f,granite);
    for(float s:{-1.f,1.f}){
        auto bridge=[&](V o,float deck,float width){
            Part arch(p.lod);
            Palacio::opening(arch,9.141f,1.673f,2.618f,5.71f,5.242f,granite,cuarzo);
            p.append(arch,Pose(o));
            p.box(o+Z*5.549f,{9.198f,5.277f,.395f},mosaico);
        };
        bridge({14.385f*s,-8.817f,suelo-5.735f},suelo,5.13f);
        slab({s*23.284f,-1.39f,suelo+.028f},9.196f,25.854f,4.832f,mosaico);
        slab({s*19.571f,10.85f,suelo-.028f},12.451f,10.478f,3.896f,granite);
        slab({s*29.538f,-9.995f,suelo-.03f},6.311f,56.46f,2.884f,granite);
        slab({s*14.833f,-4.411f,suelo-4.052f},10.933f,10.131f,1.327f,mosaico);
        for(float y:{-6.05f,-11.421f}){
            p.beam({s*9.663f,y,suelo+.044f},{s*19.036f,y,suelo+.044f},.273f,.162f,borde);
        }
        V c{s*14.777f,-2.757f,suelo-3.271f};
        p.lamp(c,(s<0?rgb(0x6335ff):rgb(0x40ddef))*8.771f,11.731f,3.29f);
        p.lamp(c-Y*6.442f,rosa*6.446f,10.17f,2.726f);
        V pu{14.291f*s,-4.261f,suelo-1.577f};
        p.lamp(pu+Z*.193f,(s<0?rgb(0x6231ff):rgb(0x13b2ce))*6.13f,6.877f,2.397f);
        p.box({9.618f*s,-2.396f,suelo-.087f},{.574f,7.433f,1.631f},granite);
        p.beam({9.617f*s,-6.19f,suelo+.766f},{9.617f*s,.321f,suelo+.766f},.661f,.126f,borde);
        escaleras(p,{s*13.969f,-5.626f,suelo-3.803f},{s*13.969f,2.681f,suelo},2.148f,19);
        escaleras(p,{s*17.241f,-10.713f,suelo},{s*17.241f,-14.576f,grada},2.316f,8);
        escaleras(p,{s*8.433f,-10.011f,suelo},{s*8.433f,-13.451f,grada},3.14f,8);
        escaleras(p,{s*4.127f,-10.012f,suelo},{s*4.127f,-13.345f,grada},4.67f,8);
        for(int i=0;i<3;i++){
            float x=s*(2.154f+i*6.47f);
            V a{x,-13.26f,-2.617f};
            p.box(a,{1.26f,.677f,5.276f},granite);
        }
        V o{s*12.229f,3.468f,suelo};
        p.box(o+Z*.327f,{1.73f,1.389f,.64f},timber);
        p.box(o+Z*.684f,{1.801f,1.446f,.14f},wood);
        for(int i=0;i<9;i++){
            V pos{s*(17.73f+i*.331f),-18.214f,.084f};
            p.box(pos,{.421f,6.871f,.271f},mosaico);
        }
    }
    slab({0,-11.708f,grada},3.17f,3.404f,3.839f,granite);
    // Concentric paving and fan-shaped steps framing the bronze player.
    for(int j=0;j<3;j++){
        V c{(j-1)*8.741f,-22.646f+(j%2?-3.959f:.0f),grada+.017f};
        p.cyl(c,3.75f,.048f,Mat(0x523944,0,37),56);
        p.ring(c+Z*.022f,X*3.525f,Y*3.525f,.087f,cuarzo,59,5);
        if(!p.lod){
            for(int k=0;k<8;k++)p.ring(c+Z*.024f,X*(.462f+k*.393f),Y*(.462f+k*.393f),.019f,Mat(0x816a56,0,Stone),44,4);
            for(int k=0;k<34;k++){
                V d=polar(tau*k/34);
                p.rod(c+Z*.026f+d*.358f,c+Z*.026f+d*3.546f,.0077f,granite,4);
            }
        }
    }
    for(int j=0;j<45;j++){
        float a=PI*(.944f+j/40.363f),b=PI*(.944f+(j+1)/40.363f);
        V x=polar(a),y=polar(b),o{0,-20.26f,grada};
        for(int i=0;i<9;i++){
            float r=14.281f+.378f*i;
            V c=o+Z*(i*.177f+.169f),d=c-Z*.326f;
            p.quad(c+x*r,c+x*(r+.396f),c+y*(r+.396f),c+y*r,cuarzo.dim(i%2?.806f:.88f));
            p.quad(d+x*r,d+y*r,c+y*r,c+x*r,granite);
            if(!p.lod)p.beam(c+x*r,c+y*r,.054f,borde);
        }
        V c=o+Z*1.585f;
        p.quad(c+x*17.613f,c+x*26.251f,c+y*26.251f,c+y*17.613f,mosaico);
        p.quad(c+x*26.251f,c+y*26.251f,c+y*26.251f-Z*5.493f,c+x*26.251f-Z*5.493f,granite);
        p.quad(c+x*26.251f-Z*5.493f,c+y*26.251f-Z*5.493f,c+y*14.682f-Z*5.493f,c+x*14.682f-Z*5.493f,negro);
    }
    for(float s:{-1.f,1.f}){
        V o{s*2.831f,-20.271f,grada+.043f};
        for(int j=0;j<9;j++){
            float theta=-.12f*j;
            V u{o.x+s*2.173f*j,o.y+.47f*sinf(j*.74f),grada+.023f};
            if(j>0)p.beam(V{o.x+s*2.173f*(j-1),o.y+.47f*sinf((j-1)*.74f),grada+.023f},u,.189f,.066f,borde);
        }
    }
    for(float s:{-1.f,1.f})for(int j=0;j<=8;j++){
        V c{19.327f*s,-11.24f+j*2.297f,suelo+.041f};
        p.rod(c,c+Y*2.29f,.054f,borde,4);
    }
}
void aljibe(Part& p,bool glass){
    p.glass=glass;
    V pts[]={{0,2.543f},{-1.937f,-1.849f},{1.937f,-1.849f}};
    V center{0,0,.525f};
    for(int j=0;j<3;j++){
        V a=pts[j],b=pts[(j+1)%3];
        auto q=[&](V x){return center+x*.894f;};
        if(glass){
            p.tri(center,q(a),q(b),Mat(0x46cdb5,.073f,Glass));
            continue;
        }
        p.tri(center-Z*.36f,q(a)-Z*.36f,q(b)-Z*.36f,Mat(0x499b90,.083f,Pattern));
        p.beam(a+Z*.306f,b+Z*.306f,.369f,.626f,granite);
        p.beam(a+Z*.63f,b+Z*.63f,.451f,.129f,borde);
        p.beam(a+Z*.091f,b+Z*.091f,.556f,.217f,borde);
        p.box(a+Z*.366f,{.541f,.546f,.687f},borde,.32f*j);
        p.lamp(a*.57f+Z*.682f,hielo*.615f,3.819f,1.139f);
        if(!p.lod)for(int i=0;i<19;i++){
            V q=lerp(a,b,(i+.5f)/19)*.871f+Z*.53f;
            p.bulb(q,.018f,hielo,.837f,1);
        }
    }
}
void plinto(Part& p){
    Mat ash(0x967058,.013f,Stone);
    for(int j=0;j<4;j++){
        float d=4.771f-j*.522f;
        ashlar(p,Z*(j*.188f+.097f),{d,d,.222f},.071f,ash);
    }
    for(int j=0;j<2;j++){
        float z=j?3.546f:.847f;
        ashlar(p,Z*z,{2.931f,2.931f,.293f},.096f,ash);
        ashlar(p,Z*(z+.23f),{2.702f,2.702f,.177f},.062f,borde);
        ashlar(p,Z*(z+.471f),{2.431f,2.431f,.413f},.105f,ash);
    }
    p.box(Z*2.417f,{2.186f,2.186f,2.193f},ash);
    for(int j=0;j<4;j++){
        V n=polar(j*PI*.5f),x=cross(Z,n),o=n*1.117f+Z*2.517f;
        p.prism(o,x*1.648f,Z*.983f,n*.08f,bronze);
        p.plane(o+n*.051f,x*1.531f,Z*.866f,negro);
        letras(p,o+n*.067f+Z*.237f,x,Z,"PLAZA",.637f,.171f,brass);
        letras(p,o+n*.067f-Z*.087f,x,Z,"DE LA CRUZ",1.294f,.187f,brass);
        for(float s:{-1.f,1.f})p.ball(o+n*.06f+x*.746f*s,.038f,brass);
        p.lamp(o+n*.911f-Z*1.623f,miel*1.231f,6.747f,2.543f);
    }
    p.cyl(Z*4.164f,1.128f,.194f,cooper,24);
}
void escultura(Part& p){
    Part body(p.lod);
    Dueto::makeActor(body,false);
    for(auto& v:body.v){
        V c{v.c[0],v.c[1],v.c[2]};
        V color=lerp(rgb(0x795038),rgb(0xe8ad63),sat(max3(c)*1.169f));
        if(v.p.z<.913f)color=lerp(color,rgb(0x52473a),.31f);
        v.c[0]=F16(color.x);v.c[1]=F16(color.y);v.c[2]=F16(color.z);v.c[3]=F16(.019f);v.type=Gold;
    }
    p.append(body,Pose());
}
void pack(Part& p){
    V size{.932f,.813f,.687f};
    p.box(Z*.352f,size,wood);
    for(int side:{-1,1}){
        for(int j=0;j<8;j++)p.box({(j-3.5f)*.113f,.415f*side,.351f},{.105f,.028f,.64f},Mat(0x86563c,.023f,Wood));
        p.beam({-.431f,side*.443f,.071f},{.431f,side*.443f,.631f},.086f,.055f,timber,Y);
        for(float h:{.039f,.651f})p.box({0,.436f*side,h},{.947f,.038f,.084f},timber);
        for(int j=0;j<2;j++)p.box({.451f*side,.352f*(j*2-1),.358f},{.048f,.084f,.675f},timber);
    }
}

void cubierta(Part& p,float w,float d,float h,int style,Mat teja,V line){
    // Alternating barrel tiles stop short of the ridge, with their curved ends exposed.
    float a=w*.5f+.37f,b=d*.5f+.36f;
    float cut=style?min(a,b)-.06f:min(a,b)*.616f;
    float inset=style?cut:cut*.868f;
    V e{0,d*.5f,0};
    int n=p.lod==0?6:3;
    for(int side:{-1,1})for(int face=0;face<2;face++){
        V x=face?Y*side:X*side,y=face?-X*side:Y*side;
        float wide=face?b:a,deep=face?a:b;
        V u=e-y*deep,v=e-y*(deep-inset)+Z*h;
        p.quad(u-x*wide,u+x*wide,v+x*(wide-inset),v-x*(wide-inset),teja);
        p.beam(u-x*wide-Z*.093f,u+x*wide-Z*.093f,.167f,timber);
        if(p.lod<2){
            if(max3(line)>.001f)bulbs(p,u-x*wide-Z*.171f-y*.107f,u+x*wide-Z*.171f-y*.107f,.292f,.047f,line,4.113f,0,true,1);
            p.rod(u+x*wide,v+x*(wide-inset),.114f,teja);
        }
        if(p.lod>0)continue;
        int count=int(wide*2/.25f);
        for(int j=0;j<count;j++){
            float delta=(j+.5f-count*.5f)*2*wide/count;
            V o=u+x*delta-Z*.013f;
            float extent=min(inset,(wide-fabsf(delta)));
            V l=o+(v-u)*(extent/inset);
            V k=unit(cross(x,l-o));
            Mat barrel=teja.dim((j%4==0?.76f:j%3?.965f:1.161f));
            p.tube(o-y*.109f,l,.113f,.0819f,barrel,n,false);
            p.tube(o-y*.108f,o+y*.06f,.091f,.081f,barrel.dim(.31f),n);
            if((j%3)==1){
                V tail=o-y*.064f-Z*.168f;
                p.beam(tail,tail+y*.631f-Z*.177f,.119f,wood);
            }
        }
    }
    float small=max(.02f,a-inset),r=max(.02f,b-inset);
    p.box(e+Z*(h-.015f),{small*2,r*2,.033f},teja);
    if(p.lod==0)for(int j=-int(small*4);j<=int(small*4);j++){
        V u=e+X*(j*.236f)+Z*h;
        p.rod(u-Y*r,u+Y*r,.112f,teja,7);
    }
}
void asistentes(World& w,Gente::Ensemble& crowd){
    Rng g(301793);
    auto idFor=[](int i){
        while(Gente::Dress(i).cargo)i=(i+1)%38;
        return i;
    };
    auto publicInfo=[&](V q,int row,int col){
        float yaw=atan2f(-q.x,q.y-1.87f)+g.s(.343f);
        float sc=g(.753f,1.085f);
        if(g.yes(.086f))sc*=.712f;
        if(row<2&&abs(q.x)<3.63f)sc*=.925f;
        int id=idFor(g.n(38));Asset* a=crowd.people[id];
        V hue0=white+g.in(.311f);
        if(g.yes(.277f))hue0*=.549f;
        a->add(patio*Pose(q,yaw,V(sc)),hue0,8.f+g(.01f,.986f));
    };
    for(int j=0;j<12;j++){
        float y=-1.353f-.759f*j;
        int n=j<2?10:j>9?11:12;
        for(int k=-n;k<=n;k++){
            if(g.yes(j>9?.15f:.027f))continue;
            float x=.76f*k+g.s(.138f)+(j%2?.178f:-.178f);
            publicInfo({x,y+g.s(.113f),suelo+.012f},j,k);
        }
    }
    for(float s:{-1.f,1.f}){
        for(int j=0;j<7;j++){
            for(int k=0;k<7;k++){
                if(g.yes(.177f))continue;
                float x=2.28f+k*1.136f;
                float y=-13.924f-.834f*j;
                if(j==4&&k==1)continue;
                publicInfo({s*x+g.s(.221f),y+g.s(.079f),grada+.011f},j+13,k);
            }
        }
        for(int i=0;i<7;i++){
            float h=(i+.558f)/7;
            for(int k=0;k<3;k++){
                if(g.yes(.4f))continue;
                float x=s*(2.581f+1.371f*k);
                publicInfo({x,-10.074f-3.221f*h,lerp(suelo,grada,h)+.13f},16+i,k);
            }
        }
        for(int i=0;i<3;i++)for(int j=0;j<9;j++){
            V q{s*(3.891f+i*4.362f),-21.582f-j*2.891f,grada+.023f};
            if(j>=4)continue;
            crowd.gathering(patio(q),g.i(2,5),.744f,g.bits());
        }
        for(int i=0;i<5;i++){
            V q{s*(12.873f+g.s(1.183f)),-7.636f-i*.738f,suelo+.021f};
            publicInfo(q,12,i);
        }
        for(int i=0;i<12;i++){
            V q{s*(20.067f+g.s(.57f)),-11.162f+i*1.647f,suelo+.044f};
            float yaw=-PI*.5f*s+g.s(.417f);
            crowd.people[idFor(g.n(38))]->add(patio*Pose(q,yaw,V(g(.81f,1.028f))),white,8.f+g.f());
        }
        for(int k=0;k<9;k++){
            float a=(k+.513f)*PI/18.17f;
            V q=V{0,-20.26f,0}+V{cosf(a)*s,-sinf(a),0}*g(14.727f,17.427f);
            q.z=grada+ceilf((length(q.xy()+Y*20.26f)-14.28f)/.378f)*.177f;
            publicInfo(q,14,k);
        }
        V a{s*15.158f,-17.746f,grada+.041f},b=a-Y*10.311f;
        for(int i=0;i<4;i++)crowd.stroll(patio(a),patio(b),i*2.979f,1.033f,g.n(37),g(.781f,1.031f));
        crowd.gathering(patio({s*8.451f,10.41f,suelo+.013f}),5,.912f,g.bits());
        crowd.gathering(patio({s*12.434f,8.01f,suelo+.013f}),3,.837f,g.bits());
    }
}
void arrabal(World& w,Barrio& city,Network& transit,Gente::Ensemble& crowd){
    Rng g(7812731);
    auto create=[&](string name,auto fn,int levels=3){
        auto a=w.model(name,levels,[&](Part& p,int){fn(p);});a->gates={.124f,.041f,.013f};return a;
    };
    auto lampara=create("Farola del foro",Fiesta::lampara);
    auto balc=create("Balaustre",balaustre,2);balc->gates={.034f,.011f,.003f};
    auto carrito=create("Vendedor ambulante",[](Part& p){Fiesta::carrito(p,1);},2);
    auto sombrilla=create("Heladería",[](Part& p){Fiesta::carrito(p,2);},2);
    auto frame=create("Baúles de las compañías",pack,2);
    auto leg=create("Columnata de la plaza",[](Part& p){Palacio::flute(p,V{},4.13f,.217f,cuarzo,11);});
    auto bike=create("Ciclista • bicicleta",[](Part& p){Fiesta::bicicleta(p,Mat(0x43685f,.02f,Enamel));},2);
    for(float s:{-1.f,1.f}){
        for(float y:{-6.116f,-11.312f}){
            vector<V> path;
            for(int i=0;i<=7;i++)path.push_back({s*(9.927f+1.268f*i),y,suelo+.013f});
            cordon(w,patio,lampara,balc,path,false);
        }
        for(int i=0;i<4;i++){
            V base{(i%2?8.619f:11.482f)*s,i<2?-10.321f:-6.41f,suelo+.057f};
            if(i==0||i==3)lampara->add(patio*Pose(base,0,V(.946f)));
        }
        vector<V> curve;
        for(int j=0;j<15;j++){
            float x=j/14.f;
            V v{s*(1.393f+12.518f*x),-19.673f+.723f*cosf2(x*1.469f),grada+.017f};
            curve.push_back(v);
        }
        cordon(w,patio,lampara,balc,curve);
        for(int j=0;j<5;j++){
            V q{s*(4.73f+j*.993f),-13.077f,grada+.013f};
            if(j%2==0)lampara->add(patio*Pose(q,0,V(.801f)));
        }
        for(int j=0;j<11;j++){
            V c{s*(.53f+j*1.106f),7.447f+g(.09f,1.18f),suelo+.022f};
            int n=g.i(1,3);
            for(int k=0;k<n;k++)frame->add(patio*Pose(c+Z*.699f*k,g.s(.219f)));
        }
        carrito->add(patio*Pose({s*14.644f,-9.11f,suelo+.034f},s*.581f,V(.897f)));
        sombrilla->add(patio*Pose({s*11.367f,6.493f,suelo+.03f},s*.937f));
        bike->add(patio*Pose({s*16.389f,-8.653f,suelo+.031f},s*.767f));
        for(int j=0;j<5;j++){
            V q{s*19.457f,-13.352f+5.874f*j,suelo+.021f};
            lampara->add(patio*Pose(q,0,V(1.121f)));
        }
    }
    auto puesto=create("Puesto de flores",[](Part& p){Fiesta::carrito(p,0);},2);
    auto sign=create("Cantina • Recuerdo",[](Part& p){
        Rotulos::Letrero l(p);
        l.frame(7.219f,2.367f,1.119f);
        l.pitch=.081f;l.radius=.031f;l.level=3.516f;
        l.letters({0,0,1.757f},"CANTINA",6.584f,1.551f,.089f,.173f,.232f,true,true);
        l.pitch=.071f;l.radius=.028f;
        l.letters({.112f,0,.351f},"RECUERDO",4.616f,.718f,.093f,.121f,.093f,true);
        l.burst({-2.466f,0,3.073f},9,1.16f,1.437f,.056f);
    });sign->gates={.046f,.021f,.006f};
    auto arches=create("Portal alto • talavera",[](Part& p){
        arqueria(p,3,9.21f,4.683f,Mat(0xcd694d),Mat(0xffca86),rgb(0xff548e));
        p.box({0,-.067f,4.927f},{9.381f,.553f,.722f},Mat(0x98462c,.008f,Stone));
        bulbs(p,{-4.64f,-.464f,4.986f},{4.64f,-.464f,4.986f},.218f,.066f,miel,5.267f);
    });
    auto balcon=create("Balcón de la Cantina",[](Part& p){
        p.box({0,0,-.084f},{9.616f,3.982f,.314f},mosaico);
        for(int s:{-1,1}){
            rail(p,{s*4.694f,-1.92f,.018f},{s*4.694f,1.836f,.018f},1.18f,negro,true);
            sconce(p,{4.416f*s,-1.862f,1.286f},-Y,miel,2.41f,1.073f);
        }
        rail(p,{-4.717f,-1.936f,.019f},{4.717f,-1.936f,.019f},1.09f,negro,true);
    });
    auto house=[&](V o,float yaw,float width,float d,float h,int e,U paint,int id){
        auto seed=g.bits();U trim=g.pick(wallPale);
        auto a=create("Portal del barrio",[&](Part& p){
            facade(p,seed,width,d,h,e,paint,trim,0,false,id%4!=0);
        });
        Pose site=patio*Pose(o,yaw);
        a->add(site,white,0,.694f);
        if(id==7)sign->add(site*Pose({0,-.27f,h+.384f},0,V(1.073f)));
        if(id%2==1){
            U roofColor=g.pick(tiles),tone=g.pick(strings);
            auto roof=create("Terracota",[&](Part& p){cubierta(p,width,d,min(width,d)*.309f,id%3==0,Mat(roofColor,.004f,Tile),rgb(tone));});
            roof->gates={.213f,.079f,.013f};
            roof->add(site*Pose({0,0,h+.137f}));
        }else if(e>2&&g.yes(.833f)){
            V u=site({g.s(.734f),d*.5f,h+.119f});
            city.house(u,giro+yaw+g.s(.22f),1,g,{.856f,.79f,.793f},.63f);
        }
        if(id==1||id==3||id==4||id==5||id==7||id==12||id==22){
            Pose port=site*Pose({0,-2.177f,0},0,V{width/9.217f,1,1});
            arches->add(port);
            if(id==12||id==1||id==7){
                Pose landing=port*Pose({0,.372f,5.213f});
                balcon->add(landing);
                (id==1?sombrilla:puesto)->add(landing*Pose({-.813f,.266f,.074f},0,V(.818f)));
                for(int j=0;j<7;j++){
                    V c=landing({(j-3)*1.078f,-1.392f,.083f});
                    crowd.people[2*g.n(19)]->add(Pose(c,giro+yaw+g.s(.337f),V(g(.776f,.934f))),white,8+g.f());
                }
            }
        }
        float power=id%4==1?2.741f:1.719f;
        for(int j=0;j<3;j++){
            V q=site({g.s(width*.35f),-1.55f,h*(j+.53f)/3});
            V c=rgb(g.pick({0xff386b,0x6069ff,0xff3b94,0xffac73,0xb964ff}));
            w.light(q,c*power,7.33f,2.754f);
            if(j==1)w.glow(q,c*.671f,16.13f);
        }
    };
    int idx=0;
    for(float s:{-1.f,1.f}){
        for(int j=0;j<4;j++){
            V o{s*(j==1?22.417f:21.926f),-13.167f+7.467f*j,suelo+.047f};
            int n=j==2?2:g.i(2,3);
            house(o,-s*PI*.5f+g.s(.117f),7.587f,5.71f,n*3.97f,n,g.pick(housePaint),++idx);
        }
        for(int k=0;k<3;k++){
            V o{s*(6.41f+k*5.826f),14.416f+g(.0f,.931f),suelo-.011f};
            int n=2+k%2;
            house(o,-.063f*s,6.103f,4.718f,n*3.711f,n,g.pick(housePaint),idx+int(10*s)+29+k);
        }
        for(int k=0;k<3;k++){
            V c{s*(15.077f+k*4.451f),15.941f,suelo+5.01f};
            if(k>0)city.house(patio(c),giro,.0f,g,V(1.062f),.708f);
        }
        V c{s*24.591f,1.164f,suelo+7.84f};
        if(s<0)city.temple(patio(c),giro,g,true,.811f);
        else city.temple(patio(c+Z*1.446f),giro,g,false,.931f);
    }
    idx=10;
    for(int j=0;j<=9;j++){
        float a=PI*(1.f+(j+.51f)/10);
        V n=polar(a);
        V o=V{0,-20.26f,1.916f}+n*20.337f;
        int f=g.i(2,4);
        house(o,a-PI*.5f,6.484f,5.12f,f*3.973f,f,g.pick(housePaint),++idx);
        if(j%3==1){
            city.temple(patio(o+n*3+Z*(f*3.96f)),giro,g,j%2,.678f);
        }
        if(j%2==0)lampara->add(patio*Pose(o-n*1.916f,0,V(1.051f)));
    }
    auto overhead=create("Banderines del foro",[](Part& p){
        for(float s:{-1.f,1.f}){
            stringsOver(p,{8.468f*s,-.261f,6.672f},{22.116f*s,-6.117f,6.341f},2.249f,.641f,517,true);
            stringsOver(p,{8.471f*s,.023f,7.76f},{21.764f*s,6.477f,11.244f},2.133f,.771f,642);
            stringsOver(p,{7.419f*s,-17.751f,3.918f},{21.284f*s,-16.817f,5.927f},1.547f,.641f,429);
            stringsOver(p,{.001f,-26.602f,6.744f},{16.297f*s,-31.662f,10.913f},2.71f,.617f,321,true);
            for(int j=0;j<4;j++){
                V a{s*7.166f,6.17f,7.673f-j*.121f},b=V{s*18.751f,12.881f-j*5.174f,4.404f};
                p.path([&](float t){return lerp(a,b,t)-Z*(1.883f*t*(1-t));},16,.021f,negro);
            }
        }
        stringsOver(p,{-16.811f,-18.467f,10.483f},{17.391f,-36.231f,14.877f},3.134f,.832f,119);
    },2);overhead->add(patio);overhead->mask=0;
    for(float s:{-1.f,1.f}){
        for(int j=0;j<4;j++){
            V o{s*18.76f,-35.617f+j*16.421f,-4.81f};
            V q=patio(o);
            city.pillar({q.x,q.y,-14.221f},q,1+j%3,.907f);
            for(int k=0;k<4;k++){
                V r=q-Z*(16.68f*k+10.826f)+g.around(3.633f)+X*s*1.637f;
                city.group(r,g(8.9f,11.671f),g(0,tau),1,k==2,Rng(g.bits()),.857f,false,.843f);
            }
        }
        V a=patio({s*21.726f,-2.633f,suelo}),b=patio({s*21.977f,-38.446f,suelo});
        city.girder(a-Z*4.74f,b-Z*4.74f,1,1.673f);
    }
    // Rear roofs and linked upper streets read past the lower merchant arcades.
    for(int j=0;j<13;j++){
        float a=(1.f+(j+.61f)/13)*PI;
        V q=patio(V{0,-20.26f,6.473f}+polar(a,31.271f+g.s(1.f)));
        city.floor(q,6.427f,giro+a,g.n(14));
        V root=q;
        for(int j=0;j<3;j++){
            float scale=g(.801f,1.237f);
            int k=city.house(root,giro+a-PI*.5f+g.s(.271f),1+j%2,g,{1.198f,1.143f,scale},.687f);
            root+=Z*(city.plans[k].h*scale-.278f)+g.around(.793f);
        }
        city.pillar({q.x,q.y,-15.612f},q,2,.683f);
        if(j%3==0)city.temple(root,giro+a,g,j%2,.838f);
    }
    for(float y:{8.27f,-16.661f,-36.733f}){
        V q=patio({0,y,-4.23f});city.pillar({q.x,q.y,-13.91f},q,0,1.146f);
    }
}

void escena(World& w,Barrio& city,Network& transit,Gente::Ensemble& crowd){
    auto create=[&](string name,auto fn,int levels=2){
        auto a=w.model(name,levels,[&](Part& p,int){fn(p);});a->gates={.119f,.036f,.013f};return a;
    };
    create("Plaza de la Cruz",layout)->add(patio);
    create("Tablado del foro",madera)->add(patio);
    create("Telón de terciopelo",cortina)->add(patio);
    create("Calavera del foro",[](Part& p){Mural a(p);a.pintar();})->add(patio*Pose({0,5.054f,.013f}));
    create("Frontón del foro",marquesina)->add(patio);
    auto alt=create("Altavoces",altavoz);
    auto wing=create("Despiece • bambalina",lateral);
    for(int j:{-1,1}){
        wing->add(patio*Pose({j*8.229f,0,0}));
        alt->add(patio*Pose({j*7.801f,-.837f,6.987f},-j*.152f,V(1.136f)));
    }
    Pose c=patio*Pose({0,-15.663f,grada});
    create("Fuentecita",[](Part& p){aljibe(p,false);})->add(c);
    auto glass=create("Cristal • fuentecita",[](Part& p){aljibe(p,true);},1);glass->mask=0;glass->add(c);
    Pose statue=patio*Pose({.152f,-26.61f,grada+.058f});
    create("Monumento • plinto",plinto)->add(statue);
    create("Monumento • músico",escultura)->add(statue*Pose({.0f,.0f,4.268f},PI-.371f,V(2.174f)));
    w.light(statue({-.14f,2.346f,7.141f}),miel*3.172f,7.814f,3.372f);
    w.light(statue({1.631f,-2.31f,6.381f}),noche*3.184f,7.57f,2.514f);
    auto cant=create("Micrófono de cinta",Conjunto::microfono);cant->gates={.053f,.018f,.011f};
    cant->add(patio*Pose({-.661f,.793f,.016f},-.317f,V(.918f)));
    cant->add(patio*Pose({3.641f,1.966f,.016f},-.471f,V(.931f)));
    cant->add(patio*Pose({-3.438f,1.517f,.016f},.138f,V(1.017f)));
    create("Violín • solista",[](Part& p){Conjunto::tocando(p,0);})->add(patio*Pose({-.158f,1.314f,.019f},-.131f,V(1.111f)),white,9.17f);
    create("Trompeta",[](Part& p){Conjunto::tocando(p,1);})->add(patio*Pose({2.472f,2.364f,.015f},-.497f,V(1.091f)),white,10.36f);
    create("Vihuela",[](Part& p){Conjunto::tocando(p,2);})->add(patio*Pose({4.173f,2.983f,.014f},-.539f,V(1.023f)),white,11.53f);
    create("Guitarra",[](Part& p){Dueto::makeActor(p,false);})->add(patio*Pose({-2.621f,2.234f,.014f},.286f,V(1.168f)),white,11.92f);
    for(int j=-2;j<=2;j++){
        V c{j*2.528f,1.072f,3.613f};
        w.light(patio(c),foco*1.481f,7.631f,2.117f);
        w.light(patio(c+V{0,2.836f,-1.031f}),(j%2?noche:rosa)*1.896f,6.619f,1.72f);
        w.light(patio(c+V{0,-2.843f,-.376f}),alba*1.217f,7.146f,2.386f);
    }
    w.light(patio({0,3.141f,6.417f}),V{.711f,.73f,1.68f}*1.176f,6.613f,2.177f);
    for(int j=-2;j<=2;j++){
        V q{j*5.983f,-6.389f,4.271f};
        w.light(patio(q),(j%2?lavanda:foco)*1.747f,11.271f,3.673f);
        w.light(patio(q-Y*10.271f),miel*1.294f,10.827f,3.469f);
    }
    w.glow(patio({0,1.763f,3.164f}),noche*.691f,18.161f);
    w.glow(patio({-13.41f,18.193f,9.148f}),noche*.815f,20.439f);
    w.glow(patio({21.135f,3.431f,11.459f}),rosa*.728f,22.14f);
    for(float side:{-1.f,1.f}){
        w.glow(patio({side*9.18f,14.171f,4.974f}),noche*1.594f,17.343f);
        w.light(patio({side*9.18f,8.641f,3.911f}),noche*3.614f,9.82f,3.711f);
    }
    asistentes(w,crowd);
    arrabal(w,city,transit,crowd);
}
}
