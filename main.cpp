#include "graphicInterface.h"
#include "EscenaRecepcion.h"
#include "EscenaAlmacen.h"
#include "EscenaLab.h"
#include "EscenaEnfermeria.h"
#include "EscenaSeguridad.h"
#include "EscenaServidores.h"
#include "EscenaControlCentral.h"
#include "EscenaSalida.h"
#include "laboratorio.h"
#include "Jugador.h"
#include "ObjetoVisual.h"
#include "Mecanismo.h"
#include "robot.h"
#include "torreta.h"
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

const int TOTAL_HABITACIONES = 8;
const int ID_BOTIQUIN = 1;
const int ID_TARJETA = 2;
const int ID_PILA = 4;

Laboratorio laboratorio;

Mecanismo acertijo(1, "Acertijo quimico", "Tengo dos atomos de hidrogeno y uno de oxigeno. Que soy?", "Acertijo", "agua");
Mecanismo secuencia(2, "Secuencia electrica", "Los indicadores de energia parpadean en este orden: 3-1-4-2", "Secuencia");
Mecanismo codigo(3, "Codigo de seguridad", "La consola central pide un codigo de 4 digitos.", "Codigo");
Mecanismo puertaSalida(4, "Puerta de emergencia", "La puerta de emergencia solo se abre con una tarjeta de acceso.", "Acceso");

Jugador *jugador = nullptr;
ObjetoVisual *objetoHabitacion[TOTAL_HABITACIONES] = {nullptr};
Enemigo *enemigoHabitacion[TOTAL_HABITACIONES] = {nullptr};
sf::Sprite *spriteEnemigoHabitacion[TOTAL_HABITACIONES] = {nullptr};

bool teclaAnterior[sf::Keyboard::KeyCount] = {false};
float tiempoSinDanio = 1.0f;
bool salidaDesbloqueada = false;
bool juegoTerminado = false;

BaseScene *crearEscena(int id);

bool teclaNueva(sf::Keyboard::Key tecla) {
    int indice = static_cast<int>(tecla);
    bool presionada = sf::Keyboard::isKeyPressed(tecla);
    bool nueva = presionada && !teclaAnterior[indice];
    teclaAnterior[indice] = presionada;
    return nueva;
}

void mostrarSalidas() {
    vector<Habitacion *> vecinos = laboratorio.getMapa().buscarVecinos(laboratorio.getHabActual()->getId());
    cout << "Puertas disponibles:";
    for (int i = 0; i < (int)vecinos.size(); i++) {
        cout << "  [" << vecinos[i]->getId() << "] " << vecinos[i]->getNombre();
    }
    cout << endl;
}

void mostrarControles() {
    cout << "\n=== CONTROLES ===" << endl;
    cout << "W A S D : mover al jugador" << endl;
    cout << "0 - 7   : ir a la habitacion con ese numero" << endl;
    cout << "E       : recoger objeto" << endl;
    cout << "F       : resolver el desafio de la habitacion" << endl;
    cout << "U       : usar botiquin" << endl;
    cout << "I       : inventario" << endl;
    cout << "H       : historial" << endl;
    cout << "M       : mapa" << endl << endl;
}

void cambiarHabitacion(int id) {
    if (laboratorio.moverJugador(id)) {
        Game::getInstance().switchScene(crearEscena(id));
        if (laboratorio.getHabActual()->EsSalida()) {
            juegoTerminado = true;
            cout << "Cierra la ventana para terminar." << endl;
            return;
        }
        mostrarSalidas();
    }
    else {
        if (!laboratorio.getMapa().buscarHabitacion(id)->EsSalida()) {
            cout << "No puedes ir a esa habitacion desde aqui." << endl;
        }
        mostrarSalidas();
    }
}

void recogerObjeto() {
    ObjetoVisual *objeto = objetoHabitacion[laboratorio.getHabActual()->getId()];
    if (objeto == nullptr || objeto->estaRecogido()) {
        cout << "No hay objetos en esta habitacion." << endl;
        return;
    }
    if (!jugador->intentarRecogerObjeto(*objeto)) {
        cout << "Acercate mas al objeto para recogerlo." << endl;
    }
}

