#ifndef GI_H
#define GI_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>
#include "EscenaBase.h"
class Game {
public:
	/// comenzar el bucle de juego
	void run();
	
	/// cambiar la escena actual por otra 
	void switchScene(BaseScene *scene);
	
	/// obtener la instancia de juego (singleton)
	static Game &getInstance();
	
	/// crear un juego especificando el modo de video y la escena inicial
	static Game &create(const sf::VideoMode &videoMode, BaseScene *scene, const std::string &name = "");

private:	
	sf::RenderWindow window;
	BaseScene *currentScene, *nextScene;
	sf::Clock clock;
	
	void processEvents();
	void actualizar();
	void dibujar();
	static Game *instance;
	Game();
};
#endif