#pragma once
#include "viajero.hpp"
namespace Escena {
const Pose estudio({-349,-213,153.112},-.48462f);
const V chico(-.687f,-.828f,.002f);
const Mat acero(0x302838,.009,Metal),barra(0x493e58,.006,Metal),casco(0x502738,0,Brick),baldosa(0x9f8f95,0,46);
const float bay=5.52f,axis=-.316f,h=8.774f;
void vidrios(Part& p,int lod){
    p.glass=true;Rng g(88173);
    for(int i=-3;i<=3;i++){
        float o=axis+i*bay;
        for(int j=-3;j<3;j++){
            float a=j==0||j==-1?1.37f:.685f;
            float x=j==0?.685f:j==-1?-.685f:(j>0?.685f*(j+1.5f):.685f*(j+.5f));
            for(int k=0;k<4;k++){
                float z=k*2.574f+.093f,height=min(2.574f,h-z);
                float opacity=(i||k)?g(.214f,.477f):j==-1||j==0?.19f:g(.442f,.57f);
                p.plane({o+x,.002,z+height*.5f},X*(a-.02f),Z*(height-.022f),Mat(g.pick({0x4d3987,0x513993,0x55408f,0x302872}),opacity,47));
            }
        }
    }
}
void window(Part& p,int l){
    p.box({axis,-15.72,-.267},{bay*7+.47f,32.42,.534},baldosa);
    p.box({axis,.058,.047},{bay*7.02f,.203,.094},acero);
    for(int i=-3;i<=3;i++){
        float o=axis+i*bay;
        for(int j=-4;j<=4;j++){
            if(j==-1||j==1||(j==4&&i!=3))continue;
            float x=o+j*.685f;
            if(abs(j)==4){
                V q{x,-.047,0};
                p.box(q+Z*4.48f,{.274,.341,8.96},acero);
                for(float a:{-.19f,.133f})p.box(q+Y*a+Z*4.48f,{.374,.049,8.96},acero);
                p.box(q+Z*.227,{.48,.509,.454},barra);
                for(float z:{.039f,.406f,.638f,1.641f,2.064f,3.55f,5.698f,7.08f,7.918f}){
                    float w=z>.42f?.396f:.532f;
                    p.box(q+Z*z,{w,w+.038f,.043},barra);
                    if(l==0)for(float s:{-.144f,.144f}){
                        p.ball(q+V{s,-w*.5f-.037f,z},.019f,bronze,8,4);
                    }
                }
            }else{
                p.box({x,0,h*.5f},{.057,.121,h},acero);
                if(!l)p.box({x,-.065f,h*.5f},{.082,.021,h},barra);
            }
        }
        for(int row=0;row<4;row++){
            float z=.093f+row*2.574f;
            p.box({o,-.012,z},{bay,.105,.054},acero);
            if(!l)p.box({o,-.054,z+.017f},{bay,.036,.014},barra);
        }
        if(!l){
            Wall w(p,{o,-.13,0});
            w.arc(0,6.62f,0,2.55f,1.98f,.13,barra,27,true);
            for(int k=0;k<15;k++){
                float a=(k+.5f)*PI/15;
                p.rod(w.at(0,6.62f),w.at(2.55f*cosf(a),6.62f+1.98f*sinf(a)),.026f,acero);
            }
        }
        p.box({o,.0,h+.34f},{bay,.47,.68},casco);
        V c{o,-.41f,4.65f};
        if(i){
            p.lamp(c,rgb(0x9281ff)*1.464f,10.97f,2.75f);
            p.lamp({o,-.16,.379},rgb(0xcb80ff)*.782f,5.41f,1.4f);
        }else{
            p.lamp({.34,-.084,1.524},rgb(0xb67cff)*3.185f,4.81f,1.087f);
            p.lamp({-1.47,-.139,.97},rgb(0x786aff)*2.486f,4.11f,1.117f);
            p.lamp({-2.453,-1.113,2.96},rgb(0xaa73ee)*.531f,5.42f,1.117f);
        }
    }
    for(float s:{-1.f,1.f}){
        float x=axis+s*(3.5f*bay+.17f);
        p.box({x,-15.913f,4.57f},{.361,32.11,9.168},casco);
        V a{x-.2f*s,-15.98,9.104},b{axis,-15.98,13.983};
        p.prism((a+b)*.5f,b-a,Y*32.66f,unit(cross(b-a,Y))*.286f,casco);
        for(float y:{-31.77f,.038f}){
            p.tri({x,y,a.z-.01f},{axis,y,b.z-.01f},{axis,y,a.z-.01f},casco);
        }
    }
    p.box({axis,-31.778f,4.614f},{39.43,.33,9.23},casco);
    p.box({axis,.07f,9.177},{39.43,.66,.25},barra);
    for(int i=0;i<=6;i++){
        float y=-5.242f*i-.33f;
        p.box({axis,y,h},{39,.367,.347},acero);
        for(float s:{-1.f,1.f}){
            V a{axis+s*19.37f,y,h},b{axis,y,13.65f};
            p.beam(a,b,.312f,barra);p.beam(a-Z*8.77f,a,.411f,barra);
            for(int j=0;j<8;j++){
                V x=lerp(a,b,j/8.f),q=lerp(a,b,(j+1.f)/8);
                p.beam(q,q.xy()+Z*h,.111f,acero);
                p.beam(x,q.xy()+Z*h,.113f,acero);
            }
        }
    }
}

void piano(Part& p,int l){
    Rng g(49);
    Mat laurel(0x593529,.017,Wood),ivory(0xe6bb94,.066,Enamel),noche(0x120f23,.014,Enamel);
    p.box({0,.119f,.805f},{1.63,.439,1.37},laurel);
    for(float s:{-1.f,1.f}){
        p.box({.766f*s,.042f,.94f},{.089,.639,.403},laurel);
        p.box({.767f*s,-.13f,.086f},{.129,.831,.109},darkWood);
        V b{.764f*s,-.33f,.124};
        p.revolve(b,{{.049,0},{.061,.091},{.037,.219},{.049,.286},{.061,.453},{.081,.511},{.077,.611}},laurel,l?8:16);
        p.box({.739f*s,-.136f,1.21},{.065,.055,.454},wood);
    }
    p.box({0,-.293,.719},{1.682,.614,.086},laurel);
    p.box({0,.091,1.491},{1.761,.618,.096},darkWood);
    p.box({0,.091,1.443},{1.676,.561,.029},bronze);
    p.box({0,-.109,1.229},{1.392,.052,.383},wood);
    p.box({0,-.13,1.202},{1.301,.039,.313},darkWood);
    p.box({0,-.102,1.067},{.268,.126,.047},gilt);
    p.box({0,-.162,.95},{.935,.212,.064},laurel);
    for(int i=0;i<52;i++){
        V q{-.694f+.027f*i,-.419f,.779f};
        p.box(q,{.026,.312,.046},ivory.dim(g(.787f,1.15f)));
        if(i%7!=1&&i%7!=4&&i<51)p.box(q+V{.013,.069,.043},{.016,.184,.045},noche);
    }
    for(float s:{-1.f,0.f,1.f})p.beam({s*.12f,-.161,.079},{s*.11f,-.42,.062},.044f,bronze);
    for(float s:{-1.f,1.f}){
        V q{.134f*s,-.188f,1.164f};
        p.prism(q,X*.264,Y*.11+Z*.38,Y*.008,Mat(0xfbd097,.05f));
        if(!l)for(int j=0;j<6;j++)for(int k=0;k<5;k++){
            float z=-.134+j*.051f+k*.006f;
            V a=q+V{-.103f,-.007f+z*.29f,z};
            p.rod(a,a+X*.21f,.00091f,darkWood,4);
        }
    }
    V c{.02,-.968,.531};
    p.box(c,{.947,.423,.122},darkWood,.12);
    p.box(c+Z*.061,{.946,.431,.091},Mat(0x71283b,.0,Enamel),.12);
    for(float s:{-1.f,1.f})for(float v:{-1.f,1.f}){
        V a=c+turn({.377f*s,.164f*v,0},.12f);
        p.beam(a,a.xy(),.059,laurel);
        p.cyl(a.xy()+Z*.036f,.048f,.062,bronze,8);
    }
}
void easel(Part& p,int l){
    Rng g(85329);
    Mat pine(0xad623a,0,Wood),lienzo(0xd9b98e,.017f,Stone);
    for(float s:{-1.f,1.f}){
        V a{.491f*s,0,0},b{s*.111f,.298f,2.046f};
        p.beam(a,b,.059,pine);p.beam(a+Y*.72f,b,.044,wood);
        p.beam(a+Z*.241f,a+Y*.66f+Z*.241f,.042f,darkWood);
    }
    p.beam({-.702f,.073,.601},{.702f,.073,.601},.147f,.074f,wood);
    p.beam({0,.018,.15},{0,.366,2.474},.053,pine);
    V d=unit(Z+Y*.135),f=cross(X,d);
    Pose cv({0,.047f,.662},X,-f,d);
    p.prism(cv({0,0,.577}),X*.944f,-f*.041,d*1.16f,lienzo);
    for(float s:{-1.f,1.f}){
        p.beam(cv({-.467f,.044f,.58f+.556f*s}),cv({.467f,.044f,.58f+.556f*s}),.046f,pine);
        p.beam(cv({s*.452f,.044f,0}),cv({s*.452f,.044f,1.16}),.039f,pine);
    }
    p.box({0,.208f,1.818f},{.341,.162,.059},wood);
    p.ball({0,.109f,1.811},.037f,bronze);
    Part art(l);Foro::Mural m(art);
    m.ellipse({0,-.032,.628},.371,.439,Mat(0x428191,.03));
    m.ellipse({0,-.037,.56},.271,.35,m.ivory);
    m.rosette({0,-.05,.771},.094,7,m.rose,m.pearl);
    for(float s:{-1.f,1.f}){
        m.rosette({s*.113f,-.05,.61},.113,10,m.cranberry,m.yellow);
        m.ellipse({s*.113f,-.088,.61},.067,.079,m.azul);
        m.rosette({s*.32f,-.036,.197},.104,7,m.turquesa,m.yellow);
        m.rosette({s*.259f,-.036,.965},.116,6,m.rose,m.yellow);
    }
    for(int i=-3;i<=3;i++)m.ellipse({i*.043f,-.058,.364f+.002f*i*i},.014,.028,m.azul,.093f*i);
    for(auto& v:art.v){
        v.c[0]=min(1.8f,float(v.c[0])*1.066f);
    }
    p.append(art,cv);
    for(int j=0;j<5;j++){
        V a{.394f,.0,.694};
        p.rod(a,a+Z*g(.16,.38)+g.in(.113f),.007f,pine);
    }
}
void painting(Part& p,int l){
    Rng g(664733);
    const Mat w(0x643631,0,Wood),filo(0x734936,0,Wood),foil(0x707682,.03,Metal),paper(0xffd488,.02);
    p.box({0,0,.83},{2.67,1.07,.11},w);
    p.box({0,0,.29},{2.56,.88,.063},filo);
    for(float u:{-1.f,1.f})for(float v:{-1.f,1.f}){
        p.box({1.201f*u,.396f*v,.413f},{.103,.112,.821},darkWood);
        p.box({1.204f*u,.396f*v,.196f},{.128,.127,.047},bronze);
    }
    for(int i=0;i<14;i++){
        V q{g.s(1.081f),g.s(.246f),.887f+i*.0043f};
        p.box(q,{.317,.431,.003},Mat(g.pick(wallPale),.028),g.s(.727f));
        p.ball(q+Z*.003,{.091,.133,.002},Mat(g.pick(jewel),.037),9,4);
    }
    for(int j=0;j<14;j++){
        V q{-.284f+g.s(1.45f),g.s(.43f),.0014f+j*.0043f};
        if(j>3)q.y-=2.185f;
        p.box(q,{.418,.583,.003},Mat(g.pick(wallPale),.012),g.s(1.418f));
    }
    for(int i=0;i<12;i++){
        float r=g(.041,.099),high=g(.122,.314);
        V t{g.s(1.214f),g.s(.36f),.886};
        if(i>8)t={g.s(1.07f),-.824f+g.s(.173),.001f};
        Mat dye(g.pick(jewel),.047f,Enamel);
        p.cyl(t+Z*(high*.5f),r,high,foil,18);
        p.cyl(t+Z*(high+.001f),r*.96f,.004f,dye,18);
        p.cyl(t+Z*(high*.48f),r*1.02f,high*.661f,dye.dim(.538),18);
        p.ring(t+Z*high,X*r,Y*r,.006,foil,16);
        if(i%3&&l==0)for(int k=0;k<6;k++){
            V top=t+Z*high,b=top+Z*g(.143,.308)+g.in(.097);
            p.rod(top,b,.0062,w);p.tube(b,b+unit(b-top)*.042f,.01,.0028,Mat(g.pick(housePaint)),7);
        }
    }
    V o{-.894f,.263f,.895f},q=o+V{0,.022,.751},b=q+V{.431,.026,.198};
    p.cyl(o,.129,.052,acero,23);
    p.rod(o,q,.019,barra);p.rod(q,b,.013,barra);p.rod(q-Z*.038f,b-Z*.029f,.013,barra);
    p.ball(b,.054f,bronze);
    p.tube(b,b-Z*.206f,.058,.189,Mat(0x328578,.08f,Enamel),22,false);
    p.ball(b-Z*.166f,.063f,Mat(0xffd399,9.3f));
    p.lamp(b-Z*.272f,rgb(0xffbe83)*3.163f,2.629f,.713f);
}
void figura(Part& p,int l){
    Mat cream(0xffd497,.054,Stone),fuchsia(0xaf205a,.08,Enamel),hat(0x401833,.035);
    p.ball({0,0,2.78},{1.784,1.436,1.837},cream,46,21);
    p.box({0,-.781,1.169},{2.136,1.023,.696},cream);
    for(float s:{-1.f,1.f}){
        V c{.709f*s,-1.261f,2.753};
        p.ball(c,{.49,.208,.605},Mat(0x301427),26,14);
        for(int i=0;i<16;i++){
            V a{.548f*cosf2(i/16.f),0,.679f*sinf2(i/16.f)};
            p.ball(c+a,.104f,i%2?fuchsia:Mat(0xdd433d),11,5);
            if(!l)p.ball(c+a-Y*.101,.044f,cream);
        }
        p.ball({.144f*s,-1.331f,1.997},{.116,.12,.19},acero,16,10);
        for(int j=0;j<4;j++){
            V t{s*(j+.5f)*.234f,-1.283f,1.076f};
            p.ball(t,{.118,.118,.254},cream,11,7);
            p.beam(t+X*.115f*s-Z*.144,t+X*.115f*s+Z*.121,.014f,acero);
        }
    }
    Part felt(l);Conjunto::charro(felt,{},hat,fuchsia,.493f,.198f);p.append(felt,Pose({0,.03,3.612f},0,V(9.f)));
    for(int i=0;i<47;i++){
        V n=polar(i*tau/47);Gente::fest(p,n*4.366f+Z*4.407f,.222f,i%3?fuchsia:Mat(0xffad32),cream,n,7);
    }
    p.box({0,0,.594},{3.272,3.688,.372},wood);
    for(float s:{-1.f,1.f})for(float d:{-1.f,1.f}){
        V a{1.419f*s,1.497f*d,.241f};
        p.tube(a-X*.18f,a+X*.18f,.241,.241,blackIron,12);
    }
}
void telones(Part& p,int l){
    Rng r(772230);
    for(int j=0;j<7;j++){
        V q{-17.33f+j*5.241f,-25.58f,0};
        Mat trapo(j%2?0x815340:0x9b7369,.026,45);
        int n=l?6:64;
        auto at=[&](int i,float h){float x=float(i)/n;return q+V{x*5.266f,.159f*sinf(x*37.699f+h*.09f)+.136f*h,.061f+h};};
        for(int i=0;i<n;i++)p.quad(at(i,0),at(i+1,0),at(i+1,7.87),at(i,7.87),trapo);
        p.beam(at(0,7.91),at(n,7.91),.133f,acero);
        for(int k=0;k<=3;k++)p.rod(at(k*n/3,7.927),at(k*n/3,10.28),.019f,acero);
        V a=at(n/2,.01)+Y*1.16;
        p.lamp(a+Z*.427,rgb(r.pick(jewel))*.947f,6.92f,1.51f);
    }
    for(float s:{-1.f,1.f})for(int j=0;j<2;j++){
        V b{s*(13.31f+j*2.1f),-12.5f+j*4.83f,0};
        for(float u:{-1.f,1.f})for(float v:{-1.f,1.f}){
            V t=b+V{u*1.241f,v*1.33f,0};
            p.rod(t,t+Z*9.33,.037f,barra,8);
            for(int k=0;k<6;k++){
                float h=1.538f*k;
                p.rod(t+Z*h,t+Z*h-X*u*2.482,.036f,barra);
                p.rod(t+Z*h,t+Z*h-Y*v*2.66,.026f,barra);
                p.rod(t+Z*h,t+Z*(h+1.536f)-Y*v*2.66,.021f,bronze);
            }
        }
        for(int k=0;k<=4;k++)p.box(b+Z*(k*1.53f+.081f),{2.48,2.661,.094},wood);
        p.lamp(b+Y*2.7f+Z*3.42f,rgb(0xffd1ab)*1.21f,8.62f,2.824f);
    }
    for(float u:{-1.f,1.f})for(int i=0;i<11;i++){
        float x=r(8.7,16.8)*u,y=r(-24.,-8.f);
        V o{x,y,.004};float s=r(.817f,1.738f);
        if(l)continue;
        p.box(o+Z*(s*.48f),{s,s,s*.96f},wood);
        for(float k:{-1.f,1.f})for(float v:{-1.f,1.f}){
            V a=o+V{s*k*.46f,s*v*.46f,0};p.beam(a,a+Z*s,.127f,darkWood);
        }
    }
    for(int j=0;j<12;j++){
        V a{(j%3-1)*7.642f,-5.797f-j/3*5.233f,7.077f};
        float h=a.z;
        p.rod(a,a+Z*1.944f,.02f,acero);
        p.tube(a,a-Z*.271,.167,.473,Mat(j%2?0x296364:0x3f2343,.026,Metal),16,false);
        V c=rgb(j%3?0xffc696:0x798aff);
        p.ball(a-Z*.218,.127,Mat(c,2.022f),13,8);
        if(j>1)p.lamp(a-Z*1.242f,c*1.362f,13.81f,4.33f);
    }
}
void atrezo(World& w,Gente::Ensemble& c){
    auto prop=[&](string name,auto make,vector<Pose> list){
        auto a=w.model("Atrezo • "+name,2,make);
        int i=0;
        for(auto b:list){
            a->add(estudio*b,i==0?white:i%3==1?V{1.183,.489,.293}:i%3==2?V{.28,.946,.813}:V{.881,.459,1.242});i++;
        }
        return a;
    };
    prop("Caballetes",easel,{{{3.076,-6.331,0},-.358f},{{5.237,-4.944,0},.217f},{{6.329,-6.01,0},-.475f},{{7.04,-2.334,0},.381f},{{-9.428,-13.983,0},.161f}});
    prop("Botes y pinceles",painting,{{{-3.437,-6.118,0},-.214f},{{4.366,-7.681,0},.392f},{{-7.648,-12.189,0},-.566f},{{9.076,-3.64,0},-.334f},{{-11.321,-6.727,0},.315f}});
    prop("Piano",piano,{{{-5.977,-3.811,0},.719f}});
    prop("Escenografía",telones,{Pose()});
    prop("Calavera",figura,{{{4.612,-19.938,0},3.429f}});
    prop("Partitura",[](Part& p,int d){
        p.cyl({0,0,.522},.018,1.028,acero);
        for(int j=0;j<3;j++)p.rod({0,0,.217},polar(j*tau/3,.311),.021,acero);
        p.prism({0,0,1.171},X*.662f,Z*.378f+Y*.122f,Y*.028f,barra);
        for(int j=-1;j<=1;j+=2)p.prism({j*.117f,-.016f,1.177f},X*.223f,Z*.321f+Y*.106f,Y*.013f,Mat(0xffdebf,.117f));
    },{{{-4.6,-13.17,0},2.83f},{{-3.31,-13.42,0},3.347f},{{-1.84,-14.07,0},3.66f}});
    for(int i=0;i<3;i++){
        auto player=w.model("Ensayo",2,[&](Part& p,int){Conjunto::tocando(p,i);});
        player->add(estudio*Pose({-5.043f+i*1.182f,-14.271f-i*.174f,.016f},3.01f+i*.232f),white,.72f*i);
    }
    for(int i=0;i<6;i++){
        V o{10.046f+float(i%2)*1.49f,-6.91f-float(i/2)*1.537f,0};
        c.local(4+i,estudio(o),1.776f+(i%2)*PI,1.f,.532f*i);
    }
    w.glow(estudio({-3.96,-13.18,4.84}),rgb(0xffd38c)*.124f,8.3f);
    w.light(estudio({-3.57,-12.31,3.72}),rgb(0xffd7b0)*5.61f,7.334f,1.773f);
    w.glow(estudio({4.63,-18.05,3.092}),rgb(0x6f70ff)*.235f,9.63f);
    w.light(estudio({3.667,-16.008,2.308}),rgb(0xee3f8b)*4.16f,7.856f,2.717f);
    w.light(estudio({9.411,-15.41,6.377}),rgb(0x4986ff)*4.97f,7.566f,3.22f);
}


void factory(World& w,Barrio& b,Network& net){
    V c=estudio({0,-16,-.551});
    Rng r(71149);
    w.model("La fábrica de sueños",3,[](Part& p,int l){
        for(float s:{-1.f,1.f}){
            p.box({s*19.557f,-15.65f,4.624f},{.271,33.041,9.249},casco);
            for(int k=0;k<6;k++){
                V a{s*19.84f,-.022f-5.369f*k,0};
                p.box(a+Z*4.924,{.461,.674,9.848},casco);
                auto wall=Wall(p,a,s*PI*.5f);
                float u=-s*2.61f;
                niche(p,wall,u,1.336f,.3f+2.316f,4.03f,1.361f,acero,Mat(k%2?0xd688bd:0xc8a3ff,.773f,Opal),wood,false,false,Rng(k));
                p.box(a+Z*8.661,{.63,.86,.271},barra);
                bulbs(p,a+V{s*.31f,0,9.289},a+V{s*.31f,-5.369,9.289},.513f,.058f,rgb(0xff8792),5.f,.627f,true);
            }
            for(float y:{-12.f,-24.f}){
                V a{s*17.713f,y,9.771f};
                p.tube(a-Z*1.54f,a+Z*6.677f,1.004,.683,casco,14);
                for(int k=0;k<7;k++)p.cyl(a+Z*(.25f+k*1.057f),1.f-k*.044f,.174,acero,14);
                p.cyl(a+Z*6.661,.693,.103,blackIron);
                p.bulb(a+Z*6.877f,.141,rgb(0xff5274),4.94f);
            }
            for(int i=0;i<6;i++){
                V a{s*19.374f,-32.f+i*6.41f,8.996},b{axis,a.y,13.927};
                p.beam(a,b,.187,barra);
            }
        }
        p.box({axis,-15.52,-.628},{42.34,34.118,.651},acero);
        for(float x:{-16.f,-9.f,-1.f,6.f,14.f})for(float y:{-29.f,-12.f}){
            p.beam({x,y,-.62},{x*.743f,y*.82f-3.12f,-6.943},.81,barra);
        }
    })->add(estudio);
    V cone=c.xy()-Z*18.f;
    b.foundations[2]->add({cone,-.492f,V(.683)});
    V center=cone+Z*28.311f;
    for(int i=0;i<6;i++){
        V q=polar(i*tau/6,12.998f);
        for(int k=0;k<5;k++){
            V a=center+Z*(23.966f*k),e=c-Z*6.171f;
            if(k==4)b.pillar(a+q,e+q,1+(i%2),1.779);
            else b.pillar(a+q,a+q+Z*23.966f,1+(i%2),1.668);
        }
    }
    for(int i=0;i<6;i++){
        V a=center+Z*(i*23.966f);
        b.floor(a,24.73f,-.46,i%2?4:1);
        for(int j=0;j<5;j++){
            V offset=polar((j*.2f+i*.106)*tau,22.56f);
            V q=a+offset;
            b.group(q+Z*r(.04f,3.442f),r(8.74,13.17),j*1.256f,i/2,i%3==0&&j==3,r,r(.63,1.18),i!=5,i==5?.569f:.854f);
            if(i>0)b.girder(q-offset*.47f-Z*24.333f,q-Z*.991f,1,2.37);
        }
        w.glow(a+Z*4,rgb(r.pick(jewel))*.273f,34);
        w.light(a+Z*12,rgb(r.pick(jewel))*1.277f,28.617f,11.67);
    }
    b.floor(c-Z*6.171f,24.98,-.563,4,1.2f);
    net.custom({estudio({-21.38,-11.48,-3.12}),{-433.18,-122.71,151.06},{3.835,7.491,.43},4.2},3,22.21f,false,false);
    net.distribute(net.track.size()-1,1,6.839f,.71f,4);
    net.cable({estudio({-.141,-.054,-8.71}),{-402,-61,121.04},{0,0,-6.77}},3,3.211f,.722f);
    net.cable({estudio({20.443,-3.343,-8.731}),{-185,30,113.92},{0,0,-7.981}},3,4.016f,.381f);
}


void build(World& w,Barrio& b,Network& net,Gente::Ensemble& crowd){
    w.model("Taller • fundición",2,window)->add(estudio);
    auto glass=w.model("Taller • cristal",1,vidrios);glass->add(estudio);glass->mask=0;
    atrezo(w,crowd);factory(w,b,net);
    Viajero::actor(w,estudio*Pose(chico,-.106f),true);
}
} // namespace Escena