bool responderDesafio(Mecanismo &mecanismo) {
    if (mecanismo.estaResuelto()) {
        cout << "Este desafio ya fue resuelto." << endl;
        return true;
    }
    jugador->activarMecanismo(mecanismo);
    mecanismo.mostrarInformacion();
    cout << "Escribe tu respuesta en la consola: ";
    string respuesta;
    getline(cin, respuesta);
    if (mecanismo.getTipo() == "Acertijo") {
        return jugador->resolverAcertijo(mecanismo, respuesta);
    }
    if (mecanismo.getTipo() == "Secuencia") {
        return jugador->resolverSecuencia(mecanismo, respuesta);
    }
    return jugador->resolverCodigo(mecanismo, respuesta);
}

void comprobarDesafios() {
    Grafo &mapa = laboratorio.getMapa();
    if (acertijo.estaResuelto()) {
        mapa.buscarHabitacion(2)->setDesafioCompletado(true);
    }
    if (secuencia.estaResuelto()) {
        mapa.buscarHabitacion(5)->setDesafioCompletado(true);
    }
    if (codigo.estaResuelto() && puertaSalida.estaResuelto()) {
        mapa.buscarHabitacion(6)->setDesafioCompletado(true);
    }
    if (!salidaDesbloqueada && mapa.buscarHabitacion(2)->getDesafioCompletado() &&
        mapa.buscarHabitacion(5)->getDesafioCompletado() && mapa.buscarHabitacion(6)->getDesafioCompletado()) {
        mapa.buscarHabitacion(7)->setDesafioCompletado(true);
        salidaDesbloqueada = true;
        cout << "La salida de emergencia esta desbloqueada." << endl;
    }
}

void resolverDesafio() {
    Habitacion *actual = laboratorio.getHabActual();
    if (!actual->getDesafio()) {
        cout << "No hay ningun desafio en esta habitacion." << endl;
        return;
    }
    switch (actual->getId()) {
        case 2:
            responderDesafio(acertijo);
            break;
        case 5:
            if (!jugador->tieneObjeto(ID_PILA)) {
                cout << "Necesitas una pila para restaurar la energia." << endl;
                break;
            }
            responderDesafio(secuencia);
            break;
        case 6:
            if (!responderDesafio(codigo)) {
                break;
            }
            if (!puertaSalida.estaResuelto()) {
                jugador->activarMecanismo(puertaSalida);
                jugador->usarObjetoEnMecanismo(ID_TARJETA, puertaSalida);
            }
            break;
    }
    comprobarDesafios();
}

void comprobarEnemigo(float elapsed) {
    int id = laboratorio.getHabActual()->getId();
    tiempoSinDanio += elapsed;
    if (enemigoHabitacion[id] == nullptr || tiempoSinDanio < 1.0f) {
        return;
    }
    sf::FloatRect zona = spriteEnemigoHabitacion[id]->getGlobalBounds();
    float distanciaX = jugador->getPosicionX() - (zona.position.x + zona.size.x / 2.0f);
    float distanciaY = jugador->getPosicionY() - (zona.position.y + zona.size.y / 2.0f);
    if (sqrt(distanciaX * distanciaX + distanciaY * distanciaY) <= enemigoHabitacion[id]->getRadio()) {
        jugador->recibirDanio(enemigoHabitacion[id]->getDamage());
        tiempoSinDanio = 0.0f;
        cout << "Un enemigo te ataco. Vida: " << jugador->getVida() << "/" << jugador->getVidaMaxima() << endl;
        if (!jugador->estaVivo()) {
            juegoTerminado = true;
            cout << "Has sido derrotado. Cierra la ventana para terminar." << endl;
        }
    }
}

class Controlador : public Entidad {
public:
    void actualizar(float elapsed) override {
        if (juegoTerminado) {
            return;
        }
        comprobarEnemigo(elapsed);
        if (juegoTerminado) {
            return;
        }
        for (int i = 0; i < TOTAL_HABITACIONES; i++) {
            sf::Keyboard::Key tecla = static_cast<sf::Keyboard::Key>(static_cast<int>(sf::Keyboard::Key::Num0) + i);
            if (teclaNueva(tecla)) {
                cambiarHabitacion(i);
                return;
            }
        }
        if (teclaNueva(sf::Keyboard::Key::E)) {
            recogerObjeto();
        }
        if (teclaNueva(sf::Keyboard::Key::F)) {
            resolverDesafio();
        }
        if (teclaNueva(sf::Keyboard::Key::U)) {
            jugador->usarObjeto(ID_BOTIQUIN);
        }
        if (teclaNueva(sf::Keyboard::Key::I)) {
            jugador->mostrarInventario();
        }
        if (teclaNueva(sf::Keyboard::Key::H)) {
            jugador->mostrarHistorial();
        }
        if (teclaNueva(sf::Keyboard::Key::M)) {
            laboratorio.mostrarMapa();
        }
    }

