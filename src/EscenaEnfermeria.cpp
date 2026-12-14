#include "EscenaEnfermeria.h"
Enfermeria::Enfermeria():spFondo(txFondo) {
	if(!txFondo.loadFromFile("assets/images/enfermeria.png"))
	return;
    spFondo.setTexture(txFondo, true);
}

void Enfermeria::actualizar(float elapsed) {	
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

void Enfermeria::process_event(const sf::Event &e){
	
}

void Enfermeria::dibujar(sf::RenderWindow &w){
	spFondo.setScale({(float)w.getSize().x / txFondo.getSize().x, (float)w.getSize().y / txFondo.getSize().y});
	w.draw(spFondo);
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void Enfermeria::add(Entidad *e){
	entidades.push_back(e);
}

void Enfermeria::remove(Entidad *e){
	para_eliminar.push_back(e);
}
