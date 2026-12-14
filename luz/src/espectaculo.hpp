#pragma once
#include "cenote.hpp"
namespace Coliseo {
constexpr float giro=2.73618f;
const Pose plaza({322.f,749.f,201.7f},giro);
constexpr float primero=45.6f,paso=.879f,sector=5.016f,foso=36.84f,tarima=2.671f;
constexpr int nfilas=42;
const Mat piedra(0x554962,0,Stone),basalto(0x342e41,0,Stone),granito(0x867772,0,Stone),sombra(0x1b192a,0,Metal),
    hierro(0x372b43,.019f,Metal),bronce(0xbb7647,.012f,Gold),oro(0xffc746,.186f,Gold),
    fresa(0xf73383,.077f,Metal),negro(0x20112b,0,Enamel),lavanda(0xcb97ff,2.611f,Opal),lucero(0x99b9ff,3.18f,Opal);
const V violeta=rgb(0x9c66ff),tinta=rgb(0x6951aa),dulce=rgb(0xdf65ff),celeste=rgb(0x69ccff),limon=rgb(0xffd989);

// Bent neon strokes. Catmull–Rom interpolation maintains a continuous line from
// one letter into the next. Separate glass, coloured enamel and the bright core.
struct Firma {
    Part& p;float scale=1,weight=.043;
    V anchor,x=X,y=Z,normal=-Y;
    Mat color=Mat(0xff8cfc,4.67,Opal),trim=Mat(0x900e8b,.371,25);
    Firma(Part& p,V origin,float s,float r,V a=X,V b=Z):p(p),scale(s),weight(r),anchor(origin),x(a),y(b),normal(unit(cross(a,b))){}
    float advance(char c){
        switch(c){
            case 'S':return 1.236;case 'E':return 1.114;case 't':return .494;case 'p':return .756;
            case 'i':return .332;case 'l':return .435;case 'r':return .584;case 'c':return .619;
            case '!':return .386;case ' ':return .528;case 's':return .594;
            case 'e':return .63;case 'n':return .738;case 'u':return .771;
            case 'o':case 'a':return .724;default:return .64;
        }
    }
    V w(V v){return anchor+x*(v.x+.112f*v.y)*scale+y*(v.y*scale)+normal*(v.z*scale);}
    float width(string s){float sum=0;for(char c:s)sum+=advance(c);return sum*scale;}
    void letter(char c,float at,float high,bool end){
        auto pen=[&](std::initializer_list<V> data){
            vector<V> a(data);
            for(V& u:a)u=w({u.x+at,u.y+high,0});
            float r=weight*scale;
            int n=p.lod==0?9:p.lod==1?4:2;
            for(int i=1;i<a.size();i++){
                V b=a[i-1],c=a[i],x=i==1?2*b-c:a[i-2],y=i+1==a.size()?2*c-b:a[i+1];
                V u=b;
                for(int j=1;j<=n;j++){
                    float f=j/float(n);
                    V v=b+((c-x)+(x*2-b*5+c*4-y+(b*3-x-c*3+y)*f)*f)*(.5f*f);
                    if(dist(u,v)<.00004f)continue;
                    if(p.lod<2)p.rod(u-normal*r*1.29,v-normal*r*1.29,r*1.81f,trim,p.lod?5:8);
                    p.rod(u,v,r,color,p.lod?5:8);
                    if(!p.lod&&j==1)p.ball(u,r,color,6,4);
                    if(!p.lod)p.rod(u+normal*r*.93,v+normal*r*.93,r*.342f,Mat(0xffe1ff,5.32f,Opal),6);
                    u=v;
                }
            }
        };
        switch(c){
            case 'S':
                pen({{.938,.886},{1,1.068},{.838,1.197},{.51,1.166},{.212,.97},{.149,.706},{.387,.522},{.877,.41},{1.079,.267},{1.027,.086},{.748,-.047},{.391,-.058},{.104,.047},{.052,.238},{.14,.364},{.245,.327}});
                if(!end)pen({{.941,.029},{1.1,.136},{1.236,.27}});
                break;
            case 'E':
                pen({{.96,.907},{.972,1.087},{.771,1.214},{.459,1.153},{.267,.984},{.26,.721},{.524,.62},{.67,.701},{.451,.724},{.132,.541},{.021,.27},{.154,.039},{.417,-.039},{.878,.078},{1.114,.27}});break;
            case 'n':
                pen({{0,.27},{.132,.509},{.165,.612},{.155,.21},{.137,.027},{.233,.343},{.477,.611},{.609,.558},{.585,.261},{.615,.072},{.738,.27}});break;
            case 'r':
                pen({{0,.27},{.123,.533},{.122,.698},{.046,.624},{.211,.537},{.427,.566},{.406,.287},{.448,.107},{.584,.27}});break;
            case 'i':
                pen({{0,.27},{.147,.59},{.168,.513},{.148,.157},{.195,.058},{.332,.27}});pen({{.157,.848},{.161,.912}});break;
            case 's':
                pen({{0,.27},{.209,.606},{.299,.657},{.286,.481},{.459,.218},{.393,.041},{.182,.029},{.086,.119},{.182,.149},{.391,.084},{.594,.27}});break;
            case 'e':
                pen({{0,.27},{.281,.325},{.463,.518},{.361,.624},{.135,.522},{.071,.262},{.165,.064},{.37,.034},{.63,.27}});break;
            case 'u':
                pen({{0,.27},{.139,.576},{.145,.494},{.136,.224},{.177,.061},{.347,.053},{.552,.361},{.585,.582},{.527,.517},{.536,.186},{.617,.062},{.771,.27}});break;
            case 'p':
                pen({{0,.27},{.128,.544},{.164,.554},{.113,-.239},{.126,-.323},{.205,.339},{.352,.563},{.509,.587},{.613,.391},{.58,.154},{.389,.013},{.198,.075},{.284,.164},{.539,.089},{.756,.27}});break;
            case 'c':
                pen({{0,.27},{.205,.551},{.401,.591},{.453,.457},{.376,.447},{.407,.554},{.218,.584},{.074,.284},{.209,.041},{.406,.042},{.619,.27}});break;
            case 't':
                pen({{0,.27},{.214,.677},{.266,1.04},{.224,.938},{.174,.306},{.217,.081},{.337,.067},{.494,.27}});pen({{-.071,.724},{.526,.747}});break;
            case 'l':
                pen({{0,.27},{.262,.672},{.312,1.02},{.24,1.142},{.132,1.032},{.102,.498},{.135,.18},{.237,.064},{.435,.27}});break;
            case 'a':case 'o':
                pen({{0,.27},{.169,.535},{.392,.606},{.555,.443},{.535,.211},{.358,.022},{.164,.087},{.105,.338},{.256,.53},{.45,.55}});
                if(c=='a')pen({{.601,.602},{.567,.367},{.552,.17},{.602,.056},{.724,.27}});
                else if(!end)pen({{.28,.567},{.364,.463},{.533,.388},{.724,.27}});break;
            case '!':
                pen({{.16,.357},{.201,1.066}});pen({{.16,.079},{.16,.121}});break;
        }
    }
    void write(string message,float level=0){
        float start=-width(message)*.5f/scale;
        for(int j=0;j<message.size();j++){
            char c=message[j];
            letter(c,start,level,j+1==message.size()||message[j+1]==' ');
            start+=advance(c);
        }
    }
};
void sol(Part& p){
    V c{0,51.51f,43.61f};
    p.tube(c+Y*1.3f,c-Y*.66f,10.714,10.74,bronce,48);
    p.tube(c-Y*.68f,c-Y*.961f,10.07,9.848,Mat(0xe59023,.157f,Metal),48);
    for(int j=-6;j<=6;j++){
        float a=j*PI/12;
        V n{sin(a),0,cos(a)},u=cross(Y,n);
        V x=c+n*9.83f-u*2.83f,y=c+n*9.83f+u*2.83f,z=c+n*(j%2?15.77f:19.44f);
        V b=(x+y+z)/3-Y*1.37f;
        p.tri(x-Y*.737f,y-Y*.737f,b,oro);p.tri(y-Y*.737f,z-Y*.737f,b,bronce);p.tri(x-Y*.737f,b,z-Y*.737f,oro.dim(.79));
        p.quad(x-Y*.737f,z-Y*.737f,z+Y*.72f,x+Y*.72f,bronce);p.quad(y-Y*.737f,z-Y*.737f,z+Y*.72f,y+Y*.72f,bronce);
        p.tri(x+Y*.72f,y+Y*.72f,z+Y*.72f,bronce);
        V h=c+n*9.51f-Y*1.37f;
        p.tube(h+Y*.43f,h-Y*.141f,.651,.58,bronce);
        if(!p.lod){
            for(int s:{-1,1}){
                p.rod((s>0?x:y)-Y*.83f,z-Y*.83f,.087,bronce);
                bulbs(p,(s>0?x:y)-Y*.94f,z-Y*.94f,.477,.064,rgb(0xffcd66),3.881f);
            }
        }
    }
    p.ring(c-Y*1.15f,X*9.36f,Z*9.36f,.348,bronce,44);
    for(int j=0;j<66;j++){
        float t=j*PI/65;
        p.bulb(c-Y*1.43f+Z*(9.346f*sinf(t))+X*(9.346f*cosf(t)),.101f,rgb(0xffce68),6);
    }
    p.lamp(c+V{0,-9.43,7.62},limon*3.06,21.41,9.326);
}
void cortina(Part& p,int l){
    float a=14.879f,z=45.273f,y=47.236f;
    int folds=l?86:383;
    auto pt=[&](int i,float h){
        float t=i/float(folds);
        return V{-a+2*a*t,y+.47f*sinf2(19*t)+.114f*cosf2(41*t)+.096f*cosf(t*176+h*.013),h};
    };
    for(int i=0;i<folds;i++){
        float x=i/float(folds);
        p.quad(pt(i,0),pt(i+1,0),pt(i+1,z),pt(i,z),Mat(x<.046||x>.96?0x431234:0x21112c,.017f,52));
    }
    auto line=[&](vector<V> points,float thick=1.f){
        float next=.011f;
        for(int j=1;j<points.size();j++){
            V a=points[j-1],b=points[j];float d=dist(a,b);
            if(d<1e-5)continue;
            p.rod(a,b,.063f*thick,Mat(0xf66c35,.941f,53),6);
            while(next<d){
                V t=lerp(a,b,next/d)-Y*.06;
                if(!l)p.ball(t,.079f*thick,Mat(0xffad42,7.437f,53),8,4);
                p.bulb(t-Y*.068f,.104f*thick,rgb(0xff7733),11.16f);
                next+=.387f;
            }
            next-=d;
        }
    };
    auto at=[](float x,float z){return V{x,46.468f,z};};
    int n=l?33:108;
    for(int i=-1;i<2;i++){
        float delta=i*.76;
        vector<V> left,right;V base{0,46.468f,15.618f};
        for(int j=0;j<=n;j++){
            float a=PI*(j/float(n)-.5f),s=sinf(a),t=cosf(a);
            float w=12.861f-4.614f*expf(-sq((s-.053f)*4.148f))-1.72f*s;
            float d=(w+delta)*t;
            left.push_back(at(-d,base.z+(13.761f+delta)*s));right.push_back(at(d,base.z+(13.761f+delta)*s));
        }
        line(left);line(right);
        vector<V> ring;
        for(int j=0;j<=78;j++){
            float r=4.621f+delta*.765f;
            ring.push_back(at(r*cosf2(j/78.f),19.976f+r*sinf2(j/78.f)));
        }
        line(ring,.94f);
        float r=1.464f+.562*i;
        for(float s:{1.f,-1.f})line({at(s*r,24.287),at(s*r,46.121)},.817f);
    }
    line({at(-3.193,9.111),at(3.193,9.111),at(3.193,10.211),at(-3.193,10.211),at(-3.193,9.111)});
    for(int j=0;j<6;j++)p.rod(at((j-2.5f)*.448f,9.724f)-Y*.074f,at((j-2.5f)*.448f,46.537f)-Y*.074f,.026f,Mat(0xffaa7a,.533,53),5);
    for(int j=0;j<16;j++){
        float z=27.16f+(1-powf(.958,j))*39;
        line({at(-1.61f,z),at(1.61f,z)},.677f);
    }
    for(int j=-2;j<=2;j++)p.lamp(at(j*4,17.211f)-Y*3.212f,rgb(0xff5618)*1.331f,11.61f,4.27f);
}
} // namespace Coliseo
