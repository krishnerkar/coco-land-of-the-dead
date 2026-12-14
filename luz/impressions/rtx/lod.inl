        for(auto& a:scene.assets){
            if(!a.mask)continue;
            auto& fixed=a.fixed;
            vector<vector<Instance*>> buckets(a.parts.size());
            for(auto& v:fixed){
                V pos=v.pose()(a.center);
                float r=a.radius*v.pose().radius();
                float horizontal=length((pos-V{0,0,0}).xy());
                if(horizontal>1030+r||pos.z>666+r)continue;
                int l=pos.z>425||horizontal>551+r?2:horizontal>310+r?1:0;
                if(r>49.f&&horizontal<670+r)l=0;
                if(a.mask==2)l=2;
                l=min(int(a.parts.size()-1),l);buckets[l].push_back(&v);
            }
            for(int l=0;l<int(a.parts.size());l++){
                auto& m=a.parts[l];
                bool dynamic=!l&&!a.animated.empty()&&a.dynamicTrace;
                if((buckets[l].empty()&&!dynamic)||m.i.empty())continue;
