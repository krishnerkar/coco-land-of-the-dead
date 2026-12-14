#pragma once
// In Bestia. The span is a bent spar carrying two overlapping rows of
// coverts and a slotted fan of primaries. Every vane has an azure dorsal
// surface, a warm ventral surface and a quill rooted in the same airfoil.
namespace Felina {
const Mat wine(0x430C26,.512,59),rose(0x98152f,.743,59),blood(0x9d1326,.88,59),
    berry(0xe62949,1.216,59),scarlet(0xf5412c,1.478,59),ember(0xff6c28,2.284,59),
    maize(0xffbe45,2.37,59),indigo(0x112d54,.438,59),irisBlue(0x144482,.547,59),
    marine(0x1c5781,.617,59),ocean(0x0d7e89,.691,59),teal(0x10ae86,.795,59),
    citron(0xb1e53a,1.046,59);
float rail(float x){
    return .737f-.14f*smooth(.38f,2.144f,x)+.813f*smooth(2.21f,4.881f,x)
        -.683f*smooth(5.237f,8.714f,x);
}
float arch(float x){
    return .514f+.437f*sinf(PI*(x-.301f)/5.818f)-.115f*smooth(4.517f,6.832f,x)
        +.436f*smooth(6.946f,8.787f,x);
}
float camber(float x,float y){
    float d=rail(x)-y;
    return arch(x)-d*(.259f+.064f*cosf(.79f*x)+.044f*max(0.f,d));
}
struct Vane{
    V a,b,side;
    float w,arc,tilt,phase,value;
    int row;
    V shape(float u,float v,float sign)const{
        float z=u*2.f-1.f;
        float h=powf(sat((1.f-v)*12.97f),.427f);
        float breadth=.851f+.248f*sin(3.734f*v+.311f)+.041f*expf(-sqr((v-.84f)*8.f));
        float split=smooth(.228f,.63f,v)*(.055f*sinf(133.3f*v+phase+2.f*z)+.039f*sinf(52.6f*v+1.18f*phase));
        float bite=.093f*soft((v-.441f-.018f*phase)*61.42f)+.17f*soft((v-.828f-.021f*phase)*79.13f);
        float halfWidth=w*(breadth+split-bite*sqr(z)-.054f*z)*h;
        float bow=arc*(.312f*sin(PI*v)+.684f*sin(2.78f*v));
        V c=lerp(a,b,v)+side*(bow+z*halfWidth);
        float thick=(.027f+.063f*w)*(1-z*z)*h;
        float ridge=.021f*(1.f-fabsf(z))*h;
        float rise=(row==1?.074f:row==2?.139f:.0f)*smooth(.996f,.856f,v)*smooth(1.f,.741f,fabsf(z));
        float pitch=tilt*z*h*(.68f+.31f*v)+.018f*sinf(phase+v*3.4f)*sinf(PI*v);
        c.z=camber(fabsf(c.x),c.y)+lerp(a.z,b.z,v)
            +ridge+pitch+sign*(thick+rise);
        return c;
    }
    Mat color(float u,float v,float sign)const{
        bool back=sign<0;
        float d=fabsf(u-.5f)*2.f;
        float t=smooth(.121f,.962f,v);
        float streak=.103f*sinf(82.f*v-10.52f*d+phase)+.109f*sinf(37.4f*v-7.11f*d+phase*.358f);
        float stripe=soft((v-.842f)*12.f)*soft(d*1.91f);
        float line=soft(d*20.11f)*smooth(.046f,.383f,v)*smooth(.934f,.713f,v);
        Mat hue;
        if(back){
            hue=mix(wine,row==0?blood:rose,t);
            hue=mix(hue,row==0?scarlet:berry,.784f*smooth(.711f,.981f,v));
            hue=mix(hue,row==0?berry:scarlet,.631f*line);
            hue=mix(hue,ember,.24f*stripe);
            hue=hue.dim(.891f+.131f*sin(7.423f*v+.21f*phase));
        }else{
            hue=mix(indigo,row==0?marine:irisBlue,t);
            hue=mix(hue,row==0?ocean:marine,.371f*smooth(.784f,.977f,v));
            hue=mix(hue,teal,.279f*line);
            hue=mix(hue,row==0?teal:citron,.307f*stripe);
        }
        return hue.dim(value*(.957f+streak-.224f*d+.134f*smooth(.41,.57,u)));
    }
    void draw(Part& p,float sign)const{
        int n=row==0?detail(p,10,6,4):detail(p,6,4,4);
        int m=row==0?detail(p,28,15,10):detail(p,18,11,6);
        auto eased=[&](float v){return (v+.866f*v*v*v*(1.f-v))*(sign<0&&row?.928f:1.f);};
        field(p,n,m,[&](float u,float v){return shape(u,eased(v),sign);},
             [&](float u,float v,V x){return color(u,eased(v),sign);},sign>0);
        if(p.lod>1)return;
        // A painted teardrop and broken bars align with the shaft. Anchor
        // them to the same section so the pattern wraps each curved vane.
        auto decal=[&](float center,float half,float thick,Mat tone){
            if(p.lod&&row>0)return;
            field(p,detail(p,6,4,3),detail(p,8,5,3),[&](float u,float v){
                float h=powf(sat(sinf(PI*v)),.598f);
                float a=.5f+thick*(u*2-1)*h*(.693f+.412f*v);
                float t=(center+half*(v*2-1))*(sign<0&&row?.928f:1.f);
                return shape(a,t,sign)+Z*(sign*.0045f);
            },[&](float u,float v,V q){return tone.dim(value*(.748f+.281f*sinf(v*PI)+.141f*sin(u*PI)));},sign>0);
        };
        bool back=sign<0;
        float drift=.019f*sinf(phase);
        if(row==2&&back&&sin(phase)<.316f)decal(.761f+drift,.048f,.178f,maize.dim(.711f));
        if(row==1)decal(.856f+drift,.049f,.173f,back?mix(ember,maize,.594f).dim(.753f):citron);
        if(row==0)decal(.884f+drift,back?.062f:.049f,back?.24f:.195f,back?mix(ember,maize,.159f):teal);
        if(row==0){
            decal(.706f+drift,.037f,.113f,back?mix(scarlet,ember,.47f):teal);
            if(!p.lod)decal(.533f,.022f,.086f,back?ember:citron);
        }
        if(p.lod||row==2)return;
        Mat shaft=back?(row?berry:scarlet):(row?ocean:marine);
        field(p,2,16,[&](float u,float v){
            float t=.14f+v*(sign<0&&row?.611f:.674f);
            float a=.50f+(u-.50f)*(.057f-.033f*v);
            return shape(a,t,sign)+Z*(sign*.0037f);
        },[&](float u,float v,V q){return shaft.dim(.621f+.437f*sin(PI*v));},sign>0);
        if(row)return;
        for(int j=0;j<13;j++)for(float s:{-1.f,1.f}){
            float u=.331f+j*.0421f+.0071f*sinf(11.357f*j+phase);
            V q=shape(.5f+s*.012f,u,sign),end=shape(.5f+s*.419f,u+.081f,sign);
            V n=unit(cross(shape(.527f,u,sign)-q,shape(.5f,u+.005f,sign)-q))*sign;
            V b=unit(cross(end-q,n));
            blade(p,q,end,n,b,.0046f,shaft.dim(.816f),.003f);
            if(j%3==0){
                V root=shape(.5f+s*.396f,u+.061f,sign);
                V edge=shape(.5f+s*.499f,u+.096f,sign);
                float t=.41f+.383f*sinf(phase+.471f*j);
                blade(p,root,lerp(root,edge,1.111f+t*.31f),n,b,.0051f,shaft.dim(.314f+t*.79f),.004f);
            }
        }
    }
};

void quill(Part& p,V base,V tip,float w,int row,int seed,bool small){
    Rng r(seed);
    V d=unit((tip-base).xy());
    float side=base.x>0?1.f:-1.f;
    V b=unit(cross(d,Z));
    float arc=side*(row==0?r(-.167f,-.021f):r(-.043f,.024f));
    float tilt=side*(row?.031f:.046f)*r(.771f,1.163f);
    if(small)tilt*=.712f;
    Vane feather{base,tip,b,w*r(.934f,1.061f),arc,tilt,r(0.f,tau),r(.746f,1.189f),row};
    feather.draw(p,1.f);feather.draw(p,-1.f);
}
void spar(Part& p,float s){
    Sweep wrist{{},Y};
    for(int i=0;i<=15;i++){
        float t=i/15.f;
        float x=.323f+6.27f*t;
        float w=.531f-.131f*t-.373f*smooth(.629f,1.f,t);
        float d=.314f-.134f*t-.158f*smooth(.521f,1.f,t);
        float z=arch(x)-.047f;
        wrist.guides.emplace_back(s*x,rail(x),z,w,d);
    }
    wrist.skin(p,[&](float u,float a){
        float underside=-s*sinf(a);
        Mat m=mix(azul,verdeazul,.236f+.54f*smooth(.178f,.96f,u));
        m=mix(m,selva,.52f*smooth(.273f,.628f,cosf(a)));
        float shadow=1.f-.29f*smooth(.263f,.018f,u)*smooth(-.65f,.48f,underside);
        return mix(m,mix(bronce,wine,.616f),smooth(.461f,.909f,underside)*smooth(.069f,.243f,u)).dim(shadow);
    },71,31,.004f);
    pelaje(p,wrist,.045f,.797f,29,23,.018f,3211,[&](float u,float a){
        float under=-s*sinf(a);
        if(under>.65f)return Mat(0,0);
        float power=.937f-.134f*u-.532f*smooth(.203f,.664f,under);
        return mix(hierba,tallo,smooth(.211f,.691f,u)).dim(power);
    });
}
// Each tip describes a separate flight feather. The widest slots are
// outboard, where twisting primaries flare apart against the sky.
const vector<V> tips={
    {.712,-1.202,.023},{1.091,-1.448,.03},{1.433,-1.59,.032},{1.814,-1.768,-.007},
    {2.142,-1.879,.014},{2.523,-1.992,.034},{2.887,-2.097,.009},
    {3.227,-2.139,.016},{3.58,-2.201,.034},{3.98,-2.24,.057},
    {4.367,-2.241,.039},{4.757,-2.226,.019},{5.154,-2.183,.05},
    {5.562,-2.091,-.036},{5.965,-1.999,.023},{6.368,-1.875,.027},
    {6.791,-1.671,.032},{7.216,-1.427,.019},{7.694,-1.11,.028},
    {8.078,-.742,.06},{8.42,-.303,.09},{8.648,.169,.13},{8.716,.648,.18}
};
void fan(Part& p,float side){
    for(int row=0;row<3;row++){
        int n=row==0?int(tips.size()):row==1?25:29;
        for(int j=0;j<n;j++){
            float t=float(j)/(n-1);
            float x=.76f+5.364f*t-.712f*sinf(t*PI);
            V a{x,rail(x)-.059f,.013f*sinf(31.31f*t)};
            V b=pathAt(tips,t);
            Rng r(1035+41*row+j+(side>0?147:0));
            b.y+=r.s(.098f);b.x+=r.s(.034f);b.z+=r.s(.053f);
            float width=.214f-.029f*t+.023f*sinf(PI*t);
            if(row==1){
                b=lerp(a,b,.584f+.076f*t+.024f*sinf(27.87f*t));
                width=.218f;
            }else if(row==2){
                b=lerp(a,b,.303f+.062f*t+.028f*sinf(27.73f*t));
                width=.179f;
            }
            a.x*=side;b.x*=side;
            quill(p,a,b,width,row,763+row*71+j+(side>0?241:0),false);
        }
    }
}
}
void pluma(Part& p,V q,V tip,float width,int row,int seed,bool small=false){
    Felina::quill(p,q,tip,width,row,seed,small);
}
void alas(Part& p,float s,bool small=false){
    U start=p.v.size();
    Felina::spar(p,s);
    Felina::fan(p,s);
    tag(p,start,small?27:26);
}