    void dibujar(sf::RenderWindow &w) override {
    }
};

Controlador controlador;

template <class Escena>
BaseScene *prepararEscena(Escena *escena, int id) {
    if (objetoHabitacion[id] != nullptr) {
        escena->add(objetoHabitacion[id]);
    }
    if (enemigoHabitacion[id] != nullptr) {
        escena->add(enemigoHabitacion[id]);
    }
    escena->add(jugador);
    escena->add(&controlador);
    return escena;
}

BaseScene *crearEscena(int id) {
    switch (id) {
        case 0: return prepararEscena(new Reception(), id);
        case 1: return prepararEscena(new Almacen(), id);
        case 2: return prepararEscena(new Lab(), id);
        case 3: return prepararEscena(new Enfermeria(), id);
        case 4: return prepararEscena(new Security(), id);
        case 5: return prepararEscena(new Servidores(), id);
        case 6: return prepararEscena(new Central(), id);
        case 7: return prepararEscena(new Exit(), id);
    }
    return nullptr;
}

void colocarObjeto(ObjetoVisual &objeto, string ruta, int habitacion) {
    objeto.cargarImagen(ruta);
    objeto.ajustarTamano(60, 60);
    objeto.setPosicion(700, 450);
    objetoHabitacion[habitacion] = &objeto;
}

int main() {
    Jugador personaje;
    jugador = &personaje;
    jugador->cargarImagenes("assets/images/jugador_frente.png", "assets/images/jugador_atras.png",
                            "assets/images/jugador_izquierda.png", "assets/images/jugador_derecha.png");
    jugador->ajustarTamano(80, 120);

    ObjetoVisual botiquin(Objeto(ID_BOTIQUIN, "Botiquin", "Recupera 30 puntos de vida.", "Salud"));
    ObjetoVisual tarjeta(Objeto(ID_TARJETA, "Tarjeta de acceso", "Tarjeta del jefe de seguridad. Al reverso tiene escrito: 2718", "Acceso"));
    ObjetoVisual herramienta(Objeto(3, "Herramienta", "Llave inglesa encontrada en el almacen.", "Herramienta"));
    ObjetoVisual pila(Objeto(ID_PILA, "Pila", "Bateria para restaurar la energia de los servidores.", "Herramienta"));
    colocarObjeto(herramienta, "assets/images/herramienta.png", 1);
    colocarObjeto(pila, "assets/images/pila.png", 2);
    colocarObjeto(botiquin, "assets/images/botiquin.png", 3);
    colocarObjeto(tarjeta, "assets/images/tarjetaAcceso.png", 4);

    secuencia.establecerSecuencia("3142");
    codigo.establecerCodigo("2718");
    puertaSalida.establecerObjetoNecesario(ID_TARJETA);

    Robot robotLaboratorio(50, 10, 0, 0, 50);
    Torreta torretaSeguridad(80, 15, 0, 0, 60);
    Robot robotServidores(50, 10, 0, 0, 50);
    Torreta torretaControl(80, 15, 0, 0, 60);
    robotLaboratorio.getSprite().setScale({0.2f, 0.2f});
    torretaSeguridad.getSprite().setScale({0.2f, 0.2f});
    robotServidores.getSprite().setScale({0.2f, 0.2f});
    torretaControl.getSprite().setScale({0.2f, 0.2f});
    enemigoHabitacion[2] = &robotLaboratorio;
    enemigoHabitacion[4] = &torretaSeguridad;
    enemigoHabitacion[5] = &robotServidores;
    enemigoHabitacion[6] = &torretaControl;
    spriteEnemigoHabitacion[2] = &robotLaboratorio.getSprite();
    spriteEnemigoHabitacion[4] = &torretaSeguridad.getSprite();
    spriteEnemigoHabitacion[5] = &robotServidores.getSprite();
    spriteEnemigoHabitacion[6] = &torretaControl.getSprite();

    mostrarControles();
    laboratorio.getHabActual()->mostrarInformacion();
    mostrarSalidas();

    Game::create(sf::VideoMode({900, 650}), crearEscena(0), "Escape del laboratorio").run();

    return 0;
}
