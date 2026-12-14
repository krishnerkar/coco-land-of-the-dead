#pragma once
#include "caravana.hpp"
#include "manantial.hpp"
#include "alcance.hpp"
#include "umbral.hpp"
// The same boy in two spaces. The bridge profile has its own close groom.
// Here a different set of muscles, a new eye-line and the light from the street.
namespace Viaje {
// Lids and the gaze move independently as the boy hears the music.
void lid(Part& p,bool top,float side=1.f){Chico::lidMesh(p,top,side);}
void memory(World& w){
    w.animate(0);
    Lago::offer(w);
    Umbral::enter(w);
    int count=0;
    for(int i=0;i<887;i++)if(w.assets[i].name=="Viajero • sudadera"){
        auto b=&w.assets[i];
        if(b->animated.empty())continue;
        V q=b->animated[0].pose().p;
        bool glass=dist(q,Escena::estudio(Escena::chico))<.3f;
        bool well=dist(q,Manantial::ojo)<3.f;
        if(!glass&&!well)continue;
        ++count;
        auto h=&w.assets[i+2];
        if(h->name!="Viajero • mirada")throw std::runtime_error("Wrong gaze");
        for(auto& m:b->parts){
            m=Part(m.lod);
            Calaca::FinishSurfaces finish(m);
            if(well){Chico::springCoat(m);continue;}
            Carta::hoody(m);
            for(auto& v:m.v){
                V &q=v.p;
                float rim=smooth(.879f,1.027f,q.z);
                float centre=1.f-smooth(.0f,.105f,length(q.xy()));
                float inset=smooth(.914f,.977f,q.z)*centre;
                float fold=.76f+.163f*cosf(17.1f*q.x+32.f*q.y)+.07f*sinf(71.f*q.x);
                if(v.type==Plaster){
                    if(q.z>.935f)q.z=.915f+(q.z-.915f)*.344f;
                }else{
                    q.z-=.0456f*rim*fold+.049f*inset+.027f*rim*smooth(-.142f,-.04f,q.y);
                    float shade=1.f-.26f*rim-.481f*inset;
                    v.c[0]*=shade;v.c[1]*=shade;v.c[2]*=shade;
                }
            }
            Part hood(m.lod);Chico::rolledHood(hood,false);
            m.append(hood,Pose({},PI));
        }
        for(int j=0;j<2;j++){
            auto& arm=w.assets[i+3+j];
            for(auto& m:arm.parts){
                m=Part(m.lod);
                Calaca::FinishSurfaces finish(m);
                if(glass)Chico::shoulder(m,j==0?-1.f:1.f);
                else Chico::reachingSleeve(m,j==0?-1.f:1.f);
            }
            arm.finish();
        }
        b->finish();
        Pose worn=Pose({0,.029f,1.157f},PI,V(.938f));
        if(glass)worn=worn*hinge({},.041f,.086f,.008f);
        else worn=hinge({0,.007f,.996f},-.094f,.029f,-.123f)*Pose({0,.022f,1.154f},PI,V{.911f,.94f,.972f});
        if(well)worn=worn*hinge({0,.026f,-.099f},.111f,0,.012f)*Pose({0,-.003f,-.0008f},0,V{.926f,.935f,.963f});
        for(auto& m:h->parts){
            int lod=m.lod;
            m=Part(lod);
            Calaca::FinishSurfaces finish(m);
            Viajero::loft(m,{{.904,.051,.048},{.954,.059,.053},{.989,.054,.047},{1.043,.055,.049,.001},{1.095,.066,.061,.009}},Chico::sienna,47);
            Part head;
            Chico::head(head,true,glass);
            if(well){Chico::springGroom(head);Chico::portrait(head);}else Chico::hair(head);
            m.append(head,worn);
        }
        h->finish();
        auto eyes=w.model(glass?"Ventanal  /  mirada de Miguel":"Cenote  /  mirada de Miguel",1,[=](Part& p,int){
            Calaca::FinishSurfaces finish(p);
            if(glass)Chico::globes(p,true);else Chico::fixedEyes(p,true);
        });
        eyes->weight=7.f;
        auto eyePose=[=](float t){
            Pose R=h->animated[0].pose()*worn;
            if(glass){
                float turn=smooth(4.281f,5.712f,t);
                float follow=smooth(4.23f,4.783f,t)-smooth(5.17f,5.84f,t);
                float listen=smooth(5.908f,6.47f,t);
                float lift=.118f-.061f*turn-.083f*listen-.006f*cosf(4.41f*t);
                float look=.00037f-.00117f*follow+.00084f*smooth(5.979f,6.081f,t);
                return R*Pose({look,0,0})*hinge({0,Chico::eyeY,Chico::eyeZ},lift,0,0);
            }
            // The eyelids close in the wide shot. Keep his gaze on the petal
            // as it rebounds, with the eye leading the chin by one frame.
            float f=blink(t,.621f)+blink(t,4.297f);
            float lead=.048f*smooth(3.692f,3.964f,t);
            V line=unit(Lago::petal(t+lead).p-R({-.003f,Chico::eyeY,Chico::eyeZ}));
            float pitch=std::clamp(.036f-.657f*dot(line,unit(R.z)),-.094f,.091f);
            float look=std::clamp(.0094f*dot(line,unit(R.x)),-.0032f,.0028f);
            return R*hinge({0,Chico::eyeY,Chico::eyeZ},pitch*(1.f-f),0,0)*Chico::wink(f,look,.00011f);
        };
        w.motion.push_back([=](float t){eyes->move(eyePose(t));});
        if(glass)for(float side:{-1.f,1.f})for(bool top:{true,false}){
            string part=string("Ventanal  /  párpado ")+(side<0?"D":"I")+(top?" superior":" inferior");
            auto cap=w.model(part,1,[&](Part& p,int){lid(p,top,side);});
            cap->weight=7.f;
            w.motion.push_back([=](float t){
                float closed=blink(t,4.561f)+blink(t,5.513f);
                float listen=smooth(5.881f,6.521f,t);
                float droop=.136f-.086f*listen+.011f*side;
                float a=lerp(top?droop:-.022f,(top?Chico::browClose:Chico::lowerClose),closed);
                cap->move(h->animated[0].pose()*worn*Chico::orbit(side)*hinge({},a,0,0));
            });
        }
    }
    if(count!=2)throw std::runtime_error("Expected two other sets for Miguel");
    const Pose home=Escena::estudio*Pose(Escena::chico);
    // A low warm source answers his glance. Leave the reversed side
    // of the face to the blue light from the window behind him.
    w.light(home({.571f,.127f,1.533f}),rgb(0xffc67b)*7.54f,1.42f,.438f);
    w.light(home({-.433f,-.275f,1.446f}),rgb(0x4470ff)*1.947f,1.61f,.417f);
    w.light(home({-.368f,.366f,1.506f}),rgb(0x52c8ff)*11.97f,1.44f,.439f);
    w.light(home({.576f,.572f,1.193f}),rgb(0xd642a7)*2.605f,1.77f,.446f);
    w.light(home({.026f,-.442f,.773f}),rgb(0xff802b)*.369f,1.07f,.286f);
    w.light(Manantial::ojo+V{-.215,.367,1.498},rgb(0x699abf)*.476f,2.881f,.82f);
    w.light(Manantial::ojo+V{-.943f,1.153f,1.652f},rgb(0x61c4ff)*2.3f,1.294f,.557f);
    w.animate(0);
}
} // Viaje
