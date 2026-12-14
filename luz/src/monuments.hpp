#pragma once
#include "streets.hpp"
void dome(Part& p,V o,float r,float h,Mat tile,Mat rib,V glow,int n=12,bool cap=true,float power=5){
    int l=p.lod;
    int seg=l==0?12:l==1?7:l==2?5:3;
    int slices=l==0?n*3:l==1?n*2:l==2?n:8;
    p.ball(o,{r,r,h},tile,slices,seg,0,PI*.5f);
    if(l<3){
        p.cyl(o,r*1.06f,r*.105f,rib,slices);p.cyl(o+Z*(.12f*h),r*1.025f,r*.047f,rib,slices);
        if(l<2)for(int i=0;i<n;i++){
            V s=polar(tau*i/n);
            auto f=[&](float t){return o+s*(cosf(t*PI*.5f)*r*1.007f)+Z*(sinf(t*PI*.5f)*h*1.01f);};
            if(l==0)p.path(f,seg,max(.03f,r*.018f),rib,5);
            else for(int j=0;j<seg;j++)p.beam(f(float(j)/seg),f(float(j+1)/seg),r*.027f,rib);
            if(power>0&&i%2==0)for(int j=1;j<=7;j++)p.bulb(f(j/9.f)+s*.06,.054,glow,power*.7f);
        }
        if(power>0)for(int i=0;i<n*3;i++)p.bulb(o+polar(tau*i/(n*3),r*1.09f),.083,glow,power);
    }
    if(cap){
        V top=o+Z*h;
        p.tube(top-Z*.1f*r,top+Z*.37f*r,.22f*r,.14f*r,rib,l>1?5:10);
        if(l<2){p.ball(top+Z*(r*.4f),.177f*r,gilt,10,5);p.rod(top+Z*(r*.38f),top+Z*(r*.77f),.027f*r,bronze);}
        p.bulb(top+Z*(r*.75f),.091f,glow,4);
    }
}
void octagonWindows(Part& m,V base,float radius,int n,float h,float narrow,Mat trim,Mat hue,int l,bool open=false){
    float a=PI/n,half=radius*sinf(a),ap=radius*cosf(a);
    for(int i=0;i<n;i++){
        float rot=tau*i/n;
        Wall f(m,base+turn(-Y*ap,rot),rot);
        float span=half*2*narrow,hh=span*.48f;
        float sill=.16f*h,upper=max(.1f,h-sill*2-hh);
        if(l<2) {
            f.pane(0,sill,.044f,span,upper,hh,hue,l==0?12:5);
            if(!l){
                f.frame(0,sill,.089f,span,upper,hh,trim,.113f);
                f.box(0,h*.5f,.13f,.036f,h*.7f,.056,iron);
                f.box(0,sill+upper,.13f,span,.041f,.055,iron);
            }
            if(!open)f.box(-half*.89f,h*.5f,.056f,.19f,h,.19f,trim);
            if(open&&l==0){
                V center=f.at(0,h*.53f,.18f);
                m.revolve(center,{{.3f,-.44f},{.23f,-.38f},{.15f,-.29f},{.13f,-.05f},{.07f,.04f}},gilt,10);
            }
        }else if(l==2)f.plane(0,h*.5f,.052f,span,upper+hh,hue);
        else m.bulb(f.at(0,h*.5f,.11f),.486f,hue.c,hue.em*2);
    }
}
void campanile(Part& p,U seed,bool tower){
    Rng rng(seed);
    int l=p.lod;
    float r=tower?rng(1.64,2.32):rng(3.5,4.95);
    float e=tower?rng(8.94,14.3):rng(5.71,9.f);
    Mat stone(rng.yes(.51)?rng.pick(wallPale):rng.pick(housePaint),0,Stone);
    Mat trim(rng.pick(wallPale),0,Stone);
    Mat cup(rng.pick({0xc34837u,0xe4783au,0x27799eu,0x4da494u,0x2a4e6fu,0x813953u,0x384c6du,0x2e6574u}),0,Tile);
    V glass=rgb(rng.pick(filament));V light=rgb(rng.pick(strings));V glow=rgb(rng.pick(jewel));
    int n=tower?4:8;
    float a0=PI/n-PI*.5f;
    float baseR=tower?r*1.39f:r;
    p.tube({},Z*e,baseR,baseR,stone,n,true,false,a0);
    p.block(Z*(e*.5f),{baseR*1.51f,baseR*1.51f,e},stone.c);
    int floors=tower?3:1;
    for(int i=0;i<floors;i++)octagonWindows(p,Z*(i*e/floors),baseR,n,e/floors,tower?.27f:.56f,trim,Mat(glass,rng(.29,1.54),Glass),l);
    auto band=[&](float z,float radius,float thickness,Mat m,bool sparkle=false){
        if(l<3)p.tube(Z*z,Z*(z+thickness),radius,radius,m,n,true,false,a0);
        if(sparkle){
            for(int a=0;a<n;a++){
                V A=Z*(z+.5f*thickness)+polar(a0+tau*a/n,radius+.1f);
                V B=Z*(z+.5f*thickness)+polar(a0+tau*(a+1)/n,radius+.1f);
                bulbs(p,A,B,l==3?.82f:.37f,l==3?.10f:.068f,light,7);
            }
        }
    };
    band(.21f,baseR*1.04f,.22f,trim);
    band(e-.56f,baseR*1.066f,.126f,trim);
    band(e-.14f,baseR*1.137f,.33f,trim,true);
    bool lit=rng.yes(.52f);
    if(tower){
        if(l<2)for(int j=0;j<4;j++){
            V d=polar(a0+j*PI*.5f);
            V x=d*(baseR*.991f);p.box(x+Z*(.5f*e),{.28f,.28f,e},trim);
            if(lit)bulbs(p,d*(baseR+.20f)+Z*.41f,d*(baseR+.20f)+Z*(e-.17f),.39,.062f,light,5);
        }
        n=8;a0=PI/n-PI*.5f;
        float belfry=e+.26f,hh=3.62f;
        p.tube(Z*(e+.16f),Z*(belfry+hh),r,r,stone,n,true,false,a0);
        octagonWindows(p,Z*belfry,r,n,hh,.71f,trim,Mat(glass,.92f,Glass),l,true);
        band(belfry+.4f,r*1.038f,.096,trim);band(belfry+hh,r*1.12f,.21f,trim,true);
        float top=belfry+hh+.21f;
        p.tube(Z*top,Z*(top+.9f),r*.88f,r*.82f,stone,n,true,false,a0);
        band(top+.82f,r*.92f,.16f,trim);
        if(rng.yes(.63f))dome(p,Z*(top+.95f),r*.83f,r*1.14f,cup,bronze,light,8,true);
        else{
            p.tube(Z*(top+.94f),Z*(top+r*2.15f),r*.95f,.11f,cup,8,true,false,a0);
            p.bulb(Z*(top+r*2.2f),.16,light,8);
        }
    }else{
        band(e+.38f,r*1.008f,.212f,stone);
        if(l<2)for(int j=0;j<n;j++){
            V x=polar(a0+j*PI*.25f,r*.994f);
            p.cyl(x+Z*(e+.54f),.16f,1.41f,trim,6);
            p.ball(x+Z*(e+1.18f),.22f,gilt,7,4);
        }
        dome(p,Z*(e+.66f),r*.918f,r*rng(.65,1.22),cup,rng.yes()?bronze:trim,light,16,true,lit?6:0);
    }
    for(int j=0;j<4;j++){
        V d=polar(PI*.5f*j);
        V loc=d*(baseR+.62f);
        p.lamp(loc+Z*1.35f,(lit?glow:glass)*3.65f,11,2.f);
        p.lamp(loc+Z*(e+.68f),light*1.73f,7.1f,1.27f);
    }
}
void crane(Part& m,U seed){
    Rng r(seed);int l=m.lod;
    Mat steel(r.pick({0x35415du,0x365765u,0x663542u,0x7a4146u,0xbc5345u}),0,Metal);
    float h=r(19,30),w=r(18,31),back=r(6,12);
    V glow=rgb(r.pick(strings));
    auto lattice=[&](V a,V b,float radius,V across,int n){
        V dir=unit(b-a),right=cross(dir,across);V x=right*radius,y=across*radius;
        if(l>1){m.beam(a,b,radius*.89f,steel);return;}
        for(int j=0;j<4;j++){
            V p=(j<2?x:-x)+(j==0||j==3?y:-y);
            V q=(j==0||j==3?x:-x)+(j==0||j==1?-y:y);
            m.beam(a+p,b+p,.097,steel);
            for(int i=0;i<n;i++){
                V A=lerp(a,b,float(i)/n),B=lerp(a,b,float(i+1)/n);
                m.beam(A+p,A+q,.061,steel);m.beam(A+(i%2?p:q),B+(i%2?q:p),.055,steel);
            }
        }
    };
    V head=Z*h,tip=head+X*w,counter=head-X*back;
    lattice({},head,.66f,X,13);lattice(counter,tip,.48f,Y,19);
    m.box(head+Z*1.4f,{2.14f,1.46f,1.8f},steel);
    m.box(head+Z*1.46f,{2.26f,1.54f,.82f},{glow,.96f,Glass});
    m.box(counter-Z*.94,{2.7f,1.5f,1.9f},iron);
    V pole=head+Z*5.65f;m.beam(head,pole,.29,steel);
    m.rod(pole,tip,.053,iron);m.rod(pole,counter,.053,iron);
    m.rod(tip,tip-Z*8,.048,iron);m.box(tip-Z*8,{1,.62,.55},bronze);
    bulbs(m,counter+Z*.53,tip+Z*.53,3,.115,glow,6);m.bulb(tip,.17,rgb(0xf53536),12,1);m.bulb(pole,.21,rgb(0xff352e),8,1);
    m.lamp(head+Y*1.42,glow*3.2f,7,2);
}
void pyramid(Part& m,int seed,bool cap=false){
    int l=m.lod;Rng r(seed);Mat stone(r.pick({0x594052u,0x574257u,0x535260u,0x6e4d52u,0x53576bu,0x624753u}),0,Stone);
    float span=76.f,step=3.54f;int count=7;
    for(int i=0;i<count;i++){
        float w=span-i*6.4f,h=step*(i+.5f);
        m.box(Z*h,{w,w,step+.02f},stone.dim(r(.75,1.02)));
        if(l<2)m.box(Z*(h+step*.44f),{w+.37f,w+.37f,.32f},sandstone.dim(.62f),0,31);
        if(l==0)m.box(Z*(h+step*.23f),{w+.23f,w+.23f,.19f},iron,0,31);
        for(int j=0;j<4;j++){
            Wall f(m,turn(-Y*(w*.5f+.22f),PI*.5f*j),j*PI*.5f);
            if(l<2||i%2==0)
                bulbs(m,f.at(-w*.5f,h+step*.51f,.19f),f.at(w*.5f,h+step*.51f,.19f),cap?.67f:3.15f,.092f,rgb(0xffc586),cap?11:4);
            if(!l&&i>=2)for(int k=0;k<int(w/3);k++)f.box(-w*.5f+(k+.51f)*3,h,.0f,2.2f,1.17f,.27f,stone.dim(.62f));
        }
    }
    m.block(Z*11,{57,57,23},stone.c);
    for(int j=0;j<4;j++){
        V axis=polar(j*PI*.5f);V side=cross(Z,axis);
        V s=axis*41.f,e=axis*15.25f+Z*(step*count);
        m.beam(s,e,8.3f,.27f,sandstone.dim(.61f));
        for(float sign:{-1.f,1.f}){
            V a=s+side*sign*4.52f,b=e+side*sign*4.52f;m.beam(a,b,1.12f,1.5f,stone);
            bulbs(m,a+Z*1.19f,b+Z*1.19f,1.35f,.122f,rgb(0xffcd75),5);
        }
        if(l<1)for(int k=0;k<87;k++){V a=lerp(s,e,(k+.5f)/87);m.prism(a,side*8.4f,-axis*.342f,Z*.37f,sandstone.dim(.52f));}
        for(int i=0;i<6;i++)for(float sign:{-1.f,1.f})m.lamp(lerp(s,e,(i+.5f)/6)+side*sign*4.57f+Z*1.47f,rgb(0xffab59)*(cap?3.36f:1.12f),7.25f,1.53f);
    }
}
