// Included inside Engine. All transforms are in metres, in the rasterizer's world space.
// Metal uses a single BLAS per unique model. Tall distant towers trace against their
// district geometry. Hero objects keep their finer silhouettes and mouldings.
using Accel = id<MTLAccelerationStructure>;
using Desc = MTLAccelerationStructureInstanceDescriptor;
struct RayInfo {Instance world;U vertex,index,mask,flags;};
struct DynamicAsset {Asset* model; U index,first,count;int level;};
struct Radiance {
    NSMutableArray<Accel>* library=nil;
    vector<Accel> refs;
    vector<Desc> instances;
    vector<RayInfo> info;
    vector<DynamicAsset> dynamics;
    Accel root=nil;
    MTLInstanceAccelerationStructureDescriptor* tlas=nil;
    Buffer scratch=nil,staticInfo=nil;
    int level=0;
    static Desc pack(const Instance& in,U id,U mask){
        Desc d{};
        V v[4]={in.x.v,in.y.v,in.z.v,in.p.v};
        static_assert(sizeof(v)==sizeof(d.transformationMatrix));
        memcpy(&d.transformationMatrix,v,sizeof(v));
        d.mask=mask;d.accelerationStructureIndex=id;d.options=MTLAccelerationStructureInstanceOptionOpaque;
        return d;
    }
    static Buffer space(id<MTLDevice> device,size_t n){
        return [device newBufferWithLength:max(size_t(256),n) options:MTLResourceStorageModePrivate];
    }
    void prepare(Engine& e,World& scene){
        if(level==0)return;
        Time t;
        library=[NSMutableArray array];
        scene.animate(0.f);
        Command cb=[e.queue commandBuffer];
        id<MTLAccelerationStructureCommandEncoder> pass=[cb accelerationStructureCommandEncoder];
        size_t totals=0,prims=0;
        for(auto& a:scene.assets){
            if(!a.mask)continue;
            auto& fixed=a.fixed;
            vector<vector<Instance*>> buckets(a.parts.size());
            for(auto& v:fixed){
                V pos=v.pose()(a.center);
                float r=a.radius*v.pose().radius();
                float horizontal=length((pos-V{0,0,0}).xy());
                if(horizontal>1030+r||pos.z>666+r)continue;
                int l=pos.z>425||horizontal>551+r?2:horizontal>310+r?1:0;
                if(r>49.f&&horizontal<670+r)l=0;
                if(a.mask==2)l=2;
                l=min(int(a.parts.size()-1),l);buckets[l].push_back(&v);
            }
            for(int l=0;l<int(a.parts.size());l++){
                auto& m=a.parts[l];
                bool dynamic=!l&&!a.animated.empty()&&a.dynamicTrace;
                if((buckets[l].empty()&&!dynamic)||m.i.empty())continue;
                @autoreleasepool{
                    auto g=[MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
                    g.vertexBuffer=e.vertices;g.vertexBufferOffset=m.offset*sizeof(Vert);g.vertexStride=sizeof(Vert);
                    g.indexBuffer=e.indices;g.indexBufferOffset=m.start*sizeof(U);g.indexType=MTLIndexTypeUInt32;
                    g.triangleCount=m.i.size()/3;g.opaque=YES;
                    auto desc=[MTLPrimitiveAccelerationStructureDescriptor descriptor];desc.geometryDescriptors=@[g];
                    auto sizes=[e.device accelerationStructureSizesWithDescriptor:desc];
                    totals+=sizes.accelerationStructureSize;prims+=g.triangleCount;
                    Accel item=[e.device newAccelerationStructureWithSize:sizes.accelerationStructureSize];
                    ensure(item!=nil,"primitive hierarchy");
                    U id=refs.size();
                    refs.push_back(item);[library addObject:item];
                    Buffer task=space(e.device,sizes.buildScratchBufferSize);
                    [pass buildAccelerationStructure:item descriptor:desc scratchBuffer:task scratchBufferOffset:0];
                    auto add=[&](const Instance& sub){
                        instances.push_back(pack(sub,id,a.mask));
                        info.push_back({sub,m.offset,m.start,a.mask,0});
                    };
                    for(auto* sub:buckets[l])add(*sub);
                    if(dynamic){
                        dynamics.push_back({&a,id,U(instances.size()),U(a.animated.size()),l});
                        for(auto& v:a.animated)add(v);
                    }
                }
            }
        }
        [pass endEncoding];
        [cb commit];awaitGPU(cb);
        tlas=[MTLInstanceAccelerationStructureDescriptor descriptor];
        tlas.instancedAccelerationStructures=library;
        tlas.instanceDescriptorBuffer=e.upload(instances);
        tlas.instanceCount=instances.size();
        if(!dynamics.empty())tlas.usage=MTLAccelerationStructureUsageRefit;
        auto sizes=[e.device accelerationStructureSizesWithDescriptor:tlas];
        root=[e.device newAccelerationStructureWithSize:sizes.accelerationStructureSize];
        scratch=space(e.device,max(sizes.buildScratchBufferSize,sizes.refitScratchBufferSize));
        staticInfo=e.upload(info);
        cb=[e.queue commandBuffer];pass=[cb accelerationStructureCommandEncoder];
        [pass buildAccelerationStructure:root descriptor:tlas scratchBuffer:scratch scratchBufferOffset:0];
        [pass endEncoding];[cb commit];awaitGPU(cb);
        fprintf(stderr,"Ray scene: %zu models %.2fM prims %zu instances incl. %zu animated batches, %.2f GiB in %.3fs\n",
                refs.size(),prims/1.e6,instances.size(),dynamics.size(),(totals+sizes.accelerationStructureSize)/1073741824.,t.t());
    }
    void update(Engine& e,Command cb){
        if(!level||dynamics.empty())return;
        for(auto& a:dynamics){
            auto& rows=a.model->animated;
            ensure(rows.size()==a.count,"dynamic instance count changed");
            for(U i=0;i<a.count;i++){
                auto& row=rows[i];
                U k=a.first+i;
                instances[k]=pack(row,a.index,a.model->mask);info[k].world=row;
            }
        }
        tlas.instanceDescriptorBuffer=e.upload(instances);
        staticInfo=e.upload(info);
        auto pass=[cb accelerationStructureCommandEncoder];
        [pass refitAccelerationStructure:root descriptor:tlas destination:nil scratchBuffer:scratch scratchBufferOffset:0];
        [pass endEncoding];
    }
    void bind(Engine& e,Compute enc) {
        if(!level)return;
        [enc setAccelerationStructure:root atBufferIndex:4];
        [enc setBuffer:e.vertices offset:0 atIndex:5];[enc setBuffer:e.indices offset:0 atIndex:6];
        [enc setBuffer:staticInfo offset:0 atIndex:7];
        for(Accel a:refs)[enc useResource:a usage:MTLResourceUsageRead];
    }
} rays;
