#pragma once
// A continuous hide over ribs, shoulders and four load-bearing limbs. The
// tail keeps its own mobile joint. All measurements are in the dog's frame.
namespace Carta {
class Hide {
    const V origin{-.199f,-.426f,-.041f};
    float pitch;
    int nx,ny,nz,N;
    vector<float> d;
    int ix(int i,int j,int k)const{return i+nx*(j+ny*k);}
public:
    explicit Hide(float h):pitch(h),nx(ceilf(.398f/h)),ny(ceilf(.782f/h)),nz(ceilf(.849f/h)),N(nx*ny*nz),d(N,1.f){}
    template<typename Dist>
    void merge(V lo,V hi,float b,Dist eval){
        int a[3],c[3];
        lo=(lo-origin-V(b+pitch*3))/pitch;
        hi=(hi-origin+V(b+pitch*3))/pitch;
        for(int i=0;i<3;i++){
            a[i]=max(0,int(floorf(lo[i])));
            c[i]=min((i==0?nx:i==1?ny:nz)-1,int(ceilf(hi[i])));
        }
        for(int z=a[2];z<=c[2];z++)for(int y=a[1];y<=c[1];y++)for(int x=a[0];x<=c[0];x++){
            V p=origin+V(float(x),float(y),float(z))*pitch;
            float &a=d[ix(x,y,z)],v=eval(p);
            a=min(a,v)-.25f/b*sq(max(0.f,b-fabsf(v-a)));
        }
    }
    void oval(V q,V width,float blend){
        V scale{1.f/width.x,1.f/width.y,1.f/width.z};
        float f=min(width.x,min(width.y,width.z));
        merge(q-width,q+width,blend,[&](V p){return (length((p-q)*scale)-1.f)*f;});
    }
    void link(V a,V b,float head,float tail,float blend){
        V d=b-a;float m=1.f/len2(d);V r(max(head,tail));
        merge(vmin(a,b)-r,vmax(a,b)+r,blend,[&](V p){
            float u=sat(dot(p-a,d)*m);
            return length(p-lerp(a,b,u))-lerp(head,tail,u);
        });
    }
    void surface(Part& p){
        vector<int> id(N,-1),hull;
        int step[]={1,nx,nx*ny};
        int axes[]={0,1,nx,nx+1,nx*ny,nx*ny+1,nx*(ny+1),nx*(ny+1)+1};
        V off[8];for(int j=0;j<8;j++)off[j]=V(j&1,(j>>1)&1,(j>>2)&1);
        for(int k=1;k<nz-1;k++)for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
            int base=ix(i,j,k);
            float sample[8];int mask=0;
            for(int a=0;a<8;a++){sample[a]=d[base+axes[a]];if(sample[a]<0)mask|=(1<<a);}
            if(!mask||mask==255)continue;
            V q{},n{};int count=0;
            for(int a=0;a<8;a++)for(int b=0;b<3;b++){
                int h=1<<b;
                if(a&h)continue;
                int v=a+h;
                float s=sample[a],t=sample[v];
                n[b]+=t-s;
                if((s<0)!=(t<0)){q+=lerp(off[a],off[v],s/(s-t));count++;}
            }
            q=origin+(V(i,j,k)+q/float(count))*pitch;n=unit(n);
            float side=smooth(-.107f,.247f,q.y),heel=1.f-smooth(.038f,.168f,q.z);
            float warm=.606f+.427f*smooth(-.255f,.886f,n.z)+.081f*side;
            Mat dye(lerp(Dos::piel.c,Dos::sombra.c,.437f*heel+.161f*side)*warm,.027f,61);
            id[base]=int(p.v.size());hull.push_back(base);
            p.v.emplace_back(q,n,dye,q.y,q.z);
        }
        for(int base:hull)for(int a=0;a<3;a++){
            if((d[base]<0)==(d[base+step[a]]<0))continue;
            int b=step[(a+1)%3],c=step[(a+2)%3];
            if(d[base]>0)std::swap(b,c);
            int i=id[base],j=id[base-b],k=id[base-b-c],l=id[base-c];
            if(min(min(i,j),min(k,l))>=0)p.four(i,j,k,l);
        }
    }
};
void xoloSkin(Part& p){
    Hide g(p.lod?.00764f:.00344f);
    g.oval({0,-.206,.411},{.116,.144,.139},.019f);
    g.oval({0,-.06,.41},{.091,.157,.094},.046f);
    g.oval({0,.111,.392},{.108,.128,.149},.033f);
    g.link({0,.118,.417},{0,.194,.648},.091f,.067f,.031f);
    g.oval({0,.211,.638},{.074,.071,.069},.029f);
    for(float s:{-1.f,1.f}){
        auto v=[&](float y,float z,float x=.083f){return V{x*s,y,z};};
        float fore=s>0?.176f:.104f,rear=s>0?-.234f:-.297f;
        g.oval(v(-.23,.398,.070),{.062,.087,.106},.041f);
        g.link(v(-.236,.405,.069),v(rear+.051,.279),.064,.044,.032);
        g.link(v(rear+.051,.283),v(rear-.034,.166),.041,.022,.019);
        g.oval(v(rear-.029,.157),{.023,.026,.025},.009);
        g.link(v(rear-.035,.158),v(rear-.007,.044),.019,.0174,.007);
        g.oval(v(fore-.035,.404,.078),{.048,.065,.109},.028);
        g.link(v(fore-.031,.43,.078),v(fore-.032,.282),.043,.032,.019);
        g.link(v(fore-.032,.286),v(fore+.009,.051),.028,.0178,.017);
        g.oval(v(fore+.006,.067),{.021,.024,.023},.006);
        for(float y:{fore+.011f,rear-.009f}){
            g.oval(v(y+.021,.028),{.032,.046,.024},.009f);
            for(int j=-1;j<=1;j++){
                V q=v(y+.052f-.009f*j*j,.0187f)+X*(.019f*j);
                g.oval(q,{.013,.03,.0163},.00351);
                p.tube(q+Y*.021f,q+Y*.038f-Z*.009f,.0071,.0014,Dos::nariz,7);
            }
        }
    }
    g.surface(p);
}
}
