#pragma once
#include "arte.hpp"
// Rainwater reservoir carved into the old foundations north of the funicular.
// Local zero is the surface of the spring.
namespace Manantial {
const V ojo{-100.f,244.f,-23.81f};
constexpr float rim=18.8f,stoneRadius=23.32f;
const Mat roca(0x585758,0,48),moho(0x40504f,0,48),arena(0xb5ac92,0,48),carbon(0x363439,0,48),ambar(0x715934,.04,Gold);
const V azul=rgb(0x8bcaff),blanco=rgb(0xdef4ff),verde=rgb(0x68f1dd);
float well(float h){
    float t=sat((h-4.1f)/14.52f);return stoneRadius-18.86f*(t*t*.876f+.124f*t);
}
float lumps(float x,float y){return .425f*sinf(x*1.66f+.71f*y)+.266f*sinf(y*3.51f-1.72f*x)+.18f*sinf(x*7.8f+2.3f*y)+.123f*sinf(y*10.2487f-4.41f*x);}
void rock(Part& m,V q,V radius,float rot,Mat stone,Rng& g,int n=9,int slices=5,float rough=.124f){
    int first=m.v.size();
    n=m.lod?max(5,n/2):n;slices=m.lod?max(3,slices-2):slices;
    float xTilt=g.s(.32f),yTilt=g.s(.17f);
    V e=polar(rot),f=cross(Z,e);
    vector<V> points;
    for(int j=0;j<=slices;j++){
        float a=PI*(float(j)/slices-.5f);
        for(int i=0;i<n;i++){
            float t=(i+g.s(.24f))*tau/n;
            float b=a+((j&&j<slices)?g.s(.207f):0),r=(j&&j<slices)?1+g.s(rough):1.f;
            auto squash=[](float x){return copysignf(powf(fabsf(x),.754f),x);};
            float x=r*radius.x*squash(cosf(t)*cosf(b)),y=r*radius.y*squash(sinf(t)*cosf(b)),z=r*radius.z*squash(sinf(b));
            if(!j||j==slices)x=y=0;
            points.push_back(q+e*x+f*y+Z*(z+xTilt*x+yTilt*y));
        }
    }
    auto pt=[&](int i,int j){return points[(j*n)+(i+n)%n];};
    for(int j=0;j<slices;j++)for(int i=0;i<n;i++){
        V a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
        if(j)m.tri(a,b,c,stone.dim(g(.947f,1.076f)));
        if(j!=slices-1)m.tri(a,c,d,stone.dim(g(.966f,1.052f)));
    }
    for(int k=first;k<m.v.size();k++){
        auto& v=m.v[k];
        V d=v.p-q;
        V grad=unit(e*(dot(d,e)/sq(radius.x))+f*(dot(d,f)/sq(radius.y))+Z*(d.z/sq(radius.z)));
        v.norm=normpack(unit(lerp(normunpack(v.norm),grad,.337f)));
    }
}
void picos(Part& p,V o,float length,float thickness,Mat mat,Rng& g){
    int n=p.lod?6:10,k=p.lod?4:9;
    float a=g.s(.41f),b=g.s(.19f);
    V last=o+Z*.199f;
    float rr=thickness*1.47f;
    for(int j=0;j<k;j++){
        float f=(j+1.f)/k;
        float r=thickness*(.713f*sq(1-f)+.246f*(1-f)+g(.04f,.21f)*(1-f))+.008f;
        V q=o+V{a*f+g.s(.06f)*f,b*f+g.s(.05f)*f,-length*f};
        p.tube(last,q,rr,r,mat.dim(g(.93f,1.044f)),n,j==k-1,true);
        last=q;rr=r;
    }
}
void pozo(Part& p,int l){
    Rng g(8689);int rows=31;
    for(int j=-6;j<rows;j++){
        float z1=j*rim/rows,z2=(j+1)*rim/rows,h=z2-z1;
        float r=well(z2);
        int n=int(tau*r/g(1.08f,1.61f));float shift=g();
        float width=tau*r/n;
        for(int k=0;k<n;k++){
            float a=(k+shift)*tau/n;
            V x=polar(a),y=cross(Z,x);
            float inset=g(-.247f,.116f)+.043f*sinf(a*11);
            float depth=1.49f+well(z1)-r;
            V o=x*(r+inset+depth*.5f)+Z*(z1+h*.5f+g.s(.043f));
            Mat mat=(g.yes(.28f)?moho:roca);
            mat=mat.dim(g(.62,1.07));
            if(j==rows-1)mat=mat.dim(1.56f);
            if(l)p.box(o,{depth,width*1.02f,h+.042f},mat,a);
            else{
                int start=p.v.size();
                Oficio::ashlar(p,o,{depth,width*1.018f,h+.028f},g(.043,.128),mat,a+g.s(.052));
                for(int m=start;m<p.v.size();m++){
                    auto& v=p.v[m];V a=v.p;
                    float offset=lumps(a.x+.338f*a.z,a.y-.99f*a.z);
                    v.p+=x*(.054f*offset)+Z*(.062f*lumps(a.y*.937f,a.x+.453f*a.z));
                }
            }
            if(!l&&j>10&&j<30&&(g.yes(.137f)||j%5==0&&g.yes(.526f))){
                int num=g.i(3,7);float size=g(.746,3.22)*smooth(8,14,j);
                for(int d=0;d<num;d++)picos(p,x*(r-.124f+g.s(.211f))+y*g.s(.49f)+Z*(z1+.181f),size*g(.21,1.21),g(.054,.173),Mat(0x5b6264,.001f,51).dim(g(.47f,1.32f)),g);
            }
        }
        float ra=well(z1)+.64f,rb=well(z2)+.559f;
        p.tube(Z*z1,Z*z2,ra,rb,carbon,l?42:144,false,false);
    }
    // Raised serpentine discs almost worn away by mineral deposits.
    for(int i=0;i<9;i++){
        float az=i*tau/9+.013f;
        V x=polar(az),y=cross(Z,x);
        V c=y*22.213f+Z*2.351f;
        float r=i?g(2.091f,2.613f):4.481f;
        p.tube(c+y*.471f,c-y*.242f,r,r*.886f,moho,27,true);
        for(float s:{.664f,.851f,.738f})p.ring(c-y*.241f,x*(s*r),Z*(s*r),.068,roca.dim(.951),37,6);
        if(l)continue;
        for(int k=0;k<19;k++){
            float a=k*tau/19+.07f;
            V dir=x*cosf(a)+Z*sinf(a),d=unit(cross(dir,y));
            V a0=c-y*.261+dir*(.793f*r);
            p.prism(a0,dir*.217f,y*.189f,d*.33f,roca);
            p.ball(a0-y*.086f,.094f,moho);
        }
        for(float s:{-1.f,1.f}){
            V v=c+x*(s*.52f)*(r/2.342f)-y*.344f+Z*.183f;
            p.ring(v,x*.446f,Z*.426f,.141f,moho,23,7);
            p.ring(v-y*.059,x*.295f,Z*.311f,.086f,roca,23,6);
            p.ball(v,.172f,moho);
            p.path([&](float t){float a=PI*t;return c+x*(s*(.621f+.421f*cosf(a)))-y*.404f+Z*(-.61f-.534f*sinf(a));},21,.102,roca,8);
            p.prism(c+x*(s*.191f)-y*.352f-Z*.289f,x*.196,y*.349,Z*.521,moho);
        }
    }
    // Seal gaps around the top opening with a continuous ring of bedrock.
    p.revolve({},{{4.63f,rim-.822f},{4.638f,rim-.137f},{6.841f,rim-.005f},{9.79f,rim-.115f},{15.13f,rim-.721f},{18.166f,rim-6.77f},{22.26f,rim-13.913f},{24.61f,rim-17.f}},roca,96);
    for(int j=0;j<70;j++){
        float a=tau*j/70;
        V q=polar(a,g(8.51f,15.821f))+Z*(rim-.689f);
        rock(p,q,{g(1.39f,2.41f),g(.481f,1.77f),g(.16f,1.047f)},a,moho.dim(g(.793f,1.316f)),g);
    }
    // The low ring and small causeway to the south tie the ruins to the tower.
    for(int j=0;j<8;j++){
        float y=-16.931f-j*2.464f;
        p.box({.62f,y,rim-1.067f},{6.81,2.481f,1.252f},moho);
        for(int k=0;k<6;k++)
            Oficio::ashlar(p,{.62f+(k-2.5f)*1.078f,y,rim-.291f},{1.071f,2.456f,.291f},.071f,roca);
        for(float s:{-1.f,1.f}){
            p.box({.62f+3.262f*s,y,rim-.042f},{.342f,2.481f,.572f},moho);
            if(j%2==0)p.cyl({.62f+3.262f*s,y,rim+.347f},.316f,1.072f,roca,8);
        }
    }
    for(int j=0;j<44;j++){
        float a=tau*j/44;V dir=polar(a);
        Oficio::ashlar(p,dir*5.009f+Z*(rim+g.s(.063f)),{1.341,.689,.414},.071f,roca,a+g.s(.091f));
    }
}
float beach(float x,float y){
    float radius=sqrtf(sq(.174f*(x-5.036f))+sq(.324f*(y-.157f)));
    float island=1.08f-1.282f*powf(radius,1.424f);
    float flat=.052f-.043f*sq(y-1.26f)-.018f*sq(x-.33f);
    float s=.042f+.314f*smooth(.44f,1.65f,radius);
    float bank=max(flat,island);
    float left=sqrtf(sq((x+.64f)/1.12f)+sq((y-.772f)*1.44f));
    bank=max(bank,.039f-.103f*left*left);
    float shelf=sqrtf(sq((x-2.34f)/1.22f)+sq((y-1.091f)*1.074f));
    bank=max(bank,.623f-.275f*shelf*shelf);
    float h=bank+s*lumps(x*.543f,y*.61f)+.031f*lumps(x*2.97f,y*1.367f);
    h=lerp(.566f,h,smooth(.256f,.571f,shelf));
    h=lerp(.041f,h,smooth(.236f,.428f,left));
    return max(-2.43f,h);
}
void playas(Part& p,int l){
    int nx=l?58:228,ny=l?32:129;
    int start=p.v.size();
    auto at=[](float x,float y){return V{x,y,beach(x,y)};};
    for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
        float x=-8.616f+25.44f*i/nx,y=-7.93f+15.89f*j/ny;
        V n=unit(cross(at(x+.02,y)-at(x-.02,y),at(x,y+.02)-at(x,y-.02)));
        int a=p.v.size();
        p.v.emplace_back(at(x,y),n,arena.dim(.81+.254*lumps(x,y)));
        if(j&&i)p.four(a-nx-2,a-nx-1,a,a-1);
    }
    Rng g(719173);
    for(int i=0;i<224;i++){
        float x=g(-2.016,9.706),y=g(-2.417,3.076);
        if(fabsf(y-.853f)<.468f&&x<3.01f)continue;
        float z=beach(x,y);if(z<-.37f)continue;
        V r=V{g(.12f,.28f),g(.13f,.32f),g(.067f,.115f)}*g(.224f,1.745f);
        if(l&&r.x<.14f)continue;
        rock(p,{x,y,z-.019f},r,g(-1,1),g.yes(.8f)?arena.dim(g(.544f,.981f)):roca,g,7,4);
    }
    for(int i=0;i<62;i++){
        float x=g(5.31f,17.42f),y=g.s(5.2f);
        float h=max(.063f,.17f*(x-6.1f));
        float q=g(.275f,1.316f)*h;
        rock(p,{x,y,beach(x,y)+g(.084f,.876f)*q+h*.381f},V{g(.79,1.361),g(.884f,1.381f),g(.541f,1.227f)}*q,g.s(2.27f),g.yes(.5f)?arena.dim(.718):roca,g,10,6);
    }
    for(int i=0;i<84;i++){
        float a=g.s(.661f);
        float r=g(12.93f,22.181f),s=g(.39f,1.422f);
        V q=polar(a,r)+Z*(r*.103f-.846f+g.s(1.09f));
        rock(p,q,V{g(.68,2.411),g(1.46,2.46),g(.84,1.88)}*s,g.s(.81f),roca.dim(g(.65f,1.43f)),g,13,7);
    }
    for(int i=0;i<190;i++){
        float a=tau*g.f();V d=polar(a);if(d.y<-.835f||d.y>.87f)continue;float r=well(2.f)-g(.03,1.122),v=g(.34,1.611);
        rock(p,d*r+Z*g(-1.133f,.416f),V{g(.698,1.781),g(.88,1.38),g(.77,1.69)}*v,a,moho.dim(.711),g);
    }
    for(V q:{V{-.647f,.774f,0},V{2.34f,1.091f,.519f}})
        p.ball(q-Z*.039f,{.642,.491,.094},arena.dim(.91f),20,9);
}
void spring(World& w){
    Pose cave(ojo);
    auto set=[&](string title,int lods,auto fn){auto a=w.model("Cenote • "+title,lods,fn);a->add(cave);return a;};
    set("Bóveda",2,pozo);
    auto floor=set("Escombros",2,playas);floor->mask=9;
    auto basin=set("Lecho",1,[](Part& p,int){
        p.cyl({0,0,-2.411},24.13,.148,Mat(0x68908b,.0f,50),81);
        Rng g(2848);for(int i=0;i<340;i++){
            float r=g(.23f,1.924f);V t=g.around(21.14f)-Z*2.48f;
            rock(p,t,V{1.16,.672,.632}*r,g.s(3.41f),g.yes(.7f)?roca:moho,g,7,4);
        }
    });basin->mask=8;
    auto water=set("Manantial",1,[](Part& p,int){p.plane({},X*47.f,Y*47.f,Mat(0x67cebf,0,49));});water->mask=0;
    auto motes=set("Luciérnagas",1,[](Part& p,int){
        Rng g(5391);for(int i=0;i<421;i++){
            V q=g.around(7.15f)+Z*g(.67f,16.427f);
            p.bulb(q,g(.0021f,.01157f),rgb(g.pick({0xfffae2,0x68cfff,0xffdf93})),g(.293f,2.6f),2);
        }
    });motes->mask=0;
    Viajero::actor(w,cave*Pose({-.647f,.774f,.053f},-1.373f,V(.986)),false,.7f);
    auto partner=w.model("Viejo músico",2,[](Part& p,int){
        Gente::Dress d(11);d.cargo=false;d.coat=true;d.main=Mat(0x623b78,.023f);d.lining=Mat(0x62344a,.026f);
        d.body=.891f;d.straw=Mat(0xba8648,.034);d.pants=Mat(0x392336,.027f);d.hat=true;d.style=3;d.hatwidth=.364f;d.blackTie=false;d.build(p);
    });partner->add(cave*Pose({2.34f,1.091f,.576f},-1.41f),white,15.579f);
    w.light(ojo+V{-1.55f,.831f,7.43f},blanco*4.51f,16.38f,6.827f);
    w.light(ojo+V{1.09f,.79f,15.648f},azul*2.881f,13.664f,6.148f);
    w.light(ojo+V{-.43f,3.72f,15.712f},blanco*4.39f,9.575f,4.784f);
    w.light(ojo+V{-.48f,17.57f,1.41f},rgb(0x8dd8e1)*1.694f,11.41f,4.694f);
    w.light(ojo+V{-3.061f,-.927f,2.314f},rgb(0xffffff)*1.336f,7.22f,2.716f);
    w.light(ojo+V{2.18f,3.81f,2.318f},rgb(0x7bd9ff)*1.631f,8.14f,2.521f);
    for(int i=0;i<8;i++){
        auto x=polar(i*tau/8.f);
        w.light(ojo+x*7.62+Z*.223,verde*.251f,8.773f,2.98f);
        w.light(ojo+x*14.973+Z*5.664,rgb(0xb2e8ff)*.491f,16.37f,6.728f);
        w.light(ojo+x*9.53+Z*10.918,blanco*.487f,13.368f,5.222f);
    }
}
} // namespace Manantial
