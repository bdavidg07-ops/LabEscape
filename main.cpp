#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

#include ".../include/EscenaRecepcion.h"

using namespace std;

int main() {

    // CREAR VENTANA
    sf::RenderWindow ventana(
        sf::VideoMode({900, 650}),
        "Escape del laboratorio"
    );

    ventana.setFramerateLimit(60);

    // CREAR ESCENA
    Reception recepcion;

    // RELOJ PARA CONTROLAR EL TIEMPO
    sf::Clock reloj;

    // CICLO PRINCIPAL
    while (ventana.isOpen()) {

        // EVENTOS
        while (const optional<sf::Event> evento = ventana.pollEvent()) {

            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }

            recepcion.process_event(*evento);
        }

        // CALCULAR TIEMPO
        float elapsed = reloj.restart().asSeconds();

        // ACTUALIZAR ESCENA
        recepcion.actualizar(elapsed);

        // DIBUJAR
        ventana.clear();

        recepcion.dibujar(ventana);

        ventana.display();
    }

    return 0;
}
