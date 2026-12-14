    vector<Light> mobiles(World& world,const View& v){
        struct Rank {float rank; Light l;};
        vector<Rank> picks;
        for(auto& a:world.assets){
            const auto& lamps=a.parts[0].lamps;
            if(lamps.empty())continue;
            for(auto& it:a.animated){
                Pose t=it.pose();float size=t.radius();
                float d=dist(t(a.center),v.eye.v);
                if(d>164+a.radius*size)continue;
                for(auto l:lamps){
                    l.center.v=t(l.center.v);l.center.w*=size;
                    l.flux.v*=it.tint.w;l.flux.w/=sq(size);
                    V o=l.center.v-v.eye.v;
                    float depth=dot(o,v.forward.v);
                    float margin=min(depth*v.right.w-fabsf(dot(o,v.right.v)),depth*v.up.w-fabsf(dot(o,v.up.v)));
                    float blend=(1.f-smooth(82.f,164.f,d))*smooth(-2.f*l.center.w,-.31f*l.center.w,margin);
                    if(blend<=0)continue;
                    l.flux.v*=blend;
                    float rank=blend*sqrtf(max3(l.flux.v))*l.center.w/(5.f+length(o));
                    picks.push_back({rank,l});
                }
            }
        }
        const int budget=32;
        float cutoff=0;
        if(picks.size()>budget){
            std::nth_element(picks.begin(),picks.begin()+budget,picks.end(),[](const Rank& a,const Rank& b){return a.rank>b.rank;});
            cutoff=picks[budget].rank;picks.resize(budget);
        }
        vector<Light> result;
        for(auto& q:picks){
            if(cutoff>1.e-7f)q.l.flux.v*=smooth(cutoff,cutoff*1.57f,q.rank);
            result.push_back(q.l);
        }
        return result;
    }
