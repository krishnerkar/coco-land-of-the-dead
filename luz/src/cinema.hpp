#pragma once
#include "mundo.hpp"
namespace Noche {
constexpr int fps=24;
struct Take{
    int id;
    string title;
    int frames;
    float start=0,rate=1;
    int samples=24;
    float shutter=.49f;
    float duration()const{return frames/float(fps);}
    float local(float x)const{return start+rate*x;}
    float u(float t)const{return (t-start)/(rate*duration());}
    Camera view(float time)const;
};
vector<Take> edit={
    {1,"El puente de cempasúchil",318,-4.441,0.937,38,0.477},
    {2,"La ciudad",216,8.043,1,32,0.481},
    {31,"Los otros puentes",150,-3.2,1,30,0.52},
    {3,"Bienvenidos",144,-5.84,1,28,0.513},
    {4,"Estación Central",162,-5.489,1,26,0.492},
    {30,"Boletos",102,1.261,1,28,0.496},
    {6,"Reuniones",156,-2.02f,.93f,26,.52f},
    {7,"La plaza",174,-1.73,0.962,28,0.48},
    {8,"Calle de los músicos",150,-2.16,0.907,27,0.484},
    {9,"La ventana",216,-2.64,1,28,0.476},
    {10,"A la orilla",192,-2.42f,.967f,24,.52f},
    {11,"Recuerdo",216,.13f,1.f,40,.487f},
    {12,"Tranvía 27",204,-7.802,1,28,0.581},
    {5,"Dos viajeros",192,-11.026f,1.f,24,.51f},
    {13,"Plaza de la Cruz",144,-4.262,1,24,0.517},
    {14,"El conjunto",120,1.738,1,28,0.521},
    {21,"Ovación",72,6.738,1,26,0.51},
    {32,"El pasadizo",216,24,1,32,0.49},
    {15,"Seize Your Moment",168,-3.824,1,28,0.54},
    {22,"En lo alto",180,2.116,1,26,0.488},
    {23,"Noche de gala",114,9.616,1,28,0.516},
    {24,"Seis cuerdas",96,14.366,1,32,0.521},
    {25,"La alberca",132,18.366,1,28,0.5},
    {16,"El cenote",216,-1.111,0.89,28,0.5},
    {17,"La guardiana",204,-27.3875,0.75,30,0.41},
    {29,"A través de la neblina",162,-21.0125,0.876,28,0.469},
    {18,"El coliseo",192,-15,1,26,0.493},
    {26,"Sunrise Spectacular",108,-7,1,26,0.483},
    {27,"Las luces",150,-2.5,1,30,0.5},
    {28,"La solista",168,3.75,1,32,0.514},
    {19,"Estrellas",168,60,1,30,0.453},
    {20,"La calavera",258,67,1,32,0.433},
    {33,"Hasta siempre",300,77.75,1,32,0.485},
};
Take byID(int n){for(auto& a:edit)if(a.id==n)return a;throw std::invalid_argument("No such shot.");}
float totalTime(){int frames=0;for(auto& a:edit)frames+=a.frames;return frames/float(fps);}
struct Moment{Take shot;float time;Camera camera()const{return shot.view(time);}};
Moment playback(float sec){
    sec=wrap(sec,totalTime());for(auto& t:edit){
        if(sec<t.duration())return {t,t.local(sec)};
        sec-=t.duration();
    }
    return {edit.front(),edit.front().start};
}
float curve(float x,float early,float late){
    return x*(early+x*((3-2*early-late)+x*(early+late-2)));
}
Camera balcony(float t,float u){
    auto r=cableOne();float k=.504f+t*4.4f/r.length;
    Pose car=r.matrix(k);V m=car({-2.879f,0,-2.893f});
    float f=curve(u,1.51f,.12f);
    float radius=lerp(14.73f,5.614f,f);
    float angle=lerp(.137f,.545f,curve(u,1.23f,.12f));
    float rise=lerp(.186f,.366f,curve(u,.96f,.17f));
    float down=lerp(.151f,.462f,curve(u,.922f,.16f));
    float horizontal=lerp(.097f,.087f,curve(u,1.15f,.48f));
    V e=m+V{-sinf(angle),-cosf(angle),rise}*radius;
    V d=unit(V{sinf(horizontal),cosf(horizontal),-down});
    Camera c(e,e+d*11.f,lerp(59.77f,79.72f,f),lerp(-1.82f,.277f,f),dist(e,m),.012f-.004f*f,1.126f,1.572f+.233f*f);
    return c;
}
Camera agua(float t,float u){
    float f=curve(u,.528f,.773f),rise=curve(smooth(.04f,.991f,u),1.041f,.872f);
    V e{2.673f-1.621f*f,-23.29f+8.51f*f,.451f+2.236f*rise};
    float angle=lerp(.0781f,-.026f,curve(u,.417f,.731f));
    float pitch=lerp(.097f,.092f,curve(u,.213f,.63f))-.049f*sinf(u*PI)+.034f*smooth(.58f,1.f,u);
    V d=unit(V{sinf(angle),cosf(angle),pitch});
    float focus=lerp(10.662f,10.353f,f);
    Camera c(Orillas::bay+e,Orillas::bay+e+d*18.f,lerp(63.11f,76.84f,f),.016f,focus,.023f,1.048f,.971f);
    return c;
}
Camera foto(float t,float u){
    float x=curve(u,.19f,.067f);
    float k=smooth(.057f,.989f,u);
    V e=lerp(V{-.807f,-2.113f,1.077f},V{-.121f,-3.491f,1.409f},x);
    e+=V{.232f,-.049f,.037f}*sinf(PI*x);
    V f=V{-1.263f,-1.18f,.952f};
    V center=lerp(V{-1.206f,-1.18f,.948f},V{-.109f,-.23f,1.137f},k);
    float rack=smooth(.377f,.76f,u);
    float lens=lerp(58.4f,75.51f,x);
    float depth=dist(e,lerp(f,V{.186f,-.082f,.886f},rack));
    float field=lerp(.0102f,.017f,k);
    Camera c(Recuerdo::room(e),Recuerdo::room(center),lens,lerp(-.928f,-.211f,x),depth,field,lerp(.89f,.976f,x),1.1f);
    return c;
}
Camera registro(float t,float u){
    // Drift out of the vestibule, craning past both stair balustrades.
    float f=curve(u,.316f,.67f),h=curve(u,.136f,.346f);
    V o=Palacio::base;
    V eye=lerp(V{-.001f,1.143f,2.818f},V{.021f,9.799f,7.461f},f);
    eye.z=lerp(2.818f,7.461f,h);
    float down=lerp(.083f,-.338f,curve(u,.29f,.43f));
    V dir=unit(V{.001f,1,down});
    Camera c(o+eye,o+eye+dir*21.f,lerp(85.3f,91.f,f),0.f,lerp(9.316f,11.571f,h),.017f,1.022f,.937f);
    return c;
}
Camera fiesta(float t,float u){
    // Start at the top of the steps, glide forward and lift to look across the fountain.
    Pose site=Fiesta::barrio;
    float move=curve(u,.336f,1.13f),arc=smooth(.261f,1.156f,u);
    float pan=lerp(.003f,.063f,curve(u,.15f,.61f));
    float pitch=lerp(.103f,.121f,move)-.076f*arc;
    V e{-.818f+.913f*move,-20.688f+13.679f*move,4.741f-.639f*move+2.323f*arc};
    V d=unit(V{sinf(pan),cosf(pan),pitch});
    Camera c(site(e),site(e+21.f*d),lerp(74.891f,88.177f,move),lerp(.049f,-.218f,move),lerp(29.261f,17.206f,move),.026f,.651f,1.385f);
    c.bloom=.789f;return c;
}
Camera guitarrero(float t,float u){
    Pose site=Fiesta::barrio*Pose({Fiesta::calle,0,Fiesta::alto});
    float move=curve(u,.671f,.694f);
    float pan=lerp(-.034f,-.164f,curve(u,.23f,.82f))-.372f*smooth(.366f,1.106f,u);
    float pitch=lerp(-.033f,-.164f,curve(u,.05f,.319f))+.027f*smooth(.323f,.774f,u)-.041f*smooth(.47f,1.017f,u);
    V e{.715f-1.784f*move,20.912f+8.796f*move,3.261f-.67f*move+.457f*sinf(move*PI)};
    V d=unit(V{sinf(pan),cosf(pan),pitch});
    float focus=lerp(11.879f,6.374f,smooth(-.082f,.923f,u));
    Camera c(site(e),site(e+d*11.f),lerp(69.27f,82.131f,move)-18.912f*smooth(.437f,1.114f,u),lerp(.18f,-.632f,move),focus,.022f+.041f*smooth(.493f,.991f,u),.655f,1.049f);
    c.bloom=.786f;return c;
}


Camera tablado(float t,float u){
    Pose p=Foro::patio;
    float fall=curve(u,.683f,.82f), swoop=curve(u,.889f,.732f);
    V o=lerp(V{12.945f,-34.813f,20.394f},V{-1.563f,-15.746f,4.848f},swoop);
    o.z=lerp(20.394f,4.848f,fall);
    V q=lerp(V{-.576f,-1.916f,1.886f},V{.12f,1.216f,2.518f},curve(u,.031f,.536f));
    Camera a(p(o),p(q),lerp(74.163f,80.316f,swoop),lerp(1.479f,-.34f,fall),dist(o,q),.022f,.457f,1.107f);
    a.bloom=.839f;return a;
}
Camera conjunto(float t,float u){
    Pose p=Foro::patio;
    float k=curve(u,.713f,.783f);
    float ang=lerp(-.721f,.622f,k);
    float r=lerp(8.753f,6.616f,k);
    float lift=curve(u,.178f,.281f);
    V e{r*sinf(ang),1.718f-r*cosf(ang),1.216f+.461f*sinf(PI*u)-.311f*lift};
    V q{-.01f+.862f*sinf(ang),1.576f,1.831f+.542f*sinf(PI*u)};
    Camera a(p(e),p(q),lerp(79.912f,74.883f,k)+7.62f*sinf(u*PI),lerp(.39f,-.66f,k),dist(e,q),.026f,.46f,1.076f);
    a.bloom=.854f;return a;
}
Camera laOvacion(float t,float u){
    Pose p=Foro::patio;
    float k=curve(u,.514f,1.362f);
    V e=lerp(V{-1.388f,3.711f,1.49f},V{.718f,3.271f,3.411f},k);
    V q=lerp(V{.109f,-13.421f,2.023f},V{.418f,-18.131f,4.427f},k);
    Camera a(p(e),p(q),lerp(76.384f,69.613f,k),-.29f,lerp(8.313f,22.571f,k),.023f,.512f,1.088f);
    a.bloom=.824f;return a;
}



Camera puerta(float t,float u){
    Pose p=Torre::site;
    float f=curve(u,.63f,.57f);
    float drop=curve(u,.33f,.147f),pivot=curve(u,.52f,.817f);
    V e=lerp(V{5.913f,-159.946f,9.848f},V{-.716f,-94.371f,3.208f},f);
    e.z=lerp(9.848f,3.208f,drop);
    float look=smooth(.571f,1.127f,u);
    V q=lerp(V{-.665f,-48.f,8.972f},V{.303f,-48.f,7.863f},pivot);
    q.z+=11.227f*look*look;
    float focal=lerp(43.877f,82.63f,curve(f,.447f,1.217f))+1.93f*look;
    Camera a(p(e),p(q),focal,lerp(.361f,-.143f,pivot),dist(e,q)-5.593f*drop,.038f,lerp(.489f,.419f,f),1.134f);
    a.bloom=.803f;return a;
}



Camera corona(float t,float u){
    Pose p=Torre::roof;
    float f=curve(u,.838f,.843f),rise=curve(u,1.199f,.161f),arc=curve(u,.384f,1.139f);
    float radius=lerp(153.37f,79.827f,f);
    float angle=lerp(.062f,-.597f,arc);
    V e{radius*sinf(angle),-radius*cosf(angle),lerp(-22.314f,36.85f,rise)};
    V q=lerp(V{0,-1.18f,1.487f},V{.14f,-5.491f,17.42f},curve(u,.757f,.179f));
    Camera a(p(e),p(q),lerp(73.417f,85.393f,f),lerp(-1.136f,1.739f,arc),dist(e,q),.031f,lerp(.648f,.373f,rise),1.333f);
    a.bloom=.794f;return a;
}
Camera galas(float t,float u){
    Pose p=Torre::roof;
    float f=curve(u,.531f,1.013f),rise=curve(u,.679f,1.151f);
    V e=lerp(V{-7.319f,-39.976f,3.184f},V{-2.279f,-25.663f,8.041f},f);
    e.z=lerp(3.077f,8.041f,rise);
    V q=lerp(V{1.773f,-10.513f,15.739f},V{.183f,-8.138f,12.011f},curve(u,.316f,.514f));
    Camera a(p(e),p(q),lerp(92.47f,91.662f,f),lerp(.911f,.117f,f),dist(e,q)*.827f,.023f,.282f,.986f);
    a.bloom=.723f;return a;
}
Camera cuerda(float t,float u){
    Pose p=Torre::salon;
    float f=curve(u,.293f,.942f);
    V e=lerp(V{-11.661f,.047f,1.267f},V{-.31f,-.106f,.717f},f);
    e.y+=.148f*sinf(f*PI);
    V q=lerp(V{7.716f,-.116f,3.887f},V{12.432f,.011f,1.949f},curve(u,.514f,.63f));
    Camera a(p(e),p(q),lerp(73.716f,86.842f,f),lerp(-.49f,.179f,f),lerp(10.77f,5.613f,smooth(.283f,.977f,u)),.025f,.307f,1.034f);
    a.bloom=.758f;return a;
}
Camera alberca(float t,float u){
    Pose p=Torre::salon;
    float f=curve(u,.818f,.053f);
    float pan=lerp(.517f,-.006f,curve(u,1.081f,.147f));
    float z=lerp(12.361f,19.941f,f);
    float r=lerp(9.619f,.336f,f);
    V q{lerp(1.096f,.073f,f),.538f*(1.f-f)+.019f,.047f};
    V e=q+V{-sinf(pan)*r,-cosf(pan)*r,z};
    Camera a(p(e),p(q),lerp(84.126f,76.376f,f),lerp(-1.18f,.121f,f),dist(e,q),.016f,lerp(.273f,.311f,f),.718f);
    a.bloom=.715f;return a;
}


Camera estudio(float t,float u){
    Pose m=Escena::estudio;
    float r=curve(u,.526f,.087f);
    float s=smooth(-.061f,.782f,u);
    float y=lerp(-11.82f,-4.621f,r);
    float x=lerp(-.863f,-.018f,s)-.309f*sinf(u*PI);
    float z=lerp(1.278f,1.026f,s)+.118f*sinf(r*PI);
    V e{x,y,z};
    float a=lerp(-.149f,.006f,smooth(-.051f,.681f,u))+.077f*sinf(s*PI);
    float pitch=lerp(.011f,.054f,curve(u,.528f,.121f))+.035f*sinf(PI*r);
    float opening=smooth(.061f,.482f,u);
    float f=lerp(5.605f+.739f*(y+11.82f)*-1.f,-y-.738f+12.26f*smooth(.241f,.991f,u),opening);
    Camera c(m(e),m(e+V{a,1,pitch}*12.f),lerp(67.27f,82.327f,r),-.614f*(1-s),f,lerp(.0262f,.00791f,opening),lerp(.747f,.844f,s),lerp(1.76f,2.143f,s));
    c.bloom=.921f;return c;
}

Camera cenote(float t,float u){
    V o=Manantial::ojo;
    float m=curve(u,.209f,.091f);
    V e=lerp(V{-3.18f,-10.318f,.417f},V{-1.242f,-16.537f,.263f},m);
    e.x-=.538f*sinf(m*PI);
    e.z+=.377f*sinf(m*PI);
    float f=smooth(.016f,.972f,u);
    float pitch=atanf(lerp(.0961f,.426f,f));
    float pan=lerp(.3583f,.0601f,curve(u,.504f,.132f));
    V dir=V{sinf(pan),cosf(pan),tanf(pitch)};
    Camera c(e+o,e+o+dir*16.f,lerp(60.872f,105.62f,f),-.41f*(1-m),length(e-V{.084f,.66f,.713f}),.015f,.814f,1.011f);
    c.bloom=.842f;return c;
}

// Across the valley the bowl of the coliseum appears, lit with wandering beams.
Camera anfiteatro(float t,float u){
    Pose p=Coliseo::plaza;
    float a=curve(u,.802f,.336f);
    float b=curve(u,.539f,.234f);
    V e=lerp(V{-39,-266,191},V{-6.31f,-183.13f,57.216f},a);
    e.x-=9.812f*sinf(a*PI);e.y+=9.041f*sinf(a*PI);
    V m=lerp(V{1,-10.451f,8},V{0,-67.474f,24.41f},b*b);
    float fov=lerp(74.f,86.721f,a)+4.01f*sinf(a*PI);
    Camera c(p(e),p(m),fov,2.282f*(1-a),length(e),.029f,.69f,lerp(1.861f,1.62f,a));
    c.bloom=.911f;return c;
}
Camera neon(float t,float u){
    Pose p=Coliseo::plaza;
    float a=curve(u,.291f,.48f);
    V e=lerp(V{.417,-139.511,2.176},V{-.118,-143.913,8.223},a);
    V m=lerp(V{-.251,-99.827,8.332},V{0,-94.1,11.791},curve(u,.466f,.22f));
    Camera c(p(e),p(m),lerp(78.f,69.f,a),.213f*(1-a),dist(e,m),.024f,.521f,1.512f);
    c.bloom=.797f;return c;
}
Camera guitarra(float t,float u){
    Pose p=Coliseo::plaza;
    float a=curve(u,.624f,.266f);
    V e=lerp(V{.146,-42.841,2.247},V{-.027,-30.6,3.614},a);
    V m=lerp(V{-.034,41,23.456},V{0,39,21.197},a);
    Camera c(p(e),p(m),lerp(87.554f,97.481f,a),0,dist(e,m),.017f,lerp(.737f,.681f,a),1.277f);
    c.bloom=1.101f;return c;
}
Camera solista(float t,float u){
    Pose p=Coliseo::plaza;
    float a=curve(u,1.148f,.104f);
    V e=lerp(V{1.443,41.773,3.624},V{-.033,36.156,3.887},a);
    V m=lerp(V{.101,30.817,4.021},V{.021,30.817,3.916},a);
    Camera c(p(e),p(m),lerp(63.881f,72.351f,a),0,dist(e,m),.006f,.798f,1.151f);
    c.bloom=.933f;return c;
}


// Forward and aft rigs share a stabilised flight tangent. Short-period
// wingbeats only affect the animal, so they need not disturb the lens.
Pose chase(float t){
    V c=Bestia::ruta(t);
    V d=unit((Bestia::ruta(t+.78f)-Bestia::ruta(t-.78f)).xy());
    V x=unit(cross(d,Z));
    return Pose(c,x,d,Z);
}
Camera vuelo(float t,float u){
    Pose p=chase(t+20.9125f);
    float a=curve(u,.733f,.031f);
    float b=curve(u,.79f,.113f);
    float turn=lerp(-.379f,.261f,a)+.272f*sinf(a*PI);
    float dista=lerp(25.377f,9.948f,b);
    float z=lerp(.338f,.221f,a)-.251f*sinf(a*PI);
    V e=V{dista*sinf(turn),dista*cosf(turn),dista*z};
    V m=lerp(V{.241f,-.284f,.041f},V{.0,1.498f,.386f},a);
    m.z+=.334f*sinf(u*PI);
    Camera c(p(e),p(m),lerp(61.66f,68.31f,smooth(.47,.98,u)),2.6f*cosf(5.11f*u),length(e-V{0,1.86,.15}),.017f-.003f*a,.926f,1.56f);
    c.bloom=.897f;return c;
}
Camera descenso(float t,float u){
    Pose p=chase(t+20.9125f);
    float a=curve(u,.463f,.398f);
    V rear=lerp(V{-8.17f,-7.75f,3.06f},V{.543f,-26.642f,16.334f},a);
    V right=V{-5.441f,-16.181f,8.128f};
    float r=sin(PI*a)*.626f;
    V e=lerp(rear,right,r)+X*(3.47f*r);
    V m=lerp(V{0,-1.184,.08},V{-.64,2.14,-1.721},a);
    Camera c(p(e),p(m),lerp(82.2f,73.71f,a),-2.76f*(1-a),length(e),.013f,.86f,1.823f);
    c.bloom=.932f;return c;
}



// The gold of a single bloom leads to the fire in every window. A dolly
// carries the lens behind the boy and his companion as focus moves to infinity.
Camera inicio(float t,float u){
    V home=Dos::cima().p;
    float s=u*13.25f;
    float a=smooth(1.41f,5.181f,s);
    float b=smooth(3.261f,12.608f,s);
    float p=smooth(1.86f,5.974f,s);
    float q=smooth(5.214f,11.029f,s);
    float late=smooth(11.761f,16.873f,s);
    V e=V{.1113f,-5.118f,.0384f}+V{-.074f,-.277f,.134f}*a+V{-.043f,2.093f,.443f}*b+V{.018f,.087f,.041f}*late;
    e.x-=.039f*sinf(PI*p)+.071f*sinf(PI*b);
    // A little arc through the foreground, turning into a level push in.
    float pan=-.234f+.222f*p+.013f*q-.021f*sinf(PI*sat(s/4.f));
    float tilt=-.128f+.186f*p+.182f*q+.018f*late;
    V f=unit(V{sinf(pan),cosf(pan),tilt});
    float focus=1.f/lerp(1.f/(dist(e,Dos::capullo+V{.022,-.045,.034})),1.f/length(e-V{.03,0,1.1}),smooth(2.26f,5.91f,s));
    float lock=smooth(7.46f,13.47f,s);
    focus=1.f/lerp(1.f/focus,1.f/11.628f,lock*.554f);
    float aperture=.00231f+.00443f*smooth(3.27f,6.471f,s)-.00361f*lock;
    Camera c(home+e,home+e+f*12.17f,49.63f+7.7f*a+14.237f*q+2.612f*late,-.631f*(1-b),focus,aperture,lerp(.571f,.785f,p),1.603f+.179f*q);
    c.bloom=.94f;c.fade=smooth(-.088f,.946f,s);
    return c;
}


Camera prodigio(float t,float u){
    float a=curve(u,.271,1.05),b=curve(u,.163f,.566f);
    V e{22.18f-53.87f*a,-353.83f+144.76f*a,75.8f+42.4f*a};
    float pan=-.069f+.207f*b,tilt=.225f+.101f*b-.137f*sq(b);
    Camera c(e,e+V{sinf(pan),cosf(pan),tilt}*50,80.93f-5.3f*b,-.64f*sinf(PI*u),305,.018f,.941f,1.32f);
    return c;
}
Camera porvenir(float t,float u){
    float a=curve(u,1.345f,.269f);
    V e{-8.15f-8.094f*a,-232.671f+57.722f*a,56.38f-14.23f*a};
    V m{1.37f-3.634f*a,-165.311f+29.717f*a,39.445f+.785f*a};
    Camera c(e,m,62.713f+9.261f*a,-.39f*(1-a),dist(e,m),.015f,.875f,1.207f);
    return c;
}
Camera andenes(float t,float u){
    float a=curve(u,.984f,.776f);
    V e{-.061f+.081f*a,-90.62f+22.451f*a,41.782f-.342f*a-.144f*sinf(a*PI)};
    V m{0,0,40.55f-.086f*a};
    return Camera(e,m,78.262f+2.714f*a,0,23.f,.013f,.861f,1.043f);
}
Camera billete(float t,float u){
    float a=curve(u,1.22f,.44f);
    V e{6.464f+.147f*a,-75.697f+5.159f*a,35.414f+.381f*a};
    return Camera(e,e+V{-.343f-.456f*a,1,.161f-.046f*a}*16,77.325f+.339f*a,-.237f*(1-a),15.11f-6.1f*a,.009f,.928f,1.253f);
}
Camera central(float t,float u){
    Route rail=panoramaRail();
    V o=rail.at(.434f+8.5f*t/rail.length,0,1.77);
    float a=curve(u,.433f,.834f),b=curve(u,.46f,.262f);
    float r=lerp(96.2f,15.621f,b);
    float h=lerp(.472f,.201f,b);
    float angle=lerp(-.034f,.864f,a);
    V e=o+V{sinf(angle),-cosf(angle),h}*r;
    V m=o+V{-r*.089f,0,r*lerp(-.192f,.015f,b)};
    return Camera(e,m,73.288f-5.354f*b,-2.731f*sinf(a*PI),dist(e,o),.029f-.012f*b,.904f,1.252f);
}
Camera peregrinos(float t,float u){
    float a=curve(u,.557f,.918f);
    V e{4.438f+19.441f*a,-435.642f+76.928f*a,69.271f+48.839f*a};
    float pan=.952f-.0671f*a;V m=e+V{sinf(pan),cosf(pan),-.163f-.153f*a}*288.41f;
    Camera c(e,m,84.151f+3.261f*a,-1.09f*sinf(PI*a),dist(e,m),.018f,1.029f,1.188f);
    return c;
}


Camera pasadizo(float t,float u){
    Pose o=Vela::origin;
    float sec=u*9.f;
    float a=smooth(.161f,2.864f,sec);
    float ascend=curve(u,.059f,.555f);
    float y=-5.27f+15.053f*ascend;
    auto soft=[](float v){return .5f*(v+sqrtf(v*v+.274f));};
    float height=.431f*(soft(y-.931f)-soft(-y-.931f)-soft(y-7.071f)+soft(-y-7.071f));
    float x=.169f+.281f*sinf(PI*a)-.206f*a+.063f*sinf(t*1.144f);
    float finish=smooth(5.7f,9.284f,sec);
    V e{x,y,height+1.472f-.047f*a+.242f*finish};
    float pan=-.469f+.473f*a-.028f*sinf(PI*u);
    float tilt=.117f+.191f*smooth(.54f,2.886f,sec)-.132f*smooth(3.352f,4.43f,sec)+.141f*smooth(4.341f,5.879f,sec)-.137f*smooth(5.921f,8.117f,sec);
    V d=unit(V{sinf(pan),cosf(pan),tilt});
    float focus=1.f/lerp(1.f/dist(e,{-1.267f,-3.731f,-.176f}),1.f/(max(2.07f,-y)),smooth(.704f,2.414f,sec));
    focus=1.f/lerp(1.f/focus,.00397f,smooth(2.688f,6.94f,sec));
    float aperture=.0173f-.0087f*a+.0081f*finish;
    Camera c(o(e),o(e+d*7.511f),66.517f+13.918f*a-11.54f*finish,1.17f*(1-a)-.49f*sinf(PI*u),
          focus,aperture,.61f+.269f*a-.236f*finish,1.274f+.282f*finish);
    c.bloom=.783f+.121f*finish;
    return c;
}


float soft(float x,float r){return (x+sqrtf(x*x+r*r))*.5f;}
Camera encore(float t,float u){
    Pose p=Coliseo::plaza;
    float rise=curve((soft(u-.125f,.066f)-soft(-.125f,.066f))/.868f,.126f,.711f),look=smooth(.102f,.871f,u);
    V e{.821f-7.631f*rise,34.646f-24.13f*rise*rise,3.92f+25.88f*rise};
    float pan=-.217f*(1.f-smooth(-.119,.472,u))+.053f*rise;
    float up=.164f+.169f*look-.067f*smooth(.63,.991,u);
    V d=unit(V{sinf(pan),-cosf(pan),up});
    float focus=1.f/lerp(1.f/dist(e,{0,30.817f,4.131f}),.0063f,smooth(.097,.459,u));
    Camera c(p(e),p(e+d*10),82.631f+7.723f*rise,-1.13f+1.95f*look,focus,.011f,.883f+.274f*look,1.273f);
    c.bloom=.891f;
    return c;
}
Camera noche(float t,float u){
    float a=curve(u,.72f,.91f);
    float x=curve(u,1.562f,.034f);
    V e{48.36f-45.3f*x,-316.77f-81.46f*a,165.214f-71.28f*a};
    float pan=-.128f+.126f*x;
    float tilt=.344f+.047f*a-.122f*smooth(.573f,.981f,u);
    Camera c(e,e+V{sinf(pan),cosf(pan),tilt}*100.f,76.47f+8.667f*a,1.617f*cosf(PI*u),281.f,.024f,.774f,1.472f);
    c.bloom=.858f;
    return c;
}
Camera despedida(float t,float u){
    // Continue the preceding aerial. Preserve the position, direction, lens,
    // exposure and velocity at the join even though we split the render here.
    Camera before=noche(77.75f,1.f);
    auto home=Dos::cima();V start=before.eye-home.p;
    float x=smooth(.057f,.687f,u),r=sat(1.f-u);
    V e{-0.083f+(start.x+.083f)*(1.f-smooth(-.011f,.397f,u)),
        -4.014f+(start.y+4.014f)*powf(r,2.857f)*(1.f-smooth(.107f,.774f,u)*.834f),
        .624f+(start.z-.624f)*powf(r,2.887f)*(1.f-smooth(.122f,.787f,u))};
    float tilt=.269f+.047f*(12.5f/10.75f)*.91f*u*(1.f-x)-.058f*x-.144f*smooth(.614f,1.15f,u);
    float pan=-.002f-.005f*x;
    V d=V{sinf(pan),cosf(pan),tilt};
    float lock=smooth(.334f,.849f,u);
    float focus=1.f/lerp(1.f/before.focus,1.f/max(3.42f,length(e-V{0,0,1.149f})),lock*.767f);
    float fov=before.fov+9.18f*u*(1.f-smooth(.0f,.429f,u))-11.85f*smooth(.166f,1.f,u);
    Camera c(home(e),home(e+d*30.f),fov,before.bank*(1.f-x),focus,before.aperture-.02f*x,before.exp+.023f*x,before.haze+.288f*x);
    c.bloom=before.bloom+.016f*x;
    c.fade=1.-smooth(.8431f,.996f,u);
    return c;
}


Camera Take::view(float time)const{
    float x=u(time);
    switch(id){
        case 19:return encore(time,x);
        case 20:return noche(time,x);
        case 33:return despedida(time,x);
        case 32:return pasadizo(time,x);
        case 2:return prodigio(time,x);
        case 31:return peregrinos(time,x);
        case 3:return porvenir(time,x);
        case 4:return andenes(time,x);
        case 30:return billete(time,x);
        case 12:return central(time,x);
        case 1:return inicio(time,x);
        case 17:return vuelo(time,x);
        case 29:return descenso(time,x);
        case 18:return anfiteatro(time,x);
        case 26:return neon(time,x);
        case 27:return guitarra(time,x);
        case 28:return solista(time,x);
        case 16:return cenote(time,x);
        case 9:return estudio(time,x);
        case 22:return corona(time,x);
        case 23:return galas(time,x);
        case 24:return cuerda(time,x);
        case 25:return alberca(time,x);
        case 15:return puerta(time,x);
        case 13:return tablado(time,x);
        case 14:return conjunto(time,x);
        case 21:return laOvacion(time,x);
        case 7:return fiesta(time,x);
        case 8:return guitarrero(time,x);
        case 5:return balcony(time,x);
        case 6:return registro(time,x);
        case 10:return agua(time,x);
        case 11:return foto(time,x);
        default:return Camera({0,-390,69.68f},{0,25,144},85,0,320,.008f);
    }
}
}
