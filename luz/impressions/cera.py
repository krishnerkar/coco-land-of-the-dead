"""The workbench. Extra scattered light through translucent surfaces in the macro shot."""
from pathlib import Path
from material import prepare

def workbench(folder):
    root=Path(folder)
    metal=prepare(root/'rushes.metal').read_text()
    target=root/'table.metal'
    def sub(a,b):
        nonlocal metal
        assert metal.count(a)==1,a
        metal=metal.replace(a,b)
    # Subsurface scattering in the candle wall is a source term. It still
    # lights the wax when the normal faces away from the central wick.
    sub('''            if(k==69u&&abs(l.c.w-1.79)<.002) {
                lampColor+=float3(2.51,.602,.11)*exp(-32.*max(0.,sqrt(r2)-.028))*(1.+.081*sin(11.73*t+l.c.x*27.1));
            }''','''            if(k==69u&&abs(l.c.w-1.79)<.002)energy*=.68;''')
    sub('''        float ndl=saturate((incidence+.125)*.89);''','''        if(k==69u&&smallScale&&abs(l.c.w-1.79)<.002&&dot(d.xy,d.xy)<.0027) {
            float phase=l.c.x*27.1;
            float ripple=.961+.090*sin(t*11.81+phase)+.055*cos(t*17.6+phase*1.379);
            // The flame is held inside the lip. Approximate variable thickness
            // from the distance to the liquid well. Red travels furthest.
            float h=max(0.,d.z-.0398);
            float thickness=.91*max(0.,length(d.xy)-.0116);
            float a=sqrt(h*h+thickness*thickness);
            float meniscus=.812+.186*dot(n,float3(-.74,.36,.53))+.104*abs(dot(n,dir));
            // The flame shifts a few millimetres from the centre line.
            float crumb=.944+.116*getNoise(noise,p*2.037)+.121*sin(213.*p.z+3.*sin(66.*p.x));
            meniscus*=mix(1.,crumb,.344);
            float3 warmth=float3(1.893,.782,.274)*exp(-float3(34.,46.,58.)*a);
            float3 lip=float3(.61,.378,.18)*exp(-float3(88.,96.,111.)*a);
            lampColor+=(warmth+lip)*ripple*meniscus;
        }
        float ndl=saturate((incidence+.125)*.89);''')
    sub('''        float rough=.862+.19*getNoise(noise,p*1.23);
        c*=rough*float3(.716,.61,.52);''','''        float banding=.5+.5*cos(614.*localG.z+1.43*sin(35.*localG.x+9.*localG.y));
        float rough=.823+.28*getNoise(noise,p*1.23)+.024*banding;
        c*=rough*float3(.695,.582,.496);
        spec=.263;expn=66.;glossTint=float3(1.,.941,.821);''')
    sub('''    if(k==70u) {
        float q=saturate(s.local.z*21.);
        c.rgb=half3(mix(mix(float3(.128,.071,.72),float3(1.,.537,.092),smoothstep(.0,.146,q)),
                         float3(1.,.085,.0067),smoothstep(.281,1.,q)));
        c.a=half(.853+12.79*smoothstep(.031,.315,q)*(1.-.891*smoothstep(.407,.981,q)));
    }''','''    if(k==70u) {
        float q=saturate((s.local.z+.0027)*19.28);
        float blue=1.-smoothstep(.007,.19,q);
        float3 hot=mix(float3(1.,.662,.263),float3(1.,.212,.014),smoothstep(.38,.89,q));
        c.rgb=half3(mix(hot,float3(.101,.137,.538),blue));
        c.a=half(.710+8.964*smoothstep(.117,.31,q)*(1.-.928*smoothstep(.36,.954,q)));
    }
    if(k==33u&&s.local.z<.0052&&length(s.local.xy)<.0062&&abs(p.x+352.449)<1.25&&abs(p.y+216.44)<1.25){
        c.rgb=half3(.071h,.078h,.296h);c.a=1.111h;
    }''')
    # Keep the near-ray offset smaller than the eyelid and the locks
    # of hair in this portrait. The wider city uses its normal bias.
    sub('float radius=smallScale?', '''bool portrait=abs(p.x+349.99)<.713&&abs(p.y+213.41)<.770&&abs(p.z-154.23)<.577;
    float radius=portrait?.00052+metres*.31:smallScale?''')
    sub('float fall=smallScale?', 'float fall=portrait?clamp(l.c.w*.025,.012,.051):smallScale?')
    sub('ray(start,(end-start)/d,margin<.047?',
        'ray(start,(end-start)/d,(margin<.047||(abs(start.x+349.99)<.74&&abs(start.y+213.41)<.795))?')
    sub('ray(o,d,(abs(o.x+352.45)<1.8&&abs(o.y+216.44)<1.8)?',
        'ray(o,d,((abs(o.x+352.45)<1.8&&abs(o.y+216.44)<1.8)||(abs(o.x+349.99)<.74&&abs(o.y+213.41)<.795))?')
    # At 46.5 seconds the first note of the answer is heard to his
    # right. Raise the actual warm key at the window, then let the
    # reflection carry on after his eyes have found its source.
    sub('float3 glints=0.;', '''float answer=.744*smoothstep(5.832,6.319,t)+.256*smoothstep(5.911,6.668,t)
                -.057*smoothstep(6.673,7.066,t);
    float3 glints=0.;''')
    sub('float3 energy=falloff(l,r2);', '''float3 energy=falloff(l,r2);
        if(abs(l.c.x+349.4292)<.003&&abs(l.c.y+213.5662)<.003&&abs(l.c.z-154.647)<.003) {
            energy*=mix(float3(.207,.329,.659),float3(1.,1.,1.),answer);
        }''')
    # Dye grain and a slight colour change below the lower lid. Coordinates
    # are local to the head, so these marks do not slide on the skin.
    sub('''    if(k==68u) {
        // Book-matched''','''    if(p.x< -346.&&p.x> -354.&&p.y> -220.&&p.y< -211.) {
        if(k==74u&&s.local.z>.962) {
            float3 m=(s.local-float3(0.,.029,1.157))*float3(-1.,-1.,1.)/.938;
            float3 h=float3(dot(m,float3(.99627,.00797,-.08589)),
                dot(m,float3(-.00448,.99916,.04083)),dot(m,float3(.086143,-.0403,.99546)));
            float2 cheek=(float2(abs(h.x),h.z)-float2(.083,-.052))/float2(.055,.03);
            float blush=exp(-dot(cheek,cheek))*(1.-smoothstep(-.134,-.087,h.y));
            float2 eye=(float2(abs(h.x),h.z)-float2(.063,.008))/float2(.053,.047);
            float shade=exp(-1.13*dot(eye,eye))*(1.-smoothstep(-.126,-.079,h.y));
            c.rgb*=half3((1.-shade*float3(.194,.335,.31))*(1.+float3(.073,-.154,-.061)*blush));
        }
        if(k==77u||k==76u) {
            float h=s.local.z;
            float radius=abs(abs(s.local.x)-.06431);
            if(k==77u) {
                float sink=smoothstep(.028,.045,-h);
                float shade=smoothstep(.004,.042,h);
                float contact=max(smoothstep(.026,.052,radius),sink);
                c.rgb*=half3((1.-.42*shade)*(1.-contact*float3(.258,.493,.538)));
                c.a*=half(.832-.69*contact-.24*shade);
                // The lower lids now occlude the globe geometrically.
                c.rgb*=half(1.-.18*smoothstep(.019,.038,h));
            }else if(k==76u&&c.a<.3h) {
                c.rgb*=half3(1.131h,1.052h,.989h);
            }
        }
        if(k==45u) {
            float3 q=s.local*float3(764.,739.,879.);
            float pitch=smoothstep(.2,1.1,length(fwidth(q)));
            float weft=.07*cos(q.x*TAU)*cos(q.z*3.14)+.29*(hash3i(int3(floor(q)))-.5);
            c.rgb*=half(1.+weft*(1.-pitch));
        }
    }
    if(k==68u) {
        // Book-matched''')
    sub('''    float3 color=c*irradiance*occ+(glints*glossTint+lampColor)*sqrt(occ);''','''    if(abs(p.x+350.)<2.16&&abs(p.y+213.41)<1.83&&abs(p.z-154.26)<.89) {
        // The warm key falls from his right. A cool return from the
        // city skims the opposite cheek, the ear and the outer sleeves.
        float3 cool=normalize(float3(-.723,.463,.531));
        float3 amber=normalize(float3(.854,-.208,.563));
        float rim=pow(1.-saturate(dot(n,-dir)),1.91);
        float sky=smoothstep(-.183,.876,dot(n,cool));
        float keyside=smoothstep(-.362,.793,dot(n,amber));
        float3 r=reflect(dir,n);
        float glint=.185+.815*answer;
        if(k==74u) {
            irradiance*=mix(float3(.641,.751,.981),float3(1.016,1.041,.93),keyside);
            lampColor*=float3(.82,.86,.917);
            lampColor+=float3(.057,.236,.615)*sky*(rim*.977+.043);
            lampColor+=float3(.131,.045,.011)*keyside*rim*glint;
            float catchlight=pow(saturate(dot(r,amber)),29.);
            lampColor+=float3(.097,.041,.021)*catchlight*glint;
        }else if(k==75u) {
            float arc=dot(n,normalize(float3(-.016,-.936,.343)));
            float lobe=exp(-31.*pow2(arc-.394))*.55+exp(-9.*pow2(arc-.262))*.245;
            lampColor+=float3(.082,.213,.49)*(sky*rim*.976+.21*lobe*(.31+sky));
            lampColor+=float3(.359,.089,.024)*max(0.,dot(n,amber))*rim*.748*glint;
            lampColor+=float3(.061,.035,.012)*pow(saturate(dot(r,amber)),13.)*glint;
        }else if(k==45u) {
            lampColor+=float3(.071,.219,.45)*rim*(.126+.88*sky);
            irradiance*=mix(float3(.69,.79,.94),float3(1.,.95,.917),keyside);
        }else if(k==76u||k==77u){
            float glow=pow(saturate(dot(r,normalize(float3(-.731,-.62,.31)))),141.);
            float small=pow(saturate(dot(r,amber)),246.);
            lampColor+=float3(.23,.441,.796)*glow+float3(.531,.241,.094)*small*glint;
        }
    }
    float3 color=c*irradiance*occ+(glints*glossTint+lampColor)*sqrt(occ);''')
    if not target.exists() or metal!=target.read_text():
        target.write_text(metal)
    return target
