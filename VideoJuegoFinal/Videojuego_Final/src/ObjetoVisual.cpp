#include "../include/ObjetoVisual.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
ObjetoVisual::ObjetoVisual(Objeto objeto)
    : objeto(objeto),
      sprite(textura),
      posicionX(objeto.getPosicionX()),
      posicionY(objeto.getPosicionY()),
      recogido(false)
{}

// GET
Objeto& ObjetoVisual::getObjeto() {
    return objeto;
}

// SET
void ObjetoVisual::setPosicion(float x, float y) {
    posicionX = x;
    posicionY = y;

    // Actualizar la posicion del objeto
    objeto.setPosicion(x, y);

    // Actualizar la posicion de la imagen
    sprite.setPosition(sf::Vector2f(posicionX, posicionY));
}

// METODOS
bool ObjetoVisual::cargarImagen(string ruta) {

    if (!textura.loadFromFile(ruta)) {
        cout << "Error al cargar la imagen del objeto: "
             << ruta << endl;
        return false;
    }

    sprite.setTexture(textura, true);

    sf::Vector2u dimensiones = textura.getSize();

    sprite.setOrigin(sf::Vector2f(
    dimensiones.x / 2.0f,
    dimensiones.y / 2.0f
    ));

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    return true;
}


void ObjetoVisual::ajustarTamano(float ancho, float alto) {

    sf::Vector2u dimensiones = textura.getSize();

    if (dimensiones.x == 0 || dimensiones.y == 0) {
        return;
    }

    float escalaX = ancho / dimensiones.x;
    float escalaY = alto / dimensiones.y;

    // Conservar las proporciones originales
    float escala = escalaX < escalaY ? escalaX : escalaY;

    sprite.setScale(sf::Vector2f(escala, escala));
}

bool ObjetoVisual::estaRecogido() {
    return recogido;
}

void ObjetoVisual::recoger() {
    recogido = true;
}

// METODOS HEREDADOS
void ObjetoVisual::actualizar(float elapsed) {
    // El objeto no necesita actualizarse porque permanece estatico.
}

void ObjetoVisual::dibujar(sf::RenderWindow &w) {
    if (recogido) {
        return;
    }

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));
    w.draw(sprite);
}