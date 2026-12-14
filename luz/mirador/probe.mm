#include "room.hpp"
#include <iomanip>
using namespace Mirador;

static bool check(Reel& r,NSString* root){
    std::ifstream f(path(root,@"cameras.tsv"));string line;
    getline(f,line);
    float shift=0,lens=0,timing=0;
    for(int i=1;i<=2160;i++){
        float a[22];for(float& v:a)f>>v;
        ensure(f.good(),"reference camera");
        Moment m=r.at(i);
        View v(m.camera,3840,1608,m.time);
        ensure(m.number==a[0]&&m.cut==a[1],"camera index");
        shift=max({shift,dist(v.eye.v,{a[3],a[4],a[5]}),dist(v.right.v,{a[6],a[7],a[8]}),
                    dist(v.up.v,{a[9],a[10],a[11]}),dist(-v.forward.v,{a[12],a[13],a[14]})});
        lens=max({lens,fabsf(18/v.right.w-a[15]),fabsf(m.camera.focus-a[16]),fabsf(m.camera.aperture-a[17])});
        timing=max(timing,fabsf(m.time-a[2]));
    }
    fprintf(stderr,"Checked 2160 camera samples. Max position and direction %.9g, lens %.9g, clock %.9g\n",shift,lens,timing);
    ensure(shift<.00005&&lens<.0001&&timing<.00005,"camera drift");
    Operator a;
    for(int k:r.cards){
        auto m=r.at(k);a.set(m);
        float ref=a.scale();
        for(int j=0;j<100;j++){
            a.drag(2,-1.5,1130,0);a.drag(-.5,.5,1130,1);
            a.drag(-.3,.3,1130,2);a.dolly(.001);a.zoom((j%2?1:-1)*.012);
            a.keys.insert('a');a.keys.insert('w');a.tick(.02,false);
        }
        a.keys.clear();for(int j=0;j<133;j++)a.tick(.02,false);
        auto c=a.state.camera;View v(c,1920,804,m.time);
        ensure(len2(a.velocity)==0&&dist(m.camera.eye,c.eye)>.01*ref&&a.altered,"free camera");
        ensure(std::isfinite(c.eye.x)&&fabsf(length(v.forward.v)-1)<.001&&fabsf(length(v.right.v)-1)<.001&&fabsf(dot(v.up.v,v.forward.v))<.001,"invalid view");
        ensure(r.step(r.step(k,1),-1)==k,"postcard stepping");
    }
    return true;
}
int main(int argc,char**argv){@autoreleasepool{
    if(argc<5){fprintf(stderr,"probe resources output {still|clay|test|motion} width frame ...\n");return 1;}
    NSString* root=[NSString stringWithUTF8String:argv[1]];
    NSString* out=[NSString stringWithUTF8String:argv[2]];
    string fn=argv[3];int w=atoi(argv[4]);
    Reel r(root);check(r,root);
    if(fn=="test")return 0;
    Time t;Stage a;
    a.create(root,NSProcessInfo.processInfo.environment[@"TRACE_LEVEL"].intValue);
    t.log("Set ready");
    if(fn=="motion"){
        Operator cam;cam.set(r.at(532));cam.keys.insert('d');
        Time m;
        for(int j=0;j<48;j++){@autoreleasepool{
            cam.tick(1./48.,false);
            auto image=a.proof(cam.state,w,0,1,.386,.632);
            ensure(image.gray!=nil&&image.lit!=nil,"metal output");
        }}
        fprintf(stderr,"48 live frames at %d in %.3f seconds. %.1f fps\n",w,m.t(),48./m.t());
        return 0;
    }
    if(fn=="clay"){
        ensure(argc==9,"specify first last samples lod");
        int first=atoi(argv[5]),end=atoi(argv[6]),spp=atoi(argv[7]);float lod=atof(argv[8]);
        auto &g=*a.lens;
        ensure(first>=1&&first<=end&&end<=2160,"range");
        int k=first;
        while(k<=end){
            int last=k;
            while(last<end&&r.at(last+1).cut==r.at(k).cut)last++;
            auto camera=[&](float t){
                auto a=r.movie.begin()+k-1,b=r.movie.begin()+last;
                auto it=std::lower_bound(a,b,t,[](const Moment& m,float time){return m.time<time;});
                if(it==b)--it;
                if(it!=a&&fabsf((it-1)->time-t)<fabsf(it->time-t))--it;
                return it->camera;
            };
            g.set(w,lod,1);
            g.visible.lock(a.city->world,w,g.H,lod,camera,r.at(k).time,r.at(last).time,42);
            for(int j=k;j<=last;j++){@autoreleasepool{
                Moment m=r.at(j);m.camera.aperture=0;
                g.set(w,lod,1);g.expose(a.city->world,m,spp,true,spp);
                auto b=g.plate(1);
                ensure(fwrite(b.data(),1,b.size(),stdout)==b.size(),"output stream");
                if(j==first||j==end||j%12==0)fprintf(stderr,"%d/%d · %.3f s/frame\n",j,end,(t.t()-2.4)/(j-first+1));
            }}
            g.visible.unlock();k=last+1;
        }
        return 0;
    }
    for(int i=5;i<argc;i++){@autoreleasepool{
        int k=atoi(argv[i]);Moment m=r.at(k);
        if(k<0){
            Operator c;c.set(r.at(-k));
            c.drag(.22*w,.026*w,w,0);
            c.dolly(.267);m=c.state;
        }
        auto pic=a.proof(m,w,0,12,1.23,1);
        auto url=[NSURL fileURLWithPath:[out stringByAppendingPathComponent:[NSString stringWithFormat:@"%d.png",k]]];
        auto b=[NSURL fileURLWithPath:[out stringByAppendingPathComponent:[NSString stringWithFormat:@"%d-clay.png",k]]];
        ensure(a.lens->exportPNG(url,0)&&a.lens->exportPNG(b,1),"PNG");
        auto c=[NSURL fileURLWithPath:[out stringByAppendingPathComponent:[NSString stringWithFormat:@"%d-pair.png",k]]];
        ensure(a.lens->exportPNG(c,.495),"pair");
        fprintf(stderr,"Frame %d finished %.2fs\n",k,t.t());
    }}
}}
