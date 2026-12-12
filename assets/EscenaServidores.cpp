#include "EscenaServidores.h"
Servidores::Servidores():spFondo(txFondo) {
	if(!txFondo.loadFromFile("assets/images/servers.png")) return;
    spFondo.setTexture(txFondo);
}

void Servidores::actualizar(float elapsed) {	
	for(auto e: entidades){
		e->actualizar(elapsed);
	}
	
	// elimina actores
	for(auto d: para_eliminar){
		auto it = std::find(entidades.begin(), entidades.end(), d);
		if(it != entidades.end()){
			entidades.erase(it);
		}
	}
	para_eliminar.clear();
}

/*void Servidores::process_event(const sf::Event &e){
	
}*/

void Servidores::dibujar(sf::RenderWindow &w){
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void Servidores::add(Entidad *e){
	entidades.push_back(e);
}

void Servidores::remove(Entidad *e){
	para_eliminar.push_back(e);
}
