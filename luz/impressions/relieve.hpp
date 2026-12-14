#pragma once
#include "cast.hpp"
namespace Viaje::Calaca {
// Periodic surfaces converge at a pole. Discard zero-area triangles
// and orient coincident pole vertices from the adjacent face before
// the mesh is passed on to the renderer and the Blender export.
struct FinishSurfaces {
    Part& p;
    size_t a,b;
    explicit FinishSurfaces(Part& mesh):p(mesh),a(p.v.size()),b(p.i.size()){}
    ~FinishSurfaces(){
        size_t end=b;
        for(size_t i=b;i+2<p.i.size();i+=3){
            U x=p.i[i],y=p.i[i+1],z=p.i[i+2];
            V normal=cross(p.v[y].p-p.v[x].p,p.v[z].p-p.v[x].p);
            if(len2(normal)<=1.01e-24f)continue;
            p.i[end++]=x;p.i[end++]=y;p.i[end++]=z;
            for(U k:{x,y,z})if(!p.v[k].norm)p.v[k].norm=normpack(unit(normal*1.e7f));
        }
        p.i.resize(end);
        for(size_t i=a;i<p.v.size();++i){
            auto& n=p.v[i].norm;
            if(!n)n=normpack(Z);
            else{
                V q=normunpack(n);
                if(fabsf(len2(q)-1.f)>.0081f)n=normpack(unit(q));
            }
        }
    }
};

// The maxilla and the mandible are carved from this one set of sections.
// Deep sockets, the flaring cheekbones and the split nasal opening keep
// their silhouette as the figure turns into profile.
const Rings shape={
    {-.219f,.003f,.002f,-.104f},{-.217f,.019f,.018f,-.095f},
    {-.211f,.027f,.031f,-.085f},{-.190f,.048f,.062f,-.069f},
    {-.162f,.068f,.087f,-.054f},{-.143f,.074f,.088f,-.053f},
    {-.119f,.073f,.086f,-.055f},{-.093f,.072f,.085f,-.057f},
    {-.079f,.084f,.099f,-.042f},{-.068f,.117f,.115f,-.019f},
    {-.061f,.143f,.137f,.007f},{-.047f,.151f,.144f,.015f},
    {-.027f,.153f,.146f,.016f},{-.006f,.143f,.147f,.014f},
    {.034f,.138f,.148f,.014f},{.068f,.141f,.145f,.017f},
    {.099f,.129f,.138f,.022f},{.125f,.096f,.111f,.023f},
    {.151f,.057f,.062f,.022f},{.158f,.002f,.003f,.023f}
};
const Mat porcelain(0xbfac8a,.061f,78),patina(0xac774e,.042f,78),
          deepInk(0x100b10,.006f,34),warmInk(0x251711,.008f,34),
          shell(0xe6d8c1,.099f,78),cap(0xcb9d24,.153f,78);

// A short periodic spline defines the outline. The signed distance is
// cached in a fine local grid for continuous normals at the orbital rim.
struct Cutout {
    V start,span;int w,h;
    vector<float> values;
    Cutout(vector<V> points,int width,int height):w(width),h(height){
        V lo{1e4f},hi{-1.e4f};
        vector<V> q;
        int n=points.size();
        for(int i=0;i<n;++i)for(int k=0;k<6;++k){
            V a=Bestia::cardinal(points[(i+n-1)%n],points[i],points[(i+1)%n],points[(i+2)%n],k/6.f);
            q.push_back(a);lo=vmin(lo,a);hi=vmax(hi,a);
        }
        start=lo-V(.029f);span=hi-lo+V(.058f);
        values.reserve(w*h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            V a=start+V{i/float(w-1),j/float(h-1),.5f}*span;
            float r=1.f;bool inside=false;
            V u=q.back();
            for(V v:q) {
                V b=v-u,c=a-u;
                r=min(r,len2(c-b*sat(dot(c,b)/max(.0000000001f,len2(b)))));
                if((v.y>a.y)!=(u.y>a.y) && a.x<u.x+c.y*b.x/b.y)inside=!inside;
                u=v;
            }
            values.push_back(sqrtf(r)*(inside?-1.f:1.f));
        }
    }
    float operator()(float x,float z)const {
        float a=(x-start.x)*(w-1)/span.x,b=(z-start.y)*(h-1)/span.y;
        if(a<=0||b<=0||a>=float(w-1)||b>=float(h-1))return .036f;
        int i=int(a),j=int(b),k=j*w+i;
        auto at=[&](int u){return lerp(values[u],values[u+1],a-i);};
        return lerp(at(k),at(k+w),b-j);
    }
};
const Cutout nasal({
    {0,-.034f},{.006f,-.039f},{.0147f,-.055f},{.0202f,-.0718f},
    {.0186f,-.0786f},{.0136f,-.0789f},{.0085f,-.0731f},
    {.0029f,-.0651f},{-.0013f,-.0636f},{-.0091f,-.0749f},
    {-.0141f,-.0792f},{-.0192f,-.0771f},{-.0188f,-.0686f},
    {-.0134f,-.0527f},{-.0051f,-.0387f}
},137,151);
const Cutout joy({
    {.0108f,.015f},{.0161f,.0421f},{.0241f,.055f},{.048f,.0532f},
    {.0814f,.0451f},{.1012f,.0294f},{.1129f,.0099f},
    {.1088f,-.0109f},{.0984f,-.0202f},{.0748f,-.028f},
    {.051f,-.0304f},{.0284f,-.0276f},{.0169f,-.0169f}
},277,229);
const Cutout wish({
    {.0116f,.0161f},{.0158f,.0421f},{.0212f,.0607f},{.0269f,.0601f},
    {.0457f,.0508f},{.0762f,.0401f},{.0959f,.0336f},{.111f,.0178f},
    {.11f,-.0013f},{.0968f,-.0187f},{.0732f,-.0301f},
    {.0465f,-.0328f},{.0264f,-.0266f},{.0158f,-.0127f}
},277,229);

struct Face {
    bool quiet;
    float socket(float x,float z)const {
        float f=fabsf(x);
        float d=z-.0033f*(x>0?1.f:-1.f)*smooth(-.005f,.055f,z);
        return quiet?wish(f,d):joy(f,d);
    }
    float aperture(float x)const {
        float f=x/.068f;
        if(fabsf(f)>=1.f)return 0.f;
        return (quiet?.0116f:.0185f)*powf(max(0.f,1.f-sq(f)),.538f)*(1.f-.094f*f);
    }
    float smileLine(float x)const{
        float f=std::clamp(x/.068f,-1.f,1.f);
        return (quiet?-.1351f:-.1401f)+(quiet?.0171f:.0328f)*sq(f)
            +(quiet?.0032f:.0056f)*f-.0031f*cosf(2.38f*f);
    }
    float mouth(float x,float z)const{
        float y=fabsf(z-smileLine(x))-aperture(x);
        return max(y,fabsf(x)-.068f);
    }
    float base(float x,float z)const {
        float q=fabsf(x);
        float cheek=-.0151f*sqexp((q-.111f)/.0318f,(z+.041f)/.0194f);
        float nose=-.0178f*sqexp(x/.0132f,(z-.009f)/.049f)
                   -.0418f*sqexp(x/.0244f,(z+.0379f)/.0268f);
        float brow=-.011f*sqexp((q-.043f)/.057f,(z-.054f)/.0253f);
        float lip=-.0039f*sqexp(x/.0438f,(z+.113f)/.027f);
        return nose+cheek+brow+lip;
    }
    float carving(float x,float z)const {
        float d=socket(x,z),n=nasal(x,z),m=mouth(x,z);
        float orbital=.047f*smooth(.0031f,-.0127f,d)+.0354f*smooth(-.003f,-.0255f,d)
                     -.00191f*bell((d-.007f)/.006f);
        float notch=.0207f*smooth(.0017f,-.0041f,n);
        float corners=.0446f*smooth(.0024f,-.0061f,m)-.0018f*bell((m-.0031f)/.0031f);
        return base(x,z)+orbital+notch+corners;
    }
    V dots(float x,float z,float loft=0)const{
        return {x,fwd(shape,z,x,.721f)+carving(x,z)-loft,z};
    }
    V form(float u,float v)const{
        float a=tau*(u-.5f);
        // More material loops on the front of the head.
        a-=.627f*sinf(a);
        V q=cheek(shape,lerp(-.219f,.158f,v),a,.721f);
        float cover=smooth(-.29f,.49f,cosf(a));
        if(cover>.0f)q.y+=cover*carving(q.x,q.z);
        return q;
    }
    Mat dye(V p)const{
        float x=p.x,z=p.z;
        float o=socket(x,z),n=nasal(x,z),m=mouth(x,z);
        float d=min(o,min(n,m));
        float fibers=.042f*sinf(124.61f*x+8.f*z+1.31f*cosf(97.f*z))+.048f*sinf(529.34f*x+22.1f*z);
        float weather=smooth(.024f,-.004f,d)*.45f+.096f+fibers;
        weather+=.146f*sqexp((fabsf(x)-.093f)/.044f,(z+.041f)/.047f);
        // Oil darkens the brow arch. A little yellow remains at the
        // polished tip of the nose, with a cooler grey on the jaw.
        float patch=.063f*sinf(x*177.87f+2.14f*sinf(98.f*z))+.034f*cosf(z*189.21f+x*213.61f);
        float grain=.036f*sinf(x*1283.81f+z*131.f)*cosf(z*816.4f-.617f*x);
        float orbital=.30f*smooth(.032f,-.004f,o)+.149f*sqexp((fabsf(x)-.008f)/.049f,(z-.063f)/.061f);
        float ash=.122f*sqexp((fabsf(x)-.039f)/.061f,(z+.111f)/.053f);
        float wear=.961f+patch+grain-orbital-ash-.146f*smooth(.071f,.122f,z);
        Mat c=mix(porcelain,patina,sat(weather*.711f)).dim(max(wear,.36f));
        if(p.y>profile(shape,z).z)return c;
        if(d<.0043f){
            float rim=smooth(.0037f,-.001f,d);
            float deep=smooth(-.0007f,-.0102f,d);
            Mat shade=mix(warmInk,deepInk,.748f+.236f*deep);
            c=mix(c,shade,rim);
            if(rim>.64f)c.type=34;
        }
        return c;
    }
    void skull(Part& p)const{
        surface(p,[&](float u,float v){return form(u,v);},
              [&](float u,float v){return dye(form(u,v));},364,212);
    }
    void teeth(Part& p)const {
        const float xs[]={-.0543f,-.0378f,-.0136f,.0099f,.0332f,.0523f};
        const float widths[]={.0088f,.0109f,.0117f,.0104f,.0106f,.0083f};
        for(int i=0;i<6;i++)for(int sign:{1,-1}){
            if(sign<0&&(quiet||i==0||i==5))continue;
            float x=xs[i]+(sign<0?.0028f:0.f),w=widths[i];
            float h=aperture(x);
            float root=smileLine(x)+sign*h;
            float len=(sign>0?(quiet?1.013f:.924f):.583f)*h;
            len*=1.f+.083f*sinf(3.94f*i+.65f*sign);
            if(sign<0&&i==3)continue;
            float slope=(smileLine(x+.002f)-smileLine(x-.002f))/.004f;
            float depth=.0093f;
            float centerZ=root-sign*(len-.006f)*.5f;
            float y0=fwd(shape,centerZ,x,.721f)+base(x,centerZ);
            float spin=x*9.74f+.076f*sinf(7.13f*i);
            Pose place({x,y0+depth+.0032f,centerZ},spin);
            bool gilt=i==1&&sign>0;
            auto cusp=[&](float u,float v){
                float a=u*tau,b=PI*(v-.5f);
                auto power=[](float x,float s){return copysignf(powf(max(.0000001f,fabsf(x)),s),x);};
                float f=power(cosf(b),.462f);
                float dx=w*power(cosf(a),.48f)*f,dy=depth*power(sinf(a),.51f)*f;
                float dz=(.003f+.5f*len)*power(sinf(b),.536f)+slope*dx*.752f;
                return place({dx,dy,dz});
            };
            surface(p,cusp,[=](float u,float v){
                float age=.191f+.134f*sign*(v-.5f)+.052f*cosf(u*7.f+v*2.f);
                return mix(gilt?cap:shell,patina,age);
            },23,16);
        }
    }
};

// The moving whites sit over two soft, dark folds. When the white
// withdraws, the contour of the closed lid catches the blue skylight.
Pose lidPose(float x,float z,float open){
    float shut=1.f-open;
    return Pose({x,.0001f+.0291f*shut,z-.0023f*shut})*
        centered({},V{1,1,1.f-.129f*shut});
}
void closedLids(Part& p){
    for(float s:{-1.f,1.f}){
        auto fold=[&](float u,float v,float side){
            float x=(u-.5f)*2.f;
            float span=sqrtf(max(.0003f,1.f-x*x));
            float crease=-.0061f-.0021f*s*x+.0059f*x*x;
            float z=crease+v*span*(side>0?.0319f:-.0201f);
            float radius=sqrtf(max(.019f,1.f-x*x-sq((z+.0004f)/.0292f)));
            // The slit follows the cornea and closes on a curved line.
            float gap=.0243f*(1.f-v*1.301f)*(.84f+.16f*span);
            float y=-.0773f-.0267f*radius+gap+.0049f*s*x;
            return V{s*.0573f-.0053f+x*.0389f,y,z};
        };
        for(float side:{1.f,-1.f}){
            surface(p,[&](float u,float v){return fold(u,v,side);},
                [=](float u,float v){
                    float front=bell((u-.45f)/.477f);
                    float t=.037f+.134f*front+.723f*front*bell((v-.151f)/.114f);
                    if(v<.083f)t*=.089f;
                    Mat crease(0x0e090e,.006f,34);
                    Mat bevel(side>0?0x382f36:0x302b31,.012f,34);
                    return mix(crease,bevel,sat(t));
                },42,23,side>0?1:-1);
        }
    }
}

// Curved eye caps, a colored limbal ring, fine radial streaks and two
// reflected points. Set the white well behind the plane of the socket.
void drawEyes(Part& p,bool quiet){
    FinishSurfaces finish(p);
    for(float s:{-1.f,1.f}){
        float w=quiet?.034f:.0321f,h=quiet?.0241f:.0219f;
        auto eyeAt=[&](float x,float z,float lift=.0f){
            float q=max(.0051f,1.f-sq(x/(w*1.144f))-sq(z/(h*1.134f)));
            float y=-.0773f-.0267f*sqrtf(q)-lift;
            return V{s*.0573f+x,y+s*x*.129f,z+.0019f-s*x*.04f};
        };
        auto edge=[&](float u,float v){
            float t=(u-.5f)*PI;
            float x=w*sinf(t);
            float root=cosf(t);
            float y=quiet?.615f*sqrtf(max(0.f,root)):.909f*root;
            float rim=.134f*sq(sinf(t))-.079f*sinf(t)*s;
            float top=y+rim-.09f*sinf(t)*s*root;
            float bottom=-.89f*root+rim;
            float z=h*lerp(bottom,top,v);
            return eyeAt(x,z);
        };
        surface(p,edge,[=](float u,float v){
            float c=sq(2*u-1),a=.529f+.176f*sinf(PI*v)-.187f*c-.272f*smooth(.515f,1.f,v);
            return Mat(0xe4dddc,.072f,77).dim(a);
        },54,31);
        for(bool top:{false,true}){
            float k=top?1.f:-1.f;
            surface(p,[&](float u,float v){
                V q=edge(u,top?1:0);
                return q+V{0.f,.0091f*sq(v)-.0012f*sinf(PI*v),k*.0098f*v};
            },[&](float u,float v){return mix(Mat(0x20181b,.012f,34),deepInk,v);},42,11,top?1:-1);
        }
        float dx=(quiet?-.0051f:-.0063f)-s*.0015f;
        float dz=quiet?-.0027f:-.0004f;
        float r=quiet?.01717f:.0159f;
        auto lens=[&](float a,float f,float offset=.0f){
            float x=dx+cosf(a)*f*r,z=dz+sinf(a)*f*r;
            return eyeAt(x,z,.00056f+.00241f*(1.f-f*f)+offset);
        };
        surface(p,[&](float u,float v){return lens(tau*u,v);},
            [&](float u,float v){
                float a=u*tau;
                float detail=.084f*sinf(94*a+.5f*sin(2.f*a))+.134f*cosf(31.f*a+v*7.91f)+.062f*cosf(78.f*a+v*3.77f);
                float fade=sin(PI*sat((v-.47f)/.49f));
                Mat berry=mix(Mat(0x770e4a,.194f,76),Mat(0xd83a63,.169f,76),sat(.411f-.218f*sinf(a)+detail));
                berry=mix(berry,Mat(0xe46232,.173f,76),sat(.391f+detail*1.32f)*fade);
                berry=mix(berry,Mat(0x300c2b,.091f,76),smooth(.809f,.95f,v));
                if(quiet){
                    // The upper lid shades the iris. The lower edge catches
                    // the reflection from the flower in the palm below.
                    float shade=1.f-.494f*smooth(.014f,.917f,sinf(a)*v);
                    berry=berry.tint({.801f,.629f,.771f}).dim(shade);
                }
                return mix(Mat(0x0d0712,.051f,76),berry,smooth(.537f,.631f,v));
            },98,32,-1);
        p.ball(lens(2.218f,.624f,.00031f),{.0027f,.0011f,.0026f},glint.dim(.791f),16,12);
        p.ball(lens(1.84f,.707f,.00028f),.00091f,glint.dim(.731f),14,9);
        p.ball(lens(-1.035f,.688f,.00021f),.00114f,Mat(0xffcb65,.632f,76),14,9);
    }
}
void eyes(Part& p){drawEyes(p,false);}
void quietEyes(Part& p){drawEyes(p,true);}

// The colored flourishes are laid along the surface of the bone. Their
// widths vary continuously from the point to the belly of each stroke.
void flourish(Part& p,const Face& face) {
    const Mat sage(0x81b43b,.127f,78),berry(0x982873,.092f,78),
        leaf(0xc6ad25,.123f,78),ochre(0xe69a32,.134f,78),
        rouge(0xd34a49,.097f,78),clove(0x994e23,.063f,78);
    auto paint=[&](vector<V> spine,float radius,Mat dye,float loft=.00069f,float bias=0,int n=23){
        auto point=[&](float u,float v){
            V q=pathAt(spine,u),unitT=unit(pathAt(spine,u+.004f)-pathAt(spine,u-.004f));
            float a=2.f*v-1.f;
            float w=powf(max(.000021f,sinf(PI*sat(u))),.726f)*radius*1.068f;
            w*=1.f+bias*(1.f-2*u);
            q+=V{-unitT.y,unitT.x}*a*w;
            float crest=.00031f+loft*(1.09f-.994f*sq(a));
            return face.dots(q.x,q.y,crest);
        };
        surface(p,point,[&](float u,float v){
            float rim=powf(fabsf(2.f*v-1.f),3.2f);
            float rub=.044f*sinf(u*32.11f)*cosf(9.f*v);
            return mix(dye,clove,.129f+.684f*rim+rub).dim(.977f-.217f*rim);
        },n,6);
    };
    auto spot=[&](V at,float r,Mat m){
        surface(p,[&](float u,float v){
            V q=at+polar(tau*u,v*r);
            return face.dots(q.x,q.y,.00044f+.00047f*(1-v*v));
        },[&](float u,float v){return mix(m,patina,.531f*v*v);},15,4,-1);
    };
    for(float s:{-1.f,1.f}){
        // Yellow and purple curls over the sockets.
        float high=.0058f*s+(face.quiet?.002f:0.f);
        auto above=[&](float x,float z){return V{s*x,z+high};};
        paint({above(.004f,.057f),above(.018f,.071f),above(.042f,.077f),above(.064f,.073f),
               above(.066f,.063f),above(.055f,.059f),above(.049f,.064f),above(.055f,.068f),above(.059f,.065f)},
            .0033f,leaf,.00068f,.132f,49);
        paint({above(.007f,.062f),above(.021f,.080f),above(.039f,.089f),above(.054f,.09f)},
            .00247f,leaf,.00062f,-.134f);
        paint({above(.051f,.083f),above(.070f,.079f),above(.079f,.068f),above(.076f,.058f),
               above(.069f,.057f),above(.068f,.063f)},.00285f,berry,.00077f,.021f,29);
        paint({above(.066f,.078f),above(.084f,.062f),above(.091f,.043f)},.0033f,berry,.00091f,.298f);
        paint({{.0003f*s,.044f},{.0021f*s,.068f},{.008f*s,.087f},{.027f*s,.102f}},.00112f,sage);
        paint({{.005f*s,.079f},{.011f*s,.092f},{.018f*s,.098f}},.00331f,sage,.001f);
        spot(above(.034f,.066f),.00213f,leaf);
        // Three little flame shapes flare out over the zygomatic arch.
        paint({{.092f*s,-.0347f},{.112f*s,-.0207f},{.128f*s,-.003f}},.0033f,rouge,.00081f,-.43f);
        paint({{.081f*s,-.048f},{.104f*s,-.037f},{.122f*s,-.027f},{.134f*s,-.019f}},
            .00487f,ochre,.00076f,-.431f);
        paint({{.073f*s,-.0561f},{.095f*s,-.0501f},{.115f*s,-.0475f}},.00272f,rouge,.00065f,.21f);
        for(int i=0;i<17;i++){
            float f=i/16.f,a=lerp(-1.984f,.874f,f);
            float x=.057f+.0653f*cosf(a),z=.0041f+.0443f*sinf(a);
            if(face.socket(s*x,z)>.002f)spot({s*x,z},.00138f+.00037f*sinf(f*PI),clove.dim(.896f));
        }
        // Mirrored leaves and spirals at the tip of his chin.
        paint({{s*.005f,-.212f},{s*.0058f,-.199f},{s*.014f,-.189f},
               {s*.029f,-.187f},{s*.0321f,-.194f},{s*.024f,-.2001f},{s*.017f,-.197f},
               {s*.019f,-.1926f},{s*.0219f,-.195f}},.00279f,sage,.00091f,.198f,41);
        paint({{s*.006f,-.192f},{s*.016f,-.183f},{s*.029f,-.181f}},.002f,sage);
    }
    paint({{0,.071f},{-.0002f,.096f},{-.0041f,.108f}},.0024f,sage,.00081f);
    paint({{-.003f,-.189f},{-.0006f,-.181f},{.0041f,-.175f}},.00241f,sage,.00083f);
}

// An elliptical, tapered lock, with a second set of thinner filaments
// following the top-lit side. All the sections share a consistent frame.
void lock(Part& p,const vector<V>& points,float width,float depth,Mat pigment,V up,int slices,int sides,float seed) {
    auto shape=[&](float u,float v){
        float a=tau*u;
        V center=pathAt(points,v);
        V delta=unit(pathAt(points,v+.001f)-pathAt(points,v-.001f));
        V y=unit(up-delta*dot(up,delta)),x=cross(y,delta);
        float turn=.266f*sinf(v*3.38f+seed);
        float factor=.78f+.355f*sinf(v*PI*1.093f);
        factor*=powf(max(.00012f,1-smooth(.424f,.9999f,v)),.694f);
        float f=factor*(.994f+.033f*sinf(4*a+v*6.114f+seed));
        return center+f*(x*width*cosf(a+turn)+y*depth*sinf(a+turn));
    };
    surface(p,shape,[&](float u,float v){
        float streak=.94f+.147f*sinf(tau*4*u+v*1.04f+seed)+.13f*cosf(tau*u*3+seed);
        return pigment.dim(streak);
    },sides,slices);
}

void groom(Part& p){
    Rng rnd(1826);
    const Mat obsidian(0x0f1116,.008f,34),espresso(0x17171f,.013f,75),
        plum(0x232030,.017f,75),satin(0x302c3c,.019f,75);
    surface(p,[&](float u,float v){
        float a=tau*(u-.5f);
        float f=smooth(.38f,1.36f,fabsf(a)),g=smooth(1.27f,2.113f,fabsf(a));
        float b=v*(.901f+.811f*f+.507f*g+.058f*sinf(9*a));
        float r=1.f+.028f*sin(17.f*a+3.194f*b)+.024f*cosf(9.184f*a-1.084f*b);
        return V{.155f*r*sinf(a)*sin(b),.024f-.177f*r*cosf(a)*sinf(b),.018f+.157f*cosf(b)};
    },[&](float u,float v){return mix(obsidian,espresso,.47f+.413f*sinf(PI*89*u+2*v));},103,39,-1);
    // Flicks across the nape. Paired locks break up the edge of the cap.
    for(int i=0;i<37;i++){
        float a=1.197f+(tau-2.394f)*(i/36.f);
        float phase=.034f*cosf(a*8.5f);
        V d{sinf(a),-cosf(a),0.f},t=cross(Z,d);
        V u=V{0,.019f,.124f}+d*.096f,v=V{0,.017f,.064f}+d*.151f;
        V w=V{0,.022f,-.029f+phase}+d*rnd(.137f,.163f)+t*.019f;
        V y=V{0,.033f,rnd(-.111f,-.069f)+phase*.33f}+d*rnd(.094f,.146f)+t*.018f;
        V tip=y+t*rnd(.008f,.039f)+d*rnd(.003f,.041f)-Z*rnd(.0f,.038f);
        vector<V> q{u,v,w,y,tip};
        lock(p,q,.0249f,.0175f,rnd.yes()?obsidian:espresso,d,21,9,rnd(0,PI));
        for(auto& at:q)at+=d*.0146f;
        lock(p,q,.0042f,.0021f,plum,d,17,5,rnd(0,PI));
    }
    for(float s:{-1.f,1.f}){
        for(int j=0;j<12;j++){
            float f=j/11.f;
            float d=s*.014f*sinf(f*PI*4);
            vector<V> hair{
                {s*(.013f+.091f*f),-.051f+.103f*f,.141f},
                {s*(.059f+.077f*f),-.115f+.122f*f,.1371f},
                {s*(.114f+.042f*f),-.106f+.128f*f,.087f+.013f*cosf(6.81f*f)},
                {s*(.143f+.027f*f),-.067f+.111f*f,.018f+d},
                {s*(.153f+.011f*f),-.022f+.131f*f,-.018f+d},
                {s*(.138f+.017f*cosf(9*f)),.033f+.102f*f,-.070f+d},
                {s*(.141f+.021f*sinf(f*13.27f)),.071f+.091f*f,-.097f+.023f*cosf(j*1.81f)}
            };
            V up=unit(V{s,-.36f,0});
            lock(p,hair,rnd(.013f,.021f),.0145f,rnd.yes()?espresso:obsidian,up,24,10,rnd(0,PI));
            for(int k=0;k<3;k++){
                auto w=hair;
                for(auto &a:w)a+=up*(.0149f+.002f*k)+rnd.in(.0037f);
                lock(p,w,rnd(.00061f,.0037f),rnd(.0006f,.0021f),k?plum:satin,up,26,5,rnd(0,PI));
            }
        }
    }
    // Asymmetric part. The longest finger of hair skims the paint.
    for(float s:{-1.f,1.f})for(int j=0;j<9;j++){
        float f=j/8.f;
        float lift=s<0?.011f:0;
        float n=rnd(-.012f,.011f);
        vector<V> q={{-.011f+.022f*f,.016f+.068f*f,.152f},
            {-.014f+.016f*f,-.061f,.163f+.014f*f},
            {-.017f+.028f*s*f,-.116f,.124f+.028f*f},
            {-.007f+s*(.026f+.029f*f),-.132f+.014f*f,.090f+.043f*f+lift},
            {s*(.057f+.036f*f),-.129f+.016f*f,.076f+.031f*f+lift+n},
            {s*(.0911f+.031f*f),-.109f+.014f*f,.056f+.032f*f+lift+n}};
        if(s<0){
            q[3].x-=.034f;q[3].z+=.016f;
            q[4].x-=.037f;q[4].y+=.017f;q[4].z-=.004f;
            q[5].x-=.032f;q[5].y+=.032f;q[5].z-=.048f;
            q.push_back({-.1281f-.021f*f,-.066f+.026f*f,-.013f-.016f*f});
        }
        V up=unit(V{.209f*s,-1,.39f});
        lock(p,q,.013f,.011f,j%3?espresso:obsidian,up,26,10,rnd(0,PI));
        for(int i=0;i<5;i++){
            auto w=q;
            for(int l=0;l<q.size();l++)w[l]+=up*(.0103f+.0014f*i)+rnd.in(.0029f)+Z*rnd(-.005f,.005f);
            lock(p,w,rnd(.00042f,.00186f),.00077f,i?satin:plum,up,29,5,rnd(0,PI));
        }
    }
    for(int k=0;k<42;k++){
        float f=k/41.f,a=tau*f,dx=.0207f*cosf(a),dy=.013f*sinf(a);
        float z=rnd(-.016f,.011f)+.008f*sq(cosf(a));
        vector<V> q{{dx,-.096f+dy,-.191f+rnd.s(.006f)},{dx*1.17f,-.107f+dy,-.216f+rnd.s(.009f)},
                    {dx*.98f,-.109f+dy,-.231f},
                    {dx*.79f+rnd.s(.004f),-.107f+dy,-.244f+.471f*z},
                    {dx*.61f+rnd.s(.004f),-.104f+dy+rnd.s(.007f),-.254f+z}};
        lock(p,q,rnd(.0019f,.0058f),.003f,k%2?obsidian:espresso,-Y,15,6,rnd(0,PI));
        for(auto& v:q)v+=V{.002f*cosf(a),.0041f*sinf(a),0.f};
        lock(p,q,.00071f,.00076f,plum,-Y,16,4,rnd(0,PI));
    }
}


// Interlaced palm. In profile the last rows fray into a sparse, uneven
// fringe. A darker, finer inner weave grounds the light passing through.
// Woven palm. Most of the outer edge relaxes under its own weight.
// One stubborn corner curls back, over the left temple.
V brimPoint(float a,float v,float lift=0.f){
    float t=powf(max(v,0.f),2.08f);
    float r=.128f+.174f*v+t*(.0082f*sinf(5*a+.94f)+.0061f*cosf(9*a-.37f)+.0032f*sinf(23*a));
    float hook=powf(.5f+.5f*cosf(a+1.047f),13.f);
    float pinch=.023f*sq(sinf(a))-.009f*cosf(3*a-.27f)+.0083f*sinf(5*a+.76f)+.0034f*sinf(7*a+.132f);
    float load=-.022f-.012f*sinf(a-.25f);
    float z=.008f-.019f*sinf(PI*.817f*v)+(pinch+load)*t+.0341f*t*t*hook;
    return V{r*sinf(a),-.917f*r*cosf(a),z+lift};
}
void sombrero(Part& p){
    Rng rnd(27125);
    const Mat tea(0x806a40,.034f,79), straw(0xb7965c,.041f,79),
        honey(0xceba83,.061f,79),husk(0x583b24,.024f,34);
    auto base=brimPoint;
    surface(p,[&](float u,float v){
        float a=u*tau;
        return base(a,v*(.735f+.028f*cosf(a*31.f)+.072f*sinf(a*6.f)),0.f);
    },[&](float u,float v){return mix(husk,tea,.137f+.106f*sinf(PI*47*v));},123,18,-1);
    constexpr int radial=142,courses=22;
    for(int i=0;i<radial;i++){
        float a=tau*i/radial;
        float limit=rnd(.908f,1.021f)+.027f*sinf(a*6.f)+.029f*sinf(a*17.f+1.54f);
        if(rnd.yes(.079f))limit*=.837f;
        float width=rnd(.586f,.882f);
        float pinch=rnd(.19f,.75f);
        Mat dye=mix(tea,honey,rnd(.04f,.861f));
        auto strip=[&](float u,float v){
            float w=(v-.5f)*width*tau/radial;
            float t=limit*u;
            float cut=smooth(limit-.082f,limit,t);
            float theta=a+.274f*t+.0062f*sinf(t*9.04f+i*1.584f)+.014f*sinf(t*6.64f);
            float lift=.00239f*cosf(t*PI*courses+i*PI)-.00055f*sq(2*v-1)+.005f*cut*sinf(6.12f*i);
            return base(theta+w*(1-cut*pinch),t,lift);
        };
        surface(p,strip,[&](float u,float v){return dye.dim(.87f+.112f*sinf(PI*v)-.079f*cosf(u*34));},37,2);
        if(rnd.yes(.49f)){
            V a0=strip(.921f,.56f),end=strip(.982f,.45f);
            V tip=lerp(a0,end,rnd(1.19f,1.984f))+rnd.in(.0037f)-Z*rnd(.002f,.014f);
            lock(p,{a0,end,tip},.0018f,.00071f,mix(straw,honey,rnd.f()),Z,8,4,rnd.f());
        }
    }
    for(int i=0;i<courses;i++){
        float t=float(i)/courses;
        Mat dye=mix(tea,honey,rnd(.137f,.913f));
        float width=rnd(.529f,.872f);
        auto weft=[&](float u,float v){
            float a=tau*u;
            float t0=t+(v-.5f)*width/courses+.003f*cosf(a*14+i*.7f);
            float z=-.00236f*cosf(PI*(i+radial*u))-.0004f*sq(2*v-1);
            return base(a+.274f*t0+.014f*sinf(t0*6.64f),t0,z);
        };
        if(i<19){
            surface(p,weft,[&](float u,float v){return dye.dim(.813f+.14f*sinf(PI*v)+.054f*cosf(tau*48*u));},
                radial*2,2,-1);
        }else{
            int k=0;
            while(k<radial){
                int stop=min(radial,k+rnd.i(7,29));
                if(rnd.yes(.56f-(i-19)*.117f)){
                    auto piece=[&](float u,float v){return weft(lerp(k,stop,u)/radial,v);};
                    surface(p,piece,[&](float u,float v){return dye.dim(.811f+.129f*sinf(PI*v));},(stop-k)*2,2,-1);
                }
                k=stop;
            }
        }
    }
    p.ring({0,.0f,.008f},X*.132f,Y*.122f,.017f,husk,59,9);
    auto crown=[](float u,float v){
        float a=tau*u;
        float r=.157f-.047f*v-.009f*cosf(4.f*a-.57f)*v+.0018f*cosf(17.f*v*PI)*cosf(42.f*a);
        return V{r*sinf(a),-.944f*r*cosf(a)+.021f*v,.136f*v+.0043f*sinf(7*a+v*3.12f)};
    };
    surface(p,crown,[&](float u,float v){
        float k=.298f+.414f*sinf(PI*36*v)*cosf(39*tau*u+v*18.f)+.123f*sinf(u*tau*63);
        return mix(tea,honey,sat(k));
    },167,67);
    // The top is woven into the crown and slightly pinched lengthwise.
    surface(p,[&](float u,float v){
        float a=tau*u;
        V q=lerp(crown(u,1.f),V{-.0041f,.029f,.128f},v);
        float height=.0137f*sinf(PI*powf(max(.0f,v),.611f));
        q.z+=height+.0012f*cosf(32.f*PI*v)*sinf(31.f*a)*(1.f-v);
        return q;
    },[&](float u,float v){
        float a=tau*u;
        float k=.254f+.281f*sinf(30*PI*v)*cosf(37*a+v*18.9f)+.116f*sinf(56*a);
        return mix(tea,straw,sat(k));
    },122,42);
    for(int i=0;i<31;i++){
        float t=.092f+.0293f*i;
        auto band=[&](float u,float v){
            V a=crown(u,t+(v-.5f)*.024f);
            return a+.0031f*unit(a.xy())*(.59f+.21f*cosf(39*tau*u+i*PI));
        };
        Mat dye=mix(straw,tea,rnd.f());
        surface(p,band,[&](float u,float v){return dye.dim(.809f+.147f*cosf(u*tau*39.f+i*PI));},137,1);
    }
}
void smile(Part& p){Face{false}.teeth(p);}
void sculpt(Part& p,bool quiet){
    Face f{quiet};f.skull(p);f.teeth(p);flourish(p,f);groom(p);
}
void boneFace(Part& p){sculpt(p,false);}
void portrait(Part& p,bool quiet){
    FinishSurfaces finish(p);
    Face f{quiet};f.skull(p);f.teeth(p);flourish(p,f);
    size_t first=p.v.size();
    groom(p);
    Pose angle=quiet?hinge({},-.482f,.198f,-.137f):hinge({},-.593f,.157f,.198f);
    Pose hat=Pose({-.002f,.059f,.117f})*angle;
    // Seat the crown over his hair, keeping the loose locks under the brim.
    for(size_t i=first;i<p.v.size();++i){
        auto& v=p.v[i];V d=v.p-hat.p;
        float x=dot(d,hat.x),y=dot(d,hat.y)/.917f,z=dot(d,hat.z);
        float r=sqrtf(x*x+y*y);
        float a=atan2f(x,-y);
        float ceiling=brimPoint(a,sat((r-.128f)/.174f)).z-.0067f;
        float fit=smooth(.103f,.131f,r)*max(.0f,z-ceiling);
        if(fit>0)v.p=v.p-hat.z*fit;
    }
    Part strawHat;sombrero(strawHat);
    p.append(strawHat,hat);
    closedLids(p);
}
void crown(Part& p){portrait(p,false);}
void blessing(Part& p){portrait(p,true);}
} // Viaje::Calaca
