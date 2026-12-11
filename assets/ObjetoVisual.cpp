#include "../include/ObjetoVisual.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
ObjetoVisual::ObjetoVisual(Objeto objeto)
    : objeto(objeto),
      sprite(textura),
      posicionX(objeto.getPosicionX()),
      posicionY(objeto.getPosicionY())
{
}

// GET
Objeto& ObjetoVisual::getObjeto() {
    return objeto;
}

// SET
void ObjetoVisual::setPosicion(float x, float y) {
    posicionX = x;
    posicionY = y;

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));
}

// METODOS
bool ObjetoVisual::cargarImagen(string ruta) {

    if (!textura.loadFromFile(ruta)) {
        cout << "Error al cargar la imagen del objeto: "
             << ruta << endl;
        return false;
    }

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    return true;
}

// METODOS HEREDADOS
void ObjetoVisual::actualizar(float elapsed) {

}

void ObjetoVisual::dibujar(sf::RenderWindow &w) {

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    w.draw(sprite);
}