#pragma once
#include "form.hpp"
// Spatial light lookup. Each cell references all sources whose support intersects it.
struct LightMap {
    static constexpr int cell=14,nx=288,ny=256,nz=88,cells=nx*ny*nz;
    static constexpr V origin{-2016,-1120,-196};
    vector<U> starts,items;
    template<class F> void overlap(Light l,U key,F f){
        float d=l.center.w;
        V lo=(l.center.v-origin-V(d))/cell,hi=(l.center.v-origin+V(d))/cell;
        int lx=max(0,int(floorf(lo.x))),rx=min(nx-1,int(hi.x)),ly=max(0,int(floorf(lo.y))),ry=min(ny-1,int(hi.y)),lz=max(0,int(floorf(lo.z))),rz=min(nz-1,int(hi.z));
        V center=(l.center.v-origin)/cell-V(.5f);
        float test=sq(d/cell);
        for(int z=lz;z<=rz;z++)for(int y=ly;y<=ry;y++){
            float k=sq(max(0.f,fabsf(z-center.z)-.5f))+sq(max(0.f,fabsf(y-center.y)-.5f));
            for(int x=lx;x<=rx;x++)if(k+sq(max(0.f,fabsf(x-center.x)-.5f))<=test)f(x+nx*(y+ny*z),key);
        }
    }
    LightMap(const vector<Light>& lights){
        starts.assign(cells+1,0);
        for(U i=0;i<lights.size();i++)overlap(lights[i],i,[&](U a,U b){starts[a+1]++;});
        for(int i=1;i<=cells;i++)starts[i]+=starts[i-1];
        items.resize(max(1u,starts[cells]));
        vector<U> cursor(starts);
        for(U i=0;i<lights.size();i++)overlap(lights[i],i,[&](U a,U b){items[cursor[a]++]=b;});
        U most=0,busy=0;
        for(int i=0;i<cells;i++){most=max(most,starts[i+1]-starts[i]);busy+=starts[i+1]!=starts[i];}
        fprintf(stderr,"Lights: %.2fM refs, %u cells occupied, peak %u, active mean %.1f\n",items.size()/1e6,busy,most,items.size()/max((float)busy,1.f));
    }
};
struct Voxels{
    static constexpr int nx=384,ny=416,nz=224;
    static constexpr V origin{-576,-360,-102};
    static constexpr float cell=3.f;
    vector<U> packed;
    Voxels(const vector<Block>& blocks){
        packed.resize(nx*ny*nz);
        for(const Block& b:blocks){
            V h=b.half;
            Pose a=b.at;
            V w=absV(a.x)*h.x+absV(a.y)*h.y+absV(a.z)*h.z+V(cell*.45f);
            V c=(a.p-origin)/cell-V(.5f);
            V lo=c-w/cell,hi=c+w/cell;
            if(lo.x>=nx||lo.y>=ny||lo.z>=nz||hi.x<0||hi.y<0||hi.z<0)continue;
            V ix=a.x*(cell/max(len2(a.x),.0001f)),iy=a.y*(cell/max(len2(a.y),.0001f)),iz=a.z*(cell/max(len2(a.z),.0001f));
            auto unorm=[](float v){return min(255u,U(max(0.f,v)*255+.5f));};
            U col=unorm(b.c.x)|(unorm(b.c.y)<<8)|(unorm(b.c.z)<<16);
            for(int k=max(int(ceilf(lo.z)),0);k<=min(int(hi.z),nz-1);k++)
            for(int j=max(int(ceilf(lo.y)),0);j<=min(int(hi.y),ny-1);j++)
            for(int i=max(int(ceilf(lo.x)),0);i<=min(int(hi.x),nx-1);i++){
                V t=V{float(i),float(j),float(k)}-c;
                V off=h-absV({dot(t,ix),dot(t,iy),dot(t,iz)});
                float alpha=sat(.5f+min3(off)/cell)*min(1.f,.15f+2*min3(h)/cell);
                U& val=packed[i+nx*(j+ny*k)];if(unorm(alpha)>val>>24)val=col|(unorm(alpha)<<24);
            }
        }
    }
};
struct MistMap{
    static constexpr int nx=224,ny=224,nz=104;
    static constexpr V origin{-1792,-1024,-240};
    static constexpr float cell=16.f;
    vector<F16> data;
    MistMap(const vector<Cloud>& sources){
        data.resize(size_t(nx)*ny*nz*4);
        for(auto& l:sources){
            V p=(l.pos.v-origin)/cell-V(.5f);
            float r=l.pos.w/cell,zmul=l.col.w;
            V ext{r,r,r*zmul},lo=p-ext,hi=p+ext;
            for(int k=max(int(lo.z),0);k<=min(int(hi.z),nz-1);k++)
            for(int j=max(int(lo.y),0);j<=min(int(hi.y),ny-1);j++)
            for(int i=max(int(lo.x),0);i<=min(int(hi.x),nx-1);i++){
                float d2=(sq(i-p.x)+sq(j-p.y)+sq((k-p.z)/zmul))/sq(r);
                if(d2>1)continue;
                V col=l.col.v*(sq(1.f-d2)/(1+6*d2));
                auto ptr=&data[4*(i+nx*(j+ny*k))];ptr[0]+=col.x;ptr[1]+=col.y;ptr[2]+=col.z;
            }
        }
    }
};
struct View{
    Q eye,forward,right,up,screen,film,air,extra,wind;
    Light flashes[28];
    // forward.w = near, right.w = tan(fovX/2), up.w = tan(fovY/2)
    View(Camera c,int w,int h,float time,V jitter={},V lens={},float scale=1,float quality=1){
        V f=unit(c.target-c.eye);V x=unit(cross(f,Z));V y=cross(x,f);
        float a=rad(c.bank);V r=x*cosf(a)+y*sinf(a), u=y*cosf(a)-x*sinf(a);
        float tx=tanf(rad(c.fov)*.5f),ty=tx*h/w;
        V deviation=(r*lens.x+u*lens.y)*c.aperture;
        eye={c.eye+deviation,time}; forward={f,.12f};right={r,tx};up={u,ty};
        float focus=c.focus>.1f?c.focus:length(c.target-c.eye);
        screen={float(w),float(h),2*jitter.x/w+dot(deviation,r)/(focus*tx),2*jitter.y/h+dot(deviation,u)/(focus*ty)};
        film={c.exp,c.bloom,c.fade,quality}; air={c.haze,scale,0,0};
    }
    bool visible(V p,float radius,float& diameter)const{
        V d=p-eye.v;float z=dot(d,forward.v);
        if(z<-radius||z>2450+radius)return false;
        diameter=(radius/max(z,1.f))/right.w;
        return fabsf(dot(d,right.v))<=(z*right.w+radius*sqrtf(1+sq(right.w))+.5f)&&fabsf(dot(d,up.v))<=(z*up.w+radius*sqrtf(1+sq(up.w))+.5f);
    }
};
struct Batch{Part* mesh; U count,offset;};
struct Visible{
    vector<Instance> slots;
    vector<Batch> batches;
    long tris=0,points=0;
    vector<Instance> buckets[4];
    // A cut uses one detail level per object, chosen by its largest projected
    // diameter during the camera move. The tight frustum is still tested per sample.
    vector<vector<int8_t>> levels;
    void unlock(){levels.clear();}
    static int detail(const Asset& a,float diameter,float lod){
        float size=diameter*lod*a.weight;
        if(size<.00085f&&a.radius>0.f)return 8;
        int l=0;
        while(l+1<int(a.parts.size())&&size<a.gates[l])l++;
        return l;
    }
    template<class Track>
    void lock(World& world,int width,int height,float lod,Track camera,float start,float end,int bands=41){
        unlock();levels.resize(world.assets.size());
        for(int j=0;j<bands;j++){
            float time=lerp(start,end,j/float(bands-1));world.animate(time);
            Camera c=camera(time);View v(c,width,height,time);
            int index=0;
            for(auto& asset:world.assets){
                auto& level=levels[index++];size_t count=asset.fixed.size()+asset.animated.size();
                if(level.size()<count)level.resize(count,9);
                size_t i=0;
                auto inspect=[&](const Instance& s){
                    int8_t& choice=level[i++];
                    if(choice==0)return;
                    float d;Pose q=s.pose();V p=q(asset.center);float r=q.radius()*asset.radius;
                    if(!v.visible(p,r+2.8f,d))return;
                    d*=r/(r+2.8f);
                    choice=min<int>(choice,detail(asset,d,lod*1.018f));
                };
                for(const auto& s:asset.fixed)inspect(s);
                for(const auto& s:asset.animated)inspect(s);
            }
        }
    }
    void gather(World& world,const View& view,float lod=1){
        slots.clear();batches.clear();tris=points=0;
        int id=0;
        for(auto& a:world.assets){
            auto* list=levels.empty()?nullptr:&levels[id++];
            int k=-1;
            int maxL=int(a.parts.size())-1;
            for(int i=0;i<=maxL;i++)buckets[i].clear();
            auto add=[&](const Instance& t){
                k++;float d=0;Pose s=t.pose();
                if(!view.visible(s(a.center),s.radius()*a.radius,d))return;
                int l=(list&&k<int(list->size())?(*list)[k]:9);
                if(l==9)l=detail(a,d,lod);
                if(l>maxL)return;
                if(a.parts[l].v.empty()&&a.parts[l].stars.empty())return;
                buckets[l].push_back(t);
            };
            for(auto& t:a.fixed)add(t);for(auto& t:a.animated)add(t);
            for(int l=0;l<=maxL;l++)if(!buckets[l].empty()){
                Part& m=a.parts[l];auto& b=buckets[l];
                batches.push_back({&m,U(b.size()),U(slots.size())});
                slots.insert(slots.end(),b.begin(),b.end());tris+=b.size()*(m.i.size()/3);points+=b.size()*m.stars.size();
            }
        }
    }
};
