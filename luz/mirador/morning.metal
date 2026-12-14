
// La primera luz. The position of a surface, in metres, sets its cue.
// The first phrase travels out of the flowers on the bridge.
// The next begins at the sound hole of the instrument on the cable car.
float firstLight(float2 uv,float z,constant View& v){
    float t=v.air.z;
    float3 p=ray(uv,v)*z+v.eye.xyz;
    float logd=log2(1.+z);
    float d=length(p-v.wind.xyz);
    float mask=1.;
    if(t<9.){
        float3 centre=float3(-.32,-424.36,67.14);
        float3 offset=(p-centre)*float3(1.24,.786,1.35);
        float r=length(offset);
        float front=.54*smoothstep(.083,.379,t)+.788*smoothstep(.5,.986,t);
        front+=1.9*smoothstep(1.224,1.72,t)+11.8*smoothstep(1.626,3.11,t)+126.*smoothstep(2.96,5.18,t);
        float gleam=front-r;
        float width=.232+.146*front;
        float flowers=smoothstep(-width,width,gleam)*smoothstep(.089,.278,t);
        float band=(.5-uv.y)*1.16+(.5-uv.x)*.34+.147*sin(8.21*uv.x);
        float crest=.109*min(8.,max(0.,logd-3.3));
        float onset=4.29+band+crest;
        float skyline=smoothstep(onset-.369,onset+.365,t);
        // A final overlap of cold light when the orchestra rises.
        mask=max(flowers,max(skyline,.24*smoothstep(2.798,4.381,t)));
    }else if(t<15.01){
        float slope=.981*uv.x+.192*uv.y;
        float flow=10.557+2.19*slope+.081*min(10.,logd);
        mask=1.-smoothstep(flow-.079,flow+.092,t);
    }else{
        // Keep near surfaces of the moving carriage separate from the canyon.
        float farField=1.-smoothstep(6.3,8.12,d);
        float edge=15.63+1.785*uv.x+.23*(.5-uv.y)+.116*min(3.,logd-4.66);
        float city=smoothstep(edge-.131,edge+.14,t);
        float radius=.237*smoothstep(18.759,19.049,t);
        radius+=.69*smoothstep(19.158,19.721,t);
        radius+=.927*smoothstep(19.834,20.324,t);
        radius+=5.8*smoothstep(20.247,21.696,t);
        float feather=.062+radius*.112;
        float wood=smoothstep(d-feather,d+feather,radius)*smoothstep(18.761,18.837,t);
        mask=mix(city,wood,farField);
        mask=max(mask,smoothstep(21.436,21.699,t));
    }
    return saturate(mask);
}
kernel void restoreLight(texture2d<float,access::read> raw [[texture(0)]],
                         texture2d<half,access::read> plaster [[texture(1)]],
                         texture2d<float,access::write> out [[texture(2)]],
                         constant float& when [[buffer(0)]],
                         uint2 id [[thread_position_in_grid]]){
    if(id.x>=raw.get_width()||id.y>=raw.get_height())return;
    float3 lit=raw.read(id).rgb;
    float4 plate=float4(plaster.read(id));
    float mask=saturate(plate.a);
    float3 value=sqrt(mix(plate.rgb*plate.rgb,lit*lit,mask));
    float rim=saturate(4.*mask*(1.-mask));
    float sky=when>=2.89&&when<=7.72?.499:1.;
    float power=rim*rim*(.072+.37*pow(rim,6.))*sky;
    value+=float3(1.04,.67,.272)*power*(1.-value*.64);
    value=mix(value,lit,smoothstep(.98,1.,mask));
    out.write(float4(value,1.),id);
}
