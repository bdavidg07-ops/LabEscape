#ifndef ESCENABASE_H
#define ESCENABASE_H
#include <vector>
#include <algorithm>
#include<SFML/Graphics/Texture.hpp>
#include<SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include "Entidad.h"

class BaseScene {
private:
	std::vector<Entidad *> entidades;
	std::vector<Entidad *> para_eliminar;
public:
	/// constructor
	BaseScene();
	
	/// funcion que ser invocada para actualizar la escena
	virtual void actualizar(float elapsed);
	
	/// funcion que ser invocada para dibujar la escena
	virtual void dibujar(sf::RenderWindow &w);

	/// funcion que ser invocada para notificar a la escena de un evento
	virtual void process_event(const sf::Event &e);

	/// agrega un nuevo actor a la escena
	void add(Entidad *e);
	
	/// eliminar un actor de la escena
	void remove(Entidad *e);
};
#endif
