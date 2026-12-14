
 void wait(Flight& f){
  if(f.submitted){VKOK(vkWaitForFences(dev,1,&f.fence,true,UINT64_MAX));VKOK(vkResetFences(dev,1,&f.fence));f.submitted=false;}
 }
 void begin(){
  job=&slots[seq++%3];wait(*job);VKOK(vkResetCommandPool(dev,job->pool,0));VKOK(vkResetDescriptorPool(dev,job->descriptors,0));cm=job->cmd;
  VkCommandBufferBeginInfo ci{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};ci.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
  VKOK(vkBeginCommandBuffer(cm,&ci));
 }
 void barrier(){
  VkMemoryBarrier b{VK_STRUCTURE_TYPE_MEMORY_BARRIER};b.srcAccessMask=VK_ACCESS_MEMORY_WRITE_BIT;
  b.dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT;
  vkCmdPipelineBarrier(cm,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,1,&b,0,nullptr,0,nullptr);
 }
 void end(bool sync=true){
  VKOK(vkEndCommandBuffer(cm));VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};si.commandBufferCount=1;si.pCommandBuffers=&cm;
  VKOK(vkQueueSubmit(queue,1,&si,job->fence));job->submitted=true;if(sync)wait(*job);
 }
 VkDeviceMemory alloc(VkMemoryRequirements req,bool mapped,bool addr){
  U wanted=mapped?VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT:VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
  U i=0;for(;i<props.memoryTypeCount;i++)if((req.memoryTypeBits&(1u<<i))&&(props.memoryTypes[i].propertyFlags&wanted)==wanted)break;
  ensure(i<props.memoryTypeCount,"memory type");VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};flags.flags=VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
  VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,addr?&flags:nullptr};ai.memoryTypeIndex=i;ai.allocationSize=req.size;
  VkDeviceMemory ret;VKOK(vkAllocateMemory(dev,&ai,nullptr,&ret));return ret;
 }
 Buf buffer(SZ bytes,bool host=false,VkBufferUsageFlags flags=0){
  Buf b;b.cap=max(bytes,SZ(64));VkBufferCreateInfo ci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};ci.size=b.cap;
  ci.usage=flags|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
  VKOK(vkCreateBuffer(dev,&ci,nullptr,&b.b));VkMemoryRequirements r{};vkGetBufferMemoryRequirements(dev,b.b,&r);b.mem=alloc(r,host,true);
  VKOK(vkBindBufferMemory(dev,b.b,b.mem,0));if(host)VKOK(vkMapMemory(dev,b.mem,0,VK_WHOLE_SIZE,0,&b.p));
  VkBufferDeviceAddressInfo ai{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};ai.buffer=b.b;b.addr=vkGetBufferDeviceAddress(dev,&ai);return b;
 }
 void freebuf(Buf& b){if(b.p)vkUnmapMemory(dev,b.mem);if(b.b)vkDestroyBuffer(dev,b.b,nullptr);if(b.mem)vkFreeMemory(dev,b.mem,nullptr);b={};}
 Buf upload(const void* data,SZ bytes,VkBufferUsageFlags flags=0){
  Buf b=buffer(bytes,false,flags),st=buffer(bytes,true);if(bytes)memcpy(st.p,data,bytes);
  begin();VkBufferCopy r{0,0,b.cap};vkCmdCopyBuffer(cm,st.b,b.b,1,&r);barrier();end();freebuf(st);return b;
 }
 template<class T> Buf upload(const vector<T>& arr,VkBufferUsageFlags flags=0){return upload(arr.data(),arr.size()*sizeof(T),flags);}
 void dynamic(Buf& b,const void* data,SZ bytes,U flags=0){
  if(!b.b||b.cap<bytes){freebuf(b);b=buffer(max(SZ(1024),bytes+bytes/4),true,flags);}
  if(bytes)memcpy(b.p,data,bytes);
 }
