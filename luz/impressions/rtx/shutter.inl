        vector<int> order;
        order.reserve(samples);
        for(int j=0;j<samples;j++)order.push_back(j);
        std::sort(order.begin(),order.end(),[](int a,int b){return radicalInverse(a,5)<radicalInverse(b,5);});
        vector<int> shutterIndex(samples);
        for(int j=0;j<samples;j++)shutterIndex[order[j]]=(j+samples/2)%samples;
        for(int j=0;j<samples;j++){{
            float u=(float(j)+.5f)/samples;
            float now=time+((shutterIndex[j]+.5f)/samples-.5f)*shutter;
            Camera c=track(now);s.animate(now);
            V jitter,lens;
            if(samples>1){jitter=V{radicalInverse(j+1,2)-.5f,radicalInverse(j+1,3)-.5f};lens=polar(j*2.399963f,sqrtf(u));}
            View v(c,W,H,now,jitter,lens,lod,quality);
            v.extra=Q(float(j),float(samples),2.f,0.f);
