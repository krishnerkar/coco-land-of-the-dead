#pragma once
#include "oficio.hpp"
// Rolling stock. Each shell and its glazing travel together. Curved bodywork
// is built from tangent profiles with rolled edges and punched window openings.
namespace Taller {
using Oficio::letras;
const Mat steel(0x33303b,0,Enamel),strip(0xa46e43,0,Gold),lacquer(0x512c34,0,Enamel),molding(0x342333,0,Enamel);
const Mat brass(0xc69256,.012,Gold),bronzed(0x8b5731,.018,Gold);
const V amber=rgb(0xffb15b),lamp=rgb(0xffd78f),turquoise=rgb(0x60deff);
const U trams[]={0xbc1333,0x208883,0xe29a33,0xea2b4b,0x267b72,0xab2853};
const U gondolas[]={0x9c1747,0xa92844,0x209688,0xb64729,0x2f5795,0xb87032};
void studs(Part& m,V a,V b,float gap,float r,Mat c){
    if(m.lod)return;
    int n=max(1,int(.5f+dist(a,b)/gap));
    for(int i=0;i<=n;i++)m.ball(lerp(a,b,float(i)/n),r,c,6,4);
}
// Rectangle perimeter with optional corner radius. Traversed counterclockwise in XY.
vector<V> outline(float x,float y,float r,int n){
    vector<V> out;
    for(int a=0;a<4;a++){
        V center{(a==0||a==3?1:-1)*(x-r),(a<=1?1:-1)*(y-r)};
        for(int j=0;j<=n;j++)out.push_back(center+polar((a+j/float(n))*PI*.5f,r));
    }
    return out;
}
struct Rim {float h,shrink;};
void shell(Part& p,V o,float x,float y,float radius,vector<Rim> edges,Mat mat,bool closed=false){
    int steps=p.lod>=2?1:p.lod==1?2:6;
    vector<V> old;
    for(int j=0;j<int(edges.size());j++){
        auto z=edges[j];float d=z.shrink;
        auto path=outline(x-d,y-d,max(.015f,radius-d),steps);
        for(auto& v:path)v+=o+Z*z.h;
        for(int i=0;i<int(path.size());i++){
            int k=(i+1)%path.size();
            if(j>0)p.quad(old[i],old[k],path[k],path[i],mat);
            if(closed&&(j==0||j==edges.size()-1)){
                V b=o+Z*z.h;
                if(j)p.tri(b,path[i],path[k],mat);else p.tri(b,path[k],path[i],mat);
            }
        }
        old.swap(path);
    }
}
// A punched, round-cornered window. The panel is solid along its edges but open
// behind the gasket. Wide rectangular bays and narrow doors share this topology.
void sash(Wall f,float u,float z,float w,float h,float ww,float hh,float r,Mat enamel,Mat trim,Mat glass,bool pane,float out=0){
    Part& m=f.m;int n=m.lod?2:5;
    auto points=outline(ww*.5,hh*.5,r,n);
    auto path=outline(w*.5,h*.5,.00001f,n);
    V o=f.at(u,z,out);
    auto at=[&](V a,float offset=0.f){return o+f.x*a.x+Z*a.y+f.front*offset;};
    if(pane||m.lod){
        if(pane&&m.lod)return;
        if(!pane)glass=Mat(0xffbb81,glass.em*4.76f,Glass);
        m.plane(o-f.front*.046f,f.x*ww,Z*hh,glass);
        if(pane)return;
    }
    auto outside=outline(ww*.5+.049,hh*.5+.049,r+.049,n);
    for(int i=0;i<int(points.size());i++){
        int k=(i+1)%points.size(); V a=points[i],b=points[k];
        V x=outside[i],y=outside[k];
        if(i%(n+1)==n){
            m.quad(at(x),at(path[i]),at(path[k]),at(y),enamel,f.front);
        }else m.tri(at(x),at(path[i]),at(y),enamel);
        m.quad(at(a,-.049),at(a,.029),at(b,.029),at(b,-.049),molding);
        m.quad(at(a,.028),at(x,.028),at(y,.028),at(b,.028),trim,f.front);
        if(!m.lod)m.quad(at(x),at(y),at(y,.029),at(x,.029),trim);
    }
    if(!m.lod){
        studs(m,f.at(u-w*.5+.031f,z-h*.44f,out+.006f),f.at(u-w*.5+.031f,z+h*.44f,out+.006f),.131f,.009f,enamel.dim(.61));
        f.box(u,z-hh*.5f-.057f,out+.059f,ww+.17,.034f,.159f,trim);
    }
}
void fanlight(Part& p,V o,float l,float w,float h,Mat panel){
    // Illuminated clerestory over the curved canopy.
    shell(p,o,l,w,.199f,{{.0,0},{h*.91f,.024f},{h,.09f}},panel,true);
    for(float s:{-1.f,1.f}){
        Wall f(p,o+Y*(w*s),X*(-s));
        int n=int(l*2.41f);
        for(int i=0;i<n;i++){
            float length=(l*2-.39f)/n;
            float u=length*(i+.5f-.5f*n);
            f.plane(u,h*.55f,.01f,length*.817f,h*.445f,Mat(i%3?0xffebc4:0xfbc49f,i%4?.72f:.46f,Glass));
            if(!p.lod)f.frame(u,h*.326f,.019f,length*.817f,h*.451f,.0f,bronzed,.023f);
        }
        f.box(0,h*.91f,.029f,l*2-.05f,.043f,.087,steel);
    }
}
void trolley(Part& p,int pick,bool pane=false){
    int l=p.lod;Rng g(1874+pick*53);
    Mat enamel(trams[pick],.124f,Enamel),cover(pick==3?0xbe354d:0x693644,.076,Enamel),edge(0xd6a163,.042,Gold);
    Mat black(0x231927,.015,Metal),lit(0x298a75,.15,Glass),accent=Mat(0xffda89,.24,Gold);
    bool open=pane||l==0;
    if(!pane){
        shell(p,{},3.77,1.265,.41,{{.458,.15},{.55,.0},{.86,0}},black,true);
        shell(p,{},3.985,1.342,.561,{{.574,.224},{.616,.128},{.752,.041},{.934,0},{1.77,0}},enamel,l>0);
        if(!l){
            shell(p,{},3.922f,1.304f,.54,{{.903f,0},{1.762f,0}},Mat(0x643026,.01,Wood));
            p.box({0,0,.862f},{7.522f,2.438f,.125f},wood);
            for(int dir:{-1,1}){
                p.box({0,dir*.96f,1.434f},{5.08f,.54f,.161f},Mat(0x164141,0,Enamel));
                p.box({0,dir*1.236f,1.78f},{5.08f,.118f,.66f},Mat(0x24463f,0,Enamel));
                p.rod({-3.12f,.47f*dir,2.639f},{3.12f,.47f*dir,2.639f},.0184f,brass);
                for(int j=-4;j<=4;j++){
                    V q{j*.679f,.47f*dir,2.633f};p.rod(q,q-Z*.11f,.013f,bronze);
                    p.ring(q-Z*.179f,Y*.081,Z*.08,.014f,brass,12);
                }
            }
            p.box({3.813f,0,1.763f},{.236f,1.687f,.229f},darkWood);
            p.rod({3.727f,-.372f,1.64f},{3.653f,-.372f,2.06f},.054f,brass);
            p.ring({3.653f,-.372f,2.06f},Y*.177,X*.173+Z*.035,.022f,steel);
        }
        shell(p,{},3.994,1.351,.57,{{1.656,0},{1.678,-.023},{1.707,-.021},{1.719,0}},edge);
        shell(p,{},4.016,1.373,.597,{{.743,.052},{.789,0},{.861,.002},{.892,.022}},steel);
        shell(p,{},4.031,1.388,.61,{{2.886,.046},{2.954,0},{3.069,.023},{3.264,.119},{3.383,.247},{3.429,.36}},cover,true);
        if(l<2){
            shell(p,{},4.04,1.399,.616,{{2.961,0},{3.015,0}},edge);
            shell(p,{},4.004,1.354,.565,{{1.047,0},{1.099,.002}},edge);
            fanlight(p,{-.087f,0,3.374f},2.966f,.77f,.346f,cover.dim(.413f));
            for(float side:{1.f,-1.f}){
                for(float x:{-2.673f,-1.824f,1.824f,2.673f}){
                    V a{x,side*.721f,.648f};
                    p.tube(a,a+Y*side*.255f,.39,.39,blackIron,16);
                    if(!l){p.tube(a+Y*side*.262f,a+Y*side*.282f,.238,.239,bronzed,16);
                        p.ring(a+Y*side*.29f,X*.211f,Z*.211f,.021f,railMetal);}
                }
                p.box({0,side*1.307f,.886f},{7.075f,.163f,.12f},steel);
                p.box({0,side*1.333f,1.622f},{6.816f,.042f,.026f},edge);
                if(!l){
                    V b{0,side*1.354f,1.334f};
                    p.box(b,{3.56f,.046f,.432f},enamel.dim(.742f));
                    letras(p,b+Y*side*.034f,-side*X,Z,"CENTRAL   27",2.61,.193f,accent,true,.028f,false,.078f);
                    for(float x:{-1.885f,1.885f})p.ball(b+X*x,{.077,.028,.077},edge,9,5);
                    studs(p,{-3.41f,side*1.347f,.977f},{3.41f,side*1.347f,.977f},.126f,.012f,strip);
                }
                V a{-.554f,.467f*side,3.694f},b{.324f,.453f*side,4.35f};
                p.rod(a,b,.038f,iron);
                p.rod({1.104f,.458f*side,3.689f},b,.039f,iron);
                p.ball(a,.093f,brass,9,5);
            }
            p.rod({.324,-.79,4.345},{.324,.79,4.345},.043f,steel);
        }
        if(!l){
            for(int i=0;i<8;i++){
                float x=(i-3.5f)*.823f;
                for(float y:{-.93f,.93f}){
                    p.box({x,y,1.357f},{.165f,.531f,.133f},darkWood);
                    p.rod({x+.299f,y,1.743f},{x+.299f,y,2.932f},.026f,brass);
                }
                p.box({x,0,2.89f},{.289f,1.71f,.048f},Mat(0xffda9d,1.64,Glass));
            }
            p.lamp({2.65,0,2.47},rgb(0x62b895)*1.37f,2.61f,1.16f);
            p.lamp({-.29,0,2.68},lamp*1.49f,3.23f,1.18f);
            p.lamp({-2.29,0,2.58},amber*1.92f,2.74f,1.31f);
        }
    }
    for(float s:{-1.f,1.f}){
        Wall front(p,{3.983f*s,0,0},s*Y);
        Wall side(p,{0,1.342f*s,0},-X*s);
        if(l<2){
            for(int j=0;j<7;j++){
                float w=6.848f/7,x=w*(j-3);
                bool door=j==0||j==6;
                sash(side,x,2.354f,w,1.192f,w-.199f,.873f,.122f,door?enamel.dim(.71):enamel,bronzed,Mat(0x82749d,g(.092,.17),Glass),pane);
                if(!pane&&!l){
                    side.box(x,2.616f,.031f,w-.16f,.042f,.052f,molding);
                    if(door){
                        side.box(x,1.47f,.081f,.037f,1.52f,.078f,steel);
                        side.box(x,2.233f,.081f,.041f,1.06f,.063f,black);
                        side.box(x,.662f,.116f,.903f,.098f,.219f,brass);
                        side.box(x,1.384f,.072f,.756,.359,.081,enamel);
                    }
                }
            }
            sash(front,0,2.354f,1.566f,1.192f,1.33f,.673f,.124f,enamel,black,lit,pane);
            if(!pane){
                if(!l)front.box(0,2.35f,.04f,.03f,.711f,.05f,strip);
                for(int d:{-1,1}){
                    V corner{3.421f*s,.78f*d,0};
                    auto at=[&](float a,float z){return corner+V{s*cosf(a)*.563f,d*sinf(a)*.563f,z};};
                    int n=l?2:6;
                    for(int j=0;j<n;j++){
                        float a=PI*.5f*j/n,b=PI*.5f*(j+1)/n;
                        p.quad(at(a,1.74),at(b,1.74),at(b,2.97),at(a,2.97),enamel);
                        if(!l)p.rod(at(a,2.879),at(b,2.879),.018,strip,6);
                    }
                    V q=front.at(.728f*d,1.345f,.016);
                    p.tube(q,q+front.front*.096f,.072,.062,brass,10);
                    p.ball(q+front.front*.108f,.051f,Mat(s>0?0xffad71:0xff1028,1.4f,Glass),9,6);
                    p.bulb(q+front.front*.111f,.064f,s>0?amber:rgb(0xff0021),1.68f);
                }
                front.box(0,3.049f,.051,1.297f,.254f,.117f,black);
                if(!l)letras(p,front.at(0,3.046f,.125f),front.x,Z,"PLAZA",.944,.167,Mat(0xffcd85,1.56f,Glass),false,0,false,.116f);
                front.box(0,1.318f,.019,1.982,.043,.041,strip);
                front.box(0,.769,.062,1.465,.21,.173,black);
            }
        }else if(!pane){
            p.box(Z*2.309f,{7.896f,2.643f,1.205f},Mat(s>0?0xffcb93:0xffba7f,1.17f,Glass),0,s>0?3:12);
            for(int j=0;j<=6;j++)p.box({(j-3)*1.158f,s*1.338f,2.36f},{.133f,.136f,1.273f},enamel);
        }
        if(!pane){
            V o=front.at(0,1.35,.058);
            V beam=s>0?lamp:rgb(0xfc2842);
            if(!l){
                p.tube(o-X*.081f*s,o+X*.136f*s,.226,.228,black,24);
                p.ring(o+X*.148f*s,Y*.191f,Z*.191f,.032,brass,26);
                p.ball(o+X*.149f*s,{.073,.173,.173},Mat(beam,s>0?3.97f:1.27f,Opal),16,7);
            }
            p.bulb(o+X*.232f*s,.21,beam,s>0?9.51f:2.87f,1);
            if(s>0){
                p.lamp(o+X*1.33f,rgb(0xffbe75)*1.53f,7.4f,1.33f);
                p.lamp(o+X*3.67f,rgb(0xffd48a)*2.14f,6.74f,1.83f);
            }
            V flood=rgb(pick%3==0?0xff8f67:0xffd899);
            for(int j=0;j<7;j++)p.bulb(side.at((j-3)*.974f,2.372,.03),.186f,flood,l==0?.037f:l==1?1.93f:6.41f);
        }
    }
}
} // namespace Taller
