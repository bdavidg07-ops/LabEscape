#include "EscenaAlmacen.h"
Almacen::Almacen():spFondo(txFondo) {
	if(!txFondo.loadFromFile("assets/images/almacen.png"))
	return;
    spFondo.setTexture(txFondo, true);
}

void Almacen::actualizar(float elapsed) {	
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

void Almacen::process_event(const sf::Event &e){
	
}

void Almacen::dibujar(sf::RenderWindow &w){
	spFondo.setScale({(float)w.getSize().x / txFondo.getSize().x, (float)w.getSize().y / txFondo.getSize().y});
	w.draw(spFondo);
	for(auto e: entidades){
		e->dibujar(w);
	}
}

void Almacen::add(Entidad *e){
	entidades.push_back(e);
}

void Almacen::remove(Entidad *e){
	para_eliminar.push_back(e);
}
