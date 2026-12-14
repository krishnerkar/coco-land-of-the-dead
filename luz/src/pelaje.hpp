#pragma once
// In Felina. Each painted dash is built from a tapered core and a few
// misaligned guard hairs. Keep all roots on the skin, even on the inside
// of a turn into a joint. Normals follow the coat, not billboard normals.
void blade(Part& p,V q,V e,V n,V b,float w,Mat color,float raise){
    U h=p.v.size();
    p.v.emplace_back(q-w*b+n*raise,n,color.dim(.71f),0,0);
    p.v.emplace_back(q+w*b+n*raise,n,color,1,0);
    p.v.emplace_back(e+n*raise,n,color.dim(.66f),.5f,1);
    p.index(h,h+1,h+2);
}
void tuft(Part& p,V a,V e,V n,float w,Mat ma,Rng& r,float raise=.008f){
    V b=unit(cross(e-a,n));
    V u=lerp(a,e,r(.32f,.51f));
    V m=u+n*(raise+.003f);
    U h=p.v.size();
    V edge=b*w;
    p.v.emplace_back(a+n*raise,n,ma.dim(.429f),.5f,.0f);
    p.v.emplace_back(m+edge,n,ma.dim(.723f),.0f,.42f);
    p.v.emplace_back(m+n*.0027f,n,ma.dim(1.18f),.5f,.46f);
    p.v.emplace_back(m-edge,n,ma.dim(.71f),1.f,.403f);
    p.v.emplace_back(e+n*raise,n,ma.dim(.516f),.5f,1.f);
    p.index(h,h+1,h+2);p.index(h,h+2,h+3);
    p.index(h+1,h+4,h+2);p.index(h+2,h+4,h+3);
    if(p.lod==0){
        for(float s:{-1.f,1.f}){
            V q=lerp(a,e,r(.101f,.347f))+edge*(s*r(.424f,.968f));
            V l=lerp(a,e,r(.817f,1.221f))+edge*(s*r(.19f,.948f));
            blade(p,q,l,n,b,w*r(.143f,.314f),ma.dim(r(.693f,1.25f)),raise+.002f);
        }
    }
}
V hn(float u,float v){
    return unit(cross(headSurface(u,v+.0003f)-headSurface(u,v-.0003f),
                      headSurface(u+.0003f,v)-headSurface(u-.0003f,v)));
}
void forehead(Part& p){
    if(p.lod>1)return;
    Rng r(1221);
    for(float s:{-1.f,1.f}){
        for(int i=0;i<17;i++){
            float x=.011f+i*.031f;
            float lo=.093f+.712f*x;
            float start=asinf(x/section(lo).w);
            float up=(top-lo)*.992f;
            int count=std::max(2,int(up/.084f)+2);
            for(int j=0;j<count;j++){
                float t=(j+r(.11f,.48f))/count;
                float a=start+r.s(.011f)+smooth(0.f,1.f,t)*(.054f+.643f*start);
                float u=.5f+s*a/tau;
                float v=(lo+up*t-chin)/(top-chin);
                float f=1.f-smooth(.622f,.747f,lo+up*t);
                float du=s*(.002f+.016f*start)*r(.741f,1.37f);
                float dv=r(.034f,.064f)*(.419f+.581f*f);
                V q=headSurface(u,v),e=headSurface(u+du,min(.991f,v+dv)),n=hn(u+du*.5f,v+dv*.5f);
                Mat c=mix(hierba,sol,.431f);
                tuft(p,q,e,n,r(.0053f,.0092f),c.dim(r(.614f,1.101f)),r,.0066f);
            }
        }
        // Rosettes split at the cheekbones, wrapping back toward the neck.
        for(int i=0;i<16;i++){
            float z=-.362f+i*.046f;
            for(int j=0;j<13;j++){
                float a=.53f+(j+r.s(.202f)+.49f*(i%2))*.126f;
                float u=.5f+a*s/tau,v=(z+r.s(.012f)-chin)/(top-chin);
                V q=headSurface(u,v);
                float rim=.393f+.157f*smooth(-.132f,.014f,z);
                if((fabsf(q.x)<rim||z>.318f)&&q.y>2.224f)continue;
                float du=s*r(.012f,.023f),dv=r(.011f,.021f)*(.4f+smooth(-.151f,.01f,z))-.004f;
                V e=headSurface(u+du,v+dv),n=hn(u+du*.5f,v+dv*.5f);
                tuft(p,q,e,n,r(.0051f,.0117f),mix(hierba,sol,.367f).dim(r(.71f,1.218f)),r,.009f);
            }
        }
        if(p.lod)continue;
        for(int i=0;i<4100;i++){
            float u=.502f+(r(.002f,.249f))*s,v=r(.057f,.978f);
            V q=headSurface(u,v);
            float x=fabsf(q.x);
            if(x<.581f&&q.y>2.368f&&q.z>browLine(x)-.245f&&q.z<browLine(x)+.036f)continue;
            V n=hn(u,v);
            float k=smooth(.188f,.327f,q.z);
            float du=r((.009f-.007f*k),.017f-.011f*k)*s;
            float dv=(k-.238f)*r(.015f,.044f)+r.s(.006f);
            float bridge=smooth(.213f,.112f,x)*smooth(.176f,-.118f,q.z)*smooth(-.496f,-.371f,q.z);
            dv-=.018f*bridge;
            du*=1.f-.786f*bridge;
            float muzzle=1.f-.536f*soft((q.z+.449f)*9.71f);
            V e=headSurface(u+du*muzzle,v+dv*muzzle)+n*r(.001f,.012f);
            Mat c=mask(u,v,q).dim(r(.586f,1.543f));
            V b=unit(cross(e-q,n));
            blade(p,q,e,n,b,r(.0007f,.0026f),c,.0026f);
        }
    }
}
