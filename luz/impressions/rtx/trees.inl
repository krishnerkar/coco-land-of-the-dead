    using Desc=VkAccelerationStructureInstanceKHR;
    struct RayInfo{Instance world;U vertex,index,mask,flags;};
    struct DynamicAsset{Asset* model;U index,first,count;int level;};
    vector<DynamicAsset> dynamics;vector<Desc> instances;vector<RayInfo> info;
    vector<Tree> refs;
    Tree tlas;Buf scratch,globalInfo,instGPU;
    static constexpr U ASINPUT=VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR;
    static constexpr U ASBUFFER=VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR;
    SZ scratchMax=0;
    struct Spec{
        VkAccelerationStructureGeometryKHR geometry{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR};
        VkAccelerationStructureBuildRangeInfoKHR range{};
        VkAccelerationStructureBuildGeometryInfoKHR args{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};
        SZ scratch=0;
    };
    Spec top;
    Desc pack(const Instance& in,U id,U mask){
        Desc d{};V cols[]={in.x.v,in.y.v,in.z.v,in.p.v};
        for(int r=0;r<3;r++)for(int c=0;c<4;c++)d.transform.matrix[r][c]=cols[c][r];
        d.mask=mask;d.accelerationStructureReference=refs[id].addr;d.flags=VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR;
        return d;
    }
    Tree allocateAS(Spec& spec,bool isTop,U n){
        auto& args=spec.args;spec.range.primitiveCount=n;
        args.type=isTop?VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR:VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        args.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR|(isTop?VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR:0u);
        args.mode=VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;args.geometryCount=1;args.pGeometries=&spec.geometry;
        VkAccelerationStructureBuildSizesInfoKHR sizes{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
        GetAccelerationStructureBuildSizesKHR(dev,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&args,&n,&sizes);
        spec.scratch=max(sizes.buildScratchSize,sizes.updateScratchSize);
        scratchMax=max(scratchMax,spec.scratch);
        Tree tree;tree.buf=buffer(sizes.accelerationStructureSize,false,ASBUFFER);
        VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR};ci.buffer=tree.buf.b;ci.size=tree.buf.cap;ci.type=args.type;
        VKOK(CreateAccelerationStructureKHR(dev,&ci,nullptr,&tree.as));
        VkAccelerationStructureDeviceAddressInfoKHR ai{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR};ai.accelerationStructure=tree.as;
        tree.addr=GetAccelerationStructureDeviceAddressKHR(dev,&ai);args.dstAccelerationStructure=tree.as;
        return tree;
    }
    void traceBuild(Spec& spec,SZ offset=0){
        auto& a=spec.args;a.pGeometries=&spec.geometry;a.scratchData.deviceAddress=((scratch.addr+255)&~SZ(255))+offset;
        const VkAccelerationStructureBuildRangeInfoKHR* rng=&spec.range;
        CmdBuildAccelerationStructuresKHR(cm,1,&a,&rng);
    }
    void tlasBuild(bool refit){
        if(refit){
            top.args.srcAccelerationStructure=tlas.as;
            top.args.mode=VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR;
        }
        for(auto& a:dynamics){
            auto& rows=a.model->animated;
            ensure(rows.size()==a.count,"dynamic count");
            for(U i=0;i<a.count;i++){
                U k=a.first+i;
                instances[k]=pack(rows[i],a.index,a.model->mask);
                info[k].world=rows[i];
            }
        }
        auto copy=[&](Buf& b,Buf& host,const auto& v){
            dynamic(host,v.data(),b.cap);
            VkBufferCopy r{0,0,b.cap};vkCmdCopyBuffer(cm,host.b,b.b,1,&r);
        };
        copy(instGPU,job->inst,instances);copy(globalInfo,job->info,info);
        barrier();traceBuild(top);barrier();
    }
    void prepareAS(World& scene){
        Time t;scene.animate(0.f);vector<Spec> specs;
        #include "lod.inl"
            specs.emplace_back();auto& spec=specs.back();auto& g=spec.geometry;
            g.geometryType=VK_GEOMETRY_TYPE_TRIANGLES_KHR;g.flags=VK_GEOMETRY_OPAQUE_BIT_KHR;
            auto& a0=g.geometry.triangles;a0.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
            a0.vertexFormat=VK_FORMAT_R32G32B32_SFLOAT;a0.vertexStride=sizeof(Vert);a0.maxVertex=U(m.v.size()-1);
            a0.vertexData.deviceAddress=vertices.addr+SZ(m.offset)*sizeof(Vert);
            a0.indexType=VK_INDEX_TYPE_UINT32;a0.indexData.deviceAddress=indices.addr+SZ(m.start)*sizeof(U);
            U id=U(refs.size());refs.push_back(allocateAS(spec,false,U(m.i.size()/3)));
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
        instGPU=buffer(instances.size()*sizeof(Desc),false,ASINPUT);globalInfo=buffer(info.size()*sizeof(RayInfo));
        top.geometry.geometryType=VK_GEOMETRY_TYPE_INSTANCES_KHR;
        auto& is=top.geometry.geometry.instances;is.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;is.data.deviceAddress=instGPU.addr;
        tlas=allocateAS(top,true,instances.size());
        scratch=buffer(max(scratchMax,SZ(384)*1024*1024)+1024);
        begin();SZ offset=0;
        for(auto& item:specs){
            if(offset+item.scratch+256>scratch.cap){barrier();offset=0;}
            traceBuild(item,offset);offset+=(item.scratch+255)&~SZ(255);
        }
        barrier();tlasBuild(false);end();
        fprintf(stderr,"RTX %zu geometries, %zu instances, %.3fs\n",refs.size(),instances.size(),t.t());
    }
