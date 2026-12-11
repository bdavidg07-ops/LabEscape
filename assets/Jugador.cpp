#include "../include/Jugador.h"
#include <iostream>
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <string>
#include "../include/ObjetoVisual.h"
using namespace std;

// CONSTRUCTOR
Jugador::Jugador()
    : vida(100),
      vidaMaxima(100),
      posicionX(100),
      posicionY(100),
      anchoVentana(900),
      altoVentana(650),
      sprite(textura)
{
}


bool Jugador::cargarImagen(string ruta) {

    if (!textura.loadFromFile(ruta)) {
        cout << "Error al cargar la imagen del jugador: "
             << ruta << endl;
        return false;
    }

    // Colocar el origen en el centro de la imagen
    sf::Vector2u dimensiones = textura.getSize();

    sprite.setOrigin(sf::Vector2f(
        dimensiones.x / 2.0f,
        dimensiones.y / 2.0f
    ));

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    return true;
}

void Jugador::ajustarTamano(float ancho, float alto) {

    sf::Vector2u dimensiones = textura.getSize();

    if (dimensiones.x == 0 || dimensiones.y == 0) {
        return;
    }

    float escalaX = ancho / dimensiones.x;
    float escalaY = alto / dimensiones.y;

    // Utilizar la escala menor para conservar las proporciones
    float escala = escalaX < escalaY ? escalaX : escalaY;

    sprite.setScale(sf::Vector2f(escala, escala));
}

// GET
int Jugador::getVida() {
    return vida;
}

int Jugador::getVidaMaxima() {
    return vidaMaxima;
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

        historial.registrarEvento(
            "El jugador recibio " + to_string(cantidad) + " puntos de dano."
        );

        if (vida == 0) {
            historial.registrarEvento("El jugador ha sido derrotado.");
        }
    }
}

