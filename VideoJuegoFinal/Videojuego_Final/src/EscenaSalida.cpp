#include "EscenaSalida.h"
Exit::Exit():spFondo(txFondo) {
	if(!txFondo.loadFromFile("assets/images/exit.png"))
	return;
    spFondo.setTexture(txFondo, true);
}

void Exit::actualizar(float elapsed) {	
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

void Exit::process_event(const sf::Event &e){
	
}

void Exit::dibujar(sf::RenderWindow &w){
	spFondo.setScale({(float)w.getSize().x / txFondo.getSize().x, (float)w.getSize().y / txFondo.getSize().y});
	w.draw(spFondo);
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void Exit::add(Entidad *e){
	entidades.push_back(e);
}

void Exit::remove(Entidad *e){
	para_eliminar.push_back(e);
}
