#pragma once
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#include "space.hpp"
using Texture=id<MTLTexture>;using Buffer=id<MTLBuffer>;using Command=id<MTLCommandBuffer>; using Compute=id<MTLComputeCommandEncoder>;
using Kernel=id<MTLComputePipelineState>;using Pipe=id<MTLRenderPipelineState>;using Pass=id<MTLRenderCommandEncoder>;
constexpr MTLPixelFormat RGBA=MTLPixelFormatRGBA16Float;
constexpr MTLPixelFormat DEPTH=MTLPixelFormatDepth32Float;
constexpr MTLPixelFormat BGRA=MTLPixelFormatBGRA8Unorm;
static void ensure(bool ok,const char* msg,NSError* error=nil){
    if(!ok){fprintf(stderr,"Failed %s%s%s\n",msg,error?" - ":"",error?error.localizedDescription.UTF8String:"");exit(3);}
}
static void awaitGPU(Command cmd){
    [cmd waitUntilCompleted];ensure(cmd.status==MTLCommandBufferStatusCompleted,"GPU command",cmd.error);
}
static float radicalInverse(U n,int base){
    float inv=1.f/base,weight=inv,sum=0;while(n){sum+=weight*(n%base);n/=base;weight*=inv;}return sum;
}
struct Engine{
    id<MTLDevice> device;id<MTLCommandQueue> queue;id<MTLLibrary> lib;
    Pipe pShape,pStars,pGlass;
    id<MTLDepthStencilState> dsShape,dsStars;
    Kernel kNoise,kBake,kProp,kAir,kLit,kSum,kShrink,kGrow,kGrade;
    Buffer vertices,indices,dots,starts,list,lamps;
    Texture blocks,gi,mist,noise;
    int W=0,H=0;
    Texture geoColor,geoNorm,zBuffer,skyView,lit,sum,output;
    Texture levels[9];
    int steps=7;
    Visible visible;
    float lod=1,quality=1; double cumulative=0;
    bool logged=false;
    bool deepPrint=false; // RGBA16 UNORM after the display transform. Defaults to BGRA8 for previews.
    id<MTLFunction> function(const char* name){auto f=[lib newFunctionWithName:[NSString stringWithUTF8String:name]];ensure(f!=nil,name);return f;}
    Kernel kernel(const char* name){
        NSError* err=nil;auto k=[device newComputePipelineStateWithFunction:function(name) error:&err];ensure(k!=nil,name,err);return k;
    }
    Pipe pipeline(const char* v,const char* f,int colors,int add=0){
        MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];d.vertexFunction=function(v);d.fragmentFunction=function(f);
        d.depthAttachmentPixelFormat=DEPTH;
        for(int k=0;k<colors;k++){auto a=d.colorAttachments[k];a.pixelFormat=RGBA;
            if(add==2){a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;a.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;a.sourceAlphaBlendFactor=MTLBlendFactorZero;a.destinationAlphaBlendFactor=MTLBlendFactorOne;}
            if(add==1){a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorOne;a.destinationRGBBlendFactor=MTLBlendFactorOne;
                a.sourceAlphaBlendFactor=MTLBlendFactorZero;a.destinationAlphaBlendFactor=MTLBlendFactorOne;}}
        NSError* err=nil;auto p=[device newRenderPipelineStateWithDescriptor:d error:&err];ensure(p!=nil,f,err);return p;
    }
    id<MTLDepthStencilState> depthTest(bool write){
        auto d=[MTLDepthStencilDescriptor new];d.depthCompareFunction=MTLCompareFunctionGreaterEqual;d.depthWriteEnabled=write;
        return [device newDepthStencilStateWithDescriptor:d];
    }
    Buffer buffer(size_t count,const void* ptr=nullptr){
        Buffer b=[device newBufferWithLength:max(count,size_t(32)) options:MTLResourceStorageModeShared];ensure(b!=nil,"buffer allocation");
        if(ptr&&count)memcpy(b.contents,ptr,count);return b;
    }
    template<class T>Buffer upload(const vector<T>& v){return buffer(v.size()*sizeof(T),v.data());}
    Texture texture(int x,int y,MTLPixelFormat fmt=RGBA,int z=1,bool mip=false,bool shared=false,bool render=false){
        auto d=[MTLTextureDescriptor new];
        d.textureType=z==1?MTLTextureType2D:MTLTextureType3D;
        d.width=x;d.height=y;d.depth=z;d.pixelFormat=fmt;d.storageMode=shared?MTLStorageModeShared:MTLStorageModePrivate;
        d.usage=MTLTextureUsageShaderRead;if(fmt!=DEPTH)d.usage|=MTLTextureUsageShaderWrite;
        if(render)d.usage|=MTLTextureUsageRenderTarget;
        if(mip)d.mipmapLevelCount=1+int(log2f(max(z,max(x,y))));
        auto a=[device newTextureWithDescriptor:d];ensure(a!=nil,"texture allocation");return a;
    }
    void mipmap(Command cb,Texture t){auto b=[cb blitCommandEncoder];[b generateMipmapsForTexture:t];[b endEncoding];}
    Compute setup(Command cb,Kernel k,std::initializer_list<Texture> maps, const View* view=nullptr,bool lights=false){
        auto b=[cb computeCommandEncoder];[b setComputePipelineState:k];U idx=0;
        for(Texture a:maps){[b setTexture:a atIndex:idx];idx++;}
        if(view)[b setBytes:view length:sizeof(View) atIndex:0];
        if(lights){[b setBuffer:starts offset:0 atIndex:1];[b setBuffer:list offset:0 atIndex:2];[b setBuffer:lamps offset:0 atIndex:3];}
        return b;
    }
    void run(Compute e,Texture target,bool volume=false){
        MTLSize dims=MTLSizeMake(target.width,target.height,volume?target.depth:1);
        [e dispatchThreads:dims threadsPerThreadgroup:volume?MTLSizeMake(8,4,4):MTLSizeMake(16,8,1)];[e endEncoding];
    }
    #include "rays.hpp"
    Engine(const char* path,int trace=0){
        device=MTLCreateSystemDefaultDevice();ensure(device!=nil,"Metal device");queue=[device newCommandQueue];
        NSError* e=nil;NSString* src=[NSString stringWithContentsOfFile:[NSString stringWithUTF8String:path] encoding:NSUTF8StringEncoding error:&e];
        ensure(src!=nil,path,e);
        rays.level=device.supportsRaytracing?trace:0;
        if(rays.level)src=[NSString stringWithFormat:@"#define TRACE %d\n%@",rays.level,src];
        lib=[device newLibraryWithSource:src options:nil error:&e];ensure(lib!=nil,"shaders",e);
        pShape=pipeline("shape","surfaces",2);pStars=pipeline("sparks","shine",1,1);pGlass=pipeline("shape","glazing",1,2);
        dsShape=depthTest(true);dsStars=depthTest(false);
        kNoise=kernel("randomField");kBake=kernel("inject");kProp=kernel("diffuseGI");kAir=kernel("atmosphere");kLit=kernel("illuminate");kSum=kernel("accumulate");kShrink=kernel("shrink");kGrow=kernel("spread");kGrade=kernel("grade");
    }
    void prepare(World& s){
        Time watch;
        size_t nv=0,ni=0,nd=0;
        for(auto& a:s.assets)for(auto& m:a.parts){m.offset=nv;m.start=ni;m.pointOff=nd;nv+=m.v.size();ni+=m.i.size();nd+=m.stars.size();}
        vertices=buffer(nv*sizeof(Vert));indices=buffer(ni*sizeof(U));dots=buffer(nd*sizeof(Dot));
        for(auto& a:s.assets)for(auto& m:a.parts){
            std::copy(m.v.begin(),m.v.end(),((Vert*)vertices.contents)+m.offset);
            std::copy(m.i.begin(),m.i.end(),((U*)indices.contents)+m.start);
            std::copy(m.stars.begin(),m.stars.end(),((Dot*)dots.contents)+m.pointOff);
        }
        {LightMap map(s.lights);starts=upload(map.starts);list=upload(map.items);lamps=upload(s.lights);}
        blocks=texture(Voxels::nx,Voxels::ny,MTLPixelFormatRGBA8Unorm,Voxels::nz,false,true);
        {Voxels occ(s.blocks);[blocks replaceRegion:MTLRegionMake3D(0,0,0,occ.nx,occ.ny,occ.nz) mipmapLevel:0 slice:0
            withBytes:occ.packed.data() bytesPerRow:occ.nx*4 bytesPerImage:occ.nx*occ.ny*4];}
        mist=texture(MistMap::nx,MistMap::ny,RGBA,MistMap::nz,true,true);
        {MistMap cloud(s.mist);[mist replaceRegion:MTLRegionMake3D(0,0,0,cloud.nx,cloud.ny,cloud.nz) mipmapLevel:0 slice:0
            withBytes:cloud.data.data() bytesPerRow:cloud.nx*8 bytesPerImage:cloud.nx*cloud.ny*8];}
        gi=texture(Voxels::nx,Voxels::ny,RGBA,Voxels::nz,true);
        Texture scratch=texture(Voxels::nx,Voxels::ny,RGBA,Voxels::nz);
        noise=texture(128,128,MTLPixelFormatRG16Float,128,true);
        Command cb=[queue commandBuffer];
        run(setup(cb,kNoise,{noise}),noise,true);mipmap(cb,noise);mipmap(cb,mist);
        run(setup(cb,kBake,{blocks,gi},nullptr,true),gi,true);
        for(int i=0;i<6;i++){
            Texture input=(i&1)?scratch:gi,output=(i&1)?gi:scratch;
            run(setup(cb,kProp,{blocks,input,output}),output,true);
        }
        mipmap(cb,gi);
        [cb commit];awaitGPU(cb);watch.log("Static lighting");
        rays.prepare(*this,s);
        fprintf(stderr,"%s • %.2f GB allocated\n",device.name.UTF8String,device.currentAllocatedSize/1.e9);
    }
    void size(int x,int y){
        if(x==W&&y==H)return;W=x;H=y;
        geoColor=texture(W,H,RGBA,1,false,false,true);geoNorm=texture(W,H,RGBA,1,false,false,true);
        zBuffer=texture(W,H,DEPTH,1,false,false,true);
        int div=quality<.8f?8:6;
        skyView=texture(max(64,W/div),max(32,H/div),RGBA,quality<.8f?58:104);
        lit=texture(W,H,RGBA,1,false,false,true);sum=texture(W,H);output=texture(W,H,deepPrint?MTLPixelFormatRGBA16Unorm:BGRA,1,false,true);
        steps=min(9,max(4,int(log2f(W))-3));
        for(int i=0;i<steps;i++)levels[i]=texture(max(1,W>>(i+1)),max(1,H>>(i+1)));
    }
    void setTarget(MTLRenderPassColorAttachmentDescriptor* d,Texture a,bool keep=false){
        d.texture=a;d.loadAction=keep?MTLLoadActionLoad:MTLLoadActionClear;d.clearColor=MTLClearColorMake(0,0,0,0);d.storeAction=MTLStoreActionStore;
    }
    void draw(Command cb,const View& view,Buffer instances,bool points){
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];
        if(points)setTarget(d.colorAttachments[0],lit,true);
        else{setTarget(d.colorAttachments[0],geoColor);setTarget(d.colorAttachments[1],geoNorm);}
        d.depthAttachment.texture=zBuffer;d.depthAttachment.loadAction=points?MTLLoadActionLoad:MTLLoadActionClear;d.depthAttachment.clearDepth=0.;d.depthAttachment.storeAction=MTLStoreActionStore;
        Pass e=[cb renderCommandEncoderWithDescriptor:d];
        [e setRenderPipelineState:points?pStars:pShape];[e setDepthStencilState:points?dsStars:dsShape];
        [e setCullMode:MTLCullModeNone];
        [e setVertexBytes:&view length:sizeof(view) atIndex:0];[e setVertexBuffer:points?dots:vertices offset:0 atIndex:1];[e setVertexBuffer:instances offset:0 atIndex:2];
        if(points){[e setFragmentBytes:&view length:sizeof(view) atIndex:0];[e setFragmentTexture:skyView atIndex:0];}
        if(points){
            [e setRenderPipelineState:pGlass];
            [e setVertexBuffer:vertices offset:0 atIndex:1];
            [e setFragmentTexture:gi atIndex:1];[e setFragmentTexture:noise atIndex:2];
            [e setFragmentBuffer:starts offset:0 atIndex:1];[e setFragmentBuffer:list offset:0 atIndex:2];[e setFragmentBuffer:lamps offset:0 atIndex:3];
            for(const Batch& b:visible.batches){
                Part& m=*b.mesh;if(!m.glass||m.i.empty())continue;
                [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:m.i.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:m.start*sizeof(U) instanceCount:b.count baseVertex:m.offset baseInstance:b.offset];
            }
            [e setRenderPipelineState:pStars];[e setVertexBuffer:dots offset:0 atIndex:1];
        }
        for(const Batch& b:visible.batches){
            Part& m=*b.mesh;
            if(points){
                if(!m.stars.empty())[e drawPrimitives:MTLPrimitiveTypePoint vertexStart:m.pointOff vertexCount:m.stars.size() instanceCount:b.count baseInstance:b.offset];
            }else if(!m.i.empty()&&!m.glass){
                [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:m.i.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:m.start*sizeof(U) instanceCount:b.count baseVertex:m.offset baseInstance:b.offset];
            }
        }
        [e endEncoding];
    }
    // A small variable light list follows moving carriages and lanterns. Fade
    // individual candidates to zero near the limit to keep swaps continuous.
    vector<Light> mobiles(World& world,const View& v){
        struct Rank {float rank; Light l;};
        vector<Rank> picks;
        for(auto& a:world.assets){
            const auto& lamps=a.parts[0].lamps;
            if(lamps.empty())continue;
            for(auto& it:a.animated){
                Pose t=it.pose();float size=t.radius();
                float d=dist(t(a.center),v.eye.v);
                if(d>164+a.radius*size)continue;
                for(auto l:lamps){
                    l.center.v=t(l.center.v);l.center.w*=size;
                    l.flux.v*=it.tint.w;l.flux.w/=sq(size);
                    V o=l.center.v-v.eye.v;
                    float depth=dot(o,v.forward.v);
                    float margin=min(depth*v.right.w-fabsf(dot(o,v.right.v)),depth*v.up.w-fabsf(dot(o,v.up.v)));
                    float blend=(1.f-smooth(82.f,164.f,d))*smooth(-2.f*l.center.w,-.31f*l.center.w,margin);
                    if(blend<=0)continue;
                    l.flux.v*=blend;
                    float rank=blend*sqrtf(max3(l.flux.v))*l.center.w/(5.f+length(o));
                    picks.push_back({rank,l});
                }
            }
        }
        const int budget=32;
        float cutoff=0;
        if(picks.size()>budget){
            std::nth_element(picks.begin(),picks.begin()+budget,picks.end(),[](const Rank& a,const Rank& b){return a.rank>b.rank;});
            cutoff=picks[budget].rank;picks.resize(budget);
        }
        vector<Light> result;
        for(auto& q:picks){
            if(cutoff>1.e-7f)q.l.flux.v*=smooth(cutoff,cutoff*1.57f,q.rank);
            result.push_back(q.l);
        }
        return result;
    }
    void sample(Command cb,World& world,View v,int index){
        auto local=mobiles(world,v);
        v.extra.w=float(local.size());
        v.wind.v.x=0;
        for(auto& event:world.flashes){
            if(v.wind.v.x==28)break;
            if(dist(v.eye.v,event.center.v)>1692.f)continue;
            v.flashes[int(v.wind.v.x++)]=event;
        }
        if(local.empty())local.emplace_back();
        visible.gather(world,v,lod);
        Buffer pos=upload(visible.slots);
        if(!logged){fprintf(stderr,"Visible: %lu groups, %lu instances, %.2fM triangles, %ld visible bulbs\n",visible.batches.size(),visible.slots.size(),visible.tris/1e6,visible.points);logged=true;}
        draw(cb,v,pos,false);
        if(!index)rays.update(*this,cb);
        run(setup(cb,kAir,{gi,mist,noise,skyView},&v),skyView);
        auto lightPass=setup(cb,kLit,{geoColor,geoNorm,zBuffer,gi,mist,noise,lit,skyView,blocks},&v,true);
        [lightPass setBytes:local.data() length:sizeof(Light)*local.size() atIndex:8];
        rays.bind(*this,lightPass);run(lightPass,lit);
        draw(cb,v,pos,true);
        Compute e=setup(cb,kSum,{lit,sum});float q=1.f/(index+1);
        [e setBytes:&q length:sizeof(q) atIndex:0];run(e,sum);
    }
    void finish(Command cb,const View& view,Texture target=nil){
        for(int i=0;i<steps;i++){
            Compute e=setup(cb,kShrink,{i?levels[i-1]:sum,levels[i]});
            int first=i==0;[e setBytes:&first length:4 atIndex:0];run(e,levels[i]);
        }
        for(int i=steps-1;i>0;i--){
            Compute e=setup(cb,kGrow,{levels[i],levels[i-1]});
            float w=i<3?.93f:.84f;[e setBytes:&w length:4 atIndex:0];run(e,levels[i-1]);
        }
        if(!target)target=output;
        run(setup(cb,kGrade,{sum,levels[0],target},&view),target);
    }
    template<class Track>
    void render(World& s,Track track,float time,int samples=1,float shutter=.48f/24){
        Command last=nil;
        // Stratify the shutter independently of the iris. The first time
        // sample also drives the motion of shadow casters and reflections.
        vector<int> order;
        order.reserve(samples);
        for(int j=0;j<samples;j++)order.push_back(j);
        std::sort(order.begin(),order.end(),[](int a,int b){return radicalInverse(a,5)<radicalInverse(b,5);});
        vector<int> shutterIndex(samples);
        for(int j=0;j<samples;j++)shutterIndex[order[j]]=(j+samples/2)%samples;
        for(int j=0;j<samples;j++){@autoreleasepool{
            float u=(float(j)+.5f)/samples;
            float now=time+((shutterIndex[j]+.5f)/samples-.5f)*shutter;
            Camera c=track(now);s.animate(now);
            V jitter,lens;
            if(samples>1){jitter=V{radicalInverse(j+1,2)-.5f,radicalInverse(j+1,3)-.5f};lens=polar(j*2.399963f,sqrtf(u));}
            View v(c,W,H,now,jitter,lens,lod,quality);
            v.extra=Q(float(j),float(samples),float(rays.level),0.f);
            Command cb=[queue commandBuffer];sample(cb,s,v,j);if(j+1==samples)finish(cb,v);
            [cb commit];if(last)awaitGPU(last);last=cb;
        }}
        if(last)awaitGPU(last);
    }
    vector<uint8_t> pixels(){
        const int rowBytes=W*(deepPrint?8:4);
        vector<uint8_t> bytes(rowBytes*H);
        [output getBytes:bytes.data() bytesPerRow:rowBytes fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];return bytes;
    }
    void save(const string& path){
        ensure(!deepPrint,"use the standard texture for PNG");
        auto bytes=pixels();auto space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto ctx=CGBitmapContextCreate(bytes.data(),W,H,8,W*4,space,uint32_t(kCGImageAlphaPremultipliedFirst)|kCGBitmapByteOrder32Little);
        ensure(ctx!=nil,"image context");auto img=CGBitmapContextCreateImage(ctx);
        NSURL* url=[NSURL fileURLWithPath:[NSString stringWithUTF8String:path.c_str()]];
        auto out=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,CFSTR("public.png"),1,nullptr);ensure(out!=nil,path.c_str());
        CGImageDestinationAddImage(out,img,nullptr);ensure(CGImageDestinationFinalize(out),path.c_str());
        CFRelease(out);CGImageRelease(img);CGContextRelease(ctx);CGColorSpaceRelease(space);
    }
};
