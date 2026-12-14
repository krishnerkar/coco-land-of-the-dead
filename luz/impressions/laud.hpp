// El hilo de oro. A lauded concert guitar, made to match the profile of
// the palace bath down to the two pearl and ebony slots in the headstock.
#pragma once
namespace Carta {
const Pose mesa = Escena::estudio * Pose({-1.45f,-4.65f,.827f});
constexpr float L=.0357f,H=.113f,x0=-9.22f*L,x1=8.63f*L;
constexpr V hole{3.12f*L,0,H};
const Mat oro(0xe39e41,.05f,Gold),blade(0x271424,.01f,Enamel),ivory(0xffebbf,.047f,34),
    black(0x110b1a,0,5),aqua(0x319f9e,.052f,25),cedar(0x893f2a,.0f,5),rim(0x381928,0,25),flor(0xd0322a,.061f,25);
void escama(Part& p,V o,V x,V y,Mat m){
    V a=o-x*.5f,b=o+x*.5f;
    V f=a;
    for(int i=1;i<=9;i++){
        float u=i/9.f;
        V t=lerp(a,b,u);
        V v=y*(sinf(u*PI)*.5f);
        V v0=y*(sinf((u-1.f/9)*PI)*.5f);
        p.quad(f-v0,t-v,t+v,f+v0,m,Z);f=t;
    }
}
void dalia(Part& p,V o,float w,float a,int n=9){
    for(int i=0;i<n;++i){
        V x=polar(tau*i/n+a,w),y=cross(Z,x);
        escama(p,o+x*.564f,x*.88f,y*.421f,i%2?flor:Mat(0xec6c2a,.074f,25));
        escama(p,o+x*.561f+Z*.00026f,x*.63f,y*.154f,oro);
    }
    p.cyl(o+Z*.00046f,w*.23f,.00076f,black,16);
    p.cyl(o+Z*.00096f,w*.147f,.00048f,ivory,16);
}
template<typename F> void ribbon(Part& p,F f,float size,Mat m,int n=70,float thin=0){
    V a=f(0),l=a,d;
    for(int i=0;i<=n;++i){
        float u=i/float(n);
        V b=f(min(1.f,u+.001f));
        V e=unit(cross(Z,b-f(u-.001f)))*(size*(1-thin*u));
        if(i)p.quad(l-d,a-e,a+e,l+d,m,Z);
        l=a;d=e;a=f(u+1.f/n);
    }
}
void drawing(Part& p){
    for(int s:{-1,1}){
        V y=Y*float(s);
        // Curved vine, a curl around each end, and inlaid mother-of-pearl leaves.
        for(int r:{0,1}){
            V o=V(r?.331f:.052f,s*(r?.13f:.081f),H+.00047f);
            float size=r?.13f:.092f;
            auto f=[=](float t){
                float a=t*tau*1.493f-.102f;
                float l=size*(.864f-.78f*t);
                return o+X*(l*cosf(a)*(r?1.f:-1.f))+y*(l*.41f*sinf(a));
            };
            ribbon(p,f,.0042f,blade,120,.76f);
            ribbon(p,[&](float t){return f(t)+Z*.000234f;},.0018f,oro,120,.89f);
            for(int j=0;j<8;j++){
                float u=.075f+j*.068f;
                V o=f(u),a=unit(f(u+.01f)-o),b=cross(Z,a);
                if((s>0)^r)b=-b;
                V x=(a*.76f+b*(j%2?.84f:-.83f))*(.022f-.00128f*j);
                V m=o+x*.54f+Z*.0004f;
                escama(p,m,x,cross(Z,x)*.487f,blade);
                escama(p,m+Z*.00024f,x*.848f,cross(Z,x)*.307f,j%2?aqua:ivory);
            }
            dalia(p,o+Z*.001f,r?.018f:.013f,s*.4f,8);
        }
    }
    // A spray of inlaid cempasúchil at the foot of the strings.
    V c(.403f,0,H+.00079f);
    for(int s:{-1,1}){
        V y=Y*float(s);
        auto vine=[&](float t){return c+X*(.028f*sinf(t*PI*1.28f))+y*(t*.097f);};
        ribbon(p,vine,.003f,blade,64,.68f);
        ribbon(p,[&](float u){return vine(u)+Z*.00025f;},.0013f,ivory,64,.76f);
        for(int i=0;i<6;++i){
            V q=vine(.21f+i*.117f);
            V x=unit(y*.6f+X*(i%2?1.f:-1.f))*(.035f-i*.0034f);
            escama(p,q+x*.51f+Z*.0004f,x,cross(Z,x)*.414f,blade);
            escama(p,q+x*.51f+Z*.0006f,x*.85f,cross(Z,x)*.309f,i%2?oro:aqua);
        }
    }
    dalia(p,c+Z*.001f,.0277f,.1f,12);
}
void rose(Part& p){
    for(auto [r,m]:vector<std::pair<float,Mat>>{{.0512,ivory},{.0524,blade},{.0534,oro},{.0546,ivory},{.056,black},{.0672,black},{.0686,ivory},{.07,oro},{.0717,blade},{.0731,ivory}}){
        p.ring(hole+Z*.0003f,X*r,Y*r,.00085f,m,160,7);
    }
    for(int j=0;j<72;j++){
        float a=j*tau/72;
        V x=polar(a),y=cross(Z,x),o=hole+x*.06166f+Z*.00037f;
        p.quad(o-x*.006f-y*.003f,o+x*.006f-y*.0035f,o+x*.006f+y*.0035f,o-x*.006f+y*.003f,rim,Z);
        o+=Z*.00027f;
        p.quad(o-x*.0057f,o-y*.00287f,o+x*.0057f,o+y*.00287f,j%2?oro:ivory,Z);
        o+=Z*.00024f;
        p.quad(o-x*.00348f,o-y*.00184f,o+x*.00348f,o+y*.00184f,j%2?flor:aqua,Z);
        p.cyl(o+Z*.00021f,.00078f,.00034f,ivory,9);
    }
}
void guitarra(Part& p){
    Rng rng(961927);
    constexpr float r=.0506f,back=.004f,split=-1.595f;
    auto edge=[&](float u,int s){return V{u*L,s*Torre::fose(u)*L,H};};
    // Deliberately leave the sound hole open. The interior has its own lining and fan braces.
    vector<float> sections;
    for(int i=0;i<=692;i++)sections.push_back(lerp(split,13.642f,i/692.f));
    for(int i=0;i<=144;i++)sections.push_back((hole.x-r*cosf(PI*i/144.f))/L);
    std::sort(sections.begin(),sections.end());
    for(int s:{1,-1}){
        V last{},out{};
        for(int i=0;i<int(sections.size())-1;++i){
            float u=sections[i],v=sections[i+1];
            V a=edge(u,s),b=edge(v,s);
            V l=a-Z*(H-back),h=b-Z*(H-back);

            V c=V{a.x,s*sqrtf(max(0.f,sq(r)-sq(a.x-hole.x))),H},d=V{b.x,s*sqrtf(max(0.f,sq(r)-sq(b.x-hole.x))),H};
            Mat top=Mat(0xe7aa67,.0094f,68).dim(rng(.974f,1.026f)*(.954f+.046f*sinf(u*5.38f)));
            p.quad(a,b,d,c,top,Z);
            if(c.y||d.y)p.quad(c,d,d-Z*.005f,c-Z*.005f,cedar,unit(hole-c));
            p.quad(l,h,b,a,rim,unit(cross(Z,b-a))*float(s));
            p.quad(l,h,{h.x,0,back},{l.x,0,back},black,Z);
            // Laminated dark and ivory binding following the contour of the soundboard.
            auto inset=[&](V a,float k){V cen(.213f,0,H);return lerp(a,cen,k);};
            for(auto [w,z,m]:vector<std::tuple<float,float,Mat>>{{0,.018f,rim},{.018f,.028f,ivory},{.028f,.035f,rim},{.035f,.041f,oro},{.041f,.046f,black}}){
                V e=Z*.00037f;
                p.quad(inset(a,w)+e,inset(b,w)+e,inset(b,z)+e,inset(a,z)+e,m,Z);
            }
            if(v>split){
                p.rod(a,b,.00146f,ivory,6);p.rod(l,h,.00167f,oro,6);
            }
        }
    }
    V l=edge(split,1),h=edge(split,-1);
    p.quad(h,l,l-Z*(H-back),h-Z*(H-back),cedar);
    p.rod(h,l,.0017f,ivory);
    p.cyl({hole.x,0,.0045f},.074f,.00067f,Mat(0x24142a),92);
    p.ring(hole-Z*.0078f,X*.054f,Y*.054f,.003f,cedar,128,6);
    rose(p);drawing(p);
    // Rosewood neck, rounded heel, fingerboard and fret wires.
    p.box({-.18f,0,H-.01f},{.307f,.054f,.019f},cedar);
    p.tube({x0,0,.090f},{-.047f,0,.086f},.0223f,.024f,cedar,24);
    p.ball({-.061f,0,.066f},{.024f,.028f,.047f},rim,26,20);
    p.box({-.1408f,0,H+.00312f},{.3776f,.059f,.00631f},black);
    for(float s:{1,-1})p.box({-.141f,s*.02965f,H+.00325f},{.3767f,.00103f,.00584f},oro);
    auto fret=[&](int i){return x0+(x1-x0)*(1-powf(.5f,i/12.f));};
    for(int i=1;i<=15;++i){
        float x=fret(i);
        p.rod({x,-.0296f,H+.00624f},{x,.0296f,H+.00624f},.00097f,ivory,9);
        if(i==3||i==5||i==7||i==9||i==12||i==15){
            for(int j=i==12?-1:0;j<=(i==12?1:0);j+=2){
                V c{(x+fret(i-1))*.5f,j*.009f,H+.00669f};
                p.quad(c-X*.0047f,c-Y*.0043f,c+X*.0047f,c+Y*.0043f,ivory,Z);
                p.cyl(c+Z*.00037f,.00153f,.00054f,aqua,9);
            }
        }
    }
    // Peg head and two slots.
    for(int s:{1,-1}){
        for(int i=0;i<140;++i){
            float u=lerp(-13.47f,-9.22f,i/140.f),v=lerp(-13.47f,-9.22f,(i+1)/140.f);
            V a=edge(u,s)+Z*.005f,b=edge(v,s)+Z*.005f,c{a.x,0,a.z},d{b.x,0,b.z};
            V z=Z*.023f;
            p.quad(a,b,d,c,blade,Z);p.quad(a,b,b-z,a-z,cedar);p.quad(a-z,b-z,d-z,c-z,cedar,-Z);
            p.rod(a,b,.00176f,ivory,7);
            p.rod(lerp(a,c,.123f),lerp(b,d,.123f),.0011f,oro,6);
        }
        V o(-.414f,s*.0194f,H+.00545f);
        p.box(o,{.055f,.015f,.0008f},black);
        for(float t:{1,-1})p.cyl(o+X*(t*.027f),.0075f,.00086f,black,16);
        for(int j=0;j<3;j++){
            V pt=o+X*(.0234f*(j-1));
            p.tube(pt-Y*.009f,pt+Y*.009f,.0042f,.0042f,ivory,12);
            p.rod(pt-Z*.009f,pt+Y*(s*.037f)-Z*.009f,.0026f,oro,8);
            p.ball(pt+Y*(s*.038f)-Z*.009f,{.0086f,.0044f,.0124f},ivory,12,8);
            p.rod(pt,V{x0,s*(.0044f+.0088f*(2-j)),H+.0101f},.00055f,oro,7);
            p.cyl(pt+Y*(s*.013f),.0035f,.002f,oro,12);
        }
    }
    dalia(p,{-.361f,0,H+.00572f},.0136f,0);
    p.box({x0,0,H+.0072f},{.0055f,.0581f,.00574f},ivory);
    p.box({x1+.0036f,0,H+.00273f},{.029f,.159f,.0056f},rim);
    p.box({x1+.006f,0,H+.0068f},{.0167f,.077f,.00564f},blade);
    p.box({x1,0,H+.0085f},{.0036f,.075f,.0083f},ivory);
    p.box({x1+.0116f,0,H+.0089f},{.0062f,.071f,.0046f},oro);
    for(int s:{1,-1})dalia(p,{x1+.004f,s*.0614f,H+.006f},.0117f,s*.7f);
    for(int i=0;i<6;++i){
        V o{x1,(i-2.5f)*.0114f,H+.013f};
        p.rod(o,o+V{.014f,0,-.004f},.00063f,ivory,7);
        p.ring(o+V{.0126f,0,-.0026f},X*.0031f,Z*.0027f,.00054f,ivory,12,6);
    }
}

#include "candle.hpp"
#include "foto.hpp"
void mueble(Part& p){
    // Striped shawl on a lacquer worktable, embroidered in staggered lozenges.
    const Mat wool(0x6b132e,.009f,31),indigo(0x2f2143,0,31),wheat(0xdd9e4c,0,31),coral(0xbc2e32,.011f,31),bay(0x136274,.017f,31);
    p.box({0,0,-.051f},{1.98f,1.16f,.089f},cedar);
    p.box({0,0,-.036f},{1.983f,1.163f,.009f},oro);
    p.box({0,0,-.004f},{1.965f,1.153f,.007f},wool);
    for(float x:{-.89f,.89f})for(float y:{-.483f,.483f})
        p.cyl({x,y,-.44f},.047f,.792f,rim,16);
    Rng r(6013);
    for(int i=-13;i<=13;i++){
        float x=i*.072f;
        Mat m=i%5==2?bay:i%3?coral:indigo;
        p.box({x,0,-.00015f},{.046f,1.15f,.00063f},m);
        for(float s:{-1,1}){
            p.box({x+s*.022f,0,.00018f},{.0023f,1.15f,.00032f},wheat);
            p.box({x+s*.028f,0,.00015f},{.0039f,1.15f,.00036f},m);
            p.box({x+s*.0181f,0,.00029f},{.0018f,1.15f,.00041f},wool);
        }
        for(int j=-14;j<=14;j++){
            V o(x,j*.038f,.0003f);
            p.quad(o-X*.012f,o-Y*.0175f,o+X*.012f,o+Y*.0175f,wool,Z);
            if(i%3==0||j%3==1){
                o+=Z*.00021f;
                p.quad(o-X*.0083f,o-Y*.011f,o+X*.0083f,o+Y*.011f,wheat.dim(.72f),Z);
                o+=Z*.00023f;
                p.quad(o-X*.0045f,o-Y*.007f,o+X*.0045f,o+Y*.007f,m,Z);
            }
        }
    }
    Ofrenda::frame(p,{-.167f,.376f,.001f},.346f);
    for(auto [x,y,h]:lights){
        luz(p,{x,y,.001f},h,r.bits());
    }
    Recuerdo::petals(p,{-.169f,.246f,.001f},.16f,r.bits(),72);
    Recuerdo::petals(p,{-.381f,-.186f,.001f},.129f,r.bits(),55);
    Recuerdo::petals(p,{.604f,-.047f,.001f},.151f,r.bits(),53);
    Recuerdo::petals(p,{-.454f,.172f,.001f},.119f,r.bits(),43);
    Recuerdo::petals(p,{.362f,-.305f,.001f},.152f,r.bits(),42);
    for(int i=0;i<53;i++){
        V o(r.s(.65f),r.s(.29f),.0036f);
        if(fabsf(o.y)<.06f+Torre::fose(o.x/L)*L)continue;
        V x=polar(r.s(PI),r(.024f,.048f));
        petal(p,o,cross(Z,x)*.61f,x,Z*r(.004f,.01f),Mat(r.pick(floatingC),r(.19f,.61f),62));
    }
}
void instrument(World& w){
    fire(w);
    auto a=w.model("El hilo de oro / seis cuerdas",1,[](Part& p,int){guitarra(p);});
    a->add(mesa);
    auto t=w.model("El hilo de oro / el retrato",1,[](Part& p,int){mueble(p);});
    t->add(mesa);
    for(auto l:t->parts[0].lamps){l.center.v=mesa(l.center.v);l.flux.v*=.923f;w.lights.push_back(l);}
    auto marigold=w.model("El hilo de oro / claveles",1,[](Part& p,int){Dos::maravilla(p,31229);});
    Rng r(38190);
    for(auto [x,y,s]:vector<std::tuple<float,float,float>>{{-.312f,.146f,.886f},{-.449f,.161f,.659f},{-.235f,.235f,.65f},{-.529f,.064f,.667f},{.547f,.139f,1.17f},{.492f,.229f,.681f},{-.542f,-.214f,1.13f},{-.435f,-.149f,.797f},{.544f,-.122f,.91f},{-.344f,-.271f,.811f},{.156f,-.256f,.74f},{.177f,.257f,.699f},{.433f,-.263f,.965f},{.027f,.216f,.712f}}){
        V d=unit(Z+r.in(.56f)),x0=unit(cross(d,polar(r(0,tau))));
        marigold->add(mesa*Pose({x,y,.038f*s},x0*s,cross(d,x0)*s,d*s),V(r(.83f,1.f)),r.s(),r(.7f,1.1f));
    }
    // Local practicals and the cool light reflected off the studio window.
    w.light(mesa({.262f,.418f,.493f}),{.194f,1.178f,4.372f},1.467f,.271f);
    w.light(mesa({-.349f,-.381f,.411f}),{1.59f,.689f,.364f},1.31f,.19f);
    w.light(mesa({.303f,-.444f,.632f}),{2.567f,1.493f,.688f},.994f,.211f);
    auto string=w.model("El hilo de oro / entorchado",1,[](Part& p,int){p.rod({},X*.05f,.00057f,Mat(0xffe6a3,.062f,Gold),9);});
    auto pet=w.model("El hilo de oro / aire",1,[](Part& p,int){
        // A single pleated ligule. Follow the veining over the furled lip.
        auto point=[](float u,float v){
            float d=.021f*powf(sinf(PI*sat(u*.989f)),.43f)*(.37f+.687f*u);
            float w=.036f*u+.0027f*sinf(9.3f*u+v*1.2f)*u-.017f;
            float curve=.0064f*sq(v)*u+.0025f*sinf(9.5f*v+u)*u*u+.0063f*sq(1-u)-.0022f*sinf(5*u);
            return V{w-.007f*u*u*v*v,v*d+.0043f*sinf(3.86f*u),curve};
        };
        U start=p.v.size();
        for(int i=0;i<=30;i++)for(int j=0;j<=32;j++){
            float u=.003f+.994f*i/30.f,v=j/16.f-1.f;
            V x=point(u+.0008f,v)-point(u-.0008f,v),y=point(u,v+.0007f)-point(u,v-.0007f);
            V c=lerp(rgb(0xeb3d03),rgb(0xffb32a),smooth(.12f,.97f,u))*(.887f+.109f*cosf(9.5f*v+u));
            p.v.emplace_back(point(u,v),unit(cross(x,y)),Mat(c,.632f+.533f*u*u,62),v*.5f+.5f,u);
            int h=i*33+j+start;if(i&&j)p.four(h-34,h-1,h,h-33);
        }
    });
    w.motion.push_back([=](float t){
        // 12 chords per string. A small first and third partial sweep through each pluck.
        float sec=t+2.64f;
        for(int j=0;j<6;++j){
            float osc=0,third=0;
            for(auto [beat,k]:vector<std::pair<float,int>>{{0.127f,1},{0.565f,0},{1.449f,1},{1.824f,4},{1.868f,3},{1.898f,3},{2.653f,3},{2.693f,2},{2.745f,1},{3.361f,5},{4.081f,2},{4.399f,3},{4.752f,5},{4.796f,3},{4.836f,4},{8.506f,2},{8.903f,1},{9.241f,1},{9.584f,4},{9.611f,3},{9.644f,1},{9.719f,2}}){
                float u=sec-beat;
                if(j!=k||u<0||u>2.f)continue;
                float q=expf(-3.7f*u);
                osc+=q*.0021f*sinf2(8.11f*u);
                third+=q*.00047f*sinf2(11.71f*u);
            }
            auto pt=[&](float u){
                V a{x0,(j-2.5f)*.0088f,H+.0104f},b{x1,(j-2.5f)*.0114f,H+.013f};
                float v=osc*sinf(u*PI)+third*sinf(3*PI*u);
                return lerp(a,b,u)+V{0,v,.436f*v};
            };
            for(int i=0;i<12;++i){
                V a=pt(i/12.f),b=pt((i+1)/12.f);
                float radius=.723f+j*.093f;
                string->move(mesa*Pose(a,(b-a)/.05f,Y*radius,Z*radius),j<3?V{.83f,.89f,1}:V{1,.856f,.616f});
            }
        }
        // One late petal bridges the distance from the street to the altar.
        float s=sat(sec/3.482f);
        V o(.268f-.094f*s+.037f*cosf(11*s),-.055f+.083f*s+.049f*sinf(s*8.5f),.1189f+.151f*(1-s)+.029f*sinf(s*11)*(1-s));
        V x=unit(polar(1.128f+.88f*sinf(11*s))+Z*(cosf(s*13)*.477f*(1-s)));
        V y=unit(cross(Z,x)+Z*(sinf(17*s)*.797f*(1-s)));
        pet->move(mesa*Pose(o,x,y,cross(x,y)));
    });
}
} // Carta
