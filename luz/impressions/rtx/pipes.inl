
    Tex image(U w,U h,U d=1,VkFormat format=F,bool mip=false,bool target=false,const void* data=nullptr){
        Tex t{};t.w=w;t.h=h;t.d=d;t.format=format;t.mips=mip?1+U(log2f(float(max(w,max(h,d))))):1;
        bool depth=format==ZF;
        VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        ci.imageType=d>1?VK_IMAGE_TYPE_3D:VK_IMAGE_TYPE_2D;ci.format=format;ci.extent={w,h,d};ci.mipLevels=t.mips;ci.arrayLayers=1;
        ci.samples=VK_SAMPLE_COUNT_1_BIT;ci.tiling=VK_IMAGE_TILING_OPTIMAL;
        ci.usage=VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_TRANSFER_DST_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        if(target)ci.usage|=depth?VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT:VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        if(!depth&&!data)ci.usage|=VK_IMAGE_USAGE_STORAGE_BIT;
        VKOK(vkCreateImage(dev,&ci,nullptr,&t.b));VkMemoryRequirements req;vkGetImageMemoryRequirements(dev,t.b,&req);
        t.mem=alloc(req,false,false);VKOK(vkBindImageMemory(dev,t.b,t.mem,0));
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image=t.b;vi.viewType=d>1?VK_IMAGE_VIEW_TYPE_3D:VK_IMAGE_VIEW_TYPE_2D;vi.format=format;
        vi.subresourceRange={U(depth?VK_IMAGE_ASPECT_DEPTH_BIT:VK_IMAGE_ASPECT_COLOR_BIT),0,t.mips,0,1};
        VKOK(vkCreateImageView(dev,&vi,nullptr,&t.view));t.single=t.view;
        if(t.mips>1){vi.subresourceRange.levelCount=1;VKOK(vkCreateImageView(dev,&vi,nullptr,&t.single));vi.subresourceRange.levelCount=t.mips;}
        begin();VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        b.srcQueueFamilyIndex=b.dstQueueFamilyIndex=family;b.oldLayout=VK_IMAGE_LAYOUT_UNDEFINED;b.newLayout=General;
        b.dstAccessMask=VK_ACCESS_MEMORY_WRITE_BIT|VK_ACCESS_MEMORY_READ_BIT;b.image=t.b;b.subresourceRange=vi.subresourceRange;
        vkCmdPipelineBarrier(cm,VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,0,nullptr,0,nullptr,1,&b);
        Buf st;
        if(data){
            SZ bytes=SZ(w)*h*d*(format==F?8:4);st=buffer(bytes,true);memcpy(st.p,data,bytes);
            VkBufferImageCopy r{};r.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1};r.imageExtent=ci.extent;
            vkCmdCopyBufferToImage(cm,st.b,t.b,General,1,&r);barrier();
        }
        end();freebuf(st);return t;
    }
    void mipmap(const Tex& t){
        int x=int(t.w),y=int(t.h),z=int(t.d);
        for(U i=1;i<t.mips;i++){
            VkImageBlit a{};a.srcSubresource={VK_IMAGE_ASPECT_COLOR_BIT,i-1,0,1};a.dstSubresource={VK_IMAGE_ASPECT_COLOR_BIT,i,0,1};
            a.srcOffsets[1]={x,y,z};x=max(x/2,1);y=max(y/2,1);z=max(z/2,1);a.dstOffsets[1]={x,y,z};
            vkCmdBlitImage(cm,t.b,General,t.b,General,1,&a,VK_FILTER_LINEAR);barrier();
        }
    }
    void allocate(){
        VkDescriptorSetAllocateInfo a{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        a.descriptorPool=job->descriptors;a.descriptorSetCount=1;a.pSetLayouts=&bindings;
        VKOK(vkAllocateDescriptorSets(dev,&a,&set));
        VkDescriptorImageInfo s[3]{};
        for(U j=0;j<3;j++){
            s[j].sampler=samplers[j];write(19+j,VK_DESCRIPTOR_TYPE_SAMPLER,&s[j]);
        }
    }
    void write(U i,VkDescriptorType type,VkDescriptorImageInfo* tex=nullptr,VkDescriptorBufferInfo* buf=nullptr,const void* next=nullptr){
        VkWriteDescriptorSet wr{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,next};wr.dstSet=set;wr.dstBinding=i;
        wr.descriptorCount=1;wr.descriptorType=type;wr.pBufferInfo=buf;wr.pImageInfo=tex;
        vkUpdateDescriptorSets(dev,1,&wr,0,nullptr);
    }
    void data(U i,const Buf& b){
        VkDescriptorBufferInfo bi{b.b,0,VK_WHOLE_SIZE};
        write(i,i?VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,nullptr,&bi);
    }
    void map(U i,const Tex& t,bool rw=false){
        VkDescriptorImageInfo ii{nullptr,rw?t.single:t.view,General};
        write((rw?30:10)+i,rw?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,&ii);
    }
    void rays(AS t){
        VkWriteDescriptorSetAccelerationStructureKHR b{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR};
        b.accelerationStructureCount=1;b.pAccelerationStructures=&t;
        write(4,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,nullptr,nullptr,&b);
    }
    void use(Ker k,bool graphics=false){
        auto kind=graphics?VK_PIPELINE_BIND_POINT_GRAPHICS:VK_PIPELINE_BIND_POINT_COMPUTE;
        vkCmdBindPipeline(cm,kind,k);vkCmdBindDescriptorSets(cm,kind,layout,0,1,&set,0,nullptr);
    }
    VkPipelineShaderStageCreateInfo shader(const char* name,VkShaderStageFlagBits stage){
        std::ifstream f(root+"/"+name+".spv",std::ios::binary|std::ios::ate);ensure(bool(f),name);
        size_t bytes=f.tellg();vector<U> buf(bytes/4);f.seekg(0);f.read((char*)buf.data(),bytes);ensure(bool(f),"reading SPIRV");
        VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.pCode=buf.data();ci.codeSize=bytes;
        VkPipelineShaderStageCreateInfo si{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
        VKOK(vkCreateShaderModule(dev,&ci,nullptr,&si.module));si.stage=stage;si.pName="main";return si;
    }
    Ker kernel(const char* name){
        VkComputePipelineCreateInfo ci{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        ci.stage=shader(name,VK_SHADER_STAGE_COMPUTE_BIT);ci.layout=layout;Ker k{};
        VKOK(vkCreateComputePipelines(dev,nullptr,1,&ci,nullptr,&k));vkDestroyShaderModule(dev,ci.stage.module,nullptr);return k;
    }
    Ker graph(const char* vs,const char* fs,int mode){
        VkPipelineShaderStageCreateInfo stages[]={shader(vs,VK_SHADER_STAGE_VERTEX_BIT),shader(fs,VK_SHADER_STAGE_FRAGMENT_BIT)};
        VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology=mode==1?VK_PRIMITIVE_TOPOLOGY_POINT_LIST:VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vp.viewportCount=vp.scissorCount=1;
        VkPipelineRasterizationStateCreateInfo raster{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        raster.lineWidth=1;raster.frontFace=VK_FRONT_FACE_COUNTER_CLOCKWISE;raster.cullMode=VK_CULL_MODE_NONE;raster.polygonMode=VK_POLYGON_MODE_FILL;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo depth{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        depth.depthTestEnable=1;depth.depthWriteEnable=mode==0;depth.depthCompareOp=VK_COMPARE_OP_GREATER_OR_EQUAL;
        VkPipelineColorBlendAttachmentState ba[2]{};
        for(auto& b:ba){b.colorWriteMask=15;b.blendEnable=mode>0;
            b.srcColorBlendFactor=mode==2?VK_BLEND_FACTOR_SRC_ALPHA:VK_BLEND_FACTOR_ONE;
            b.dstColorBlendFactor=mode==2?VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA:VK_BLEND_FACTOR_ONE;
            b.srcAlphaBlendFactor=VK_BLEND_FACTOR_ZERO;b.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE;}
        VkPipelineColorBlendStateCreateInfo blend{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};blend.attachmentCount=mode?1:2;blend.pAttachments=ba;
        VkDynamicState dynamicList[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dy.dynamicStateCount=2;dy.pDynamicStates=dynamicList;
        VkFormat formats[]={F,F};VkPipelineRenderingCreateInfo ri{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
        ri.colorAttachmentCount=blend.attachmentCount;ri.pColorAttachmentFormats=formats;ri.depthAttachmentFormat=ZF;
        VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,&ri};
        ci.stageCount=2;ci.pStages=stages;ci.pVertexInputState=&vi;ci.pInputAssemblyState=&ia;ci.pViewportState=&vp;
        ci.pRasterizationState=&raster;ci.pMultisampleState=&ms;ci.pDepthStencilState=&depth;
        ci.pColorBlendState=&blend;ci.pDynamicState=&dy;ci.layout=layout;
        Ker k{};VKOK(vkCreateGraphicsPipelines(dev,nullptr,1,&ci,nullptr,&k));
        for(auto& i:stages)vkDestroyShaderModule(dev,i.module,nullptr);return k;
    }
};
