#pragma once
#include "device.hpp"
#include "inverse.inl"
struct Engine: Context{
    Ker shape,sparks,glass,kNoise,kBake,kProp,kAir,kLit,kSum,kShrink,kGrow,kGrade;
    Buf vertices,indices,dots,starts,list,lamps,readback,localPose;
    Tex blocks,gi,mist,noise,geoColor,geoNorm,zBuffer,skyView,lit,sum,output,levels[9];
    Visible visible;float lod=1,quality=1;bool deepPrint=true;int W=0,H=0,steps=0;
    #include "trees.inl"
    #include "lights.inl"
    Engine(const char* dir,int rt){
        ensure(rt==2,"Use full ray tracing");init(dir);
        shape=graph("shape","surfaces",0);glass=graph("shape","glazing",2);sparks=graph("sparks","shine",1);
        kNoise=kernel("randomField");kBake=kernel("inject");kProp=kernel("diffuseGI");
        kAir=kernel("atmosphere");kLit=kernel("illuminate");kSum=kernel("accumulate");
        kShrink=kernel("shrink");kGrow=kernel("spread");kGrade=kernel("grade");
    }
    void shine(){data(1,starts);data(2,list);data(3,lamps);}
    void run(Ker pipe,std::initializer_list<Tex> maps,U writeIndex,bool volume=false){
        U j=0;const Tex* target=nullptr;
        for(auto& t:maps){
            if(j==writeIndex)target=&t;
            map(j,t,j==writeIndex);j++;
        }
        ensure(target,"target");use(pipe);
        U sx=volume?8:16,sy=volume?4:8;
        vkCmdDispatch(cm,(target->w+sx-1)/sx,(target->h+sy-1)/sy,volume?(target->d+3)/4:1);barrier();
    }
    void prepare(World& s){
        Time t;
        size_t nv=0,ni=0,nd=0;
        for(auto& a:s.assets)for(auto& m:a.parts){m.offset=nv;m.start=ni;m.pointOff=nd;nv+=m.v.size();ni+=m.i.size();nd+=m.stars.size();}
        auto copy=[&](auto select,SZ bytes,U usage){
            Buf st=buffer(bytes,true);
            for(auto& a:s.assets)for(auto& m:a.parts)select(m,st.p);
            Buf b=buffer(bytes,false,usage);begin();VkBufferCopy c{0,0,b.cap};vkCmdCopyBuffer(cm,st.b,b.b,1,&c);barrier();end();freebuf(st);return b;
        };
        vertices=copy([](Part& m,void* p){std::copy(m.v.begin(),m.v.end(),(Vert*)p+m.offset);},nv*sizeof(Vert),ASINPUT);
        indices=copy([](Part& m,void* p){std::copy(m.i.begin(),m.i.end(),(U*)p+m.start);},ni*sizeof(U),ASINPUT|VK_BUFFER_USAGE_INDEX_BUFFER_BIT);
        dots=copy([](Part& m,void* p){std::copy(m.stars.begin(),m.stars.end(),(Dot*)p+m.pointOff);},nd*sizeof(Dot),0);
        {LightMap lm(s.lights);starts=upload(lm.starts);list=upload(lm.items);lamps=upload(s.lights);}
        {Voxels v(s.blocks);blocks=image(v.nx,v.ny,v.nz,VK_FORMAT_R8G8B8A8_UNORM,false,false,v.packed.data());}
        {MistMap m(s.mist);mist=image(m.nx,m.ny,m.nz,F,true,false,m.data.data());}
        gi=image(Voxels::nx,Voxels::ny,Voxels::nz,F,true);Tex tmp=image(gi.w,gi.h,gi.d);
        noise=image(128,128,128,F,true);
        begin();allocate();run(kNoise,{noise},0,true);mipmap(noise);mipmap(mist);
        allocate();shine();run(kBake,{blocks,gi},1,true);
        for(int i=0;i<6;i++){
            allocate();run(kProp,{blocks,(i&1)?tmp:gi,(i&1)?gi:tmp},2,true);
        }
        mipmap(gi);end();t.log("Static lighting");
        prepareAS(s);localPose=buffer(128*1024*1024);
    }
    void size(int x,int y){
        W=x;H=y;geoColor=image(x,y,1,F,false,true);geoNorm=image(x,y,1,F,false,true);
        zBuffer=image(x,y,1,ZF,false,true);lit=image(x,y,1,F,false,true);
        skyView=image(max(64,x/6),max(32,y/6),104);
        sum=image(x,y);output=image(x,y,1,VK_FORMAT_R16G16B16A16_UNORM);
        readback=buffer(SZ(x)*y*8,true);steps=min(9,max(4,int(log2f(x))-3));
        for(int j=0;j<steps;j++)levels[j]=image(max(1,x>>(j+1)),max(1,y>>(j+1)));
    }

    #include "walk.inl"
