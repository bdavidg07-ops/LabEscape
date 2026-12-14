#include "EscenaLab.h"
Lab::Lab():spFondo(txFondo) {
	if(!txFondo.loadFromFile("assets/images/laboratory.png"))
	return;
    spFondo.setTexture(txFondo, true);
}

void Lab::actualizar(float elapsed) {	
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

void Lab::process_event(const sf::Event &e){
	
}

void Lab::dibujar(sf::RenderWindow &w){
	spFondo.setScale({(float)w.getSize().x / txFondo.getSize().x, (float)w.getSize().y / txFondo.getSize().y});
	w.draw(spFondo);
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void Lab::add(Entidad *e){
	entidades.push_back(e);
}

void Lab::remove(Entidad *e){
	para_eliminar.push_back(e);
}
