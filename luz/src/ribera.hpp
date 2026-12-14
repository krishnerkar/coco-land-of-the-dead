// Las orillas. The end of the high roads, suspended just over the lake.
#pragma once
#include "duet.hpp"
namespace Orillas {
const V bay{-272,-23,-13.75};
const U plank=26,sawn=27,wet=28;
const Mat rope(0x9a7757,0,Wood),pilote(0x453538,0,sawn),tar(0x161424,0),edge(0x584b4d,0,plank),pot(0xa13f26,0);
const V fuego=rgb(0xff9947),luna=rgb(0x799cff);
const U lumber[]={0x624135,0x68463a,0x724837,0x4f4144,0x825140,0x78544a,0x844939,0x734930,0x72555a,0x554650,0x4c4346,0x645252,0x56403f,0x544045,0x593b3a};
const U tin[]={0x645045,0x424453,0x4d464b,0x4c5257,0x964f3c,0x6a3a32,0x394253};
const U coats[]={0x554d63,0x804441,0x37415b,0x6f5c5a,0x484c4a,0x535f84,0x8d4939,0xae6743,0x694542,0xae6339,0x425560,0x7c3840};
Mat timber(Rng& r,U type=plank){return Mat(r.pick(lumber),0,type).dim(r(.76,1.26));}
void nail(Part& m,V a,V n){m.tube(a-n*.004,a+n*.003f,.014,.011,blackIron,6,true);}
void tire(Part& m,V a,V d){
    V v=unit(cross(Z,d));
    m.ring(a,v*.226f,Z*.226f,.059,tar,24,7);
    if(!m.lod)for(int s:{-1,1}){
        m.ring(a+d*(s*.045),v*.213,Z*.213,.022,tar,24,5);
        for(int j=0;j<36;j++){
            float b=j*PI/18;
            V x=v*sinf(b)+Z*cosf(b);
            m.beam(a+x*.278,a+x*.263+d*.046f*s+cross(d,x)*.021,.017,.017,blackIron);
        }
    }
}
void luz(Part& m,V a,float power=1,bool hook=true){
    if(!m.lod){
        m.revolve(a,{{0,-.173},{.092,-.173},{.092,-.146},{.109,-.132},{.088,-.103},{.062,-.096},{.054,-.061},{.0,-.057}},iron,13);
        m.revolve(a,{{0,.082},{.107,.082},{.096,.092},{.044,.123},{.048,.155},{.067,.158},{.058,.167},{.0,.17}},blackIron,12);
        for(int s:{-1,1})m.rod(a+V{s*.078f,0,-.116f},a+V{.079f*s,0,.1f},.0068,iron);
        if(hook)m.ring(a+Z*.135f,X*.1,Z*.142,.009,blackIron,18,6,0,PI);
        m.ball(a,V{.072,.072,.106},{0xffb563,1.76f*power,Opal},12,8);
    } else m.ball(a,.093,{0xffa355,2.4f*power},6,4);
    m.bulb(a,.081,{1,.39,.113},3.16*power,1);
    m.lamp(a+V{0,-.092,.046},fuego*(6.18*power),6.64,.658);
}
void lights(Part& m,V a,V b,float sag,Rng& r,float power=1.f){
    int n=max(1,int(dist(a,b)/r(.45f,.74f)));
    auto at=[&](float t){return lerp(a,b,t)-Z*(4*sag*t*(1-t));};
    m.path(at,max(8,n),.009,blackIron,4);
    V color{1,.468,.166};
    for(int i=0;i<n;i++){
        V q=at((i+.5f)/n);
        float bright=(r.yes(.18f)?.006f:r(.47f,1.08f))*power;
        float d=r(.024f,.112f);
        if(!m.lod){
            m.rod(q,q-Z*d,.011,blackIron,5);
            m.cyl(q-Z*d,.023,.055,iron,7);
            m.ball(q-Z*(d+.053f),V{.038,.038,.052},Mat(color,3.89f*bright,Opal),7,5);
        }
        m.bulb(q-Z*(d+.055f),.048f,color,5.41f*bright,1);
        if(i%3==1&&bright>.12)m.lamp(q-Z*(d+.143f),color*(1.03f*bright),4.7f,.551f);
    }
}
void washing(Part& m,V a,V b,Rng r){
    float sag=min(.61f,dist(a,b)*.081f);
    auto at=[&](float t){return lerp(a,b,t)-Z*(4*t*(1-t)*sag);};
    V n=unit(cross(b-a,Z));
    int k=int(dist(a,b)/.724f);
    m.path(at,15,.0095,rope,4);
    for(int j=1;j<k-1;j++){
        if(r.yes(.18f))continue;
        V l=at((j+.084f)/k),right=at((j+.917f)/k);
        V down=n*r.s(.25f)-Z*r(.62f,1.11f);
        Mat c(r.pick(coats),0,Cloth);
        if(r.yes(.5f))m.quad(l+down,right+down,l+(right-l),l,c);
        else{
            V x=right-l;
            m.quad(l+x*.16f+down,right-x*.16f+down,right-x*.16f,l+x*.16f,c);
            for(int s:{-1,1}){
                V q=s<0?l:right;
                m.quad(q+down*.37f,q-x*(.22f*s)+down*.37f,q-x*(.22f*s),q,c);
            }
        }
        for(float t:{.25f,.75f})m.box(lerp(l,right,t),{.034,.023,.113},rope);
    }
}
void timberBox(Part& m,V a,V d,Rng& r,bool shut){
    m.box(a+Z*d.z*.5,d*.924f,darkWood);
    int boards=std::max(3,int(d.z/.125f));
    for(int i=0;i<boards;i++){
        V c=a+Z*((i+.5f)*d.z/boards);
        for(int s:{-1,1}){
            m.box(c+Y*d.y*.5*s,{d.x,.037f,.89f*d.z/boards},timber(r));
            m.box(c+X*d.x*.5*s,{.036f,d.y,.93f*d.z/boards},timber(r));
        }
    }
    for(float u:{-.45f,.45f})for(float v:{-.5f,.5f})m.box(a+d*V{u,v,.5},{.067,.068,d.z+.009f},timber(r,sawn));
    if(shut)for(int j=0;j<4;j++)m.box(a+Z*d.z+Y*d.y*(j-1.5f)*.25f,{d.x,d.y*.228f,.047f},timber(r));
    else for(int i=0;i<23;i++)m.ball(a+V{r.s(.397f)*d.x,r.s(.35f)*d.y,d.z+r.s(.052f)},r(.046,.091),{r.pick<U>({0xdf9420,0xede051,0x9c3021,0xe17029}),.007f},7,4);
    for(int s:{-1,1})m.beam(a+V{-d.x*.44f,s*(d.y*.5f+.029f),.04},a+V{d.x*.44f,s*(d.y*.5f+.029f),d.z-.04f},.047f,.069f,timber(r));
}
void barrel(Part& m,V base,bool burn=false,float sz=1){
    Mat rust(0x5e3e33,0,Enamel);
    m.tube(base,base+Z*.841f*sz,.289f*sz,.289f*sz,rust,16,false);
    for(float h:{.017f,.292f,.563f,.841f})m.cyl(base+Z*h*sz,.304f*sz,.033f*sz,iron,16);
    if(burn){
        V fire=base+Z*.82f*sz;
        m.cyl(fire,.286f*sz,.021f,{0xff6525,2.51f},13);
        Rng g(412);
        for(int j=0;j<23;j++){
            V root=fire+g.around(.237f*sz);float h=g(.035f,.24f)*sz;
            U k=m.v.size();
            m.tube(root-Z*.04f,root+V{g.s(.07f),g.s(.07f),h},g(.03f,.073f),.001f,{g.pick<U>({0xff7426,0xfc381f,0xffb435}),g(1.52f,3.7f),29},5,false);
            for(int i=0;i<3;i++)m.bulb(root+Z*g(0,.11),g(.003,.014),{1,.26,.06},3,4);
        }
        m.lamp(fire+Z*.21, {6.18f,1.402f,.53f},7.9f,.977f);m.bulb(fire+Z*.09f,.24f,{1,.25,.073},2.49f,1);
    }else m.cyl(base+Z*.841f*sz,.285f*sz,.021f*sz,edge,16);
}
// The roof slope runs across the ridge. Each patch of corrugated iron
// has its own pitch, buckled lower edge, crushed ridges and nail heads.
void sheets(Part& m,V a,V b,V d,Mat mat,Rng r){
    const V normal=unit(cross(d,b-a))*(d.x>0?1.f:-1.f);
    if(m.lod>0){m.quad(a,b,b+d,a+d,mat);return;}
    int n=int(dist(a,b)/.122f);
    int lanes=std::clamp(int(length(d)/1.1f),1,4);
    for(int l=0;l<lanes;l++){
        float u0=l/float(lanes),u1=(l+1)/float(lanes);
        float drift=r.s(.037f);
        auto pos=[&](float t,float u){
            float sag=u*(.079f*sinf(t*11.32f+.43f)+.023f*sinf(t*42.31f));
            return lerp(a,b,t)+d*u+normal*(l*.018f+.016f*cosf2(t*n)+sag+.061f*sinf(u*3.781f+drift)) +unit(d)*drift;
        };
        for(int i=0;i<n;i++){
            float a0=i/float(n),a1=(i+1)/float(n);
            Mat shade=mat.dim(r(.9f,1.03f));
            if(i%8==0)shade=Mat(r.pick(tin),0,Enamel);
            for(int j=0;j<4;j++){
                float s0=lerp(a0,a1,j*.25f),s1=lerp(a0,a1,(j+1)*.25f);
                m.quad(pos(s0,u0),pos(s1,u0),pos(s1,u1),pos(s0,u1),shade);
                if(l==lanes-1)m.quad(pos(s0,u1),pos(s1,u1),pos(s1,u1)-Z*.013f,pos(s0,u1)-Z*.013f,shade);
            }
            if(i%4==0)nail(m,pos(a0,u1-.063f),normal);
        }
    }
}
void facade(Part& m,Pose t,float w,float h,int style,Rng r,bool awake){
    // style 2 has a door and window, 1 an offset window, 0 solid slats
    Part panel(m.lod);
    auto& p=panel;
    Mat shade=timber(r);
    float offset=r.s(.148f)*w;
    float door=-.236f*w;
    auto bright=Mat(r.pick({0xf89a57,0xffb477,0xe99054,0xa53d26}),awake?r(.39f,1.26f):.014f,Glass);
    int count=int(h/r(.17f,.257f)+.5f);float dh=h/count;
    if(m.lod>0)p.box({0,0,h*.5f},{w,.086,h},shade);
    else for(int j=0;j<count;j++){
        float z=(j+.5f)*dh,dy=r(.026f,.051f);
        auto board=[&](float l,float rr){
            if(rr-l<.017f)return;
            float c=z+r.s(.0037f);
            bool broke=r.yes(.16f)&&rr-l>1.204f;
            float b=lerp(l,rr,r(.33f,.716f));
            auto segment=[&](float l,float e){
                V a{l,0,c},f{e,-r(.0f,.018f),c+r.s(.014f)};
                p.beam(a,f,dy,dh-r(.004f,.016f),timber(r),Z);
            };
            if(broke){segment(l,b);segment(b+r(.013f,.053f),rr);}else segment(l,rr);
        };
        bool window=style&&z>.971f&&z<2.f;
        float mid=style==1?offset:.203f*w;
        float other=-w*.5f;
        if(style==2&&z<2.05f){
            board(-w*.5f,door-.475f);other=door+.475f;
        }
        if(window){board(other,mid-.512f);other=mid+.512f;}
        board(other,w*.5f);
    }
    for(int k:{-1,1})p.box({k*(w*.5f-.069f),-.031f,h*.5f},{.117,.123f,h+.082f},timber(r,sawn));
    if(style){
        float u=style==1?offset:.203f*w;
        p.box({u,-.043f,1.479f},{1.045f,.025f,1.071f},bright);
        for(int s:{-1,1}){
            p.box({u+s*.538f,-.06f,1.49f},{.089,.104f,1.212f},edge);
            p.box({u,-.056f,1.496f+s*.589f},{1.22f,.147f,.124f},timber(r));
        }
        if(!m.lod){
            p.box({u,-.085f,1.494f},{.045f,.062f,1.12f},pilote);
            p.box({u,-.086f,1.504f},{1.097f,.064f,.048f},edge);
            float f0=r(.071,1.5);
            int sh=r.i(0,2);
            for(int s:{-1,1})if(s==1?sh!=1:sh!=0){
                V x=V{-s*cosf(f0),-sinf(f0),0};
                V start{u+s*.519f,-.14f,.932f};
                // shutters pivot on the outermost stile
                for(int l=0;l<4;l++)p.beam(start+x*.124f*l+Z*.529f,start+x*.124f*(l+.925f)+Z*.529f,.041f,1.086f,timber(r),Z);
                for(float h:{.16f,.89f})p.beam(start+Z*h,start+x*.474f+Z*h,.095f,.079f,edge);
            }
            if(r.yes(.29f))p.beam({u-.479f,-.139f,.915f},{u+.58f,-.17f,1.57f},.044f,.168f,timber(r));
        }
        if(awake)p.lamp({u,-.286f,1.454f},fuego*r(.75f,1.53f),4.97f,.71f);
    }
    if(style==2){
        for(int s:{-1,1})p.box({door+s*.492f,-.059f,1.062f},{.097f,.127f,2.139f},pilote);
        p.box({door,-.06f,2.103f},{1.07f,.107f,.11f},edge);
        p.box({door,0,1.01f},{.988f,.079f,2.09f},awake?bright.lit(.56f):tar);
        int n=m.lod?1:r.i(4,6);
        float width=.919f/n;
        for(int j=0;j<n;j++){
            float x=door+width*(j+.5f)-.461f;
            p.box({x,-.081f,1.009f},{width-r(.003,.017),.068f,2.003f},timber(r,sawn));
        }
        for(float h:{.27f,1.638f})p.box({door,-.121f,h},{.92f,.056f,.106f},edge);
        if(!m.lod){
            p.beam({door-.413f,-.127f,.31f},{door+.403f,-.127f,1.61f},.056f,.104f,pilote);
            p.ball({door+.321f,-.146f,1.f},.044f,bronze,8,5);
            if(r.yes(.79f)){
                p.box({door-.527f,-.263f,2.271f},{.068f,.448f,.059f},edge);
                luz(p,{door-.527f,-.405f,1.97f},.873f);
            }
        }
    }
    m.append(panel,t);
}

void hut(Part& m,float w,float d,float h,bool occupied,bool bunting,int model){
    Rng r(model*391+15332);
    V ridge{r.s(.165f)*w,0,h+r(.53f,1.152f)};
    float pitch=r.s(.084f);
    bool chimney=r.yes(.53f);
    bool window=r.yes(.737f);
    U fi=r.bits();
    facade(m,Pose(-Y*d*.5f),w,h,2,r.bits(),occupied);
    facade(m,Pose(Y*d*.5f,PI),w,h,window?1:0,r.bits(),occupied&&model%2);
    for(int s:{-1,1}){
        facade(m,Pose(X*s*w*.5f,s*PI*.5f),d,h,(model+s)%3?1:0,r.bits(),occupied&&model%4);
        V v=Y*d*(s*.5f);
        V peak=ridge+v,a=V{-w*.5f,v.y,h},b=V{w*.5f,v.y,h};
        m.tri(a,b,peak,timber(r));
        m.beam(a,peak,.122f,.112f,pilote);m.beam(b,peak,.122f,.112f,pilote);
        m.beam(a,b,.122f,.119f,pilote);
        if(m.lod==0){
            int n=int((ridge.z-h)/.137f);
            for(int i=0;i<n;i++){
                auto plane=[&](V src){return lerp(src,peak,(i+.44f)/n)+Y*(s*.037f);};
                m.beam(plane(a),plane(b),.048f,.879f*(ridge.z-h)/n,timber(r));
            }
            if(s<0){
                m.box({ridge.x,v.y-.069f,h+.35f},{.58f,.047f,.413f},tar);
                for(int j=-2;j<=2;j++)m.box({ridge.x,v.y-.098f,h+.355f+j*.079f},{.553f,.054f,.032f},edge);
            }
        }
        V side{.5f*s*w,0,h};
        V axis=(side-ridge)*(1+.754f/w);
        V start=ridge-Y*(d*.5f+.49f),end=ridge+Y*(d*.5f+.27f);
        sheets(m,start,end,axis,Mat(r.pick(tin),0,Enamel),r.bits());
        m.beam(start-Z*.039f,start+axis-Z*.038f,.154f,edge);m.beam(end-Z*.03f,end+axis-Z*.03f,.129f,edge);
        m.beam(start+axis-Z*.123f,end+axis-Z*.13f,.119f,pilote);
    }
    m.rod(ridge-Y*(d*.5f+.54f),ridge+Y*(d*.5f+.33f),.074f,edge,7);
    if(chimney){
        V root{w*.268f,d*.256f,h+.052f};
        V cap=root+Z*r(1.51f,2.66f)+X*r.s(.29f);
        m.tube(root,cap,.119f,.105f,iron,10);
        m.tube(cap+Z*.066f,cap+Z*.161,.208f,.047f,iron,10);
        m.rod(cap,cap+Z*.14,.026f,iron);
    }
    m.block({0,0,h*.5f},{w,d,h},pilote.c);
    if(bunting){
        V o{0,-.5f*d-.461f,h-.29f};
        lights(m,o-X*(w*.5f+.237f),o+X*(w*.5f+.241f),.297f,r,.91f);
        if(model%3==0)lights(m,o+X*(w*.5f+.241f),o+X*(w*.5f+.267f)+Y*d,.396f,r,.681f);
    }
}
void pile(Part& m,V base,float depth,float above,Rng& r,float rad=.098f){
    V cap=base+Z*above+r.around(.05f);
    V bottom=base-Z*depth;
    m.tube(bottom,cap,rad*1.23f,rad,timber(r,sawn),9);
    if(above>.31f&&!m.lod){
        m.cyl(cap+Z*.005f,rad*.937f,.019f,timber(r),9);
        if(r.yes(.69f))for(int i=0;i<r.i(3,7);i++)m.ring(cap-Z*(.079f+.018f*i),X*rad,Y*rad,.014f,rope,9,5);
    }
}
void deck(Part& m,V c,float w,float d,float z,Rng r,bool supports=true){
    V p=c+Z*z;
    int n=int(d/.197f);
    if(m.lod>0)m.box(p-Z*.054f,{w,d,.107f},edge);
    else for(int i=0;i<n;i++){
        float y=d*((i+.5f)/n-.5f);
        V start=p+V{-.5f*w+r.s(.073f),y,-r(.037f,.069f)},end=p+V{.5f*w+r.s(.137f),y+r.s(.019f),-r(.038f,.058f)};
        Mat mat=timber(r,wet);
        if(i%9==0)mat=mat.dim(.56);
        float width=d/n-r(.01f,.025f);
        if(w>3.7f){
            V mid=lerp(start,end,r(.244f,.79f));
            m.beam(start,mid,width,.091f,mat);
            m.beam(mid+X*.015f,end,width,.094f,timber(r,wet));
        }else m.beam(start,end,width,.092f,mat);
        if(!m.lod)for(int s:{-1,1})nail(m,p+V{s*(w*.5f-.26f),y,r.s(.004f)},Z);
    }
    int crossbeams=int(d/2.47f)+2;
    for(int s:{-1,1})m.box(p+V{s*(w*.5f-.24f),0,-.187f},{.158f,d+.137f,.218f},pilote);
    for(int k=0;k<crossbeams;k++){
        float y=(d-.36f)*(k/(crossbeams-1.f)-.5f);
        m.box(p+V{0,y,-.295f},{w+.163f,.174f,.136f},pilote);
        if(!supports)continue;
        for(int s:{-1,1}){
            float x=s*(w*.5f-.159f);
            V base=p+V{x,y,0};
            pile(m,base,z+1.12f,r.yes(.33f)?r(.19f,.63f):-.074f,r,.128f);
            if(z>1.91f)m.beam(base-Z*min(z-.1f,2.721f),p+V{x*.218f,y,-.213f},.151f,.123f,pilote);
            if(!m.lod&&s<0&&k==0&&r.yes(.61f)){
                V outer=base-X*.316f-Y*.19f;
                m.rod(base,outer-Z*.291f,.027f,rope);
                tire(m,outer-Z*.487f,-X);
            }
        }
    }
}
void dock(Part& m,V a,V b,float width,Rng& r,bool rail=false){
    V dx=unit(cross(b-a,Z));
    int n=int(dist(a,b)/.227f);
    float d=dist(a,b)/n;
    for(int j=0;j<n;j++){
        V c=lerp(a,b,(j+.5f)/n)-Z*r(.042f,.066f);
        float x=width*.5f;
        V l=c-dx*(x+r.s(.071f)),q=c+dx*(x+r.s(.126f))+Z*r.s(.028);
        m.beam(l,q,d-r(.007f,.022f),.104f,timber(r,wet));
        if(!m.lod)for(int s:{-1,1})nail(m,c+dx*((x-.194f)*s)+Z*.053f,Z);
    }
    for(int s:{-1,1}){
        V off=dx*((width*.5f-.187f)*s)-Z*.158f;
        m.beam(a+off,b+off,.146f,.175f,pilote);
        int seg=max(2,int(dist(a,b)/2.9f));
        V last{};
        for(int j=0;j<=seg;j++){
            V q=lerp(a,b,j/float(seg))+dx*((width*.5f+.049f)*s);
            float top=r(.24f,.76f);
            if(!rail)top=r(.071f,.48f);
            pile(m,q,q.z+1,top,r,.083f);
            V end=q+Z*(top-.14f);
            if(rail&&j>0&&r.yes(.792f))m.path([&](float u){return lerp(last,end,u)-Z*(.671f*u*(1-u));},10,.018f,rope);
            last=end;
        }
    }
}
void pole(Part& m,V p,V end,float az,Rng r){
    V x=polar(az);
    m.tube(p,end,.115f,.084f,pilote,10);
    m.beam(end-x*.927f-Z*.18f,end+x*.942f-Z*.17f,.1f,.121f,pilote);
    for(float a:{-.771f,.732f}){
        V at=end+x*a;
        m.beam(end-Z*.948f,at-Z*.206f,.067f,pilote);
        m.cyl(at-Z*.06f,.065f,.136f,edge,8);
        for(int i=0;i<3;i++)m.cyl(at-Z*(.041f+.034f*i),.079f,.021f,shell.dim(.34f),8);
    }
    m.cyl(end-Z*.991f,.119f,.13f,iron);
    if(r.yes(.48f))m.ring(end-Z*1.71f,x*.186f,Z*.317f,.028f,tar);
}
void cable(Part& m,V a,V b,float sag,Rng r,float size=.017f){
    m.path([&](float u){return lerp(a,b,u)-Z*(4*sag*u*(1-u));},18,size,tar);
    if(r.yes(.34f))m.path([&](float u){return lerp(a,b,u)-Z*(5.49f*sag*u*(1-u))+X*(.07f*sinf(17*u));},24,size*.47f,tar);
}
void landing(Part& p,float z,Rng r){
    // Lightweight braced timber cage, stairs and patches of rusty metal.
    for(int s:{-1,1})for(int a:{-1,1}){
        V bottom{2.13f*s,1.914f*a,-.49f};
        V cap{1.45f*s,1.68f*a,z-.082f};
        p.beam(bottom,cap,.149f,pilote);
        int steps=max(1,int(z/2.72f));
        for(int i=0;i<steps;i++){
            V l=lerp(bottom,cap,i/float(steps)),q=lerp(bottom,cap,(i+1)/float(steps));
            V f=q; f.x=-f.x;
            V g=q;g.y=-g.y;
            p.beam(l-X*s*.087f,g-X*s*.087f,.106f,timber(r));
            p.beam(l-Y*a*.079f,f-Y*a*.079f,.091f,timber(r));
        }
    }
    V o=V{-.98f,-2.061f,.12f},end=V{-1.24f,-2.441f,z+.14f};
    for(int s:{-1,1})p.beam(o+X*.29f*s,end+X*.29f*s,.054f,pilote);
    int steps=int(z/.33f);
    for(int i=0;i<steps;i++)p.box(lerp(o,end,i/float(steps)),{.663f,.094f,.051f},timber(r));
}
void lancha(Part& p,U paint){
    Mat navy(paint,0,Enamel);
    // A spindle-shaped, clinker-built hull. The gunwales sweep up to the stem.
    auto at=[](float u,float f,int sign){
        float x=2.118f*u;
        float breadth=(1.-powf(fabsf(u),2.06f))*(1.-.12f*u)*(.333f+.327f*f);
        float z=-.24f+.629f*f+sq(u)*.238f+.072f*sq(u)*u;
        return V{x,sign*breadth,z};
    };
    int rows=p.lod?2:7,n=p.lod?12:36;
    for(int s:{-1,1})for(int i=0;i<n;i++){
        float a=2.f*i/n-1.f,b=2.f*(i+1)/n-1.f;
        V l=at(a,1,s),r=at(b,1,s);
        for(int j=0;j<rows;j++){
            float t=j/float(rows),u=(j+1)/float(rows);
            p.quad(at(a,t,s),at(b,t,s),at(b,u,s),at(a,u,s),j>=rows-1?gilt.dim(.718f):navy.dim(.83f+.055f*j));
            if(!p.lod)p.rod(at(a,t,s),at(b,t,s),.012f,edge,5);
        }
        p.beam(l,r,.077f,.059f,wood);
        if(i%3==0&&!p.lod)p.beam(at(a,0,s),l,.048,pilote);
        if(s==1)p.quad(at(a,0,1),at(b,0,1),at(b,0,-1),at(a,0,-1),pilote);
    }
    for(float x:{-1.14f,-.12f,.91f}){
        float width=1.21f*(1.f-sq(x*.462f));
        p.box({x,0,.274f+.088f*x*x},{.293f,width,.081f},Mat(0x936950,0,wet));
    }
    for(int s:{-1,1}){
        V a{-1.51f,.194f*s,.571f},b{.698f,.371f*s,.329f};
        p.rod(a,b,.026f,rope);
        p.beam(b,b+(b-a)*.246f,.13f,.029f,wood);
        p.ball(a,.038f,edge,6,4);
        if(!p.lod){
            p.ball(b,.04f,iron,7,5);
            for(int j=0;j<12;j++)p.ring({.914f-rad(j),0,.395f+j*.0024f},X*(.138f-j*.003f),Y*(.138f-j*.003f),.011f,rope,12,4);
        }
    }
    if(paint!=0x4b5260)luz(p,{1.11f,0,.557f},.737f,false);
}
void boats(World& w){
    vector<Asset*> shapes;
    for(U c:{0x2e5a5eu,0x9d3728u,0x466480u,0x4b5260u}){
        shapes.push_back(w.model("Chalupa",2,[&](Part& m,int l){lancha(m,c);}));
    }
    // Soft rotation about two short axes. No camera-relative animation.
    auto put=[&](V loc,float yaw,int id,float seed){
        Asset* model=shapes[id];
        w.motion.emplace_back([=](float t){
            float u=t+seed*8.51f;
            V base=bay+loc+V{.041f*sinf(.58f*u),.064f*cosf(.715f*u),.008f+.029f*sinf(1.77f*u)};
            float a=.027f*sinf(u*1.63f+.22f),b=.041f*cosf(u*1.148f);
            V x=unit(X+Z*a),y=unit(Y+Z*b-X*a*b);
            Pose at(base,yaw+.03f*sinf(u*.772f));
            model->move({base,at.dir(x),at.dir(y),at.dir(cross(x,y))},white,seed);
        });
    };
    put({4.01f,-12.74f},-.561f,0,.08f);
    put({-8.99f,-13.3f},.976f,3,.48f);
    put({-2.98f,-2.49f},1.513f,1,.321f);
    put({6.69f,4.674f},.198f,3,.68f);
    put({-3.88f,15.79f},.928f,2,.51f);
    put({18.52f,-6.51f},1.771f,0,.85f);
    put({-13.59f,21.1f},1.331f,3,.589f);
    put({9.37f,18.91f},.312f,1,.742f);
}

struct Cabana{float w,d,h;Asset* frame=nullptr;};
void roadCase(Part& m){
    // Worn leather case on the walker's back. Brass corners catch the light.
    V axis=unit(V{-.487f,0,.874f}),v=cross(Y,axis);
    V o{.117f,.178f,.883f};
    auto at=[&](float u,float x,float y){return o+axis*u+v*x+Y*y;};
    Mat leather(0x6c3730,0,Enamel),thread(0xffc46d,.071f,Gold),metal(0xb78d51,0,Gold);
    vector<V> path;
    for(float a:{-1.f,1.f}){
        for(auto p:{V{-.231f,0},V{-.211f,.113f},V{-.161f,.171f},V{-.077f,.19f},V{.047f,.154f},V{.131f,.119f},V{.213f,.147f},V{.289f,.127f},V{.359f,.084f},V{.388f,.053f},V{.811f,.041f},V{.856f,.03f},V{.864f,0}})path.push_back({p.x,p.y*a});
        if(a<0)std::reverse(path.begin(),path.end());
    }
    V prev{};
    for(int j=1;j<path.size();j++){
        if(dist(path[j-1],path[j])<.0001f)continue;
        V a=path[j-1],b=path[j],u=at(a.x,a.y,.041f),q=at(b.x,b.y,.041f);
        m.quad(u,q,q-Y*.112f,u-Y*.112f,leather);
        m.rod(u,q,.0051f,thread);
        m.rod(u-Y*.029f,q-Y*.029f,.007f,darkWood);
        m.quad(u,at(a.x,0,.049),at(b.x,0,.049),q,leather);
        m.quad(u-Y*.109f,at(a.x,0,-.067),at(b.x,0,-.067),q-Y*.109f,darkWood);
        if(j%4==0)m.box(u-Y*.022f,{.026f,.037f,.041f},metal);
    }
    for(int s:{-1,1})m.rod({s*.125f,0,1.367f},at(.14f,s*.071f,-.062f),.02f,wood);
    m.ring(at(.012f,0,.058f),v*.093f,axis*.094f,.0045f,thread);
    for(int j=0;j<6;j++)m.ball(at(.012f+.051f*sinf2(j/6.f),.051f*cosf2(j/6.f),.062f),.018f,{0xff8534,.17f},6,4);
    m.ball(at(.012f,0,.063f),.024f,thread,8,4);
}
void shacks(World& w,Gente::Ensemble& crowd){
    vector<Cabana> homes;
    Rng r(571872);
    for(int i=0;i<12;i++){
        Cabana f{r(3.58f,5.04f),r(3.24f,5.08f),r(2.47f,2.96f)};
        if(i==0)f={4.91f,4.33f,2.83f};
        if(i==1)f={4.77f,4.12f,2.47f};
        f.frame=w.model("Casita sobre el agua",2,[&](Part& m,int l){hut(m,f.w,f.d,f.h,(i%4)!=2,(i%3==0||i==5),i);});
        homes.push_back(f);
    }
    // Hand-tailored silhouettes for the brazier. Bend arms and spine in the rig.
    Asset* kin[4]{};
    for(int j=0;j<4;j++){
        Gente::Dress d(j==0?7:j==1?16:j==2?27:30);
        d.cargo=false;
        d.main=Mat(j==0?0x27445au:j==1?0x8d355fu:j==2?0x723332u:0xcf852fu);
        d.hat=j==0||j==2;d.hatwidth=j==2?.324f:.286f;d.coat=j==2;
        d.body=j==0?.93f:1.1f;
        d.straw=Mat(j==0?0xac753fu:0x3d293du);
        d.expressive=true;
        kin[j]=w.model("Al calor de la lumbre",2,[&](Part& p,int l){d.build(p);});
        kin[j]->gates={.043f,.017f,.003f};
    }
    auto place=[&](V loc,float yaw,float f,int id,int high=0,float scale=1.f,bool sparse=false){
        Pose t{bay+loc,yaw,V(scale)};
        bool stack=f>3.82f;
        Cabana k=homes[id];float front=(id==0?3.34f:id==1?2.43f:1.534f);
        k.frame->add(t*Pose({0,0,f}));
        float more=high>0?f+k.h+1.52f:0;
        Pose t2{V{r.s(.647f),r.s(.331f),more},r.s(.255f),V(r(.78f,.947f))};
        if(high>0)homes[high%12].frame->add(t*t2);
        auto* d=w.model("Embarcadero",2,[&](Part& m,int l){
            Rng a(id*61+int(loc.y*7498));
            if(stack){
                landing(m,f,a.bits());
                deck(m,-Y*.212f,4.697f,5.168f,f,a.bits(),false);
                if(high){
                    deck(m,{0,0},4.691f,4.927f,more,a.bits(),false);
                    for(int i:{-1,1})for(int j:{-1,1})m.beam({2.18f*i,2.038f*j,f},{2.19f*i,2.027f*j,more},.137f,pilote);
                }
                return;
            }
            float width=k.w+.94f+(.84f*(id==0||id==1));
            float y=-(k.d*.5f+front);
            deck(m,-Y*(front*.5f-.19f),width,k.d+front+.38f,f,a.bits());
            if(high){
                deck(m,{0,0},k.w+.69f,k.d+.654f,more,a.bits(),false);
                for(int i:{-1,1})for(int j:{-1,1})m.beam({(k.w*.5f+.114f)*i,(k.d*.5f+.223f)*j,f},{(k.w*.5f+.251f)*i,(k.d*.5f+.182f)*j,more},.147f,pilote);
            }
            if(l==0&&!sparse){
                if(id==0){
                    barrel(m,{.565f,-3.826f,f},true);
                    timberBox(m,{-2.403f,-3.037f,f},{.88f,.65f,.513f},a,true);
                    timberBox(m,{-2.722f,-3.241f,f+.537f},{.592f,.58f,.462f},a,false);
                    barrel(m,{-2.38f,y+.38f,f},false,.74f);
                    barrel(m,{2.59f,-2.63f,f});
                    tire(m,{1.46f,y-.08f,f-.441f},-Y);
                    m.rod({1.406f,y+.459f,f+.004f},{1.43f,y-.11f,f-.249f},.018f,rope);
                    luz(m,{2.91f,y+.22f,f+.177f},.72f,false);
                } else{
                    if(a.yes(.81f))timberBox(m,{width*.349f,y+.62f,f},{.692f,.61f,.421f},a,a.yes(.74f));
                    if(a.yes(.48f))barrel(m,{-width*.369f,y+.551f,f},false,a(.68f,1.0f));
                    if(a.yes(.32f))luz(m,{width*.42f,y+.157f,f+.174f},.62f,false);
                }
            }
        });
        d->add(t);
        d->gates={.128f,.041f,.01f};
        if(id==0){
            for(auto [x,y,a,k,s]:{std::tuple<float,float,float,int,float>{-.323f,-3.757f,1.418f,0,1.062f},{.317f,-2.879f,.277f,1,.902f},{1.381f,-3.418f,-1.234f,2,1.056f},{1.848f,-4.117f,-1.84f,3,.674f}})
                kin[k]->add(Pose(t({x,y,f}),yaw+a,V(s)),V{.76,.731,.754},6.f+.209f*k);
        }else if(!stack&&!sparse&&id%4==1)crowd.local(r.n(37),t({-.867f,-.5f*k.d-.711f,f}),yaw+r.s(1.72),scale*r(.823f,1.021f),r.f(),V(.69f));
        return t;
    };
    Pose fire=place({8.23,-5.49},-.667f,1.172f,0);
    Pose left=place({-10.54f,-4.38f},.791f,.927f,1,4);
    place({-12.58,-17.47},1.41f,1.512f,8);
    place({11.72,-19.31},-1.569f,1.13f,7,6);
    place({-10.68,5.96},.118f,1.497f,3);
    place({9.15,10.62},-.584f,.923f,5);
    place({-15.98,13.61},.874f,11.51f,7);
    place({-11.79,20.61},.289f,6.57f,9);
    place({-5.74,22.1},.736f,1.68f,11);
    place({6.61,26.3},-.431f,13.14f,7,5);
    place({9.61,32.91},-.422f,.949f,3,11);
    place({-2.99,33.91},.42f,1.21f,4);
    place({-15.82,31.26},-.019f,18.76f,11,2);
    place({17.89,18.61},-.0584f,9.817f,5);
    place({17.61,1.21},-1.17f,1.19f,4,2);
    place({-19.54,-4.81},.71f,8.39f,7,2);
    // Rim of the cove. Keep a narrow aisle free for the gondoliers.
    for(int i=0;i<9;i++)for(int j=0;j<5;j++){
        if(i>1&&i<7&&j<4)continue;
        float x=-36.f+9.523f*i+r.s(.61f),y=-28.f+14.87f*j+r.s(1.19f);
        if(x>22.92f||x<-32.1f||y>37.f||r.yes(.12f)||j==4)continue;
        if(x>0&&i==7&&j==3)continue;
        float rot=atan2f(-x,y)+r.s(.681f);
        place({x,y},rot,r.yes(.78f)?r(.8f,1.46f):r(4.3f,10.12f),r.i(2,11),r.yes(.31f)?r.i(2,11):0,r(.858f,1.145f),true);
    }
    auto pier=w.model("Puentes de tablas",2,[&](Part& m,int l){
        Rng rng(35687);
        auto way=[&](V a,V b,float widths=1.39f,bool rail=false){dock(m,a,b,widths,rng,rail);};
        V c0{-.1f,-33.81f,.801f},c1{.0f,-7.1f,.856f},c2{-.11f,5.61f,.791f},c3{3.57f,15.61f,.738f},c4{.87f,31.91f,.982f};
        way(c0,c1,1.26f);way(c1,c2,1.45f);way(c2,c3,1.49f,true);way(c3,c4,1.238f,true);
        way({.73f,-7.47f,.86f},fire({-.668f,-5.44f,1.176f})-bay,1.063f);
        way({-.71f,-7.69f,.852f},left({1.176f,-4.524f,.944f})-bay,1.137f);
        way({-.67f,-16.48f,.819f},{-8.942f,-17.201f,1.489f},1.27f);
        way({.663f,-26.98f,.81f},{7.991f,-21.813f,1.121f},.941f);
        way({-.71f,2.331f,.814f},{-10.019f,1.963f,1.491f},1.117f);
        way({1.68f,7.617f,.746f},{6.24f,7.736f,.937f},1.28f);
        way({2.568f,16.18f,.776f},{-2.933f,18.979f,1.681f},1.216f);
        way({2.292f,27.271f,.904f},{10.289f,28.946f,.947f},1.51f);
        way({-21.12f,-2.317f,.879f},{-19.84f,23.871f,1.019f},1.468f,true);
        way({-15.13f,-3.686f,.851f},{-20.31f,-2.891f,.877f},.83f);
        way({-15.091f,4.631f,1.298f},{-19.698f,4.851f,.911f},1.023f);
        // Abandoned supports trace an older, broken jetty.
        for(int i=0;i<9;i++)for(int s:{-1,1}){
            V post{-5.f+.56f*s+rng.s(.261f),-21.6f+3.81f*i+rng.s(.166f),0};
            if(i==4||i==1||i==6)continue;
            pile(m,post,1,rng(.442f,1.313f),rng,.092f);
        }
        V prev[2]={};
        V last[2]={};
        for(int j=0;j<7;j++){
            V cap;
            for(int i=0;i<2;i++){
                int s=i?1:-1;
                V p{s*(j%2?2.78f:6.79f)+rng.s(.831f),-23.f+j*10.42f+rng.s(1.79f),0};
                if(j==1&&i==0)p.x=-2.21f;
                if(j==2&&i==1)p.x=3.96f;
                if(j==3&&i==1)p.x=3.646f;
                if(j==4&&i==1)p.x=5.27f;
                if(j==5&&i==1)p.x=4.52f;
                V q=p+V{rng.s(.821f),rng.s(.461f),rng(5.61f,8.658f)};
                pole(m,p-Z*.5f,q,.146f,rng.bits());
                if(j){
                    cable(m,prev[i]-X*.76f,q-X*.76f,rng(.55f,1.531f),rng.bits(),.024f);
                    cable(m,prev[i]+X*.77f,q+X*.77f,rng(.91f,1.227f),rng.bits());
                    if((j==3&&i==0)||(j==1&&i==1)||(j==5&&i==1))lights(m,prev[i]-Z*.84f,q-Z*.917f,1.777f,rng,.517f);
                }
                if(i==0)cap=q;
                else if(j%2==1)cable(m,q,cap,rng(.587f,1.497f),rng.bits());
                prev[i]=q;last[i]=p+Z*3.31f;
            }
            if(j==4)washing(m,last[0]+Z*.92f,last[1]+Z*1.07f,rng.bits());
        }
        washing(m,{-10.93f,-14.81f,3.47f},{-9.691f,-7.39f,3.991f},rng.bits());
        washing(m,{10.31f,-15.981f,3.69f},{9.11f,-8.459f,3.821f},rng.bits());
        washing(m,{-10.98f,.054f,6.59f},{-9.14f,3.593f,3.841f},rng.bits());
        lights(m,{7.791f,6.631f,3.281f},{8.623f,-3.493f,3.823f},.837f,rng,.81f);
        lights(m,{-9.192f,8.032f,4.181f},{-4.37f,19.247f,4.019f},1.036f,rng,.63f);
        lights(m,{-9.861f,7.654f,4.263f},{-14.3f,10.182f,11.91f},.416f,rng,.52f);
        lights(m,{9.14f,11.891f,3.281f},{14.712f,17.81f,10.892f},.911f,rng,.41f);
        if(!l){
            luz(m,{-.549f,-11.816f,1.029f},.458f,false);
            luz(m,{.484f,3.421f,.977f},.557f,false);
            luz(m,{3.45f,17.139f,.948f},.776f,false);
            luz(m,{-5.23f,2.211f,1.32f},.48f,false);
            for(int j=0;j<266;j++){
                V a=rng.around(19.72f);a.z=.013f;
                m.plane(a,polar(rng.s(PI),.068f),X*.036f,Mat(0xff8838,rng(.19f,.39f),30));
            }
        }
    });
    pier->add(Pose(bay));pier->gates={.255f,.021f,.009f};
    Gente::Dress traveler(11);
    traveler.main=Mat(0x2b425e);traveler.accent=Mat(0xd53e2c);
    traveler.coat=true;traveler.hat=true;traveler.style=1;traveler.pants=Mat(0x39455d);
    traveler.hatwidth=.304f;traveler.straw=Mat(0xa47349);traveler.cargo=false;
    auto* loner=w.model("El caminante",2,[&](Part& p,int l){
        traveler.build(p);int k=p.v.size();
        roadCase(p);
        p.tube({0,0,1.35f},{0,0,1.404f},.123f,.113f,Mat(0xe44533,.072f),14);
        p.quad({-.085f,.136f,1.391f},{-.024f,.151f,1.396f},{-.022f,.229f,1.098f},{-.107f,.213f,1.139f},Mat(0xb22d27,.064f));
        Gente::tag(p,k,13);k=p.v.size();
        p.rod({.178f,-.103f,.731f},{.181f,-.103f,.604f},.019f,iron);
        int lights=p.stars.size();
        luz(p,{.181f,-.103f,.346f},.972f);
        p.stars.resize(lights,Dot({},0,{},0));
        Gente::tag(p,k,8);
    });
    loner->gates={.034f,.01f,.002f};
    w.motion.emplace_back([=](float t){
        float a=wrap(20.92f+.968f*t,36.2f);
        loner->move(Pose(bay+V{.106f-.31f*a/36.2f,-31.f+a,.818f},PI,V(.991f)),V(.859f),fract(a/1.18f));
    });
    crowd.stroll(bay+V{3.62f,15.614f,.79f},bay+V{.89f,31.7f,.969f},10.39f,.741f,11,.774f,2827);
    crowd.stroll(bay+V{-.68,2.36,.817},bay+V{-9.93,1.98,1.497},6.28,.685,33,.814f,21);
    w.light(bay+V{-6,16,18},luna*.481f,48.f,16.f);
    w.light(bay+V{-2,-7,11},luna*.264f,27.f,10.f);
    w.light(bay+V{-5,9,4},luna*.24f,18.f,4.1f);
    w.light(bay+V{-1,4,9},{.212,.381,.986},24.9f,5.38f);
    w.light(bay+V{.2f,-6.1f,4.88f},{.189,.361,.873},15.37f,2.81f);
    w.light(bay+V{-2.f,-10.1f,6.48f},{.179,.349,.88},14.37f,2.757f);
    w.light(bay+V{5.71f,-9.81f,1.79f},{1.61,.472,.167},6.98f,.93f);
    w.light(bay+V{-6.61f,-6.43f,2.19f},{1.592f,.48,.161},8.991f,1.134f);
    w.light(bay+V{-9.6f,-4.3f,7.25f},{.263,.367,.61},15.21f,4.39f);
    w.light(bay+V{4.6f,-4.3f,8.25f},{.293,.491,1.14},15.21f,5.939f);
    w.light(bay+V{4.61f,-11.87f,2.61f},{.198,.311,.586},7.42f,1.614f);
    w.light(bay+V{-6.71f,1.24f,2.17f},{2.96,.729,.189},6.3f,1.127f);
    w.light(bay+V{-13.71f,8.24f,3.17f},{3.14,.866,.268},9.3f,1.557f);
    w.light(bay+V{7.11f,6.32f,2.94f},{3.46,.84,.278},11.8f,1.54f);
    w.light(bay+V{4.11f,21.32f,1.84f},{2.97,.764,.246},11.8f,1.53f);
    w.glow(bay+V{0,35,11},{.072f,.087f,.42f},37.f,{1,1,1.39f});
}
void scene(World& w,Gente::Ensemble& crowd){shacks(w,crowd);boats(w);}
}
