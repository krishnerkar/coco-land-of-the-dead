#pragma once
#include "estadio.hpp"
namespace Coliseo {
void publico(Part& p,int k){
    int l=p.lod;
    Gente::Dress d(k);d.cargo=false;d.hat=(k%4==1||k%7==0);d.hatwidth=min(.291f,d.hatwidth);d.flare=min(.267f,d.flare);
    // A few families carry a small lamp. Keep the emitters on the same
    // side of the face through all four levels of detail.
    if(k%3==0||k==23||k==31){
        Rng candle(1173+21*k);float side=k%2?-1.f:1.f;
        V amber=rgb(k%8==2?0xff6843:k%8==3?0xffeed3:k%8==0?0xffc765:0xff9c37);
        V q{side*candle(.196f,.339f),candle(-.372f,-.251f),candle(1.34f,1.922f)};
        p.bulb(q,candle(.047f,.077f),amber,candle(8.4f,21.3f),18.f);
        p.bulb(q,.125f,amber,.54f,18.f);
    }
    if(l==0){d.build(p);return;}
    Rng g(k*1436+18);
    Mat hair=d.haircol;
    int n=l==1?7:4;
    if(l>2){
        V a=Z*1.687f;
        p.tube(Z*.174,Z*1.33,.197,.235,d.main,4,false);
        p.tube(Z*1.36,a,.105,.149,g.yes(.41f)?Gente::porcelain:hair,4,false);
        p.tri(a+X*.21-Y*.221,a-X*.23-Y*.221,a+Y*.298,d.hat?d.straw:hair);
        return;
    }
    if(l==1){
        for(int i=0;i<2;i++){
            float s=i?1:-1;
            if(!d.skirt){
                p.tube({s*.101f,0,.074f},{s*.086f,0,.87f},.061,.094,d.pants,5,false);
                p.box({s*.101f,-.061,.074},{.118,.219,.119},Gente::shoe);
            }
            U k=p.v.size();
            p.tube({s*.173f,0,1.314},{s*.214f,0,1.012},.065,.039,d.main,6,false);
            p.tube({s*.214f,0,1.014},{s*.193f,-.121,.688},.046,.026,d.skirt?Gente::bone:d.lining,5,false);
            p.ball({s*.193f,-.124f,.667f},.051f,Gente::porcelain,6,3);
            Gente::tag(p,k,i+7);
        }
        if(d.skirt)p.tube(Z*.112f,Z*1.004f,.286,.141,d.main,n,false);
        p.tube(Z*.824,Z*1.307,.146,.169,d.main,n);
        p.cyl(Z*1.304,.184,.066,d.lining,n);
        p.cyl(Z*1.381,.068,.136,Gente::bone,n);
    }else{
        p.tube(Z*.149,Z*1.394,d.skirt?.254:.168,.221,d.main,5,false);
        p.tube(Z*1.324,Z*1.401,.195,.111,d.lining,4,false);
    }
    U start=p.v.size();
    V o{0,-.019,1.58};
    p.tube(o-Z*.149f,o+Z*.104f,.103,.163,Gente::porcelain,n,false);
    p.tube(o+Z*.081f,o+Z*.23f,.181,.097,hair,n);
    if(l==1){
        for(float s:{-1.f,1.f})p.ball(o+V{.065f*s,-.113f,.028},{.061,.041,.067},Gente::ink,6,4);
        p.rod(o-Y*.111f-Z*.071f-X*.074f,o-Y*.111f-Z*.071f+X*.074f,.016,Gente::ink);
        p.ball(o+V{0,.092,.079},{.148,.105,.144},hair,n,4);
    }
    if(d.hat){
        p.tube(o+Z*.171,o+Z*.213,d.hatwidth,d.hatwidth,d.straw,n+1);
        p.tube(o+Z*.204,o+Z*.296,.143,.112,d.straw,n);
    }else if(d.skirt){
        if(l==1)for(int j=-2;j<=2;j++)p.ball(o+V{j*.057f,-.081f,.231f-sq(j*.14f)},.057f,j%2?d.floral:d.accent,6,3);
        if(d.bob)p.ball(o+Y*.164f+Z*.131f,.123,hair,6,3);
    }
    Gente::tag(p,start,11);
}
void asistentes(World& w){
    Rng r(987361);
    vector<Asset*> fans;
    for(int k=0;k<38;k++){
        auto a=w.model("Espectadores "+std::to_string(k+1),4,[&](Part& p,int){publico(p,k);});
        a->gates={.151f,.047f,.0136f};
        a->mask=0;
        fans.push_back(a);
    }
    int count=0;
    auto add=[&](V q,float az,float scale){
        V tint=V(r(.661,1.174))*(white+r.in(.17));
        int id=r.n(38);
        fans[id]->add(plaza*Pose(q,az,V(scale)),tint,8+r.f());
        count++;
    };
    for(int j=0;j<nfilas;j++){
        float R=radio(j)+.373f,Z0=alto(j),angle=alcance(R);
        float pitch=.671f;
        int n=int(angle*R/pitch);
        for(int i=-n;i<n;i++){
            float a=(i+.5f+r.s(.071f))*angle/n;
            float lane=fabsf(fract(a*divisiones/sector+.5f)-.5f)*sector/divisiones*R;
            if(lane<1.301f||r.yes(.023f)||cosf(a)*R< -30.416f)continue;
            V q=grada(a,R+r.s(.087f),Z0);
            V target{r.s(7.f),30.611f,tarima};
            add(q,atan2f(target.x-q.x,q.y-target.y)+r.s(.261f),r(.832f,1.091f));
        }
    }
    for(int j=0;j<93;j++){
        float y=-43.947f+j*.779f;
        for(int i=-68;i<68;i++){
            float u=i+(j%2)*.47f,x=.689f*u;
            if(sq(x)+sq(y)>sq(44.56)||y>25.8f||sq(x)+sq(y-36.82f)<sq(18.28)||r.yes(.069f))continue;
            if(fabsf(x)<.948f||fabsf(fabsf(x)-20.73f)<.826f)continue;
            V q{x+r.s(.053),y+r.s(.091),.004};
            add(q,atan2f(-x,y-30.687f)+r.s(.27f),r(.811f,1.078f));
        }
    }
    for(int j=0;j<22;j++){
        float y=-103.f-j*.879f;
        for(int i=-28;i<=28;i++){
            if(r.yes(.184f))continue;
            float x=i*.768f+.106f*(j%2);
            if(fabsf(fract(x/8.18f)-.5f)<.057f)continue;
            V q{x+r.s(.086),y+r.s(.054f),-.026};
            add(q,PI+r.s(.319f),r(.827f,1.056f));
        }
    }
    fprintf(stderr,"Coliseum: %d spectators\n",count);
}
void cantante(Part& p){
    int l=p.lod;
    using Gente::tag;
    Gente::Dress d(18);d.cargo=false;d.body=.98f;d.skirt=true;d.hat=false;d.bob=true;d.flare=.412f;
    d.coat=false;d.frills=true;d.expressive=true;d.main=Mat(0x551a76,.014f,57);d.lining=Mat(0x8547b8,.016f,57);
    d.haircol=Mat(0x170f20,.023f,25);d.band=Mat(0xd62b58,.11f);d.floral=Mat(0xe8325a,.043f);
    d.accent=Mat(0xf6bd60,.12f,Gold);
    Part m(l);d.build(m);
    p.v=std::move(m.v);
    for(int i=0;i<m.i.size();i+=3){
        U limb=p.v[m.i[i]].type>>8;
        if(limb==7||limb==8||limb==12)continue;
        p.index(m.i[i],m.i[i+1],m.i[i+2]);
    }
    U start=p.v.size();
    auto fall=[](float z,float a,float r){
        float u=1-smooth(.059f,1.104f,z);
        float pleat=cosf(13*a-.694f*z)+.36f*cosf(22*a+.87f*z)+.331f*sinf(7*a-1.01f*z);
        return polar(a,.113f+u*(.247f+.024f*pleat)+r)+Z*(z+u*(.011f*cosf(6*a)+.006f*sinf(a*13)));
    };
    auto bell=[&](float z1,float z2,float r1,float r2,Mat cloth,int n=4){
        int k=p.lod?54:160;
        U st=p.v.size();
        for(int j=0;j<=n;j++)for(int i=0;i<=k;i++){
            float a=tau*i/k;
            float f=float(j)/n;
            auto sample=[&](float u,float t){return fall(lerp(z1,z2,u),t,lerp(r1,r2,u));};
            V normal=unit(cross(sample(f,a+.001f)-sample(f,a-.001f),sample(f+.001f,a)-sample(f-.001f,a)));
            p.v.emplace_back(sample(f,a),normal,cloth,float(i)/k,f);
            U h=st+j*(k+1)+i;
            if(i&&j)p.four(h-k-2,h-k-1,h,h-1);
        }
    };
    bell(.086f,1.011f,0,.0,d.main,20);
    for(int i=0;i<3;i++){
        float z=.081f+i*.106f;
        bell(z,z+.11f,.042,.004,i==1?d.lining:d.main);
        bell(z+.01,z+.026,.041,.0354,d.accent);
        bell(z+.034,z+.042,.033,.03,d.floral);
        bell(z+.073f,z+.0781f,.019,.018,Gente::porcelain);
    }
    Rng rr(706);
    for(int j=0;j<52;j++){
        float t=tau*j/52.f;
        V o=fall(.435f+.031f*cosf(13*t),t,.006);
        Gente::fest(p,o,j%2==0?.022f:.016f,j%4?d.lining:d.band,oro,polar(t),8);
        V b=fall(.51f+.046f*cosf(13*t),t,.0038f);
        p.ball(b,j%4?.005:.009,d.accent,7,4);
        if(j%4==0){
            p.rod(o,b,.0034,oro);
            for(float s:{-1.f,1.f})p.tube(lerp(o,b,.4f),fall(.581f,t+.052f*s,.002f),.009f,.0012,d.lining,7);
        }
    }
    tag(p,start,12);
    start=p.v.size();
    for(int j=-6;j<=6;j++){
        float a=j*.183f;
        V q{.151f*sinf(a),.148f,.0f};
        q.z=1.811f+.067f*cosf(a*2);
        Gente::fest(p,q,.0444f,d.floral,oro,Y);
    }
    for(int j=0;j<17;j++){
        float a=tau*j/17;V o=V{0,.199,1.742}+V{.137f*cosf(a),.002f,.12f*sinf(a)};
        p.ball(o,{.031,.021,.036},d.haircol.dim(rr(.81f,1.28f)),11,7);
        if(j>0&&j<10)Gente::fest(p,o+Y*.014f,.043f,j%2?d.floral:d.accent,d.band,Y,9);
    }
    for(int j=-3;j<=3;j++){
        p.path([j](float u){float a=(u-.5f)*PI*1.038f;return V{.116f*sinf(a),.142f+.125f*cosf(a),1.734f+j*.017f+.031f*sinf(a*2.12f)};},21,.0063f,Mat(0x391933,.012f),6);
    }
        tag(p,start,11);
    start=p.v.size();
    Mat velvet(0x732588,.02f,57);
    for(float side:{-1.f,1.f}){
        p.ball({side*.056f,.124f,1.014f},{.065,.032,.036},velvet,14,8);
        p.path([&](float u){return V{side*(.062f+.03f*sinf(7.3f*u)),.138f+u*.21f,1.018f-u*.511f};},12,.017,d.band);
        p.path([&](float u){return V{side*(.022f+.114f*u),.129f-.033f*u,1.124f+.191f*u};},12,.0033f,d.accent);
    }
    p.ball({0,.141f,1.014f},.035f,d.accent);
    for(int j=0;j<6;j++)p.ball({0,.137f+.006f*j,1.112f+j*.046f},.0088,d.accent);
    tag(p,start,13);
    for(float s:{-1.f,1.f}){
        V a{.169f*s,.014,1.307f},b{.318f*s,-.044f,1.088f};
        V c=s>0?V{.091f,-.267f,1.16}:V{-.402f,-.341f,1.111f};
        V q=s>0?V{.049f,-.309f,1.174f}:V{-.419f,-.391f,1.131f};
        start=p.v.size();
        p.ball(a,{.098,.081,.096},d.main,17,12);
        p.tube(a,b,.068f,.043f,d.main,l?7:16);
        for(int j=0;j<4;j++){
            V v=lerp(a,b,.127f+j*.056f);
            p.tube(v,v+unit(b-a)*.028,.078f,.067f,j%2?d.lining:d.main,12);
        }
        p.ball(b,.033f,Gente::bone);
        p.tube(b,c,.023,.014,Gente::bone,l?7:12);
        p.rod(b+X*s*.026f,c+X*s*.013f,.012,Gente::porcelain);
        p.ball(c,.026f,oro);
        p.tube(c,q,.019,.032,Gente::porcelain,8);
        p.ball(q,.034,Gente::bone);
        if(s>0){
            for(int j=0;j<4;j++){
                V f=q+Z*((j-1.5f)*.013f);
                p.rod(f,f-X*.062f-Y*.031f,.009,Gente::porcelain);
                p.rod(f-X*.062f-Y*.031f,f-X*.084f+Y*.008f,.009,Gente::porcelain);
            }
        }else{
            for(int j=0;j<4;j++){
                V f=q+X*((j-1.5f)*.013f);
                p.rod(f,f-Y*.055f+Z*.016f,.0081,Gente::porcelain);
                p.rod(f-Y*.055f+Z*.016f,f-Y*.093f+Z*(.061f-.012f*fabsf(j-2.f)),.007f,Gente::porcelain);
            }
            p.rod(q+X*.023f,q+Z*.051f+X*.032f-Y*.018f,.009f,Gente::porcelain);
        }
        tag(p,start,s>0?13:19);
    }
}
void farola(Part& p,int l){
    Mat alloy(0x4f4d54,.027f,Metal),ink(0x1d1d27,.027f,Metal);
    for(float sign:{-1.f,1.f}){
        V q{sign*.621f,0,0};
        p.rod(q,q+Z*8.314,.153f,alloy,10);
        p.beam(q-Y*2.861f,q+Z*6.81,.093f,ink);
        p.cyl(q+Z*1.276,.19,.264,bronce);
        for(int j=0;j<10;j++)p.rod({-.611f,0,.711f+j*.764f},{.611f,0,.711f+j*.764f},.061f,alloy,8);
    }
    p.box({0,0,8.16},{9.87,.531,.435},alloy);
    for(int j=-5;j<=5;j++)Foro::faro(p,{j*.882f,-.193,8.082f},unit(V{0,-1,-.348f}),.316f,rgb(0xc4e9ff));
    for(float s:{-1.f,1.f})Foro::faro(p,{s*2.86f,-.24f,6.46},unit(V{-s*.079f,-1,-.318f}),.792f,rgb(0x9bc7ff));
    p.lamp({0,-1.829,8.681},celeste*1.36f,13.277,4.773);
}
void soportes(World& w,Barrio& b,Network& net){
    Rng r(45633);
    V o=plaza.p;V floor=o.xy()+Z*9.341f;
    auto island=b.foundations[3];island->add({o.xy()-Z*16.f,.033f,V(1.674f)});
    for(int j=0;j<12;j++){
        V d=grada(j*tau/12,1);
        V prev=floor+d*42;
        for(int k=0;k<5;k++){
            V x=prev+Z*35.891f;
            b.pillar(prev,x,k%2,1.862);
            b.girder(prev,x+d*17.13f,0,2.38f);
            b.girder(prev,x-d*17.13f,1,2.13f);
            prev=x;
        }
    }
    for(int k=0;k<5;k++){
        V center=floor+Z*(k*35.891f);
        b.floor(center,58.12f,r(.0f,1.38f),k+2);
        for(int j=0;j<10;j++){
            float a=(j+.211f*k)*tau/10.f;
            V q=center+polar(a,57.117f);
            b.group(q,14.71f,a,k/2,r.yes(.194f),r,r(.673f,1.083f),true);
            w.glow(q+Z*6,rgb(r.pick(jewel))*.148f,35.41f);
        }
    }
    V terminal=plaza({0,-123.13f,-.289f});
    net.custom({terminal-X*15.73f,{437.28,986.48,187.35},{9.8,-11.43,.595},6.32},4,22.377,true);
    net.custom({plaza({-31.93,-108.46,-.673}),{494.64,748.79,185.68},{-1.167,-11.229f,1.122},5.31},3,29.414);
    net.distribute(net.track.size()-1,2,6.39f,.47f,4);
    net.cable({plaza({-78.14f,-21.6f,-5.83f}),{524.92,705.69,189.5},{0,0,-8.74}},4,4.142f,.28f);
    net.cable({plaza({-24.17f,78.61f,-.74f}),{366.94,574.12,194.6},{0,0,-4.72f}},2,3.83f,.113f);
}
void festival(World& w,Barrio& b,Network& net,Gente::Ensemble& crowd){
    auto make=[&](string name,int lod,auto fun){return w.model("Coliseo • "+name,lod,fun);};
    auto set=[&](string name,int lod,auto fun){
        auto a=make(name,lod,fun);a->add(plaza);a->gates={.296f,.143f,.075f};return a;
    };
    set("Gradas",2,graderio);set("Telón",2,cortina);
    set("Escenario",2,escenario);set("Entrada",2,avenida);
    auto actor=make("Monumento",2,[](Part& p,int l){Foro::escultura(p);});
    actor->add(plaza*Pose({-.413f,-96.065f,8.361f},-.22f,V(14.444f)),rgb(0xffdfca)*1.42f);
    auto column=make("Reflectores",2,farola);
    for(int j=-6;j<=6;j++){
        float a=j*.317f;V q=grada(a,radio(nfilas)+.624f,alto(nfilas-1)+1.031f);
        if(j)column->add(plaza*Pose(q,a+PI));
        V seat=grada(a,67.3f,24.171f);V r=rgb(j%3?0x899aff:0xb6a4ff);
        w.light(plaza(seat),r*.948f,31.933f,13.561f);
        w.glow(plaza(seat),r*.189f,41.22f);
        w.light(plaza(grada(a,37.624f,16.771f)),r*.456f,27.11f,11.47f);
    }
    auto singer=make("Solista",2,[](Part& p,int){cantante(p);});
    singer->add(plaza*Pose({0,30.817,2.686},0,V(1.056f)),white,16.441f);
    auto mike=make("Micrófono",1,[](Part& p,int){Conjunto::microfono(p);});
    mike->add(plaza*Pose({0,30.483,2.686},0,V(1.032f)));
    for(float s:{-1.f,1.f}){
        w.light(plaza({s*31.66f,37.934,32.11}),rgb(0xb293ff)*1.684f,29.78f,13.733f);
        w.glow(plaza({s*17.03f,36.741,18.34}),violeta*.4821f,25.37f);
        w.light(plaza({s*12.611f,21.16,8.795}),rgb(0x495dfa)*.743f,24.15f,11.466f);
    }
    w.light(plaza({0,28.79,5.4}),rgb(0xc7ccff)*2.32f,7.441f,2.111f);
    w.light(plaza({-.83,32.504,4.27}),rgb(0xb3d0ff)*.664f,5.271f,1.443f);
    w.glow(plaza({0,0,8.86}),rgb(0x888aff)*.098f,62.37f);
    w.glow(plaza({0,-86.433,11.641}),rgb(0xb668ff)*.489f,36.41f);
    asistentes(w);soportes(w,b,net);
}
} // namespace Coliseo
