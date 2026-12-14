from pathlib import Path
import subprocess as sp,sys,re,os,concurrent.futures,hashlib
src=sys.argv[1] if len(sys.argv)>1 else 'rushes'
s=Path('../'+src+'.metal').read_text()
out=Path(src);out.mkdir(exist_ok=True)
s=s[s.index('constant float PI'):]
s=re.sub(r'^constexpr sampler.*$','',s,flags=re.M)
s=re.sub(r'\b(in|out|static_assert|matrix|uniform|linear|sample|precise|smooth|point|triangle|centroid|flat|interface|shared|namespace|texture)\b(?!\s*\()',r'zz\1',s)
s=s.replace('packed_float3','float3').replace('[[position]]',': SV_Position').replace('[[point_size]]',': SV_PointSize')
s=s.replace('uint type [[zzflat]]','nointerpolation uint type').replace('[[color(0)]]',': SV_Target0').replace('[[color(1)]]',': SV_Target1')
s=s.replace('using RayWorld=raytracing::instance_acceleration_structure;','typedef RaytracingAccelerationStructure RayWorld;')
s=s[:s.index('    raytracing::intersector')]+'''
    RayDesc R={start,margin<.047?.00048:.013,(end-start)/d,d-margin};
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH|RAY_FLAG_FORCE_OPAQUE> rq;
    rq.TraceRayInline(scene,0u,1u,R);while(rq.Proceed()){}
    return rq.CommittedStatus()==COMMITTED_TRIANGLE_HIT;
}
'''+s[s.index('RayBounce castRay'):]
s=s[:s.index('    raytracing::intersector')]+'''
    RayDesc R={o,(abs(o.x+352.45)<1.8&&abs(o.y+216.44)<1.8)?.00061:.014,d,far};
    RayQuery<RAY_FLAG_FORCE_OPAQUE> rq;
    rq.TraceRayInline(scene,0u,mask,R);while(rq.Proceed()){}
    RayBounce b=(RayBounce)0;
    if(rq.CommittedStatus()!=COMMITTED_TRIANGLE_HIT){b.dist=-1.;return b;}
    b.dist=rq.CommittedRayT();
    b.p=o+d*b.dist;
    RayInfo info=scopes[rq.CommittedInstanceIndex()];
    Vertex v=verts[info.vertexBase+tris[info.index+rq.CommittedPrimitiveIndex()*3]];
'''+s[s.index('    b.n=normalW'):]
s=re.sub(r'\bauto (\w+)=castRay',r'RayBounce \1=castRay',s)
s=s.replace('constant View&','View').replace('constant float&','float').replace('constant int&','int').replace('constant ','static const ')
s=s.replace('mix(','lerp(').replace('fract(','frac(').replace('discard_fragment()','discard').replace('dfdx(','ddx(').replace('dfdy(','ddy(')
s=re.sub(r'\bdevice const (\w+)\*',r'StructuredBuffer<\1>',s)
s=re.sub(r'texture([23])d<(?:half|float),access::(write|read_write)>',r'RWTexture\1D<float4>',s)
s=re.sub(r'texture([23])d<half(?:,access::read)?>',r'Texture\1D<float4>',s)
s=s.replace('depth2d<float,access::read>','Texture2D<float>')
s=s.replace('.sample(','.SampleLevel(').replace('level(','(')
s=re.sub(r'(\w+)\.read\(([^\)]+)\)',r'\1[\2]',s)
s=re.sub(r'(\w+)\.get_(width|height|depth)\(\)',lambda m:'dimensions('+m[1]+').'+{'width':'x','height':'y','depth':'z'}[m[2]],s)
def write(m):
    t=m[2];n=0
    for i,c in enumerate(t):
        if c=='(':n+=1
        elif c==')':n-=1
        elif not n and c==',':return m[1]+'['+t[i+1:]+']='+t[:i]+';'
    raise ValueError(t)
