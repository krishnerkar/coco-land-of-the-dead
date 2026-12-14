#include "vulkan.hpp"
#include "marks.hpp"
#include "freeze.hpp"
int main(int argc,char **argv){{
    if(argc!=10){fprintf(stderr,"usage: project marks width height rt lod shader lock record[- or folder] guitar\n");return 1;}
    std::ifstream in(argv[1]);ensure(bool(in),"marks file");
    int W=atoi(argv[2]),H=atoi(argv[3]),rt=atoi(argv[4]);
    float lod=atof(argv[5]);bool lock=atoi(argv[7]);string dir=argv[8];
    Time all;Engine gpu(argv[6],rt);
    Mundo scene;World &world=scene.world;
    if(atoi(argv[9])&1)Carta::instrument(world);
    if(atoi(argv[9])&2)Carta::cameo(world);
    if(atoi(argv[9])&1)Viaje::memory(world);
    // A clean second exposure from exactly the same seat, focus and clock.
    // Hold the empty seat in the reflection and on the camera negative.
    if(atoi(argv[9])&4){
        world.motion.emplace_back([&world](float){
            for(auto& a:world.assets)
                if(a.name.find("El Mirador  /  Héctor")==0)a.animated.clear();
        });
    }
    // Only the negative requests the high depth buffer. The app, interactive
    // exploration and stills keep their own BGRA8 preview path.
    const char* bitDepth=std::getenv("LUZ_DEPTH");
    gpu.deepPrint=dir=="-" && bitDepth && string(bitDepth)=="16";
    if(gpu.deepPrint)fprintf(stderr,"Deep negative %d x %d RGBA16\n",W,H);
    if(FILE *f=fopen("scene.geo","rb")){
        Transfer stream{f,false};stream.graph(world);fclose(f);
        fprintf(stderr,"Mac scene imported, %zu lights, %zu solids, %zu clouds\n",world.lights.size(),world.blocks.size(),world.mist.size());
    }else ensure(false,"original geometry");
    gpu.prepare(world);gpu.size(W,H);gpu.lod=lod;all.log("Ready");
    Carta::Shot shot;
    while(shot.read(in)){
        auto track=[&](float time){return shot.view(time);};
        if(lock)gpu.visible.lock(world,W,H,lod,track,shot.marks[0].t,shot.marks[shot.n].t,std::clamp(2+shot.n/5,9,42));
        Time timer;
        int complete=0;
        for(int i:shot.frames){{
            float a=shot.marks[i].t,b=shot.marks[i+1].t;
            gpu.render(world,track,.5f*(a+b),shot.spp,shot.shutter*(b-a));
            if(dir=="-"){
                size_t n=fwrite(gpu.readback.p,1,gpu.readback.cap,stdout);ensure(n==gpu.readback.cap,"video pipe");
            }else ensure(false,"expected stdout");
            ++complete;
            if(complete==1||complete==shot.frames.size()||complete%12==0)
                fprintf(stderr,"%s %d/%lu  %.3fs/frame  %.2fs total\n",shot.name.c_str(),complete,shot.frames.size(),timer.t()/complete,all.t());
        }}
    }
    all.log("Complete");
}}
