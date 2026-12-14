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
      sprite(texturaFrente)
{
}


bool Jugador::cargarImagenes(string rutaFrente, string rutaAtras,
                             string rutaIzquierda, string rutaDerecha) {

    bool correcto = true;

    if (!texturaFrente.loadFromFile(rutaFrente)) {
        cout << "Error al cargar la imagen frontal." << endl;
        correcto = false;
    }

    if (!texturaAtras.loadFromFile(rutaAtras)) {
        cout << "Error al cargar la imagen trasera." << endl;
        correcto = false;
    }

    if (!texturaIzquierda.loadFromFile(rutaIzquierda)) {
        cout << "Error al cargar la imagen izquierda." << endl;
        correcto = false;
    }

    if (!texturaDerecha.loadFromFile(rutaDerecha)) {
        cout << "Error al cargar la imagen derecha." << endl;
        correcto = false;
    }

    if (!correcto) {
        return false;
    }

    sprite.setTexture(texturaFrente, true);

    sf::Vector2u dimensiones = texturaFrente.getSize();

    sprite.setOrigin(sf::Vector2f(
        dimensiones.x / 2.0f,
        dimensiones.y / 2.0f
    ));

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));

    return true;
}

void Jugador::ajustarTamano(float ancho, float alto) {

    sf::Vector2u dimensiones = texturaFrente.getSize();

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
void Jugador::cambiarDireccion(int direccion) {

    switch (direccion) {

        case 0:
            sprite.setTexture(texturaFrente, true);
            break;

        case 1:
            sprite.setTexture(texturaAtras, true);
            break;

        case 2:
            sprite.setTexture(texturaIzquierda, true);
            break;

        case 3:
            sprite.setTexture(texturaDerecha, true);
            break;

        default:
            return;
    }

    sf::Vector2u dimensiones = sprite.getTexture().getSize();

    sprite.setOrigin(sf::Vector2f(
        dimensiones.x / 2.0f,
        dimensiones.y / 2.0f
    ));
}

void Jugador::recibirDanio(int cantidad) {

    if (cantidad > 0 && vida > 0) {

        int vidaAnterior = vida;

        vida -= cantidad;

        if (vida < 0) {
            vida = 0;
        }

        int danoRecibido = vidaAnterior - vida;

        historial.registrarEvento(
            "El jugador recibio " +
            to_string(danoRecibido) +
            " puntos de dano."
        );

        if (vida == 0) {
            historial.registrarEvento(
                "El jugador ha sido derrotado."
            );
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
    if (!estaVivo()) {
        cout << "No puedes usar objetos porque estas derrotado." << endl;
        return;
   }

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

    float mitadAncho = 15.0f;
    float mitadAlto = 15.0f;

    if (sprite.getTexture().getSize().x > 0 &&
        sprite.getTexture().getSize().y > 0) {

        sf::Vector2u dimensiones = sprite.getTexture().getSize();

        sf::Vector2f escala = sprite.getScale();

        mitadAncho = dimensiones.x * abs(escala.x) / 2.0f;
        mitadAlto = dimensiones.y * abs(escala.y) / 2.0f;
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
    if (!estaVivo()) {
        return false;
    }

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

    if (!estaVivo()) {
        return false;
    }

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

    if (!estaVivo()) {
        return;
    }

    float velocidad = 200.0f;
    float movimientoX = 0.0f;
    float movimientoY = 0.0f;

    // MOVIMIENTO Y DIRECCION

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        movimientoY = -1.0f;
        cambiarDireccion(1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        movimientoY = 1.0f;
        cambiarDireccion(0);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        movimientoX = -1.0f;
        cambiarDireccion(2);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        movimientoX = 1.0f;
        cambiarDireccion(3);
    }

    // NORMALIZAR MOVIMIENTO DIAGONAL

    if (movimientoX != 0 && movimientoY != 0) {
        movimientoX *= 0.7071f;
        movimientoY *= 0.7071f;
    }

    // ACTUALIZAR POSICION

    posicionX += movimientoX * velocidad * elapsed;
    posicionY += movimientoY * velocidad * elapsed;

    limitarMovimiento();

    sprite.setPosition(sf::Vector2f(posicionX, posicionY));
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
    if (!estaVivo()) {
        cout << "No puedes activar mecanismos porque estas derrotado." << endl;
        return;
    }

    if (mecanismo.estaResuelto()) {
        cout << "Este mecanismo ya fue resuelto." << endl;
        return;
    }

    if (mecanismo.estaActivo()) {
        cout << "Este mecanismo ya esta activo." << endl;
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


bool Jugador::resolverAcertijo(Mecanismo &mecanismo,
                               string respuesta) {
    if (!estaVivo()) {
        cout << "No puedes resolver acertijos porque estas derrotado." << endl;
        return false;
    }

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

// DESAFIO DE CODIGO DE SEGURIDAD

bool Jugador::resolverCodigo(Mecanismo &mecanismo, string codigo) {

    if (!estaVivo()) {
        cout << "No puedes resolver desafios porque estas derrotado." << endl;
        return false;
    }

    if (mecanismo.comprobarCodigo(codigo)) {

        cout << "Codigo de seguridad correcto." << endl;

        historial.registrarEvento(
            "El jugador resolvio el codigo de seguridad."
        );

        return true;
    }

    cout << "Codigo incorrecto." << endl;

    historial.registrarEvento(
        "El jugador fallo al intentar resolver un codigo de seguridad."
    );

    return false;
}


// DESAFIO DE SECUENCIA ELECTRICA

bool Jugador::resolverSecuencia(Mecanismo &mecanismo, string secuencia) {

    if (!estaVivo()) {
        cout << "No puedes resolver desafios porque estas derrotado." << endl;
        return false;
    }

    if (mecanismo.comprobarSecuencia(secuencia)) {

        cout << "Secuencia electrica correcta." << endl;

        historial.registrarEvento(
            "El jugador resolvio la secuencia electrica."
        );

        return true;
    }

    cout << "Secuencia incorrecta." << endl;

    historial.registrarEvento(
        "El jugador fallo al intentar resolver una secuencia electrica."
    );

    return false;
}

bool Jugador::usarObjetoEnMecanismo(int idObjeto, Mecanismo &mecanismo) {

    if (!estaVivo()) {
        cout << "No puedes utilizar mecanismos porque estas derrotado." << endl;
        return false;
    }

    // Comprobar si el jugador tiene el objeto
    if (!inventario.buscarObjeto(idObjeto)) {
        cout << "No tienes el objeto necesario." << endl;
        return false;
    }

    // Obtener el objeto
    Objeto* objeto = inventario.obtenerObjeto(idObjeto);
    if (objeto == nullptr) {
        cout << "No se pudo obtener el objeto." << endl;
        return false;
    }

    if (objeto->getTipo() != "Acceso") {
        cout << "Necesitas una tarjeta de acceso." << endl;
        return false;
    }

    // Comprobar si el mecanismo necesita ese objeto
    if (!mecanismo.comprobarObjetoNecesario(idObjeto)) {
        cout << "Este objeto no permite utilizar el mecanismo." << endl;
        return false;
    }

    // Comprobar si el mecanismo esta activo
    if (!mecanismo.estaActivo()) {
        cout << "El mecanismo no esta activo." << endl;
        return false;
    }

    // Resolver el mecanismo
    if (mecanismo.resolver(idObjeto)) {

        cout << "Has utilizado " << objeto->getNombre() << "." << endl;
        cout << "Mecanismo desbloqueado." << endl;

        historial.registrarEvento(
            "El jugador utilizo " + objeto->getNombre() +
            " en el mecanismo " + mecanismo.getNombre()
        );

        return true;
    }

    return false;
}