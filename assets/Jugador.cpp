#include "../include/Jugador.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <iostream>
#include <SFML/Window/Keyboard.hpp>

using namespace std;

// CONSTRUCTOR
Jugador::Jugador() {
    vida = 100;
    vidaMaxima = 100;
    posicionX = 100;
    posicionY = 100;
    anchoVentana = 900;
    altoVentana = 650;
}

// GET
int Jugador::getVida() {
    return vida;
}

float Jugador::getPosicionX() {
    return posicionX;
}

float Jugador::getPosicionY() {
    return posicionY;
}

// SET
void Jugador::setPosicion(float x, float y) {
    posicionX = x;
    posicionY = y;
}

// METODOS
void Jugador::recibirDanio(int cantidad) {

    if (cantidad > 0) {
        vida -= cantidad;

        if (vida < 0) {
            vida = 0;
        }
    }
}

void Jugador::curar(int cantidad) {

    if (cantidad > 0) {
        vida += cantidad;

        if (vida > vidaMaxima) {
            vida = vidaMaxima;
        }
    }
}

bool Jugador::estaVivo() {
    return vida > 0;
}

void Jugador::recogerObjeto(Objeto objeto) {

    if (inventario.agregarObjeto(objeto)) {
        cout << "Objeto recogido: "
             << objeto.getNombre() << endl;
    }
    else {
        cout << "El objeto ya esta en el inventario." << endl;
    }
}

void Jugador::usarObjeto(int id) {

    if (!inventario.buscarObjeto(id)) {
        cout << "No tienes ese objeto." << endl;
        return;
    }

    Objeto* objeto = inventario.obtenerObjeto(id);

    if (objeto->getTipo() == "Salud") {
        curar(30);
        inventario.eliminarObjeto(id);

        cout << "Has utilizado un botiquin." << endl;
    }
    else {
        cout << "Este objeto requiere una interaccion especial." << endl;
    }
}

void Jugador::limitarMovimiento() {

    // Limite izquierdo
    if (posicionX < 15) {
        posicionX = 15;
    }

    // Limite superior
    if (posicionY < 15) {
        posicionY = 15;
    }

    // Limite derecho
    if (posicionX > anchoVentana - 15) {
        posicionX = anchoVentana - 15;
    }

    // Limite inferior
    if (posicionY > altoVentana - 15) {
        posicionY = altoVentana - 15;
    }
}

// METODOS HEREDADOS
void Jugador::actualizar(float elapsed) {

    float velocidad = 200.0f;

    // MOVIMIENTO HACIA ARRIBA
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        posicionY -= velocidad * elapsed;
    }

    // MOVIMIENTO HACIA ABAJO
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        posicionY += velocidad * elapsed;
    }

    // MOVIMIENTO HACIA LA IZQUIERDA
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        posicionX -= velocidad * elapsed;
    }

    // MOVIMIENTO HACIA LA DERECHA
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        posicionX += velocidad * elapsed;
    }

    limitarMovimiento();
}

void Jugador::dibujar(sf::RenderWindow &w) {

    sf::CircleShape jugador(15);

    jugador.setFillColor(sf::Color::Green);
    jugador.setPosition(sf::Vector2f(posicionX, posicionY));

    w.draw(jugador);
}
