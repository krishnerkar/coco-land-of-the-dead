#pragma once
#include "form.hpp"
const Mat iron{0x373145,0,Metal},blackIron{0x20182c,0,Metal},bronze{0x9d613c,0,Gold},gilt{0xe2a055,0,Gold},mint{0x58b49c,0,Metal},wood{0x673627,0,Wood},darkWood{0x371b27,0,Wood};
const Mat sandstone{0xb58362,0,Stone},ochre{0xb46234,0,Plaster},plinth{0x423242,0,Stone},shell{0xffdfa1,0,Stone};
const U housePaint[]={0xd83246,0xaf213a,0xc13579,0xf25b27,0xe78937,0xffbf45,0xf8a35e,0x0e9b92,0x67a080,0x70a846,0x027c91,0x3375b2,0x4b4996,0x7247ab,0x934068,0xbd3b86,0xed7850,0x1eb7c4,0xe47d35,0x0d8d73,0x9cc8c0,0x9c3151,0xbf5743,0x466992,0xbd6827,0x918bb8};
const U wallPale[]={0xffcf87,0xf8e2c6,0xf3a47e,0xd58e5c,0xf4c694,0xc69b9e,0x9cb194,0xe7dbb4};
const U filament[]={0xffad47,0xffda82,0xffcf78,0xff8338,0xffe793,0xffc265,0xffefaf,0xff9f58,0xbbecff,0xffcb91,0x99fff4,0xff83a4};
const U jewel[]={0xff3986,0xff772f,0x41e6ff,0xff51da,0xffcc58,0x77feeb,0xff8c44,0xf54d6e,0x6daaff,0x9c65ff,0xff6ba5,0xf67673};
const U strings[]={0xff7784,0xffc06d,0xffaddf,0x9eefff,0xffdf96,0xf853a0,0xffb875,0xffeed2,0xbd9cff,0x5afbd6,0xff876d,0xffe9c1,0xfecee4,0x59ceff,0xea78f5,0xffdfaf};
const U tiles[]={0x963928,0xb24625,0x964038,0x8e4e53,0x753935,0x217882,0x88314c,0x6a4462,0xb5533b};
void bulbs(Part& m,V a,V b,float pitch,float r,V col,float power=5,float sag=0,bool wire=false,float anim=0){
    int n=max(1,int(dist(a,b)/pitch+.49f));
    auto at=[&](float t){return lerp(a,b,t)-Z*(4*t*(1-t)*sag);};
    if(wire&&m.lod==0)m.path(at,sag==0?1:min(18,n),min(.022f,r*.35f),blackIron,4);
    for(int i=0;i<n;i++)m.bulb(at((i+.5f)/n),r,col,power,anim);
}
void festoon(Part& m,V a,V b,float sag,float spacing,U seed,bool cut=true){
    Rng rng(seed);int count=max(1,int(dist(a,b)/spacing));
    auto at=[&](float t){return lerp(a,b,t)-Z*(4*sag*t*(1-t));};
    if(m.lod<2)m.path(at,16,.018,iron,5);
    for(int i=0;i<count;i++){
        V l=at((i+.09f)/count),r=at((i+.91f)/count);float len=rng(.74,1.22)*spacing;
        V delta=unit(cross(r-l,Z))*rng.s(.23f)-Z*len;
        U shade=rng.pick(jewel);
        if(cut)m.quad(l+delta,r+delta,r,l,Mat(shade,.155,Paper));
        V bulb=at((i+.02f)/count)-Z*.1;
        m.bulb(bulb,.064,rgb(0xffcf8a),9);
        if(i%5==0)m.lamp(bulb-Z*.26,rgb(0xffbf78)*1.85f,5.5f,1.12);
    }
}
void rail(Part& m,V a,V b,float h,Mat steel=iron,bool fancy=false){
    m.beam(a+Z*h,b+Z*h,.066f,steel);m.beam(a+Z*.12f,b+Z*.12f,.052f,steel);
    int n=max(2,int(dist(a,b)/.27f));V hop=(b-a)/n;
    for(int j=0;j<=n;j++){
        V x=a+hop*j;m.beam(x,x+Z*h,j%5==0?.058f:.032f,steel);
        if(fancy&&j<n){V center=x+hop*.5f+Z*h*.59f;m.ring(center,hop*.49f,Z*h*.22f,.014,bronze,9,4);}
    }
}
// A local facade looks down the negative Y axis. The same trim can turn a corner.
struct Wall{
    Part& m;V o,x,front;
    Wall(Part& m,V p,float angle=0):m(m),o(p),x(polar(angle)),front(cross(x,Z)){}
    Wall(Part& m,V p,V dx):m(m),o(p),x(dx),front(cross(dx,Z)){}
    V at(float h,float z,float out=0)const{return o+x*h+Z*z+front*out;}
    void box(float u,float z,float out,float w,float h,float depth,Mat a,int mask=63){m.prism(at(u,z,out),x*w,-front*depth,Z*h,a,mask);}
    void plane(float u,float z,float out,float w,float h,Mat a){m.plane(at(u,z,out),x*w,Z*h,a);}
    void arc(float u,float z,float out,float w,float h,float thick,Mat a,int n=12,bool bevel=false){
        V base=at(u,z,out);
        for(int j=0;j<n;j++){
            float t=PI*j/n,t2=PI*(j+1)/n;
            V l=x*cosf(t),r=x*cosf(t2),ll=Z*sinf(t),rr=Z*sinf(t2);
            V a0=base+l*w+ll*h,a1=base+r*w+rr*h,b0=a0+(l+ll)*thick,b1=a1+(r+rr)*thick;
            m.quad(a0,b0,b1,a1,a,front);
            if(bevel){m.quad(b0,b0-front*thick,b1-front*thick,b1,a.dim(.83));m.quad(a1,a1-front*thick,a0-front*thick,a0,a.dim(.62));}
        }
    }
    void pane(float u,float z,float out,float w,float h,float head,Mat c,int steps=10){
        plane(u,z+h*.5f,out,w,h,c);
        if(head>.01f){
            V center=at(u,z+h,out);
            for(int j=0;j<steps;j++){
                float a=PI*j/steps,b=PI*(j+1)/steps;
                m.tri(center,center+x*(w*.5f*cosf(a))+Z*(head*sinf(a)),center+x*(w*.5f*cosf(b))+Z*(head*sinf(b)),c);
            }
        }
    }
    void frame(float u,float z,float out,float w,float h,float arch,Mat trim,float thick=.14f){
        box(u-w*.5f-thick*.5f,z+h*.5f,out,w*0+thick,h+.05f,thick,trim,59);
        box(u+w*.5f+thick*.5f,z+h*.5f,out,thick,h+.05f,thick,trim,59);
        if(arch>.01f)arc(u,z+h,out+thick*.5f,w*.5f,arch,thick,trim,m.lod?7:16,!m.lod);
        else box(u,z+h+thick*.5f,out,w+thick*2.8f,thick,thick*1.5f,trim);
        box(u,z-.036f,out+.034f,w+thick*3.f,thick*.85f,thick*1.75f,trim);
    }
};
void sconce(Part& m,V p,V front,V hue,float intensity,float size=1){
    V c=p+front*(.27f*size);float r=.15f*size;
    if(m.lod==0){
        m.rod(p,c,r*.19f,bronze);m.tube(c+Z*r,c+Z*r*1.75f,r*1.36f,r*.3f,iron,6);
        m.tube(c-Z*r,c-Z*r*1.5f,r*.93f,0,iron,6);
        m.tube(c-Z*r,c+Z*r,r*.8f,r,Mat(hue,4,Opal),6);
        for(int i=0;i<6;i++){V d=polar(i*PI/3,r);m.rod(c-Z*r+d*.8f,c+Z*r+d,.012f*size,blackIron,4);}
    }
    m.bulb(c+front*.08f,r*1.18f,hue,6,1);m.lamp(c+front*.18f,hue*intensity,5.85f*size,1.14f*size);
}
void streetLamp(Part& m,V base,float h,float size=1,bool arms=false,V color=rgb(0xffcd80)){
    V peak=base+Z*h;
    if(m.lod==0)m.revolve(base,{{.22,0},{.22,.2},{.15,.26},{.13,.7},{.078,.84},{.049,h*.83f},{.12,h*.84f},{.065,h}},iron,10);
    else m.rod(base,peak,.078f,iron);
    int count=arms?3:1;
    for(int j=0;j<count;j++){
        V q=peak;if(j>0){q+=X*(j==1?.55f:-.55f)*size-Z*.24f;m.rod(peak-Z*.66f,q,.05f,bronze);}
        float r=.19f*size;
        if(m.lod==0){
            m.ball(q+Z*r,{r,r,r*1.3f},Mat(color,2.7f,Opal),12);
            m.tube(q+Z*2*r,q+Z*r*2.9f,r*1.22f,.022,iron,10);
            m.tube(q-Z*r*.6f,q,r*.38f,r*1.12f,bronze,10);
        }
        m.bulb(q+Z*r,r*1.24f,color,8,1);
    }
    m.lamp(peak,color*(arms?8.6f:5.3f),11,1.75);
}
void niche(Part& m,Wall f,float u,float z,float w,float h,float arch,Mat trim,Mat pane,Mat shutter,bool balcony,bool door,Rng rng){
    bool rich=m.lod==0;
    if(m.lod>=2){f.plane(u,z+(h+arch)*.5f,.04f,w,h+arch,pane);return;}
    f.pane(u,z,.038f,w,h,arch,pane,rich?12:5);
    if(!rich){
        if(door||balcony)f.plane(u,z-.05f,.08f,w+.36f,.18f,trim);
        if(arch>.12f)f.arc(u,z+h,.068f,w*.5f,arch,.116f,trim,5,false);
        if(balcony)f.box(u,z,.26f,w+.64f,.21f,.59f,trim,59);
        return;
    }
    f.frame(u,z,.115f,w,h,arch,trim,door?.186f:.12f);
    if(arch>.12f){
        f.box(u,z+h+arch+.06f,.199f,.245f,.275f,.12f,trim);
        f.box(u,z+h,.079f,w,.079f,.08f,wood);
        for(int j=1;j<=4;j++){
            float t=PI*j/5;m.rod(f.at(u,z+h,.094f),f.at(u+.5f*w*cosf(t),z+h+arch*sinf(t),.094f),.017f,bronze,4);
        }
    }
    if(door){
        f.box(u,z+.12f,.225f,w+.16,.24,.55,plinth);
        if(pane.em<.8||rng.yes(.57)){
            f.plane(u,z+h*.5f,.08f,w*.96f,h-.05f,shutter);
            for(float sign:{1.f,-1.f}){
                float xx=u+sign*w*.245f;
                f.box(xx,z+h*.27,.10f,w*.355f,h*.3f,.03,shutter.dim(.55f));
                f.box(xx,z+h*.68,.10f,w*.355f,h*.36f,.036,pane.lit(pane.em*.62f));
                f.box(xx,z+h*.68,.126f,.025f,h*.36f,.036,bronze);
                m.ball(f.at(u+sign*.064,z+1.07,.158f),.053f,gilt,6,4);
            }
        }
    }else{
        f.box(u,z+h*.5f,.085f,.046f,h,.06f,wood);
        f.box(u,z+h*.54f,.085f,w,.051f,.06f,wood);
        if(h>1.03f&&rng.yes(.36f))for(float sign:{1.f,-1.f}){
            float xx=u+sign*(w*.74f+.16f);f.box(xx,z+h*.5f,.109f,w*.43f,h,.07f,shutter);
            for(int j=0;j<8;j++)f.box(xx,z+h*(j+.5f)/8,.165f,w*.4,.045,.075,shutter.dim(.75));
        }
    }
    if(balcony){
        float half=w*.5f+.39,base=z-.05f;
        f.box(u,base-.071f,.39f,half*2,.19f,.92f,trim);
        rail(m,f.at(u-half,base,.80f),f.at(u+half,base,.80f),.76,blackIron,true);
        for(float s:{-1.f,1.f}){
            rail(m,f.at(u+s*half,base,.05f),f.at(u+s*half,base,.80f),.76);
            V a=f.at(u+s*(half-.23f),base-.58f,.0f);m.beam(a,a+Z*.46f+f.front*.66f,.077f,bronze);
            if(rng.yes(.42f)){
                V pot=f.at(u+s*(half-.17f),base+.66f,.825f);
                m.tube(pot,pot+Z*.24f,.14,.18,ochre,7);
                for(int l=0;l<7;l++){V pos=pot+Z*.28+rng.around(.2f)+Z*rng.s(.06f);m.ball(pos,.093f,Mat(rng.pick({0xff7332u,0xffbb33u,0xcc1555u}),.33f),6,3);}
            }
        }
    }
}
void hipRoof(Part& p,V c,float w,float d,float h,float ridge,Mat tile,Mat trim,V glow,float gain){
    float a=w*.5f,b=d*.5f;
    V l=c-X*(a*ridge)+Z*h,r=c+X*(a*ridge)+Z*h;
    V A=c-X*a-Y*b,B=c+X*a-Y*b,C=c+X*a+Y*b,D=c-X*a+Y*b;
    p.quad(A,B,r,l,tile);p.quad(C,D,l,r,tile);
    p.tri(B,C,r,tile);p.tri(D,A,l,tile);
    if(p.lod<2){p.box(c-Z*.05f,{w,d,.15f},trim,0,47);p.beam(l,r,.16f,trim);}
    if(!p.lod)for(V v:{A,B,C,D})p.rod(v,v.x<c.x?l:r,.115f,tile.dim(1.21),7);
    if(gain>0&&p.lod<3){
        for(V v:{A,B,C,D})bulbs(p,v,v.x<c.x?l:r,.39f,.065f,glow,gain*.71f);
    }
}
struct House {
    float w,d,h,fh;int floors,style;
    Mat wall,trim,frame,roof,shutter;
    float bright;V bulbsC,pool;
    U seed;
    House(U id,int style):style(style),seed(hash32(id+130039u+style*254335u)){
        Rng r(seed);w=r(5.28,9.35);d=r(5.3,8.55);floors=r.pick({1,1,2,2,2,3});
        if(style==0){w+=1.55f;floors=min(2,floors);}
        if(style==2)floors=r.pick({1,2,2,3});
        if(style==3){w-=.83f;floors=r.i(2,4);}
        fh=r(3.05,3.91);h=fh*floors;
        wall=Mat(r.pick(housePaint));if(style==0&&r.yes(.36f))wall=Mat(r.pick(wallPale));
        trim=Mat(r.yes(.72f)?r.pick(wallPale):r.pick(housePaint));
        frame=Mat(r.yes(.79f)?r.pick(wallPale):r.pick(housePaint),0,Stone);
        shutter=Mat(r.pick(housePaint),0,Wood);roof=Mat(r.pick(tiles),0,Tile);
        bright=r.yes(.65f)?r(5.1f,17.7f):0;
        bulbsC=rgb(r.pick(strings));pool=rgb(r.yes(.45f)?r.pick(jewel):r.pick(filament));
    }
    void build(Part& m,int l)const{
        Rng r(seed+79);bool full=l==0;
        V body{w,d,h};m.box(Z*(h*.5f),body,wall);
        m.block(Z*(h*.5f),body,wall.c);
        bool tiled=style<3&&r.yes(style==0?.68f:.32f);
        bool stripe=style==3||r.yes(.25f);
        bool waist=r.yes(.38f),ledge=r.yes(.46f);
        bool gable=!tiled&&style!=3&&r.yes(.33f);
        bool line=r.yes(.46f);
        int finish=r.n(6);
        float eaves=r(.15,.36),ridge=r(.1,.85),top=r(1.,2.5);
        if(l<=1){
            m.box(Z*.26f,{w+.12f,d+.12f,.5f},shutter.dim(1.35f),0,31);
            m.box(Z*(h-.1f),{w+.31f,d+.31f,.26f},trim,0,31);
            if(waist||stripe)for(int k=1;k<floors;k++)m.box(Z*(k*fh+.01f),{w+.23f,d+.23f,.18f},trim,0,31);
        }
        if(l<=2){
            m.box(Z*(h+.05f),{w+eaves*2,d+eaves*2,.19f},trim.dim(.89f),0,31);
            if(!tiled&&ledge&&l<=1){m.box(Z*(h+.29f),{w+.04f,d+.04f,.38f},wall.dim(.7f),0,31);m.box(Z*(h+.49f),{w+.21f,d+.21f,.1f},trim,0,31);}
        }
        if(tiled)hipRoof(m,Z*(h+.14f),w+.54f,d+.59f,top,ridge,roof,trim,bulbsC,bright*.55f);
        if(full){
            for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
                V x{s*(w*.5f-.095f),t*(d*.5f-.095f),h*.5f};
                if(style==0||stripe)m.box(x,{.33f,.33f,h-.22f},frame);
                else if(style==2)m.rod(x+V{s*.16f,t*.16f,0}-Z*(h*.47f),x+V{s*.16f,t*.16f,0}+Z*(h*.485f),.054f,bronze);
            }
            if(!tiled&&finish%3==0){
                V c=Z*(h+.45f)+V{w*.19f,d*.22f};m.cyl(c+Z*.58f,.77f,1.21f,iron,14);
                for(float z:{.12f,.89f,1.15f})m.cyl(c+Z*z,.8f,.074f,bronze,14);
                m.tube(c+Z*1.16f,c+Z*1.45f,.83f,0,iron,14);
                for(int k=0;k<4;k++)m.beam(c+polar(k*PI*.5f,.41f)-Z*.43f,c+polar(k*PI*.5f,.41f),.12f,iron);
            }else if(finish==1){
                V a{w*.22f,-d*.13f,h};m.rod(a,a+Z*3.7f,.046f,iron);
                for(int i=0;i<3;i++)m.rod(a+Z*(2.64f+i*.36f)-X*.66f,a+Z*(2.64f+i*.36f)+X*.66f,.028f,iron);
            }
        }
        for(int side=0;side<4;side++){
            float a=side*PI*.5f, span=side%2?d:w,depth=side%2?w:d;
            Wall f(m,turn(-Y*(depth*.5f),a),a);
            Rng g(hash32(seed+side+862));
            int count=max(2,int(span/(style==0?2.42f:2.19f)));
            int entry=g.n(count);
            bool main=side%2==0,arch=style==0||(style!=3&&g.yes(.36f));
            if(gable&&side==0&&l<3){
                V left=f.at(-span*.34f,h,.2f),right=f.at(span*.34f,h,.2f),tip=f.at(0,h+1.33f,.2f);
                m.tri(left,right,tip,wall);m.beam(left,tip,.17f,trim);m.beam(right,tip,.17f,trim);
                if(bright){bulbs(m,left,tip,.32,.059,bulbsC,bright);bulbs(m,tip,right,.32,.059,bulbsC,bright);}
            }
            if(bright){
                float y=max(.27f,eaves+.044f);
                V left=f.at(-span*.5f-y,h+.14f,y),right=f.at(span*.5f+y,h+.14f,y);
                float mul=l==3?2.5f:1.f;
                bulbs(m,left,right,.365f*mul,.068f*sqrtf(mul),bulbsC,bright);
                if(line||style==0)bulbs(m,f.at(-span*.5f-.10f,.22f,.15f),f.at(-span*.5f-.10f,h-.1f,.15f),.396f*mul,.056*sqrtf(mul),bulbsC,bright*.91f);
            }
            for(int floor=0;floor<floors;floor++){
                bool row=(floor!=0&&main&&style!=3&&g.yes(.51f));
                if(full&&style==3)f.box(0,fh*(floor+.71),.088f,span-.48f,.85f,.14f,iron);
                for(int k=0;k<count;k++){
                    Rng x(seed*72+side*182+floor*97+k*31);
                    bool door=(main&&floor==0&&entry==k);
                    float u=span*((k+.5f)/count-.5f);
                    bool on=x.yes(door?.79f:.49f);
                    float width=door?1.42f:style==3?span/count*.69f:x(.68,1.16);
                    float z=fh*floor+(door?.05f:row?.32f:style==3?1.84f:.97f);
                    float rise=door?2.21f:row?1.92f:style==3?.68f:1.32f;
                    float archH=(arch||door)?width*x(.35f,.54f):0;
                    V glass=rgb(x.pick(filament));
                    float glow=on?x(.28,2.17):.014f;
                    if(on&&x.yes(.16))glass=pool;
                    Mat pane(on?glass:rgb(0x25192d),glow,Glass);
                    if(l==3){if(on)m.bulb(f.at(u,z+rise*.54f,.046f),.405f,glass,glow*2.08f);}
                    else if(l<2||on)niche(m,f,u,z,width,rise,archH,frame,pane,shutter,row,door,x);
                    if(door)sconce(m,f.at(u+width*.5f+.34f,2.11,.24f),f.front,pool,x(1.9,5.4));
                    if(on&&(!door)&&x.yes(.21f))m.lamp(f.at(u,z+rise*.56f,.6f),glass*.92f,4.4,.87f);
                    if(l<2&&door&&(style==1||style==2)&&finish==4){
                        for(int jj=-3;jj<=3;jj++){V o=f.at(u+jj*.36f,z+rise+archH+.42f,.088f);
                            Mat c=jj%2==0?shutter:trim;m.prism(o+f.front*.52f-Z*.178f,f.x*.362f,-f.front*1.04f+Z*.36f,Z*.055f,c);
                            m.prism(o+f.front*1.024f-Z*.441f,f.x*.361f,-f.front*.04f,Z*.16f,c);}
                    }
                }
            }
            if(full&&side==0&&style<2){
                for(int j=0;j<11;j++)f.box(span*((j+.5f)/11-.5f),h-.26f,.14f,.16,.22,.34f,frame);
            }
        }
    }
};
