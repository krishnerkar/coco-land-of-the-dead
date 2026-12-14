#pragma once
// Where the well opens onto the aerial. Put the *same* articulated animal in
// the cone above the actors before the outgoing aerial camera takes over.
// Match the two entrance pupils, lens, roll and feather phase at the splice.
// Only the coordinate frame changes, like a travelling miniature on a stage.
namespace Viaje::Umbral {
constexpr float landing=-24.0986f;  // exterior clock in the first flying frame
constexpr float stop=4.902f;
constexpr float slope=.8964f;
inline float wingClock(float well){return landing+(Lago::second(well)-stop)*slope;}
inline V inBasis(const Pose& b,V v){return {dot(v,b.x),dot(v,b.y),dot(v,b.z)};}
inline Pose basis(V f){
    f=unit(f);V r=unit(cross(f,Z));return Pose({},r,f,cross(r,f));
}
inline Pose cameo(float time){
    float local=wingClock(time)+20.9125f;
    Pose rig=Noche::chase(local),cat=Bestia::vuelo(local);
    // Right-handed camera bases: right, direction of travel, projected up.
    V eye{-5.f,31.f,4.0f},target{0,.7f,.36f};
    Pose from=basis(target-eye);
    Pose to=basis({0,.16f,1});
    const float scale=.409f;
    auto rotate=[&](V d){return to.dir(inBasis(from,inBasis(rig,d)))*scale;};
    V end=Manantial::ojo+V{0.f,-.4024f,16.275f};
    V at=end+rotate(cat.p-rig(eye));
    float before=stop-Lago::second(time);
    at+=X*(.687f*before*before)-to.z*(.474f*before*before);
    return {at,rotate(cat.x),rotate(cat.y),rotate(cat.z)};
}
inline void enter(World& w){
    auto b=&w.assets[710];
    if(b->name!="Alebrije • Guardiana")throw std::runtime_error("Missing wing rig");
    w.motion.emplace_back([b](float t){
        float s=Lago::second(t);
        if(s<3.069f||s>stop+.041f)return;
        // The negative seed carries the matched feather clock. Use the same
        // aperture pass for live camera retakes and the Blender scene.
        b->animated[0]=Instance(cameo(t),white,wingClock(t));
    });
}
}
