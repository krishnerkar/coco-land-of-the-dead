#pragma once
#include "streets.hpp"
// The marquee alphabets are made of extruded metal channels and individual lamps.
namespace Oficio {
using Stroke=vector<V>;
using Letter=vector<Stroke>;
float advance(char c){return c=='I'?.44f:c=='M'||c=='W'?1.05:c==' '? .46f:c=='L'?.648f:c=='1'?.5f:.754f;}
Letter outline(char c,bool serif){
    Letter g;
    auto path=[&](std::initializer_list<V> a){g.emplace_back(a);};
    auto ellipse=[&](V o,float x,float y,float a,float b,int n){Stroke l;for(int j=0;j<=n;j++){
        float t=lerp(a,b,j/float(n));l.push_back(o+V{cosf(t)*x,sinf(t)*y});}g.push_back(l);};
    auto foot=[&](float x,float y){if(serif)path({{x-.117f,y},{x+.117f,y}});};
    auto stem=[&](float x,bool both=true){path({{x,0},{x,1}});foot(x,0);if(both)foot(x,1);};
    switch(c){
      case 'A':path({{0,0},{.377,1},{.754,0}});path({{.136,.37},{.618,.37}});foot(0,0);foot(.754,0);break;
      case 'B':stem(.04); path({{.04,1},{.389,1}});ellipse({.392,.769},.28,.231,PI*.5,-PI*.5,11);
        path({{.04,.538},{.41,.538}});ellipse({.41,.269},.301,.269,PI*.5,-PI*.5,11);path({{.04,0},{.41,0}});break;
      case 'C':ellipse({.4,.50},.385,.5,PI*.201,PI*1.80,21);break;
      case 'D':stem(.05);path({{.05,1},{.286,1}});ellipse({.286,.5},.436,.5,PI*.5,-PI*.5,18);path({{.05,0},{.286,0}});break;
      case 'E':case 'F':
        stem(.07);path({{.07,1},{.676,1},{.7,.89}});path({{.07,.527},{.54,.527}});
        if(serif)path({{.54,.62},{.54,.43}});
        if(c=='E')path({{.07,0},{.70,0},{.723,.12}});break;
      case 'G':ellipse({.391,.50},.378,.5,PI*.215,PI*1.96,23);path({{.756,.44},{.478,.44}});break;
      case 'H':stem(.044);stem(.71);path({{.044,.49},{.71,.49}});break;
      case 'I':stem(.22);if(serif){path({{.017,0},{.425,0}});path({{.017,1},{.425,1}});}break;
      case 'J':path({{.05,.24},{.059,.13},{.12,.05},{.21,0},{.399,0},{.54,.064},{.61,.17},{.63,.34},{.63,1}});foot(.63,1);break;
      case 'K':stem(.06);path({{.7,1},{.06,.38}});path({{.286,.58},{.723,0}});foot(.7,1);foot(.72,0);break;
      case 'L':stem(.047);path({{.047,0},{.61,0},{.63,.144}});break;
      case 'M':path({{.044,0},{.044,1},{.525,.04},{1.,1},{1.,0}});foot(.044,0);foot(1,0);foot(.044,1);foot(1,1);break;
      case 'N':path({{.037,0},{.037,1},{.708,0},{.708,1}});foot(.037,0);foot(.037,1);foot(.708,1);break;
      case 'o':path({{.281,1.104},{.527,1.246}});[[fallthrough]];
      case 'O':case '0':ellipse({.377,.50},.373,.5,0,tau,24);break;
      case 'R':case 'P':stem(.042);path({{.042,1},{.414,1}});ellipse({.414,.74},.292,.26,PI*.5,-PI*.5,12);
        path({{.042,.48},{.414,.48}});if(c=='R'){path({{.334,.48},{.725,0}});foot(.721,0);}break;
      case 'Q':ellipse({.377,.50},.373,.5,0,tau,24);path({{.45,.28},{.782,-.08}});break;
      case 'S':path({{.697,.838},{.586,.953},{.457,.998},{.262,.989},{.133,.94},{.062,.851},{.049,.743},{.094,.643},{.198,.561},{.54,.426},{.651,.35},{.707,.253},{.697,.144},{.629,.062},{.506,.01},{.333,0},{.18,.031},{.055,.118},{.019,.198}});break;
      case 'T':stem(.377);path({{0,.863},{0,1},{.754,1},{.754,.863}});break;
      case 'U':path({{.04,.35},{.04,1}});path({{.714,.35},{.714,1}});ellipse({.377,.35},.337,.35,PI,tau,12);foot(.04,1);foot(.714,1);break;
      case 'V':path({{.005,1},{.377,0},{.749,1}});foot(.005,1);foot(.749,1);break;
      case 'W':path({{0,1},{.26,0},{.525,.906},{.79,0},{1.05,1}});break;
      case 'X':path({{0,0},{.754,1}});path({{0,1},{.754,0}});break;
      case 'Y':path({{0,1},{.377,.53},{.754,1}});path({{.377,.53},{.377,0}});foot(.377,0);foot(0,1);foot(.754,1);break;
      case 'Z':path({{0,1},{.75,1},{0,0},{.75,0}});break;
      case '-':path({{.11,.49},{.644,.49}});break;
      case '1':path({{.077,.80},{.26,1},{.26,0}});foot(.26,0);break;
      case '2':path({{.04,.76},{.083,.9},{.18,.97},{.39,1},{.59,.963},{.7,.86},{.707,.74},{.647,.609},{.018,0},{.738,0}});break;
      case '3':ellipse({.371,.751},.318,.249,PI*.93,-PI*.5,11);ellipse({.365,.251},.329,.251,PI*.5,-.94*PI,11);break;
      case '4':path({{.58,0},{.58,1},{.04,.29},{.744,.29}});break;
      case '5':path({{.701,1},{.127,1},{.051,.546},{.337,.629}});ellipse({.363,.315},.332,.315,.51*PI,-.879*PI,15);break;
      case '6':ellipse({.38,.315},.331,.315,0,tau,19);path({{.049,.32},{.05,.649},{.1,.839},{.244,.957},{.409,1},{.574,.968},{.67,.908}});break;
      case '7':path({{.02,1},{.71,1},{.142,0}});break;
      case '8':ellipse({.375,.753},.29,.249,0,tau,15);ellipse({.375,.254},.327,.254,0,tau,16);break;
      case '9':ellipse({.376,.684},.331,.315,0,tau,19);path({{.707,.68},{.697,.352},{.64,.161},{.51,.043},{.345,0},{.18,.032},{.084,.091}});break;
    }
    return g;
}
void letras(Part& m,V center,V x,V up,string label,float width,float height,Mat mark,bool serif=true,float loft=0,bool lamps=false,float weight=.069f){
    float tracking=serif?.246f:.217f;
    float extent=-tracking;for(char c:label)extent+=advance(c)+tracking;
    float xs=width/extent,off=-width*.5f;
    V front=unit(cross(x,up));
    float r=height*weight*.5f;
    for(char c:label){
        auto strokes=outline(c,serif);
        float mid=off+xs*advance(c)*.5f;
        float slope=-8*mid*loft/(width*width);
        V y=unit(up-x*slope);
        auto map=[&](V q,float z){float a=off+q.x*xs;
            return center+x*a+up*((1-sq(a*2/width))*loft)+y*(height*(q.y-.5f))+front*z;};
        for(auto& path:strokes){
            float next=.05f*height;
            for(int j=1;j<int(path.size());j++){
                V a=map(path[j-1],0),b=map(path[j],0);
                float d=dist(a,b);if(d<1.e-6)continue;
                V tangent=unit(b-a);V norm=unit(cross(front,tangent));
                a=a-tangent*r*.29f;b+=tangent*r*.29f;
                if(lamps&&m.lod<2){
                    m.prism((a+b)*.5f-front*r*.9,b-a+2.f*tangent*r*.22,norm*(2*r+.041f),front*r*1.54f,Mat(0xaa245f,.22f,Metal));
                    while(next<d){
                        V p=a+tangent*next+front*(r*.72f);
                        m.bulb(p,r*.49f,rgb(0xff619c),3.16f);
                        if(!m.lod)m.ball(p,r*.46f,Mat(0xff9acd,3.6f,Opal),6,4);
                        next+=height*.122f;
                    }
                    next-=d;
                }
                m.plane((a+b)*.5f,b-a,norm*r*2,mark);
            }
        }
        off+=xs*(advance(c)+tracking);
    }
}
// bevel a dressed stone block. 8-sided perimeter, 4 rings, real chamfered arrises.
void ashlar(Part& p,V pos,V size,float edge,Mat mat,float yaw=0){
    V e=size*.5f;
    float r=min(edge,min3(e)*.47f);
    if(p.lod>0||r<.0005f){p.box(pos,size,mat,yaw);return;}
    V axis=polar(yaw),side=cross(Z,axis);
    U first=p.v.size();
    for(int k=0;k<4;k++){
        float bevel=(k==0||k==3)?r:0;
        float z=(k<2?-1:1)*(e.z-r+bevel);
        for(int i=0;i<8;i++){
            float rx=(i==1||i==2||i==5||i==6)?r:0;
            float ry=r-rx;
            float signx=i<2||i>=6?1:-1;
            float signy=i<4?1:-1;
            float x=(e.x-max(rx,bevel*.79f))*signx;
            float y=(e.y-max(ry,bevel*.79f))*signy;
            V n=unit((axis*signx*(rx==0?1:.184)+side*signy*(ry==0?1:.184))*(bevel>0?.39f:1.f)+Z*((k<2?-1:1)*(bevel>0?1.f:.12f)));
            p.v.emplace_back(pos+axis*x+side*y+Z*z,n,mat);
            if(k){U a=first+(k-1)*8+i,b=first+(k-1)*8+(i+1)%8;p.four(a,b,b+8,a+8);}
        }
    }
    for(int k:{0,3}){
        U i=first+k*8;
        V a=p.v[i+1].p,b=p.v[i+2].p,c=p.v[i+5].p,d=p.v[i+6].p;
        p.quad(a,b,c,d,mat,k?Z:-Z);
        for(U j:{0u,4u}){V a=p.v[i+j].p,b=p.v[i+j+1].p,c=p.v[i+(j+6)%8].p,d=p.v[i+(j+7)%8].p;
            p.quad(a,b,c,d,mat,k?Z:-Z);}
    }
}
}
