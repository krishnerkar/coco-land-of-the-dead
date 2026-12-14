#pragma once
#include "xolo.hpp"
// Groom and knit details seen only by the camera on the bridge.
namespace Carta {
template <typename Path,typename Shade>
void cloth(Part& p,Path pos,Shade shade,int m,int n,bool reverse=false){
    U off=p.v.size();
    for(int j=0;j<=m;++j)for(int i=0;i<=n;++i){
        float t=float(j)/m,s=float(i)/n;
        V a=pos(t+.00071f,s)-pos(t-.00071f,s);
        V b=pos(t,s+.00071f)-pos(t,s-.00071f);
        V normal=unit(reverse?cross(b,a):cross(a,b));
        p.v.emplace_back(pos(t,s),normal,shade(t,s),t,s);
        U k=off+j*(n+1)+i;
        if(j&&i){
            if(reverse)p.four(k-n-2,k-n-1,k,k-1);
            else p.four(k-n-2,k-1,k,k-n-1);
        }
    }
}
void hair(Part& p){
    const V middle{0.f,-.01f,1.15f};
    const V size{.161f,.154f,.166f};
    auto braid=[&](float t,float a,float r){
        V n{sinf(a)*sinf(t),-cosf(a)*sinf(t),cosf(t)};
        V delta={-.017f,.003f,.004f};
        return middle+n*(size+V(r))+delta*sq(smooth(.31f,.99f,n.z));
    };
    Rng r(91676);
    // Broad locks overlap on the crown. The parting curves slightly to the
    // left and opens into short curls and stray individual hairs at the nape.
    for(int level=0;level<3;level++){
        int count=level==0?18:level==1?26:33;
        for(int j=0;j<count;++j){
            float a=tau*j/count+.327f*level+r.s(.054f);
            float side=cosf(a);
            if(level==2&&side<-.324f)continue;
            float low=level==0?.014f:level==1?.48f:1.1f;
            float high=(level==0?1.08f:level==1?1.741f:2.303f)+r.s(.176f)-.31f*smooth(.114f,-.796f,side);
            if(side<-.51f)high=min(high,1.128f);
            if(high<low+.13f)continue;
            float width=tau/count*r(.706f,1.198f);
            float depth=r(.0061f,.0148f);
            float tilt=r(.146f,.291f),fold=r(.021f,.077f);
            float off=r(.32f,3.9f),shade=r(.72f,1.072f);
            float tip=r(-.0041f,.0174f);
            auto shape=[=](float u,float v){
                float k=2*v-1;
                float span=width*(1.022f-.39f*u)*(.061f+.939f*sqrtf(max(.00003f,1.f-powf(sat(u),3.f))));
                float t=lerp(low,high,u)-.039f*sq(k)*sinf(PI*u);
                float b=a+tilt*(1.f-u)+span*k+fold*sinf(u*4.7f+off);
                float base=.0037f+.006f*smooth(1.65f,.11f,t);
                float h=base+depth*sinf(.87f*PI*u)*(.89f-.65f*sq(k));
                h+=.00062f*sinf(13.2f*v-1.41f*u+off)-.0004f*cosf(23.188f*v-2.6f*u);
                h+=(-.008f+tip)*smooth(.69f,1.f,u);
                if(level>0)h-=.012f*(1.-smooth(.02f,.43f,u));
                return braid(t,b,h);
            };
            auto tint=[=](float u,float v){
                float br=shade*(.901f+.086f*sinf(19.27f*v-1.44f*u)+.1f*sin(57*v+off-1.13f*u));
                return Mat(0x271522,.021f,61).dim(br);
            };
            cloth(p,shape,tint,p.lod?13:31,p.lod?6:17);
            for(int f=0;f<(p.lod?1:8);f++){
                float mix=r(.031f,.969f),phase=r.s(.063f),amount=r(.0007f,.0041f);
                float skew=r.s(.097f),reach=r(.84f,1.111f),scale=r(.00017f,.00046f);
                auto filament=[&](float k){
                    V a=shape(k*reach,sat(mix+phase*sinf(5.f*k)+skew*k));
                    return a+unit(a-middle)*(.00005f+amount*sq(sinf(PI*.913f*k)));
                };
                V start=filament(0);
                Mat ink=Mat(r.f()>.881f?0x633240:0x351927,.011f,61).dim(r(.47f,1.099f));
                int n=15;
                for(int i=1;i<=n;i++){
                    float k=i/float(n);
                    V end=filament(k);
                    p.tube(start,end,scale*(1.06f-.58f*k),scale*(1.06f-.83f*k),ink,4,false);
                    start=end;
                }
            }
        }
    }
    // Three small lifts at the crown break the circular contour in silhouette.
    for(int j=0;j<3;++j){
        V a{.034f+.019f*j,.016f,1.307f};
        V b{-.048f-.016f*j,-.021f,1.397f-.016f*j};
        V c{-.122f-.029f*j,-.048f-.024f*j,1.338f-.039f*j};
        auto root=[&](float u){return lerp(lerp(a,b,u),lerp(b,c,u),u);};
        auto pos=[&](float u,float v){
            float z=v*tau;
            V n=unit(root(u+.001f)-root(u-.001f)),m=unit(cross(n,Y));
            return root(u)+(Y*(cosf(z)*.023f)+m*(sinf(z)*.014f))*max(.007f,1.f-powf(sat(u),1.418f));
        };
        cloth(p,pos,[](float u,float v){return Mat(0x281121,.013f,61).dim(.95f+.068f*cosf(v*54));},24,13,true);
    }
}
}
namespace Carta {
using Viajero::Slice;
void hoody(Part& p){
    using Viajero::cotton;
    using Viajero::trim;
    using Viajero::fold;
    const Mat fleece(0xbc1426,.019f,45),hem(0x891022,.013f,45),yarn(0xdc3844,.027f,45);
    Viajero::sudadera(p);
    // The upturned lining sags softly towards the back, beneath the head.
    for(auto &v:p.v){
        V &q=v.p;
        float release=smooth(.95f,1.023f,q.z);
        float back=smooth(-.054f,-.128f,q.y);
        q.z-=release*(.027f*back+.013f+.014f*sinf(31.f*q.x)*back);
        q.y+=.009f*release*back;
        float h=smooth(.52f,.62f,q.z)*(1.-smooth(.792f,.91f,q.z));
        q.y-=back*h*(.006f*sinf(24.f*q.x+43.f*q.z)+.004f*cosf(54.f*q.x-6.f*q.z));
    }
    auto side=[&](float u,float v){
        float k=2.f*v-1.f;
        float a=sinf(k*1.361f);
        float w=.047f+.092f*powf(smooth(-.11f,.671f,u),.723f)+.005f*sinf(4.39f*u);
        w*=1+.016f*sinf(24.3f*u+4.3f*k);
        float z=.717f+.256f*u+.044f*sq(k)*(1.f-u)+.024f*sq(k)*u+.009f*a;
        z+=.013f*sinf(k*4.2f+1.73f*u)*(.2f+.8f*u);
        float x=w*a-.023f*sq(1.f-u)+.005f*sinf(8.f*u);
        float y=-.092f-(.068f+.017f*u+.032f*sinf(PI*u))*cosf(k*1.362f);
        y+=.056f*(1.f-smooth(.0f,.164f,u));
        y+=.004f*sinf(k*14.-2.f*u)+.002f*sinf(12.f*u+k*4.);
        y+=.007f*expf(-140.f*sq(k-.09f*(1.f-u)));
        y-=.008f*expf(-39.f*sq(k+.60f-.14f*u));
        return V{x,y,z};
    };
    auto dye=[&](float u,float v){
        float rim=.87f+.146f*cosf(14.f*v-2.f*u)+.045f*sinf(v*75.f+8.f*u);
        return fleece.dim(rim*(.744f+.215f*sinf(u*PI)));
    };
    cloth(p,side,dye,p.lod?21:54,p.lod?31:75,true);
    // Sewn return on the turned lip. Tunnel and shadow stay dimensional
    // as the crane passes above the traveller.
    auto lip=[&](float u,float v){
        float a=PI*u;
        return side(1.f,v)+V{0,.025f*(1.f-cosf(a)),.014f*sinf(a)-.021f*sq(u)};
    };
    cloth(p,lip,[&](float u,float v){return u<.51f?fleece:hem;},13,55,false);
    p.path([&](float v){return side(.959f,v)-Y*.00071f;},44,.00164f,hem,6);
    p.path([&](float u){return side(u,.5f+.045f*(1.f-u))-Y*.00062f;},41,.00154f,trim,5);
    p.path([&](float v){return lip(.19f,v);},62,.0022f,fold,6);
    for(float a:{.013f,.987f}){
        p.path([&](float u){return side(u,a);},47,.0055f,trim,7);
        p.path([&](float u){return side(u,a)-Y*.0029f;},47,.0028f,fold,7);
    }
    if(!p.lod){
        for(int i=0;i<36;i++){
            float a=i/36.f;
            p.rod(side(.958f,a)-Y*.00216f,side(.958f,a+.0178f)-Y*.00216f,.00045f,yarn,5);
            p.rod(side(a,.5f+.045f*(1.f-a))-Y*.002f,side(a+.016f,.5f+.045f*(1.f-a-.016f))-Y*.002f,.00042f,yarn,5);
        }
        for(int i=0;i<128;i++){
            float a=tau*i/128.f;
            V b{.123f*cosf(a),-.011f+.114f*sinf(a),.48f+.001f*cosf(9.f*a)};
            p.tube(b,b+V{.004f*cosf(a),.004f*sinf(a),.034f},.00145f,.00142f,i%2?hem:trim,4,false);
        }
        p.ring({0,-.011f,.48f},X*.123f,Y*.114f,.0023f,fold,72,6);
        p.ring({0,-.011f,.517f},X*.126f,Y*.117f,.00124f,hem,72,5);
    }
}
void nearBridge(World& world){
    V base=Dos::cima().p;
    auto shadow=[](V pt){
        auto ray=[&](float x,float y,float ax,float ay){
            return expf(-sq((pt.x-x)/ax)-sq((pt.y-y)/ay));
        };
        float a=ray(.064f,-.026f,.264f,.217f)+ray(-.492f,-.371f,.189f,.467f);
        float b=ray(-.018f,-.054f,.081f,.124f)+ray(.151f,.106f,.082f,.142f);
        float c=ray(-.561f,-.226f,.064f,.104f)+ray(-.409f,-.156f,.057f,.098f)
               +ray(-.596f,-.634f,.066f,.096f)+ray(-.434f,-.583f,.054f,.079f);
        return max(.19f,(1.f-.26f*a)*(1.f-.68f*max(b,c)));
    };
    // Local marigolds have a contact imprint under each paw and boot.
    vector<std::pair<Asset*,Instance>> centres;
    for(auto &a:world.assets)if(a.name=="Cempasúchil"){
        a.fixed.erase(std::remove_if(a.fixed.begin(),a.fixed.end(),[&](const Instance& g){
            if(length(g.p.v-base)>2.93f)return false;
            centres.push_back({&a,g});return true;
        }),a.fixed.end());
    }
    for(auto [a,g]:centres){
        auto bed=world.model("Pisadas",1,[&](Part& p,int){
            p=a->parts[0];
            for(auto &v:p.v){
                V q=g.pose()(v.p)-base;
                float k=shadow(q);
                v.p.z-=.017f*(1.f-k);
                v.c[0]*=k;v.c[1]*=k*k;v.c[2]*=k;
            }
        });
        bed->mask=0;bed->fixed.push_back(g);
    }
    // Individual curled petals in the topmost layer, with deep orange stems.
    auto curls=world.model("El sendero",1,[&](Part& p,int){
        Rng g(381482);
        for(int i=0;i<1526;i++){
            V o{g.s(1.98f),g(-1.71f,.462f),g(.009f,.043f)};
            float k=shadow(o);
            float angle=g(0,tau);
            if(k<.69f)continue;
            o.z+=.0616f*o.y;
            V a=polar(angle,g(.025f,.056f)),b=cross(Z,a)*g(.284f,.564f);
            float curl=g(.003f,.013f);
            auto pos=[&](float u,float v){
                float t=v*2.f-1.f;
                float h=.057f+.824f*sinf(PI*(.04f+.818f*u))+.055f*cosf(16.f*u);
                float r=u-.5f+.047f*sinf(7.f*t+u)*sq(u);
                return o+a*r+b*(h*t)+Z*(curl*(.61f*sq(t)+u*u*(.421f+.341f*cosf(t*7.f))));
            };
            Mat dye(g.pick(petals),g(.6f,1.31f),23);
            cloth(p,pos,[&](float u,float v){return dye.dim(k*(.37f+.68f*u+.161f*cosf(17.f*v)));},6,5);
        }
    });
    curls->add(Pose(base));curls->mask=0;
}
void crossing(World& world){
    for(int i=0;i<int(world.assets.size());i++){
        auto &a=world.assets[i];
        if(i==711&&a.name=="Viajero • sudadera"){
            for(auto &part:a.parts){part=Part(part.lod);hoody(part);}
            a.finish();
        }
        if(i==713&&a.name=="Viajero • mirada"){
            for(auto &part:a.parts)hair(part);
            a.finish();
        }
        if(a.name=="Xoloitzcuintle"){
            for(auto &part:a.parts){part=Part(part.lod);xoloSkin(part);}
            a.finish();
        }
    }
    nearBridge(world);
}
}
