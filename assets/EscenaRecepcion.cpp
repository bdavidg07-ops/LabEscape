#include "../include/EscenaRecepcion.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Reception::Reception() : spFondo(txFondo) {

    // CARGAR FONDO
    if (!txFondo.loadFromFile("assets/images/reception.png")) {
        cout << "Error al cargar el fondo de recepcion." << endl;
    }

    // CARGAR IMAGENES DEL JUGADOR
    if (!jugador.cargarImagenes(
        "assets/images/jugador_frente.png",
        "assets/images/jugador_atras.png",
        "assets/images/jugador_izquierda.png",
        "assets/images/jugador_derecha.png"
    )) {
        cout << "Error al cargar las imagenes del jugador." << endl;
    }

    // AJUSTAR TAMAÑO DEL JUGADOR
    jugador.ajustarTamano(45, 45);

    // AGREGAR JUGADOR A LA ESCENA
    add(&jugador);
}

// ACTUALIZAR ESCENA
void Reception::actualizar(float elapsed) {
    BaseScene::actualizar(elapsed);
}

// DIBUJAR ESCENA
void Reception::dibujar(sf::RenderWindow &w) {
    w.draw(spFondo);
    BaseScene::dibujar(w);
}
  
