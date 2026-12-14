    void beginPass(bool points){
        auto attachment=[&](Tex& t){
            VkRenderingAttachmentInfo a{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
            a.imageView=t.view;a.imageLayout=General;a.loadOp=points?VK_ATTACHMENT_LOAD_OP_LOAD:VK_ATTACHMENT_LOAD_OP_CLEAR;
            a.storeOp=VK_ATTACHMENT_STORE_OP_STORE;return a;
        };
        VkRenderingAttachmentInfo colors[]={attachment(points?lit:geoColor),attachment(geoNorm)};
        auto z=attachment(zBuffer);z.clearValue.depthStencil={0,0};
        VkRenderingInfo r{VK_STRUCTURE_TYPE_RENDERING_INFO};r.renderArea={{0,0},{U(W),U(H)}};r.layerCount=1;
        r.colorAttachmentCount=points?1:2;r.pColorAttachments=colors;r.pDepthAttachment=&z;vkCmdBeginRendering(cm,&r);
        VkViewport vp{0.f,float(H),float(W),-float(H),0.f,1.f};
        vkCmdSetViewport(cm,0,1,&vp);vkCmdSetScissor(cm,0,1,&r.renderArea);
        vkCmdBindIndexBuffer(cm,indices.b,0,VK_INDEX_TYPE_UINT32);
    }
    void draw(int mode){
        allocate();data(0,job->view);data(23,mode==1?dots:vertices);data(24,localPose);
        if(mode){map(0,skyView);if(mode==2){map(1,gi);map(2,noise);shine();}}
        use(mode==1?sparks:mode==2?glass:shape,true);
        for(auto& batch:visible.batches){
            Part& m=*batch.mesh;
            if(mode==1){
                if(!m.stars.empty())vkCmdDraw(cm,m.stars.size(),batch.count,m.pointOff,batch.offset);
            }else if(bool(m.glass)==(mode==2)&&!m.i.empty()){
                vkCmdDrawIndexed(cm,m.i.size(),batch.count,m.start,m.offset,batch.offset);
            }
        }
    }
    void closePass(){vkCmdEndRendering(cm);barrier();}
    template<class T>void push(T t){static_assert(sizeof(T)==4);vkCmdPushConstants(cm,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,4,&t);}
    bool logged=false;
    void sample(World& world,View v,int index){
        #include "sequence.inl"
        if(!logged){fprintf(stderr,"Visible %zu groups %zu instances %.2fM triangles %ld bulbs\n",visible.batches.size(),visible.slots.size(),visible.tris/1e6,visible.points);logged=true;}
        SZ bytes=visible.slots.size()*sizeof(Instance);ensure(bytes<=localPose.cap,"instance budget");
        dynamic(job->pose,visible.slots.data(),bytes);
        dynamic(job->view,&v,sizeof(v),VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
        dynamic(job->lights,local.data(),local.size()*sizeof(Light));
        barrier();VkBufferCopy cp{0,0,bytes};if(bytes)vkCmdCopyBuffer(cm,job->pose.b,localPose.b,1,&cp);barrier();
        beginPass(false);draw(0);closePass();
        if(!index)tlasBuild(true);
        allocate();data(0,job->view);run(kAir,{gi,mist,noise,skyView},3);
        allocate();data(0,job->view);shine();rays(tlas.as);data(5,vertices);data(6,indices);data(7,globalInfo);data(8,job->lights);
        run(kLit,{geoColor,geoNorm,zBuffer,gi,mist,noise,lit,skyView,blocks},6);
        beginPass(true);draw(2);draw(1);closePass();
        allocate();push(1.f/(index+1));run(kSum,{lit,sum},1);
    }
    void finish(){
        for(int i=0;i<steps;i++){
            allocate();push(int(i==0));run(kShrink,{i?levels[i-1]:sum,levels[i]},1);
        }
        for(int i=steps-1;i>0;i--){
            allocate();push(i<3?.93f:.84f);run(kGrow,{levels[i],levels[i-1]},1);
        }
        allocate();data(0,job->view);run(kGrade,{sum,levels[0],output},2);
        VkBufferImageCopy cp{};cp.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1};cp.imageExtent={U(W),U(H),1};
        vkCmdCopyImageToBuffer(cm,output.b,General,readback.b,1,&cp);
        VkMemoryBarrier b{VK_STRUCTURE_TYPE_MEMORY_BARRIER};b.srcAccessMask=VK_ACCESS_TRANSFER_WRITE_BIT;b.dstAccessMask=VK_ACCESS_HOST_READ_BIT;
        vkCmdPipelineBarrier(cm,VK_PIPELINE_STAGE_TRANSFER_BIT,VK_PIPELINE_STAGE_HOST_BIT,0,1,&b,0,nullptr,0,nullptr);
    }
    template<class Track>
    void render(World& s,Track track,float time,int samples=1,float shutter=.48f/24){
        #include "shutter.inl"
            begin();sample(s,v,j);if(j+1==samples)finish();end(j+1==samples);
        }}
    }
};
