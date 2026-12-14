// Vulkan 1.3 offscreen film backend for RTX.
#pragma once
#include "space.hpp"
#include <vulkan/vulkan.h>
#include <filesystem>
#include <cstdlib>
#include <cassert>
#include <memory>
static void ensure(bool b,const char* m){if(!b){fprintf(stderr,"Failed: %s\n",m);exit(3);}}
#define VKOK(a) do{VkResult r_=(a);if(r_){fprintf(stderr,"%s failed %d at %d\n",#a,int(r_),__LINE__);exit(3);}}while(0)
#define DO(n) PFN_vk##n n=nullptr
#define SET(n) n=(PFN_vk##n)vkGetDeviceProcAddr(dev,"vk"#n);ensure(n!=nullptr,#n)
using SZ=VkDeviceSize;using Image=VkImage;using AS=VkAccelerationStructureKHR;using Ker=VkPipeline;
constexpr auto F=VK_FORMAT_R16G16B16A16_SFLOAT;constexpr auto ZF=VK_FORMAT_D32_SFLOAT;
constexpr auto General=VK_IMAGE_LAYOUT_GENERAL;constexpr U family=VK_QUEUE_FAMILY_IGNORED;
struct Buf{VkBuffer b{};VkDeviceMemory mem{};SZ cap{};void* p{};SZ addr{};};
struct Tex{Image b{};VkImageView view{},single{};VkDeviceMemory mem{};U w,h,d,mips;VkFormat format;};
struct Flight{VkCommandPool pool{};VkCommandBuffer cmd{};VkDescriptorPool descriptors{};VkFence fence{};Buf pose,view,lights,inst,info;bool submitted=false;};
struct Tree{AS as{};Buf buf;SZ addr{};};
struct Context{
 VkInstance instance{};VkPhysicalDevice card{};VkDevice dev{};VkQueue queue{};U qIndex=0;
 VkPhysicalDeviceMemoryProperties props{};VkPipelineLayout layout{};VkDescriptorSetLayout bindings{};VkSampler samplers[3]{};
 VkCommandBuffer cm{};Flight slots[3];Flight* job=nullptr;U seq=0;
 VkDescriptorSet set{};std::string root;
 DO(CreateAccelerationStructureKHR);DO(GetAccelerationStructureBuildSizesKHR);DO(CmdBuildAccelerationStructuresKHR);DO(GetAccelerationStructureDeviceAddressKHR);
 void init(const char* dir){
  root=dir;VkApplicationInfo a{VK_STRUCTURE_TYPE_APPLICATION_INFO};a.pApplicationName="El hilo de oro";a.apiVersion=VK_API_VERSION_1_3;
  VkInstanceCreateInfo ci{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ci.pApplicationInfo=&a;
  VKOK(vkCreateInstance(&ci,nullptr,&instance));
  U n=0;VKOK(vkEnumeratePhysicalDevices(instance,&n,nullptr));ensure(n,"GPU count");
  vector<VkPhysicalDevice> list(n);VKOK(vkEnumeratePhysicalDevices(instance,&n,list.data()));
  U wanted=getenv("LUZ_ID")?atoi(getenv("LUZ_ID")):0,k=0;
  for(auto p:list){
   VkPhysicalDeviceProperties pr{};vkGetPhysicalDeviceProperties(p,&pr);if(pr.vendorID!=0x10de)continue;
   fprintf(stderr,"GPU %u %s, max storage %u, point limit %.0f\n",k,pr.deviceName,pr.limits.maxStorageBufferRange,pr.limits.pointSizeRange[1]);
   if(k++==wanted)card=p;
  }
  ensure(card,"NVIDIA graphics device");vkGetPhysicalDeviceMemoryProperties(card,&props);
  vkGetPhysicalDeviceQueueFamilyProperties(card,&n,nullptr);vector<VkQueueFamilyProperties> qs(n);vkGetPhysicalDeviceQueueFamilyProperties(card,&n,qs.data());
  for(qIndex=0;qIndex<n;qIndex++)if((qs[qIndex].queueFlags&3)==3)break;
  ensure(qIndex<n,"graphics queue");
  float priority=1;VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};qi.queueFamilyIndex=qIndex;qi.queueCount=1;qi.pQueuePriorities=&priority;
  const char* exts[]={"VK_KHR_acceleration_structure","VK_KHR_ray_query","VK_KHR_deferred_host_operations"};
  VkPhysicalDeviceRayQueryFeaturesKHR query{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR};query.rayQuery=true;
  VkPhysicalDeviceAccelerationStructureFeaturesKHR accel{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR,&query};accel.accelerationStructure=true;
  VkPhysicalDeviceVulkan13Features v13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,&accel};v13.dynamicRendering=v13.maintenance4=true;
  VkPhysicalDeviceVulkan12Features v12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,&v13};v12.bufferDeviceAddress=v12.scalarBlockLayout=v12.shaderFloat16=true;
  VkPhysicalDeviceVulkan11Features v11{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,&v12};
  v11.storageBuffer16BitAccess=v11.uniformAndStorageBuffer16BitAccess=v11.shaderDrawParameters=true;
  VkPhysicalDeviceFeatures f{};f.largePoints=f.shaderStorageImageExtendedFormats=f.shaderStorageImageWriteWithoutFormat=f.shaderInt16=f.robustBufferAccess=true;
  VkDeviceCreateInfo di{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,&v11};di.pEnabledFeatures=&f;di.queueCreateInfoCount=1;di.pQueueCreateInfos=&qi;di.enabledExtensionCount=3;di.ppEnabledExtensionNames=exts;
  VKOK(vkCreateDevice(card,&di,nullptr,&dev));vkGetDeviceQueue(dev,qIndex,0,&queue);
  SET(CreateAccelerationStructureKHR);SET(GetAccelerationStructureBuildSizesKHR);SET(CmdBuildAccelerationStructuresKHR);SET(GetAccelerationStructureDeviceAddressKHR);
  vector<VkDescriptorSetLayoutBinding> bl;
  for(U i=0;i<39;i++){
   if(i==9||i==22||(i>=25&&i<=29))continue;
   auto d=i==0?VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:i==4?VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
   i>=30?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:i>=23||i<10?VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
   i>=19?VK_DESCRIPTOR_TYPE_SAMPLER:VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
   bl.push_back({i,d,1,VK_SHADER_STAGE_ALL,nullptr});
  }
  VkDescriptorSetLayoutCreateInfo li{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};li.bindingCount=U(bl.size());li.pBindings=bl.data();
  VKOK(vkCreateDescriptorSetLayout(dev,&li,nullptr,&bindings));
  VkPipelineLayoutCreateInfo pli{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};pli.setLayoutCount=1;pli.pSetLayouts=&bindings;
  VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT,0,4};pli.pushConstantRangeCount=1;pli.pPushConstantRanges=&range;
  VKOK(vkCreatePipelineLayout(dev,&pli,nullptr,&layout));
  for(int j=0;j<3;j++){
    VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    si.minFilter=si.magFilter=VK_FILTER_LINEAR;si.mipmapMode=VK_SAMPLER_MIPMAP_MODE_LINEAR;si.maxLod=j?20:0;
    si.addressModeU=si.addressModeV=si.addressModeW=j==0?VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE:j==1?VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER:VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VKOK(vkCreateSampler(dev,&si,nullptr,&samplers[j]));
  }
  for(auto& slot:slots){
   VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};pi.queueFamilyIndex=qIndex;
   VKOK(vkCreateCommandPool(dev,&pi,nullptr,&slot.pool));
   VkCommandBufferAllocateInfo ai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};ai.commandPool=slot.pool;ai.commandBufferCount=1;
   VKOK(vkAllocateCommandBuffers(dev,&ai,&slot.cmd));
   VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};VKOK(vkCreateFence(dev,&fi,nullptr,&slot.fence));
   VkDescriptorPoolSize sizes[]={{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,64},{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,768},{VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,640},{VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,640},{VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,64},{VK_DESCRIPTOR_TYPE_SAMPLER,192}};
   VkDescriptorPoolCreateInfo dp{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dp.maxSets=64;dp.poolSizeCount=6;dp.pPoolSizes=sizes;
   VKOK(vkCreateDescriptorPool(dev,&dp,nullptr,&slot.descriptors));
  }
 }
 #include "memory.inl"
 #include "pipes.inl"
