#pragma once
#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#define Pattern LuzTilePattern
#include "metal.hpp"
#include "marks.hpp"
#undef Pattern
#include <optional>
#include <memory>
#include <atomic>
#include <set>

namespace Mirador{
constexpr int lengthFrames=2160;
constexpr float aspect=160.f/67.f;
static int even(float h){return 2*max(1,int(roundf(h/2)));}
static string path(NSString* root,NSString* child){
    return [root stringByAppendingPathComponent:child].fileSystemRepresentation;
}
struct Moment{
    int number=1,cut=1;
    float time=0,speed=0;
    Camera camera;
};
struct Reel {
    vector<Moment> movie;
    vector<int> cards;
    vector<string> names,titles;
    explicit Reel(NSString* root){
        std::ifstream f(path(root,@"marks.txt"));
        int cut=0;
        Carta::Shot segment;
        while(f>>cut){
            ensure(segment.read(f),"camera track");
            for(int i=0;i<segment.n;i++){
                auto &a=segment.marks[i],&b=segment.marks[i+1];
                float t=(a.t+b.t)*.5f;
                Moment m{int(movie.size()+1),cut,t,(b.t-a.t)*24,segment.view(t)};
                movie.push_back(m);
            }
        }
        ensure(movie.size()==lengthFrames,"camera table duration");
        std::ifstream d(path(root,@"titles.txt"));
        string t;
        while(getline(d,t)&&!t.empty())titles.push_back(t);
        std::ifstream cardsFile(path(root,@"cards.txt"));
        int j;
        while(cardsFile>>j){
            cardsFile.get();
            getline(cardsFile,t);cards.push_back(j);names.push_back(t);
        }
        ensure(titles.size()==18&&names.size()==16&&cards[2]==532,"marks");
    }
    int closest(int frame)const{
        int best=0;
        for(int i=1;i<cards.size();i++)if(abs(cards[i]-frame)<abs(cards[best]-frame))best=i;
        return best;
    }
    int step(int frame,int direction)const{
        int i=closest(frame);
        if(direction<0){
            if(cards[i]>=frame)i--;
        }else if(cards[i]<=frame)i++;
        return cards[(i+cards.size())%cards.size()];
    }
    Moment at(int frame)const{return movie[std::clamp(frame,1,lengthFrames)-1];}
};

static V swivel(V v,V axis,float theta){
    float cp=cosf(theta),sp=sinf(theta);
    return v*cp+axis*dot(axis,v)*(1-cp)+cross(axis,v)*sp;
}
struct Operator {
    Moment state{};
    V start{},velocity{};
    float startFocus=1;
    std::set<int> keys;
    bool altered=false,boost=false,precision=false;
    void rest(){keys.clear();velocity=V();boost=precision=false;}
    void set(Moment m){
        rest();state=m;start=m.camera.eye;startFocus=max(.14f,m.camera.focus);
        altered=false;
    }
    void touch(){
        Camera& c=state.camera;
        altered=true;c.fade=1;
        // A free camera navigates with a deep focus. Keep the lens and the mood.
        c.aperture=0;
    }
    float scale()const{
        return std::clamp(.54f*startFocus+.42f*dist(start,state.camera.eye),.20f,78.f);
    }
    float speed()const{return scale()*(boost?7.5f:precision?.1125f:1.f);}
    void move(V delta,bool dolly=false){
        Camera& c=state.camera;
        V f=unit(c.target-c.eye);
        if(len2(c.eye+delta)>3600.f*3600.f)return;
        touch();c.eye+=delta;
        if(dolly)c.focus=std::clamp(c.focus-dot(delta,f),.15f,1200.f);
        c.target=c.eye+f*max(c.focus,1.f);
    }
    void drag(float x,float y,float width,int mode){
        Camera& c=state.camera;
        View v(c,1920,804,state.time);
        float dx=x*2*v.right.w/width,dy=y*2*v.right.w/width;
        V f=v.forward.v,r=v.right.v,u=v.up.v;
        float range=std::clamp(c.focus,.152f,460.f);
        if(mode==2){move((-r*dx+u*dy)*range);return;}
        // Orbit with the subject under the lens, or turn about the camera itself.
        V point=c.eye+f*range;
        float yaw=atanf(dx),pitch=atanf(dy);
        V pivot=fabsf(f.z)<.88?Z:u;
        V nr=swivel(r,pivot,yaw);
        V nf=unit(swivel(swivel(f,pivot,yaw),nr,pitch));
        if(length(nf.xy())<.00017f)return;
        V xaxis=unit(cross(nf,Z)),yaxis=cross(xaxis,nf);
        touch();
        c.bank=atan2f(dot(nr,yaxis),dot(nr,xaxis))*(180/PI);
        if(mode==0)c.eye=point-nf*range;
        c.target=c.eye+nf*max(range,1.f);
    }
    void dolly(float amount){
        Camera& c=state.camera;
        amount=std::clamp(amount,-.326f,.326f);
        move(unit(c.target-c.eye)*(amount*speed()),true);
    }
    void zoom(float steps){
        touch();float& angle=state.camera.fov;
        angle=std::clamp(angle*expf(-steps),9.f,119.f);
    }
    bool tick(float dt,bool direct){
        Camera& c=state.camera;
        View v(c,1920,804,state.time);
        V drift=v.forward.v*(keys.count('w')?1.f:0.f)-v.forward.v*(keys.count('s')?1.f:0.f)
                +v.right.v*(keys.count('d')?1.f:0.f)-v.right.v*(keys.count('a')?1.f:0.f)
                +Z*(keys.count('e')?1.f:0.f)-Z*(keys.count('q')?1.f:0.f);
        bool active=len2(drift)>1.e-6;
        V goal=active?unit(drift)*speed():V();
        float decay=direct?0:expf(-(active?18.f:22.f)*dt);
        velocity=lerp(goal,velocity,decay);
        if(len2(velocity)<1.e-6){velocity=V();return false;}
        move(velocity*dt);
        return true;
    }
};
static NSImage* imageFrom(id<MTLTexture> tex){
    size_t w=tex.width,h=tex.height;
    // Each presentation must own its pixels while the sensor accumulates the next.
    NSMutableData *data=[NSMutableData dataWithLength:w*h*4];
    [tex getBytes:data.mutableBytes bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
    CGDataProviderRef provider=CGDataProviderCreateWithCFData((__bridge CFDataRef)data);
    auto space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGImageRef image=CGImageCreate(w,h,8,32,w*4,space,
        uint32_t(kCGBitmapByteOrder32Little)|kCGImageAlphaNoneSkipFirst,provider,NULL,true,kCGRenderingIntentDefault);
    NSImage *pic=[[NSImage alloc] initWithCGImage:image size:NSMakeSize(w,h)];
    CGImageRelease(image);CGColorSpaceRelease(space);CGDataProviderRelease(provider);
    return pic;
}
struct Pair {
    NSImage* lit=nil;
    NSImage* gray=nil;
    bool complete=false;
};
struct Sensor:Engine {
    Kernel kSculpt;
    Texture stone,sculpt;
    int samples=0;
    Sensor(NSString* root,int tracing=0):Engine(path(root,@"Mirador.metal").c_str(),tracing){
        kSculpt=kernel("plaster");
    }
    void set(int width,float detail,float shading){
        lod=detail;
        if(width!=W || quality!=shading || !stone){
            quality=shading;W=0;size(width,even(width/aspect));
            stone=texture(W,H);sculpt=texture(W,H,BGRA,1,false,true);
        }
        samples=0;
    }
    void expose(World& world,const Moment& m,int stop,bool justClay=false,int maxSamples=24){
        if(!samples)world.animate(m.time);
        Command before=nil;
        while(samples<stop){@autoreleasepool{
            int i=samples++;
            V shift{},iris{};
            if(i>0){
                shift=V{radicalInverse(i+1,2)-.5f,radicalInverse(i+1,3)-.5f};
                iris=polar(2.399963f*i,sqrtf(radicalInverse(i,3)));
            }
            View v(m.camera,W,H,m.time,shift,iris,lod,quality);
            v.extra=Q(i,maxSamples,float(rays.level),0);
            Command cb=[queue commandBuffer];
            if(!justClay){
                sample(cb,world,v,i);
                if(samples==stop)finish(cb,v);
            }else{
                visible.gather(world,v,lod);
                draw(cb,v,upload(visible.slots),false);
            }
            run(setup(cb,kSculpt,{geoNorm,zBuffer,stone,sculpt},&v),sculpt);
            [cb commit];if(before)awaitGPU(before);before=cb;
        }}
        if(before)awaitGPU(before);
    }
    vector<uint8_t> plate(float split){
        if(split<=0.f)return pixels();
        vector<uint8_t> b(W*H*4);
        [sculpt getBytes:b.data() bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
        if(split>=1.f)return b;
        auto a=pixels();int cut=roundf(split*W);
        for(int y=0;y<H;y++)memcpy(b.data()+(y*W+cut)*4,a.data()+(y*W+cut)*4,(W-cut)*4);
        return b;
    }
    bool exportPNG(NSURL* url,float split){
        auto b=plate(split);
        auto s=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto ctx=CGBitmapContextCreate(b.data(),W,H,8,W*4,s,uint32_t(kCGImageAlphaPremultipliedFirst)|kCGBitmapByteOrder32Little);
        if(!ctx){CGColorSpaceRelease(s);return false;}
        auto img=CGBitmapContextCreateImage(ctx);
        auto st=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,CFSTR("public.png"),1,nullptr);
        bool ok=false;
        if(st){CGImageDestinationAddImage(st,img,nullptr);ok=CGImageDestinationFinalize(st);CFRelease(st);}
        CGImageRelease(img);CGContextRelease(ctx);CGColorSpaceRelease(s);
        return ok;
    }
};
struct Stage{
    std::unique_ptr<Sensor> lens;
    std::unique_ptr<Mundo> city;
    std::atomic_bool ready{false};
    void create(NSString* root,int trace=0){
        lens=std::make_unique<Sensor>(root,trace);
        city=std::make_unique<Mundo>();
        auto& w=city->world;
        Carta::instrument(w);Carta::cameo(w);Viaje::memory(w);
        lens->prepare(w);ready=true;
    }
    Pair proof(const Moment& m,int width,int from,int to,float detail,float shade,bool present=true){
        Sensor& g=*lens;
        if(!from || width!=g.W || from!=g.samples)g.set(width,detail,shade);
        g.expose(city->world,m,to);
        Pair p{};
        if(present){p.lit=imageFrom(g.output);p.gray=imageFrom(g.sculpt);}
        p.complete=true;return p;
    }
};
}