s=re.sub(r'(\w+)\.write\(([^;]+?)\);',write,s)
s=s.replace('refrac(','refract(')
s=s.replace('fragment half4 shine(LightPoint ', 'struct BulbIn {float4 pos: SV_Position;half4 c;half3 brush;};\nfragment half4 shine(BulbIn ')
# Interpolators use float on both Turing+ and RTX Blackwell graphics queues.
s=re.sub(r'struct (?:Vary|LightPoint|BulbIn|GBuffer) \{[^}]*\}',lambda m:m[0].replace('half','float'),s)
s=s.replace('fragment half4 ','fragment float4 ')
s='''#define TRACE 2
[[vk::binding(19)]] SamplerState linearClamp;
[[vk::binding(20)]] SamplerState cubeEdge;
[[vk::binding(21)]] SamplerState wrp;
uint2 dimensions(Texture2D<float4> t){uint2 n;t.GetDimensions(n.x,n.y);return n;}
uint2 dimensions(RWTexture2D<float4> t){uint2 n;t.GetDimensions(n.x,n.y);return n;}
uint3 dimensions(Texture3D<float4> t){uint3 n;t.GetDimensions(n.x,n.y,n.z);return n;}
uint3 dimensions(RWTexture3D<float4> t){uint3 n;t.GetDimensions(n.x,n.y,n.z);return n;}
'''+s
pat=r'^(kernel|vertex|fragment) (\w+) (\w+)\(([^{}]*?)\)\s*\{'
kernels={}
for m in re.finditer(pat,s,re.M):
    p=m.end();l=1
    while l:
        l+=int(s[p]=='{')-int(s[p]=='}');p+=1
    kernels[m[3]]=m,p
def make(name):
    m,end=kernels[name];stage={'kernel':'compute','vertex':'vertex','fragment':'fragment'}[m[1]]
    pre='';params=[];body='';ret=''
    a=re.sub(r'#if TRACE|#endif','',m[4])
    for raw in a.split(','):
        q=re.fullmatch(r'(\S+)\s+(\w+)\s*\[\[(\w+)(?:\((\d+)\))?\]\]',raw.strip())
        if not q:raise ValueError(raw)
        typ,key,qual,num=q.groups()
        if qual=='buffer' or qual=='texture':
            if typ=='View':typ='ConstantBuffer<View>'
            if typ in ('int','float'):
                pre+='struct Push { '+typ+' amount; }; [[vk::push_constant]] Push push;\n'
                body+=typ+' '+key+'=push.amount;\n'
            else:
                ix=int(num)+(10 if qual=='texture' else 0)
                if stage=='vertex':ix+=22 if ix else 0
                prefix=''
                if typ.startswith('RW'):
                    ix+=20
                    fmt='rgba16' if name=='grade' else 'rgba16f'
                    prefix='[[vk::image_format("'+fmt+'")]] '
                pre+=prefix+'[[vk::binding('+str(ix)+')]] '+typ+' '+key+';\n'
        elif qual=='stage_in':params.append(typ+' '+key)
        else:
            sem={'thread_position_in_grid':'DispatchThreadID','vertex_id':'VulkanVertexID','instance_id':'VulkanInstanceID','point_coord':'PointCoord'}[qual]
            params.append(typ+' '+key+':SV_'+sem)
    if stage=='compute':
        pre+=('[numthreads(8,4,4)]' if name in {'inject','diffuseGI','randomField'} else '[numthreads(16,8,1)]')+'\n'
    if stage=='fragment' and m[2]!='GBuffer':ret=' : SV_Target0'
    ep=pre+'[shader("'+stage+'")]\n'+m[2]+' '+name+'('+','.join(params)+')'+ret+'{\n'+body
    result=s
    for key,(k,e) in reversed(list(kernels.items())):
        result=result[:k.start()]+(ep+result[k.end():e] if key==name else '')+result[e:]
    f=out/(name+'.slang')
    o=f.with_suffix('.spv')
    if f.is_file() and f.read_text()==result and o.exists() and o.stat().st_mtime>=f.stat().st_mtime:return
    f.write_text(result)
    with f.with_suffix('.err').open('w') as log:
        p=sp.run(['slangc',str(f),'-entry',name,'-target','spirv','-profile','spirv_1_5','-fvk-use-scalar-layout','-O2','-o',str(o)],stderr=log)
    print(name,p.returncode,flush=True)
if __name__=='__main__':
    with concurrent.futures.ThreadPoolExecutor(3) as pool:list(pool.map(make,sys.argv[2:] or kernels))
