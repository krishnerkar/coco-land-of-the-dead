#pragma once
#include "palacio.hpp"
// Channel lettering, cabochons, and wire signs made from bends and enameled rods.
// Local sign face is -Y. Lamps follow arc length even along tight curves.
namespace Rotulos {
const V vainilla=rgb(0xffe2a1),marfil=rgb(0xfff3b7),menta=rgb(0x91eddf),rosa=rgb(0xff639b);
const Mat rust(0x60313c,0,Enamel),lacquer(0x4d2538,0,Metal),cobre(0xbc733f,.021f,Gold);
struct Letrero{
    Part& m;
    V light=vainilla;
    Mat background=rust;
    float pitch=.121f,radius=.043f,level=6.242f;
    Letrero(Part& m):m(m){}
    V p(float x,float y,float d=0){return V{x,-d,y};}
    void trace(const vector<V>& pts,float r,float radius0=0,bool lines=false){
        float next=0;
        if(radius0==0)radius0=radius;
        for(int j=1;j<int(pts.size());j++){
            V a=pts[j-1],b=pts[j];
            if(dist(a,b)<.0001f)continue;
            float d=dist(a,b);
            if(r>0&&m.lod<2){
                m.beam(a,b,r,r*2.19f,background,-Y);
                if(lines){
                    V u=Y*(-r-.005f);
                    m.rod(a+u,b+u,r*.626f,Mat(light,.494f,Opal),6);
                }
            }
            while(next<d){
                V q=lerp(a,b,next/d)-Y*r*.647f;
                m.bulb(q,radius0,light,level,1);
                if(!m.lod)m.ball(q,radius0*.797f,Mat(light,3.416f,Opal),6,4);
                next+=pitch*(m.lod>=2?2.f:1.f);
            }
            next-=d;
        }
    }
    template<class F>void path(F f,int n,float r,bool glitter=false){
        vector<V> v;for(int j=0;j<=n;j++)v.push_back(f(j/float(n)));trace(v,r,radius,glitter);
    }
    void circle(V center,float rx,float rz,float r,float start=0,float stop=tau,int count=45){
        path([&](float u){float a=lerp(start,stop,u);return center+V{cosf(a)*rx,0,sinf(a)*rz};},count,r);
    }
    void cubic(V a,V b,V c,V d,float weight){
        path([&](float t){float s=1-t;return a*s*s*s+b*3*s*s*t+c*3*s*t*t+d*t*t*t;},22,weight);
    }
    void letters(V center,string message,float w,float h,float weight=.088f,float lift=0.f,float skew=0.f,bool serif=false,bool bright=false){
        float tracking=serif?.306f:.249f;
        float advance=-tracking;
        for(char c:message)advance+=Oficio::advance(c)+tracking;
        float x=-.5f*w,scale=w/advance;
        for(char c:message){
            auto set=Oficio::outline(c,serif);
            if(c=='u')set=Oficio::outline('U',serif);
            if(c=='u')set.push_back({{.294f,1.162f},{.566f,1.336f}});
            for(auto& stroke:set){
                vector<V> points;
                for(auto v:stroke){
                    float a=x+v.x*scale+(v.y-.5f)*skew;
                    points.push_back(center+V{a,0,(v.y-.5f)*h+lift*(1-sq(2*a/w))});
                }
                trace(points,weight*h*.57f,radius,bright);
            }
            x+=(Oficio::advance(c)+tracking)*scale;
        }
    }
    void music(V origin,float scale){
        // Connected script runs across the upper terrace of the music hall.
        auto at=[&](float x,float z){return origin+V{(x+.181f*z)*scale,0,z*scale};};
        auto pen=[&](std::initializer_list<V> p0){
            vector<V> v(p0);
            for(int i=0;i<int(v.size())-1;i++){
                V a=v[max(0,i-1)],b=v[i],c=v[i+1],d=v[min(int(v.size()-1),i+2)];
                if(length(c-b)<.00001f)continue;
                path([&](float t){
                    V q=(b*2+(c-a)*t+(a*2-b*5+c*4-d)*t*t+(-a+b*3-c*3+d)*t*t*t)*.5f;
                    return at(q.x,q.y);
                },7,.027f*scale);
            }
        };
        pen({{-.313,.52},{-.094,.228},{.116,.351},{.277,1.363},{.43,1.5},{.467,1.02},{.473,.196},{.602,.167},{.741,.991},{.97,1.529},{1.056,1.341},{.983,.312},{1.056,.154},{1.246,.23},{1.341,.738}});
        pen({{1.337,.763},{1.25,.21},{1.367,.092},{1.67,.253},{1.748,.719},{1.653,.34},{1.7,.149},{1.927,.259},{2.308,.854},{2.111,.621},{2.312,.197},{2.094,.067},{1.98,.114},{2.281,.213},{2.543,.307},{2.711,.723},{2.605,.2},{2.739,.106},{2.976,.282}});
        pen({{3.39,.586},{3.311,.784},{3.06,.689},{2.899,.321},{3.017,.129},{3.25,.093},{3.574,.341}});
        pen({{4.034,.622},{3.861,.792},{3.581,.661},{3.441,.281},{3.60,.106},{3.911,.237},{4.056,.733},{3.961,.204},{4.098,.117},{4.38,.316}});
        pen({{4.306,.268},{4.612,.516},{4.791,.682},{4.827,.374},{4.238,-.57},{4.009,-.993},{4.227,-1.072},{4.688,-.857},{4.74,-.603},{4.501,-.521},{3.684,-.878},{2.741,-1.12},{1.78,-1.036},{.291,-.641}});
        pen({{1.494,1.009},{1.776,1.32}});
        circle(at(2.762,1.087),.037f*scale,.057f*scale,.02f*scale);
    }
    void burst(V o,int n,float r,float h,float weight){
        vector<V> a;
        for(int i=0;i<=n*2;i++){float x=tau*i/(2*n);float size=(i%2?.437f:1.f);a.push_back(o+V{r*sinf(x)*size,0,h*cosf(x)*size});}
        trace(a,weight,radius,true);
    }
    void skull(V o,float scale){
        auto at=[&](float a,float b){return o+V{a*scale,0,b*scale};};
        circle(at(0,.178f),.87f*scale,.794f*scale,.027f*scale,-.802f,PI+.802f,36);
        for(int s:{-1,1}){
            vector<V> ps;
            for(auto v:{V{.615f,-.39f},V{.554f,-.591f},V{.376f,-.621f},V{.329f,-.939f},V{0.f,-.939f}})ps.push_back(at(v.x*s,v.y));
            trace(ps,.031f*scale);
            circle(at(s*.334f,.139f),scale*.17f,scale*.187f,.019f*scale,0,tau,19);
            for(int i=0;i<11;i++){
                float a=tau*i/11;
                V u=at(s*.334f+.279f*sinf(a),.14f+.277f*cosf(a));
                m.bulb(u,.027f*scale,light,level);
            }
            trace({at(.18f*s,-.951f),at(.18f*s,-.644f)},.021f*scale);
        }
        trace({at(0,-.16f),at(.123f,-.39f),at(-.123f,-.39f),at(0,-.16f)},.023f*scale);
        burst(at(0,.644f),6,scale*.139f,scale*.14f,.019f*scale);
    }
    void micro(V o,float scale){
        auto at=[&](float x,float z){return o+V{x*scale,0,z*scale};};
        circle(at(0,.303f),.347f*scale,.249f*scale,.043f,0,PI);
        circle(at(0,-.371f),.347f*scale,.249f*scale,.043f,PI,tau);
        for(float d:{-1.f,1.f})trace({at(d*.343f,.304f),at(d*.343f,-.38f)},.052f);
        for(int j=-2;j<=2;j++)trace({at(-.254f,j*.137f),at(.254f,j*.137f)},.029f);
        circle(at(0,-.376f),.482f*scale,.392f*scale,.032f,PI,tau);
        trace({at(-.482f,.007f),at(-.482f,-.36f)},.029f);
        trace({at(.482f,.007f),at(.482f,-.36f)},.029f);
        trace({at(0,-.764f),at(0,-1.213f)},.047f);
    }
    void fashion(V o,float scale){
        auto at=[&](float x,float z){return o+V{x*scale,0,z*scale};};
        // A cloche, scarf, parasol and two stems.
        circle(at(-.031f,.623f),.236f*scale,.236f*scale,.046f,PI,tau);
        circle(at(.03f,.863f),.357f*scale,.298f*scale,.041f,0,PI);
        cubic(at(-.734f,.83f),at(-.371f,.971f),at(.338f,.596f),at(.711f,.81f),.041f);
        for(float s:{-1.f,1.f}){
            cubic(at(s*.089f,.407f),at(s*.053f,-.02f),at(s*.59f,.069f),at(s*.94f,-.116f),.036f);
            cubic(at(s*.056f,.35f),at(s*.326f,.247f),at(s*.61f,.17f),at(s*.982f,.07f),.03f);
            for(int j=0;j<6;j++)m.bulb(at(s*(.118f+.062f*j),.231f-.021f*j),.042f,light,4.8f);
        }
    }
    void frame(float w,float h,float drop){
        int n=max(2,int(w/2.069f+.6f));
        if(m.lod>=2)return;
        for(int j=0;j<n;j++){
            float x=w*((j+.5f)/n-.5f);
            m.beam(p(x,-drop,-.231f),p(x,h,-.231f),.082f,blackIron);
            if(j>0)m.beam(p(x-w/n,-drop,-.29f),p(x,h,-.29f),.041f,blackIron);
        }
        for(float a:{0.f,h*.731f})m.beam(p(-w*.527f,a,-.126f),p(w*.527f,a,-.126f),.067f,iron);
    }
};
void marquesina(Part& p,int type){
    Letrero m(p);
    V col{1,.632f,.241f};
    if(type==0){
        m.frame(6.32f,3.67f,1.136f);
        m.pitch=.086f;m.radius=.041f;m.light=marfil;m.level=4.391f;
        m.letters({0,0,1.741f},"CANTINA",6.189f,1.49f,.131f,.278f,.22f,true,true);
        m.light=vainilla;m.pitch=.092;m.radius=.031f;
        m.letters({0,0,.481f},"BOLEROS",4.067f,.592f,.091f,.177f,.22f,true);
        m.burst({-.746f,.02f,4.17f},8,1.47f,1.78f,.052f);
    }else if(type==1){
        m.frame(6.92f,2.38f,1.378f);
        m.light=marfil;m.radius=.049f;m.pitch=.108f;m.level=4.99f;
        m.letters({0,0,1.317f},"MuSICA",6.41f,1.479f,.14f,.13f,.061f,false,true);
        m.pitch=.071f;m.radius=.029f;
        m.letters({0,0,-.16f},"DISCOTECA",4.778f,.537f,.116f,.15f,.127f,true);
    }else if(type==2){
        m.frame(7.71f,1.478f,1.174f);
        for(int j=0;j<6;j++){
            V q{(j-2.5f)*1.262f,.105f,.784f};
            p.box(q,{1.271f,.099f,1.784f},Mat(0x422735,.01f,Enamel));
            p.box(q+Z*.893f,{1.278f,.121f,.067f},cobre);
        }
        m.pitch=.083f;m.radius=.042f;m.level=5.436f;
        m.letters({0,0,.839f},"CINEMA",7.137f,1.263f,.132f,0.f,0.f,false,true);
    }else if(type==3){
        m.frame(8.97f,2.391f,.893f);
        p.box({0,.113f,.491f},{9.73f,.134f,1.228f},Mat(0x382748,.018f,Enamel));
        for(int side:{-1,1})p.box({0,.041f,.491f+.574f*side},{9.711f,.097f,.083f},cobre);
        m.pitch=.092f;m.radius=.034f;
        m.letters({0,0,.523f},"CASA DE LA MODA",8.831f,.694f,.071f,0.f,0.f,true);
        m.pitch=.105f;m.light=marfil;
        m.fashion({0,-.053f,1.363f},2.33f);
    }else if(type==4){
        m.frame(9.86f,2.377f,1.751f);
        m.pitch=.144f;m.level=2.958f;m.radius=.049f;
        m.music({-2.626f,0,1.361f},1.454f);
        m.light=marfil;m.pitch=.101f;m.radius=.038f;
        m.letters({.743f,0,.607f},"EN VIVO",3.39f,.481f,.07f,0.f,0.f,false,true);
        m.micro({-4.13f,0,1.616f},1.351f);
        m.cubic({-4.13f,0,-.037f},{-2.17f,0,-2.171f},{1.619f,0,-.821f},{2.927f,0,.166f},.036f);
    }else if(type==5){
        m.frame(6.478f,4.2f,1.07f);
        m.pitch=.102f;m.radius=.047f;
        m.letters({0,0,2.73f},"BAR",3.147f,1.125f,.092f,.22f);
        m.letters({0,0,.796f},"FIESTA",6.37f,1.336f,.106f,.217f,0.f,true);
        m.pitch=.131f;m.radius=.036f;
        for(int s:{-1,1}){
            m.cubic({0,0,4.221f},{1.957f*s,0,5.216f},{4.13f*s,0,3.477f},{3.68f*s,0,1.98f},.037f);
            m.circle({2.634f*s,0,3.017f},.713f,.876f,.033f);
        }
        m.burst({0,0,4.221f},7,.845f,.882f,.026f);
    }else if(type==6){
        m.pitch=.121f;m.radius=.036f;m.level=5.61f;
        m.skull({0,0,0},2.037f);
        for(float s:{-1.f,1.f})m.burst({s*2.259f,0,1.382f},5,.39f,.37f,.032f);
    }else if(type==7){
        m.frame(5.631f,3.66f,.874f);
        m.pitch=.129f;m.radius=.039f;
        for(float s:{-1.f,1.f}){
            m.cubic({s*.861f,0,1.491f},{s*1.34f,0,3.612f},{s*4.861f,0,4.192f},{s*3.96f,0,2.74f},.034f);
            for(int i=0;i<6;i++){
                m.cubic({s*.93f,0,1.471f},{s*(1.4f+i*.355f),0,2.643f},{s*(2.531f+i*.349f),0,3.532f},{s*(2.05f+i*.363f),0,2.159f-i*.202f},.031f);
                m.cubic({s*.813f,0,1.193f},{s*1.89f,0,.7f},{s*(2.071f+.321f*i),0,.768f},{s*(2.12f+i*.363f),0,2.173f-i*.202f},.031f);
            }
        }
        m.skull({0,0,1.56f},1.513f);
    }else if(type==8){
        m.pitch=.111f;m.radius=.046f;m.level=4.56f;
        m.letters({0,0,.451f},"PLAZA",3.338f,.73f,.116f,.629f,.149f,true);
        m.circle({0,.025f,-.331f},3.673f,1.879f,.049f,0,PI);
        for(float s:{-1.f,1.f})m.burst({s*2.686f,0,.486f},5,.546f,.534f,.031f);
    }
    for(int j=-1;j<=1;j++)p.lamp({2.37f*j,-.419f,1.571f},col*2.43f,6.419f,1.47f);
}
}
