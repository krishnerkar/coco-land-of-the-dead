#pragma once
#include <type_traits>
struct Transfer {
 FILE* f;bool write;
 void bytes(void* ptr,size_t n){
   ensure((write?fwrite(ptr,1,n,f):fread(ptr,1,n,f))==n,"scene stream");
 }
 template<typename T> void scalar(T& t){static_assert(std::is_trivially_copyable_v<T>);bytes(&t,sizeof(t));}
 template<typename T> void vec(vector<T>& arr){
   U num=arr.size();scalar(num);ensure(num<50000000,"capacity");
   if(!write){
      if constexpr (std::is_same_v<T,Vert>)arr.resize(num,Vert({},Z,Mat(0x111111)));
      else if constexpr (std::is_same_v<T,Dot>)arr.resize(num,Dot({},1,{},0));
      else arr.resize(num);
   }
   if(num)bytes(arr.data(),sizeof(T)*num);
 }
 void graph(World& w){
   U n=w.assets.size();scalar(n);ensure(n==w.assets.size(),"asset count");
   for(auto& a:w.assets){
      U len=a.name.size();scalar(len);ensure(len<=4096,"name");
      string nm=a.name;nm.resize(len);bytes(nm.data(),len);
      if(nm!=a.name){fprintf(stderr,"Expected %s got %s\n",nm.c_str(),a.name.c_str());exit(5);}
      scalar(a.center);scalar(a.radius);scalar(a.weight);scalar(a.gates);scalar(a.mask);scalar(a.dynamicTrace);
      vec(a.fixed);U parts=a.parts.size();scalar(parts);ensure(parts==a.parts.size(),"parts");
      for(auto& m:a.parts){scalar(m.glass);scalar(m.bounds);vec(m.v);vec(m.i);vec(m.stars);vec(m.lamps);}
   }
   vec(w.lights);vec(w.blocks);vec(w.mist);U end=1903;scalar(end);ensure(end==1903,"footer");
 }
};
