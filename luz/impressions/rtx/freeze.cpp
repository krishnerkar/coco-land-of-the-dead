#include "space.hpp"
static void ensure(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
#include "marks.hpp"
#include "freeze.hpp"
int main(){
 Mundo scene;auto &w=scene.world;
 Carta::instrument(w);Carta::cameo(w);Viaje::memory(w);
 Transfer stream{stdout,true};stream.graph(w);
}
