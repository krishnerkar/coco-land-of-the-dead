
// Mirador. A warm sculpting light uses the actual opaque geometry buffers.
// The rays, aperture and surface positions belong to the same film camera.
kernel void plaster(constant View& v [[buffer(0)]],
                    texture2d<half,access::read> normal [[texture(0)]],
                    depth2d<float,access::read> depth [[texture(1)]],
                    texture2d<half,access::read_write> held [[texture(2)]],
                    texture2d<float,access::write> copy [[texture(3)]],
                    uint2 id [[thread_position_in_grid]]){
    if(any(id>=uint2(v.screen.xy)))return;
    float2 uv=(float2(id)+.5)/v.screen.xy;
    float3 bg=mix(float3(.20,.231,.30),float3(.487,.51,.536),saturate(uv.y*1.38));
    float d=depth.read(id);
    float3 value=bg;
    if(d>0.0000005){
        float z=v.fwd.w/d;
        float3 pos=z*ray(uv,v);
        float3 n=normalize(float3(normal.read(id).xyz)+1e-7);
        float3 eye=normalize(-pos); n=dot(n,eye)<0?-n:n;
        float3 key=normalize(-.67*v.right.xyz+.81*v.up.xyz-.59*v.fwd.xyz+float3(.0,.0,.47));
        float3 bounce=normalize(.54*v.right.xyz-.63*v.up.xyz-.48*v.fwd.xyz);
        float3 rim=normalize(.87*v.right.xyz+.59*v.up.xyz+.48*v.fwd.xyz);
        float shade=.62+.38*dot(n,key);
        float rimPower=saturate(dot(n,rim));
        float3 tint=mix(float3(.893,.891,.922),float3(1.,.979,.918),shade);
        float spec=pow(saturate(dot(n,normalize(key+eye))),35.);
        float3 color=(.191+.72*shade*shade+.08*spec)*tint;
        color+=float3(.119,.134,.161)*saturate(dot(n,bounce));
        color+=float3(.22,.23,.251)*rimPower*rimPower;
        // Log-polar depth samples pick up cornices, shell rims and facial contours.
        float inv=1./v.screen.x;
        float metres=2.*z*v.right.w*inv;
        int count=v.film.w<.8?12:32;
        float phase=v.extra.x*2.39996323+.839;
        float2 inc=float2(cos(phase),sin(phase));
        float sumOccl=0.,sumWeight=0.,edge=0.;
        float radius=clamp(1.51*pow(z,.37)/metres,9.,v.screen.x*.039);
        for(int i=0;i<count;i++){
            float u=(float(i)+.16)/float(count);
            float r=1.11+radius*u*u;
            int2 p=int2(id)+int2(round(r*inc));
            inc=float2(-.737369*inc.x-.675491*inc.y,.675491*inc.x-.737369*inc.y);
            if(any(p<0)||any(p>=int2(v.screen.xy)))continue;
            float a=depth.read(uint2(p));
            float weight=1./(1.+u*.8);sumWeight+=weight;
            if(a<=1.e-7)continue;
            float other=v.fwd.w/a;
            float3 offset=ray((float2(p)+.5)/v.screen.xy,v)*other-pos;
            float ratio=length(offset)/max(.000001,r*metres);
            float c=max(0.,dot(n,normalize(offset))-.043);
            sumOccl+=weight*c*rsqrt(1.+.023*ratio*ratio);
            if(i<4){
                float3 m=normalize(float3(normal.read(uint2(p)).xyz)+.000001);
                edge+=max(.0,1.-abs(dot(n,m)))*(1.-smoothstep(2.,5.,ratio));
            }
        }
        color*=exp(-2.37*sumOccl/max(.001,sumWeight)-edge*.058);
        float aerial=.12+.88*exp(-.00217*length(pos));
        value=mix(bg,color,aerial);
    }
    float4 color=float4(value,1);
    float count=v.extra.x;
    if(count>0)color=mix(float4(held.read(id)),color,1./(count+1.));
    held.write(half4(color),id);
    copy.write(color,id);
}
