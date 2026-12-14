// Hand-poured beeswax with a fluted silver drip tray, liquid well and braided wick.
static void luz(Part& p,V o,float h,Rng rng){
    Mat wax(0xffdbad,.013f,69),dip(0xffdea0,.017f,69),wick(0x381122,.017f),bronze(0x994922,0,Gold);
    float r=rng(.027f,.036f);
    p.revolve(o,{{0,0},{r*1.33f,0},{r*1.55f,.005f},{r*1.53f,.009f},{r*1.31f,.008f},{r*1.21f,.003f},{0,.003f}},bronze,48);
    p.ring(o+Z*.0086f,X*r*1.55f,Y*r*1.55f,.0014f,oro,51,6);
    p.cyl(o+Z*((h-.018f)*.5f+.002f),r,h-.018f,wax,58);
    for(int i=0;i<52;++i){
        float a=tau*i/52,b=tau*(i+1)/52;
        auto edge=[&](float a,int j){
            float d=h+.0026f*sinf(a*3)+.0012f*sinf(13*a)+.0015f*cosf(7*a);
            float z[]={h-.031f,d-.0035f,d,d-.003f,h-.011f,h-.01f};
            float x[]={1,1.012f,.974f,.79f,.616f,0};
            return o+polar(a,x[j]*r)+Z*z[j];
        };
        for(int j=0;j<5;j++)p.quad(edge(a,j),edge(b,j),edge(b,j+1),edge(a,j+1),j<1?wax:dip,j<3?polar((a+b)*.5f):Z);
    }
    p.cyl(o+Z*(h-.009f),.617f*r,.004f,Mat(0xffad52,.222f,25),53);
    for(int i=0;i<18;i++){
        float a=tau*(i+rng.s(.35f))/18;
        float t=rng(.004f,.038f)*(rng.yes(.2f)?1.74f:1.f),w=rng(.00114f,.00444f);
        V pos=o+polar(a,r-.00034f)+Z*(h-t);
        V up=o+polar(a+.031f,r*.984f)+Z*(h-.004f);
        p.tube(pos,up,w*.664f,w,wax,10);
        p.ball(pos,{w*.79f,w*.79f,w*1.264f},dip,8,6);
    }
    V tip=o+Z*(h+.0064f);
    p.rod(tip-Z*.019f,tip,.00111f,wick,9);
    p.ball(tip,.0013f,Mat(0xe6350a,1.941f,33),8,6);
    p.bulb(tip+Z*.014f,.0179f,{1,.493f,.063f},2.48f,1);
    p.lamp(o+Z*(h+.044f),{5.1f,1.733f,.56f},1.79f,.123f);
}
struct Soporte {float x,y,h;};
const Soporte lights[]={{.026f,.322f,.206f},{.121f,.377f,.141f},{-.397f,.293f,.126f},{-.508f,.307f,.223f},{.644f,.244f,.247f},{-.685f,-.098f,.145f},{.537f,-.277f,.102f}};
void fire(World& w){
    // Thin blue mantle beneath a warm, off-white, incandescent centre.
    auto fire=w.model("El hilo de oro / velas",1,[](Part& p,int){
        p.revolve({},{{0,-.003f},{.0041f,-.003f},{.0066f,.002f},{.0088f,.011f},{.009f,.017f},{.0071f,.024f},{.0047f,.033f},{.00179f,.044f},{0,.0505f}},Mat(0xff921d,4.1f,70),20);
        p.revolve({},{{0,-.0046f},{.0034f,-.0042f},{.0054f,-.0026f},{.0056f,.001f},{.0041f,.0041f}},Mat(0x4935bd,1.72f,33),20);
    });
    fire->mask=0;
    auto mote=w.model("El hilo de oro / polvo",1,[](Part& p,int){
        p.ball({},.000536f,Mat(0xffc467,2.03f,33),6,3);
    });
    mote->mask=0;
    w.motion.push_back([=](float t){
        for(auto [x,y,h]:lights){
            float a=x*37.412f+.173f*t,d=.5f+.23f*sinf(6.17f*t+a)+.14f*sinf(12.313f*t+a*1.88f)+.07f*sinf(25.53f*t+a*.692f);
            V up={.11f*sinf(t*3.715f+1.1f*a)+.046f*sinf(t*19.3f+a),.032f*cosf(t*9.14f+a),.843f+.271f*d};
            V o{x,y,h+.0074f};
            fire->move(mesa*Pose(o,X*(1.f-.12f*d),Y*(1.f-.14f*d),up),white,0,.841f+.33f*d);
        }
        Rng r(78836);
        for(int i=0;i<553;i++){
            float a=r(0,tau),v=r(.019f,.063f);
            V o{r.s(.71f)+.051f*sinf(a+t*.716f),r(-.172f,.916f)+.043f*cosf(a+t*.633f),.048f+fract(r.f()+v*t)};
            float heat=.111f+.787f*expf(-sq((o.z-.264f)/.185f));
            float br=(.114f+.973f*sq(.51f+.49f*sinf(a*17.23f+3.17f*t)))*heat;
            float size=r(.34f,1.361f);
            mote->move(mesa*Pose(o,0,V(size)),white,0,br);
        }
    });
}
