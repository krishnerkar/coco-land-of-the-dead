#pragma once
#include "relieve.hpp"
#include "marfil.hpp"
namespace Viaje::Calaca {
const Mat liquorice(0x22192a,.023f,34),denimViolet(0x483e6d,.045f,34),
    wornViolet(0x645691,.052f,34),lining(0x2b203b,.022f,34),thread(0x8c7895,.049f,34),
    braid(0x704438,.032f,34),port(0x650c25,.033f,34),plumRed(0x360a20,.019f,34),
    carmine(0x991131,.046f,34),olive(0x6c592b,.041f,34),oliveShade(0x3d2d1c,.022f,34),
    brassOld(0x99662e,.039f,6),sole(0x472d21,.019f,34);
Mat velvet(float u,float v,float side=1.f) {
    float ripples=.496f+.149f*cosf(v*9.7f+u*2.1f)+.071f*cosf(22*v+u*4.27f);
    ripples+=.073f*sinf(u*13.67f+v*2.16f+side)+.118f*sin(v*4.85f+side*.7f);
    Mat m=mix(lining,wornViolet,sat(ripples));
    float fleck=.5f+.28f*cosf(104*u+17*v)+.231f*sinf(117*v+u*19);
    return m.dim(.889f+.211f*fleck);
}
void anatomy(Part& p){
    // Cervical vertebrae are set forward of the shoulders. Below them
    // the thoracic curve gives a little negative space between each rib.
    auto spine=[](float u){
        return V{-.051f*u-.026f*sq(u),.029f+.061f*sinf(PI*1.13f*u)-.051f*sq(u),.089f+.602f*u};
    };
    constexpr int count=18;
    for(int j=0;j<count;j++){
        float a=j/float(count),u=(j+.5f)/count;
        V root=spine(a),tip=spine((j+1.f)/count),center=spine(u);
        V z=unit(tip-root),x=shaftAxis(z,X),y=cross(z,x);
        float w=.0284f+.0051f*cosf(u*3.874f);
        auto disc=[&](float s,float t){
            float f=tau*s;
            float swell=.909f+.163f*sq(2*t-1)+.047f*cosf(4*f)+.061f*sinf(3*f-j);
            return lerp(root,tip,t)+w*swell*(x*cosf(f)+y*sinf(f)*.918f);
        };
        surface(p,disc,[&](float s,float t){return mix(chalk,marrow,.128f+.363f*sq(t*2-1));},22,8);
        for(float s:{-1.f,1.f}){
            oval(p,center+x*(s*w*.89f)+y*w*.412f,x*w*.61f,y*w*.541f,z*w*.451f,ash,12,8);
        }
        oval(p,center+y*w*.921f,x*w*.617f,y*w*.917f,z*w*.514f,mix(chalk,ash,.43f),13,8);
    }
    auto sternum=[](float t){return V{-.019f-.021f*t,-.112f+.017f*sq(2*t-1),.242f+.198f*t};};
    Sweep keel{{{sternum(-.03f),.002f,.003f},{sternum(.047f),.012f,.012f},
        {sternum(.273f),.021f,.016f},{sternum(.639f),.019f,.014f},
        {sternum(.91f),.024f,.017f},{sternum(1.f),.018f,.016f}},X};
    keel.skin(p,[&](float u,float a){
        return mix(chalk,ash,.15f+.119f*sinf(u*5.f*PI+a*.272f)+.071f*cosf(a*3));
    },29,19);
    for(float s:{-1.f,1.f}){
        for(int i=0;i<7;i++){
            float g=i/6.f;
            float w=.107f-.041f*sq((g-.52f)*1.81f);
            float h=.246f+g*.177f;
            V b=spine((h-.095f)/.586f);
            V end=i<2?V{s*(.102f-.024f*i)-.016f,-.074f-i*.013f,h-.056f}:sternum(.079f+.203f*(i-2));
            V side=b+V{s*w,-.103f,-.009f};
            V right=side+V{-s*.018f,-.039f,-.025f};
            vector<Girth> v={{b,.012f,.014f},{b+V{s*w*.536f,.008f,.012f},.009f,.011f},
                {b+V{s*w*.923f,-.038f,.011f},.009f,.014f},{side,.008f,.013f},
                {right,.008f,.0121f},{lerp(right,end,.577f)-Y*.008f-Z*.008f,.009f,.011f},
                {end,i<2?.002f:.011f,i<2?.003f:.013f}};
            Sweep rib{v,Z};
            rib.skin(p,[&](float u,float a){return mix(chalk,ash,.169f+.102f*cosf(a)+.062f*sinf(5.46f*u));},32,14);
        }
        V joint{.157f*s-.04f,-.004f,.486f};
        Sweep clavicle{{{sternum(1.f),.017f,.018f},{sternum(1.f)+V{s*.055f,.016f,.019f},.012f,.011f},
            {joint+V{-.044f*s,-.027f,.004f},.016f,.014f},{joint,.022f,.024f}},Z};
        clavicle.skin(p,ash,24,17);
        carpal(p,joint,{.037f,.033f,.031f},.241f*s);
        oval(p,joint+V{-.045f*s,.043f,-.027f},X*.06f,Y*.016f,Z*.068f,mix(ash,marrow,.2f),19,12);
    }
}

void braces(Part& p){
    // The worn suspenders tuck under the open lapels. The slides and
    // small leather tabs catch highlights when the torso tips forward.
    for(float s:{-1.f,1.f}){
        vector<V> line{{s*.049f-.007f,-.106f,.084f},{s*.057f-.009f,-.117f,.15f},
            {s*.065f-.018f,-.122f,.281f},{s*.074f-.034f,-.124f,.412f},
            {s*.092f-.044f,-.055f,.481f},{s*.092f-.044f,.012f,.491f},
            {s*.079f-.039f,.10f,.411f},{s*.045f-.022f,.117f,.292f},{.008f*s-.01f,.103f,.109f}};
        V down=unit(line[1]-line[0]);
        Sweep tab{{{line[0]-Z*.009f,.011f,.005f},{line[0]+Z*.014f,.017f,.005f},
            {line[1],.014f,.004f},{line[1]+Z*.031f,.012f,.004f}},X};
        tab.skin(p,sole,17,13);
        surface(p,[&](float u,float v){
            V q=pathAt(line,v);
            return q+V{.0251f*(u-.5f),-.0028f*sinf(PI*u)-.0012f*sinf(7.16f*v),.0008f*sinf(2.f*u)};
        },[&](float u,float v){
            return mix(liquorice,Mat(0xb95649,.053f,34),.754f*bell((u-.5f)/.105f));
        },15,35);
        for(float lateral:{-.012f,.012f})p.path([&](float v){return pathAt(line,v)+X*lateral;},35,.0019f,sole,5);
        V q=lerp(line[1],line[2],.232f+.119f*s);
        p.box(q-Y*.0048f,{.031f,.006f,.011f},brassOld);
        p.ball(line[0]-Y*.009f,.0049f,brassOld,11,7);
    }
}
void coat(Part& p,float s){
    Rng rng(s>0?692:938);
    auto shell=[&](float u,float v){
        float r=smooth(.5f,1.f,v);
        float a=u*2.688f+.467f+.224f*sinf(PI*v)-.137f*r;
        float bias=.187f-.057f*u+.023f*sinf(u*6.41f+s*.349f)-.057f*bell((u-.022f)/.086f);
        float rip=.025f*sinf(9.7f*u+1.751f*s)+.009f*sinf(67.1f*u)+.0042f*cosf(112.3f*u+.92f*s);
        float z=lerp(bias,.489f+.046f*cosf(1.74f*a)-.018f*sin(2.21f*a),v)+rip*powf(max(0.f,1.f-v),13.f);
        float w=.164f-.012f*v+.017f*sq(2*v-1);
        float fold=.009f*sinf(21*u+4.27f*v+s)*sinf(PI*v)+.004f*cosf(38.1f*u-v*4.5f);
        float y=.026f-.011f*r-(.151f+.019f*(1.f-v)+fold)*cosf(a);
        return V{-.014f-.034f*v+s*(w+fold)*sinf(a),y,z};
    };
    surface(p,shell,[&](float u,float v){return velvet(v,u*tau,s).dim(.887f+.149f*v);},78,39,int(s));
    p.path([&](float u){return shell(u,.019f);},85,.0024f,denimViolet,6);
    p.path([&](float u){return shell(u,.994f);},74,.0038f,wornViolet,6);
    // Loose thread and missing chunks on the two cut edges.
    for(int i=0;i<63;i++){
        float f=rng(.0f,.975f),d=rng(.004f,.018f);
        V a=shell(f,.007f),b=shell(f+d,.007f);
        V tip=lerp(a,b,rng.f())-Z*rng(.002f,.022f)+rng.in(.0031f);
        if(rng.yes(.491f))p.tri(a,b,tip,mix(denimViolet,lining,rng.f()));
        else p.tube(a,tip,.0007f,.00023f,thread,4,false);
    }
    for(float t:{.177f,.563f,.913f}){
        p.path([&](float v){V q=shell(t,v);return q+X*(.0014f*s);},33,.0017f,lining,5);
        for(int k=0;k<27;k++){
            float v=k/28.f;
            p.rod(shell(t+.005f,v)+X*(.0013f*s),shell(t+.005f,v+.015f)+X*(.0013f*s),.00069f,thread,4);
        }
    }
    // A pair of shaped facings turn back over the chest. The V in the
    // outer edge is a physical notch, seen from both camera positions.
    vector<V> inward={{s*.072f-.014f,-.139f,.141f},{s*.083f-.019f,-.138f,.251f},
        {s*.093f-.034f,-.135f,.378f},{s*.069f-.043f,-.119f,.469f},
        {s*.061f-.051f,-.051f,.526f},{s*.072f-.048f,.049f,.506f}};
    vector<V> outer={{s*.077f-.014f,-.141f,.137f},{s*.123f-.021f,-.125f,.259f},
        {s*.147f-.029f,-.113f,.359f},{s*.123f-.037f,-.115f,.381f},
        {s*.151f-.04f,-.099f,.419f},{s*.116f-.041f,-.062f,.492f},
        {s*.112f-.041f,.005f,.528f},{s*.118f-.042f,.070f,.49f}};
    auto facing=[&](float u,float v){
        V a=pathAt(inward,v),b=pathAt(outer,v);
        V point=lerp(a,b,u);
        point.y-=.009f*sinf(PI*u)+.0031f*sinf(3.367f*v+u*PI);
        return point;
    };
    surface(p,facing,[&](float u,float v){
        return velvet(v,u*.422f+.316f,s).dim(1.15f+.1f*sinf(u*PI));
    },16,45,int(s));
    p.path([&](float v){return facing(1.f,v);},62,.00271f,denimViolet,6);
    p.path([&](float v){return facing(.0f,v);},53,.00214f,lining,6);
    for(int i=0;i<39;i++){
        float v=i/39.f;
        V a=facing(.904f,v)-Y*.0011f,b=facing(.904f,v+.012f)-Y*.0011f;
        p.rod(a,b,.00078f,thread,4);
    }
    // Sleeveless shoulder panel with a contrasting old lining.
    auto armhole=[&](float u,float v){
        float a=lerp(-1.82f,1.613f,u);
        V o={-.04f+s*(.091f+.045f*v),.008f,.447f};
        return o+Y*(.121f*sinf(a))+Z*(.079f*cosf(a)-.017f*sq(sinf(a))-.007f*v+.0027f*sinf(11*a));
    };
    surface(p,armhole,[&](float u,float v){return velvet(u,v*.541f,s);},39,13,-int(s));
    p.path([&](float u){return armhole(u,.979f);},37,.006f,Mat(0x554559,.028f,34),8);
}
void kerchief(Part& p){
    // Folded burgundy silk. It falls in a loop behind the neck and
    // passes below both collarbones into a single off-centre knot.
    V center{-.031f,-.139f,.434f};
    for(float s:{-1.f,1.f}){
        vector<V> q{{-.057f,.052f,.53f},{s*.052f-.056f,.037f,.534f},
            {s*.059f-.047f,-.037f,.518f},{s*.044f-.047f,-.092f,.482f},
            {s*.029f-.04f,-.127f,.44f},center};
        Sweep tie;
        tie.axis=Z;
        for(int j=0;j<q.size();j++)tie.guides.push_back({q[j],j<3?.026f:.018f,.016f});
        tie.skin(p,[&](float t,float a){
            return mix(plumRed,carmine,.469f+.258f*sin(4.f*a+t*7.041f)+.126f*cosf(7.f*a-t*5.761f));
        },42,24,.0019f);
        float length=s>0?.098f:.172f;
        auto tail=[&](float u,float v){
            float width=.017f+.016f*sin(PI*v);
            width*=1.f-.86f*smooth(.66f,1.f,v);
            V point=center+V{s*(.009f+.041f*v),-.014f-.014f*sin(PI*v*.835f),-length*v};
            point.x+=(u-.5f)*2.f*width;
            point.y-=.0049f*sin(PI*3.7f*u-.814f*v)+.0027f*cosf(u*6.f+2.317f*v);
            point.z+=.024f*v*(u-.5f);
            return point;
        };
        surface(p,tail,[&](float u,float v){
            return mix(plumRed,carmine,sat(.556f+.196f*sinf(11.f*u-2.1f*v)+.127f*v+.071f*cosf(23.89f*u)));
        },24,27,-1);
        for(float edge:{.016f,.989f})p.path([&](float v){return tail(edge,v);},21,.00113f,port,4);
    }
    p.ball(center,{.027f,.022f,.019f},port,27,16);
    for(int j=0;j<4;j++) {
        float a=j*.0071f-.011f;
        p.ring(center+Z*a,X*.026f+Z*.006f,Y*.022f,.007f,j%2?port:plumRed,37,9);
    }
}
void saco(Part& p){
    FinishSurfaces finish(p);
    anatomy(p);braces(p);coat(p,-1);coat(p,1);kerchief(p);
}

V shoulder(float s){return {.153f*s-.038f,-.006f,.482f};}
V elbow(float s){return s<0?V{-.381f,-.298f,.269f}:V{.254f,.103f,.228f};}
V wrist(float s){return s<0?V{-.393f,-.487f,.0023f}:V{-.008f,.337f,.0059f};}
// The hands stay on the brass bar while the chest sways. Both humeri
// are rigid and equal. A shallow socket lets the scapula glide over
// each head of the humerus, never shearing the bone or the cuff.
V upperRest(float s){
    V e=elbow(s);
    return e+unit(shoulder(s)-e)*.359f;
}
Pose followShoulder(Pose actor,Pose chest,float side){
    V b=elbow(side),a=shoulder(side),ax=unit(a-b);
    V x=unit(cross(Y,ax)),y=cross(ax,x);
    V A=chest(a),B=actor(b),u=unit(A-B);
    V X0=unit(cross(actor.y,u)),Y0=cross(u,X0);
    auto Q=[&](V v){return X0*dot(x,v)+Y0*dot(y,v)+u*dot(ax,v);};
    return Pose(B-Q(b),Q(X),Q(Y),Q(Z));
}
void sleeve(Part& p,float s){
    FinishSurfaces finish(p);
    V a=upperRest(s),b=elbow(s);
    armBone(p,a,b,s<0?unit(V{.747f,.664f,0}):Y);
    if(s<0)return;
    Sweep cloth{{{lerp(a,b,.211f),.064f,.056f},
        {lerp(a,b,.284f),.057f,.059f},{lerp(a,b,.473f),.055f,.055f},
        {lerp(a,b,.712f),.053f,.051f},{lerp(a,b,.833f),.057f,.056f},
        {b,.057f,.056f}},X};
    cloth.skin(p,[&](float t,float u){return velvet(t,u,s);},32,34,.0026f);
    p.path([&](float u){return cloth.surface(.011f,tau*u);},36,.0059f,denimViolet,8);
    p.path([&](float u){return cloth.surface(u,2.284f,.0016f);},31,.0021f,lining,5);
    p.ball(b,V(.058f),denimViolet,23,13);
}
void fingers(Part& p,float s){
    FinishSurfaces finish(p);
    V b=elbow(s),c=wrist(s);
    const bool right=s<0;
    V forward=right?unit(V{.664f,-.747f,-.009f}):unit(V{.997f,-.031f,-.004f});
    V side=unit(cross(Z,forward));
    forearmPair(p,b,c,side,side);
    if(!right){
        Sweep cloth{{{b,.054f,.056f},{lerp(b,c,.142f),.062f,.063f},
            {lerp(b,c,.222f),.058f,.054f},{lerp(b,c,.576f),.044f,.049f},
            {lerp(b,c,.811f),.047f,.044f}},X};
        cloth.skin(p,[&](float u,float v){return velvet(u,v);},32,32,.0029f);
        p.path([&](float u){return cloth.surface(u,2.284f,.0016f);},32,.0021f,lining,5);
        Rng rnd(4687);
        for(int i=0;i<36;i++){
            V a=cloth.surface(.992f,tau*i/36.f),v=cloth.surface(.992f,tau*(i+1)/36.f);
            V tip=lerp(a,v,rnd.f())+unit(c-b)*rnd(.009f,.052f)+rnd.in(.006f);
            p.tri(a,v,tip,rnd.yes(.56f)?denimViolet:lining);
            if(rnd.yes(.432f))p.tube(tip,tip-Z*.006f,.0013f,.00027f,thread,4,false);
        }
    }
    heel(p,c,forward-Z*.27f,side,.887f);
    // Finger joints follow the actual radius of the brass handrail.
    V o=c+forward*.047f-Z*(.082f+c.z);
    for(int j=0;j<4;j++){
        float u=(j-1.5f)/1.5f;
        float towardThumb=-s*u;
        float fan=.0367f*u;
        float t=.932f+.073f*towardThumb+.044f*(1.f-u*u);
        float rise=.0043f*(1.f-towardThumb);
        auto contact=[&](float angle){
            float stretch=angle-.22f;
            float spread=fan+.004f*stretch*u-.0023f*stretch;
            float lift=rise*smooth(1.16f,.173f,angle);
            // The oval rail has a brass lower tube and a narrower birch
            // strip offset toward the fingers. Clear both with each joint.
            float sa=sinf(angle),ca=cosf(angle);
            float wood=.013f*sa+.023f*ca;
            float pad=.0101f*t+.0065f-.0044f*smooth(.883f,1.729f,angle);
            float rim=wood+sqrtf(sq(.045f+pad)-sq(.013f)-sq(.023f)+sq(wood));
            float radius=max(.055f+pad,rim)+lift*.467f;
            return o+side*spread+(forward*sa+Z*ca)*radius;
        };
        V start=c+side*(.0241f*u)+forward*.026f-Z*.0021f;
        float k=.224f-.174f*sq(u)+.119f*towardThumb;
        float reach=t*(.975f+.078f*towardThumb-.076f*sq(u));
        V a=contact(k),mid=contact(k+.649f*reach),end=contact(k+1.164f*reach),tip=contact(k+1.543f*reach);
        digit(p,start,a,.0114f*t,.0106f*t,side,false,false,j);
        digit(p,a,mid,.0106f*t,.0103f*t,side,false,false,j+1);
        digit(p,mid,end,.0099f*t,.0091f*t,side,false,false,j+2);
        digit(p,end,tip,.0091f*t,.0084f*t,side,true);
    }
    V thumb=c-side*(s*.048f)+forward*.0138f-Z*.011f;
    V mid=c-side*(s*.063f)-forward*.0138f-Z*.043f;
    V tip=c-side*(s*.058f)-forward*.0276f-Z*.072f;
    digit(p,c-side*s*.019f,thumb,.0141f,.0132f);
    digit(p,thumb,mid,.0126f,.0119f);
    digit(p,mid,tip,.0119f,.0114f,Y,true);
}
void hands(Part& p){fingers(p,-1);fingers(p,1);}

const V knees[2]={{-.099f,-.493f,.039f},{.302f,-.269f,-.056f}};
const V ankles[2]={{-.089f,-.429f,-.398f},{.251f,-.454f,-.449f}};
void stripe(Part& p,Sweep a,int n,float focus){
    auto paint=[](float t,float angle){
        float w=angle+.013f*sinf(t*14.f+angle*2.3f);
        float k=.5f+.5f*cosf(20.f*w);
        float wear=.962f+.094f*sinf(t*21.73f+angle*.771f)+.052f*cosf(3.165f*angle+16*t);
        return mix(oliveShade,olive,smooth(.287f,.712f,k)).dim(wear);
    };
    a.skin(p,paint,n,100,.0017f);
    p.path([&](float t){return a.surface(t,.491f,.0011f);},27,.0019f,oliveShade,5);
    p.path([&](float t){return a.surface(focus+.0221f,t*tau,.0012f);},41,.0021f,oliveShade,6);
}
void belt(Part& p,V z){
    Sweep centered{{{z+V{0,0,.001f},.138f,.105f},{z+V{0,0,.054f},.119f,.093f},
        {z+V{0,0,.089f},.108f,.094f},{z+V{0,0,.106f},.11f,.099f}},X};
    centered.skin(p,[&](float t,float a){
        return mix(oliveShade,olive,smooth(.189f,.651f,.5f+.5f*cosf(a*31.f)));
    },22,124);
    for(int i=0;i<7;i++){
        float f=.069f+.0054f*i;
        p.ring(z+Z*f,X*.113f,Y*.101f,.0048f,i==0||i==6?braid:sole,48,7);
    }
    V clasp=z+V{0,-.107f,.0857f};
    p.box(clasp,{.061f,.008f,.041f},brassOld);
    p.box(clasp-Y*.004f,{.049f,.009f,.031f},sole);
    p.box(clasp-Y*.009f+X*.009f,{.027f,.002f,.0043f},brassOld);
    for(float s:{-1.f,1.f}){
        V tab=z+V{s*.057f,-.094f,.083f};
        p.box(tab,{.021f,.017f,.058f},sole,s*.416f);
        p.ball(tab-Y*.0117f,.004f,brassOld,10,6);
    }
}
void fray(Part& p,Sweep cloth,V d,int seed){
    Rng rnd(seed);
    for(int j=0;j<36;j++){
        float a=tau*j/36;
        V u=cloth.surface(.994f,a),v=cloth.surface(.994f,tau*(j+1)/36);
        V tip=lerp(u,v,.231f+.508f*rnd.f())+d*rnd(.009f,.049f)+rnd.in(.003f);
        p.tri(u,v,tip,j%3?oliveShade:olive);
        if(rnd.yes(.672f))p.tube(tip,tip-Z*rnd(.001f,.017f),.00113f,.00021f,braid,5,false);
    }
}
void seated(Part& p){
    FinishSurfaces finish(p);
    p.ball({0,.009f,.018f},{.141f,.107f,.077f},oliveShade,33,17);
    belt(p,{});
    for(int j=0;j<2;j++){
        float s=j?1.f:-1.f;V a={s*.063f,-.021f,.041f},b=knees[j];
        V d=unit(b-a);
        Sweep pants{{{a,.081f,.076f},{lerp(a,b,.18f),.073f,.068f},
            {lerp(a,b,.385f),.058f,.057f},{lerp(a,b,j?.656f:.786f),.054f,.059f},
            {lerp(a,b,j?.713f:.912f),.057f,.055f}},X};
        stripe(p,pants,32,j?.811f:.916f);
        fray(p,pants,d,921+j);
        longBone(p,lerp(a,b,.482f),b,.0291f,Z,.879f,-.0013f);
        knee(p,b,s,true);
    }
}
void winding(Part& p,V a,V b,float radius){
    V d=unit(b-a),x=shaftAxis(d,X),y=cross(d,x);
    for(int i=0;i<4;i++){
        V start=lerp(a,b,.546f+.044f*i);
        surface(p,[&](float u,float v){
            float angle=u*tau;
            float r=radius+i*.00074f+.0007f*sinf(4*angle+i*.561f);
            return start+(x*cosf(angle)+y*sinf(angle))*r+d*(.0187f*v+.004f*cosf(2*angle+i*.911f));
        },[&](float u,float v){return mix(ash,chalk,.426f+.291f*sinf(PI*v));},36,7);
    }
}
void foot(Part& p,V b,V f,V side,float s){
    V up=unit(cross(f,side));
    carpal(p,b,{.025f,.023f,.027f},.232f*s);
    carpal(p,b-.029f*f-.017f*up,{.033f,.029f,.024f},.573f*s);
    carpal(p,b+.027f*f-.014f*up,{.029f,.034f,.02f},-.751f*s);
    for(int i=0;i<5;i++){
        float u=.5f*(i-2),k=1.f-.177f*u*s;
        V start=b+.027f*f+.018f*u*side-.021f*up;
        V mid=b+f*(.147f-.012f*sq(u)-.009f*u*s)+.047f*u*side-.033f*up;
        V end=mid+f*(.029f*k)+.003f*u*side-.006f*up;
        digit(p,start,mid,.0113f*k,.0103f*k,up,false,false,i);
        digit(p,mid,end,.0104f*k,.0102f*k,up,false,false,i+1);
        digit(p,end,end+f*(.024f*k)-up*.002f,.0101f*k,.0099f*k,up,true);
    }
}
void leg(Part& p,int j){
    FinishSurfaces finish(p);
    V a=knees[j],b=ankles[j];
    if(!j){
        Sweep pants{{{a-Z*.012f,.053f,.051f},{lerp(a,b,.237f),.057f,.052f},
            {lerp(a,b,.385f),.053f,.058f},{lerp(a,b,.52f),.051f,.056f}},X};
        stripe(p,pants,28,.823f);fray(p,pants,unit(b-a),2727);
    }
    longBone(p,a,b,.022f,Y,.979f,-.0039f);
    longBone(p,a+X*.024f,b+X*.017f,.0086f,Y,.744f,.0007f);
    if(j)winding(p,a,b,.0269f);
    V f=unit(j?V{-.13f,-.648f,-.704f}:V{.027f,-.399f,-.918f}),side=unit(cross(Z,f));
    foot(p,b,f,side,j?1.f:-1.f);
}
} // Viaje::Calaca
