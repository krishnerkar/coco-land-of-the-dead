    // Skylight from the open cenote wraps the wet hair and turns the cheek.
    if(k>=74u&&k<=77u&&distance(p,float3(-100.575,244.673,-22.625))<.62) {
        float feather=1.-smoothstep(.359,.62,distance(p,float3(-100.575,244.673,-22.625)));
        float3 sunlit=color;
        float3 north=normalize(float3(-.836,.16,.643));
        float3 key=normalize(float3(.873,-.083,-.303));
        float hair=k==75u?1.:0.;
        float skin=k==74u?1.:0.;
        float facing=saturate(dot(-dir,n));
        float contour=pow(1.-facing,2.08);
        float raking=max(0.,dot(n,north));
        float open=smoothstep(-.24,.912,dot(n,key));
        float turn=.513+.544*open;
        float rimS=pow(raking,1.6)*(.658+.943*contour);
        color*=mix(float3(.812,.915,1.03),float3(.777,.91,1.136)*turn,skin);
        color+=float3(.053,.141,.247)*rimS*(.451+skin*.785+hair*.976)*(.39+.61*occ);
        color+=float3(.024,.046,.086)*(.25+.754*saturate(dot(n,float3(-.71,-.58,.38))))*(1.-open)*skin;
        color+=pow(saturate(dot(refl,north)),18.)*float3(.086,.162,.232)*hair;
        color=mix(sunlit,color,feather);
    }
