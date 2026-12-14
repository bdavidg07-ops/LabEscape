#ifndef ESERV_H
#define ESERV_H
#include "EscenaBase.h"
class Servidores: public BaseScene{
private:
    sf::Texture txFondo;
    sf::Sprite spFondo;
    std::vector<Entidad *> entidades;
	std::vector<Entidad *> para_eliminar;
public:
    Servidores();
    /// funcion que ser invocada para actualizar la escena
	void actualizar(float elapsed) override;
	
	/// funcion que ser invocada para dibujar la escena
	void dibujar(sf::RenderWindow &w) override;

	/// funcion que ser invocada para notificar a la escena de un evento
	void process_event(const sf::Event &e) override;

	/// agrega un nuevo actor a la escena
	void add(Entidad *e);
	
	/// eliminar un actor de la escena
	void remove(Entidad *e);
};
#endif