#pragma once
#include "terminal.hpp"
#include "portals.hpp"
#include "ribera.hpp"
#include "recuerdo.hpp"
#include "palacio.hpp"
#include "fiesta.hpp"
#include "cruz.hpp"
#include "alberca.hpp"
#include "arte.hpp"
#include "cenote.hpp"
#include "publico.hpp"
#include "animal.hpp"
#include "pirotecnia.hpp"
#include "luceros.hpp"
#include "alba.hpp"
// Persistent scene owner. Drivers, interactive viewer and Blender hand-off all use this graph.
struct Mundo {
    World world;
    Barrio b;
    Network transit;
    Flowers flowers;
    Estacion::Interchange station;
    Gente::Ensemble crowd;
    Mundo():b(world),transit(world,b),flowers(world,b),station(world,b),crowd(world){
        b.design();
        transit.lay();
        flowers.design();
        station.design();
        crowd.arrivals(flowers);
        Termino::scene(world,transit,crowd);
        Mirador::build(world,b,transit,crowd);
        Orillas::scene(world,crowd);
        Recuerdo::build(world);
        Palacio::build(world,crowd);
        Fiesta::build(world,b,transit,crowd);
        Foro::escena(world,b,transit,crowd);
        auto palm=world.model("Palmera",3,[](Part& p,int){Torre::palmera(p);});
        auto treble=world.model("Clave de sol",2,[](Part& p,int){Torre::clave(p);});
        Gente::Ensemble gala(world,true);
        Torre::base(world,gala,palm,treble);
        Torre::roofWorks(world,palm,treble,gala);
        Torre::cortejo(world,gala);
        Escena::build(world,b,transit,crowd);
        Manantial::spring(world);
        Coliseo::festival(world,b,transit,crowd);
        Bestia::guardian(world);
        Dos::atardecer(world,crowd);
        Dos::ofrenda(world);
        Barrancas::interlace(world,b,transit);
        Calzada::design(world,flowers,b,crowd);
        Vela::build(world,b,crowd);
        Chispa::score(world);
        Pasaje::riders(world,transit,crowd);
        Luceros::vigilia(world,b);
        Alba::cañada(world,b,transit);
        world.bake();
    }
    Mundo(const Mundo&)=delete;
};
