#include <algorithm>
#include "EscenaBase.h"

BaseScene::BaseScene() {
	
}

void BaseScene::actualizar(float elapsed) {	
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

void BaseScene::process_event(const sf::Event &e){
	
}

void BaseScene::dibujar(sf::RenderWindow &w){
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void BaseScene::add(Entidad *e){
	entidades.push_back(e);
}

void BaseScene::remove(Entidad *e){
	para_eliminar.push_back(e);
}