void Jugador::curar(int cantidad) {
    if (cantidad > 0 && vida < vidaMaxima) {

        int vidaAnterior = vida;

        vida += cantidad;

        if (vida > vidaMaxima) {
            vida = vidaMaxima;
        }

        int vidaRecuperada = vida - vidaAnterior;

        historial.registrarEvento(
            "El jugador recupero " +
            to_string(vidaRecuperada) + " puntos de vida."
        );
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

    // Comprobar si el objeto existe
    if (!inventario.buscarObjeto(id)) {
        cout << "No tienes ese objeto." << endl;
        return;
    }

    Objeto* objeto = inventario.obtenerObjeto(id);

    // IDENTIFICAR TIPO DE OBJETO

    if (objeto->getTipo() == "Salud") {

        if (vida == vidaMaxima) {
            cout << "Tu vida ya esta al maximo." << endl;
            return;
        }

        curar(30);
        inventario.eliminarObjeto(id);

        cout << "Has utilizado un botiquin." << endl;
        cout << "Vida actual: " << vida << endl;
    }

    else if (objeto->getTipo() == "Acceso") {

        cout << "Tienes una tarjeta de seguridad." << endl;
        cout << "Puedes utilizarla en puertas restringidas." << endl;

    }

    else if (objeto->getTipo() == "Herramienta") {

        cout << "Tienes una herramienta disponible." << endl;
        cout << "Puedes utilizarla en ciertos mecanismos." << endl;

    }

    else {
        cout << "No se reconoce el tipo de objeto." << endl;
    }
}

void Jugador::mostrarInventario() {
    inventario.mostrarInventario();
}

bool Jugador::tieneObjeto(int id) {
    return inventario.buscarObjeto(id);
}

void Jugador::limitarMovimiento() {

    // Obtener el tamaño real del jugador
    float mitadAncho = 15.0f;
    float mitadAlto = 15.0f;

    if (textura.getSize().x > 0 && textura.getSize().y > 0) {

        sf::Vector2f escala = sprite.getScale();

        mitadAncho = textura.getSize().x * abs(escala.x) / 2.0f;
        mitadAlto = textura.getSize().y * abs(escala.y) / 2.0f;
    }

    // LIMITE IZQUIERDO
    if (posicionX < mitadAncho) {
        posicionX = mitadAncho;
    }

    // LIMITE SUPERIOR
    if (posicionY < mitadAlto) {
        posicionY = mitadAlto;
    }

    // LIMITE DERECHO
    if (posicionX > anchoVentana - mitadAncho) {
        posicionX = anchoVentana - mitadAncho;
    }

    // LIMITE INFERIOR
    if (posicionY > altoVentana - mitadAlto) {
        posicionY = altoVentana - mitadAlto;
    }
}

bool Jugador::intentarRecogerObjeto(Objeto &objeto) {

    // Calcular distancia entre jugador y objeto
    float diferenciaX = posicionX - objeto.getPosicionX();
    float diferenciaY = posicionY - objeto.getPosicionY();

    float distancia = sqrt(
        diferenciaX * diferenciaX +
        diferenciaY * diferenciaY
    );

    // Comprobar si esta suficientemente cerca
    if (distancia <= 40) {

        // Agregar objeto al inventario
        if (inventario.agregarObjeto(objeto)) {
            cout << "Objeto recogido: "
                 << objeto.getNombre() << endl;

            historial.registrarEvento(
                "El jugador recogio: " + objeto.getNombre());

            return true;
        }
    }

    return false;
}

bool Jugador::intentarRecogerObjeto(ObjetoVisual &objetoVisual) {

    if (objetoVisual.estaRecogido()) {
        return false;
    }

    if (intentarRecogerObjeto(objetoVisual.getObjeto())) {
        objetoVisual.recoger();
        return true;
    }

    return false;
}

// METODOS HEREDADOS
void Jugador::actualizar(float elapsed) {

    float velocidad = 200.0f;

    // Variables para almacenar la direccion
    float movimientoX = 0;
    float movimientoY = 0;

    // MOVIMIENTO HORIZONTAL
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        movimientoX += 1;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        movimientoX -= 1;
    }

    // MOVIMIENTO VERTICAL
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        movimientoY += 1;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        movimientoY -= 1;
    }

    // CORREGIR VELOCIDAD DIAGONAL
    float magnitud = sqrt(
        movimientoX * movimientoX +
        movimientoY * movimientoY
    );

    if (magnitud > 0) {
        movimientoX /= magnitud;
        movimientoY /= magnitud;
    }

    // ACTUALIZAR POSICION
    posicionX += movimientoX * velocidad * elapsed;
    posicionY += movimientoY * velocidad * elapsed;

    // LIMITAR MOVIMIENTO
    limitarMovimiento();
}

void Jugador::dibujar(sf::RenderWindow &w) {

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    w.draw(sprite);
}

void Jugador::registrarEvento(string evento) {
    historial.registrarEvento(evento);
}

void Jugador::mostrarHistorial() {
    historial.mostrarHistorial();
}

void Jugador::activarMecanismo(Mecanismo &mecanismo) {

    if (mecanismo.estaResuelto()) {
        cout << "Este mecanismo ya fue resuelto." << endl;
        return;
    }

    mecanismo.activar();

    cout << "Mecanismo activado: "
         << mecanismo.getNombre() << endl;

    historial.registrarEvento(
        "El jugador activo el mecanismo: " +
        mecanismo.getNombre()
    );
}

bool Jugador::resolverMecanismo(Mecanismo &mecanismo) {

    if (mecanismo.resolver()) {

        cout << "Desafio resuelto: "
             << mecanismo.getNombre() << endl;

        historial.registrarEvento(
            "El jugador resolvio: " +
            mecanismo.getNombre()
        );

        return true;
    }

    cout << "No se pudo resolver el mecanismo. Intenta de nuevo." << endl;

    return false;
}

bool Jugador::resolverAcertijo(Mecanismo &mecanismo,
                               string respuesta) {

    if (mecanismo.resolver(respuesta)) {

        cout << "Acertijo resuelto correctamente." << endl;

        historial.registrarEvento(
            "El jugador resolvio el acertijo: " +
            mecanismo.getNombre()
        );

        return true;
    }

    cout << "Respuesta incorrecta." << endl;

    historial.registrarEvento(
        "El jugador intento resolver: " +
        mecanismo.getNombre() +
        " y fallo."
    );

    return false;
}