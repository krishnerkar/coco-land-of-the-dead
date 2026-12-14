#include "room.hpp"
using namespace Mirador;
// One pass per sample for the plaster surface and its illumination clock.
// Input is BGRA from the actual 4K movie. No additional camera is fitted.
struct Study:Sensor{
    Kernel project;Texture negative;
    Study(NSString* root,int width):Sensor(root,0){
        set(width,2.01f,1);project=kernel("restoreLight");
        negative=texture(W,H,BGRA,1,false,true);
    }
    void material(World& world,Carta::Shot& shot,int frame,int spp,const vector<uint8_t>& video){
        float mark=(frame+.5f)/24;
        [negative replaceRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0 withBytes:video.data() bytesPerRow:W*4];
        float a=shot.marks[frame].t,b=shot.marks[frame+1].t;
        Command previous=nil;
        // Stratify the moving lens and keep the first sample at mid-shutter.
        vector<int> order;
        for(int i=0;i<spp;i++)order.push_back(i);
        std::sort(order.begin(),order.end(),[](int i,int j){return radicalInverse(i,5)<radicalInverse(j,5);});
        vector<int> shutter(spp);
        for(int i=0;i<spp;i++)shutter[order[i]]=(i+spp/2)%spp;
        for(int i=0;i<spp;i++){@autoreleasepool{
            float offset=((shutter[i]+.5f)/spp-.5f)*shot.shutter;
            float now=.5f*(a+b)+offset*(b-a);
            Camera c=shot.view(now);
            world.animate(now);
            V shift=V{radicalInverse(i+1,2)-.5f,radicalInverse(i+1,3)-.5f};
            V iris=polar(i*2.399963f,sqrtf((float(i)+.5f)/spp));
            View v(c,W,H,now,shift,iris,lod,quality);
            v.air.v.z=mark+offset/24;
            v.extra=Q(i,spp,0,0);
            Pose stage=world.assets[152].animated[0].pose()*Viaje::origin;
            auto instrument=stage*Viaje::body(now+.126f)*Viaje::Chico::stick;
            v.wind=Q(instrument(Carta::hole),1.f);
            visible.gather(world,v,lod);
            Command cmd=[queue commandBuffer];
            draw(cmd,v,upload(visible.slots),false);
            run(setup(cmd,kSculpt,{geoNorm,zBuffer,stone,sculpt},&v),sculpt);
            if(i+1==spp){
                auto pass=setup(cmd,project,{negative,stone,output});
                [pass setBytes:&mark length:4 atIndex:0];run(pass,output);
            }
            [cmd commit];if(previous)awaitGPU(previous);
            previous=cmd;
        }}
        awaitGPU(previous);
    }
};
int main(int argc,char**argv){@autoreleasepool{
    if(argc!=5){fprintf(stderr,"usage: morning source-directory output-width samples-per-frame directory-or-dash\n");return 1;}
    NSString* dir=[NSString stringWithUTF8String:argv[1]];
    std::ifstream f(path(dir,@"flight.txt"));
    Carta::Shot shot;ensure(shot.read(f)&&shot.n==564,"flight timing");
    int w=atoi(argv[2]),spp=atoi(argv[3]);string out=argv[4];bool motion=out=="-";
    ensure(spp>0,"shutter samples");
    Time all;
    Study g(dir,w);Mundo scene;World& world=scene.world;
    Carta::instrument(world);Carta::cameo(world);Viaje::memory(world);
    g.prepare(world);
    auto track=[&](float t){return shot.view(t);};
    g.visible.lock(world,g.W,g.H,g.lod,track,shot.marks[0].t,shot.marks[shot.n].t,42);
    all.log("Locked the original 564-frame camera and visibility");
    vector<uint8_t> original(w*g.H*4);
    size_t raw=original.size();
    for(int i=0;i<shot.n;i++){@autoreleasepool{
        size_t got=fread(original.data(),1,raw,stdin);ensure(got==raw,"movie input");
        if(!motion&&std::find(shot.frames.begin(),shot.frames.end(),i)==shot.frames.end())continue;
        if(motion&&((i>=157&&i<250)||i>522)){
            ensure(fwrite(original.data(),1,raw,stdout)==raw,"RGB stream");
        }else{
            g.material(world,shot,i,spp,original);
            if(motion){
                auto picture=g.pixels();ensure(fwrite(picture.data(),1,raw,stdout)==raw,"RGB stream");
            }else g.save(out+"/Study_"+std::to_string(i+1)+".png");
        }
        if(i%12==0||i==563)fprintf(stderr,"Shot %d/564  ·  %.3fs\n",i+1,all.t());
    }}
    all.log("Study exposed");
}}
