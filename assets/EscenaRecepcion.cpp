#include "../include/EscenaRecepcion.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Reception::Reception() : spFondo(txFondo) {

    if (!txFondo.loadFromFile("assets/images/recepcion.png")) {
        cout << "Error al cargar el fondo de recepcion." << endl;
    }
}

// ACTUALIZAR ESCENA
void Reception::actualizar(float elapsed) {

    // Actualiza las entidades heredadas de BaseScene
    BaseScene::actualizar(elapsed);
}

// DIBUJAR ESCENA
void Reception::dibujar(sf::RenderWindow &w) {

    // Primero dibuja el fondo
    w.draw(spFondo);

    // Después dibuja las entidades de la escena
    BaseScene::dibujar(w);
}
  
