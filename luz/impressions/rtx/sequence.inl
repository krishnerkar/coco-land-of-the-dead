        auto local=mobiles(world,v);
        v.extra.w=float(local.size());
        v.wind.v.x=0;
        for(auto& event:world.flashes){
            if(v.wind.v.x==28)break;
            if(dist(v.eye.v,event.center.v)>1692.f)continue;
            v.flashes[int(v.wind.v.x++)]=event;
        }
        if(local.empty())local.emplace_back();
        visible.gather(world,v,lod);
