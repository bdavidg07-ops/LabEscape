#ifndef JUGADOR_H
#define JUGADOR_H
#include "Entidad.h"
#include "Inventario.h"
#include "Historial.h"
#include "Mecanismo.h"
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <string>
class ObjetoVisual;
using namespace std;
class Jugador : public Entidad {
private:
    int vida;
    int vidaMaxima;
    float posicionX;
    float posicionY;
    float anchoVentana;
    float altoVentana;

    // IMAGENES DEL JUGADOR
    sf::Texture texturaFrente;
    sf::Texture texturaAtras;
    sf::Texture texturaIzquierda;
    sf::Texture texturaDerecha;
    sf::Sprite sprite;

    Inventario inventario;
    Historial historial;

public:
    // CONSTRUCTOR
    Jugador();

    // GET
    int getVida();
    int getVidaMaxima();
    float getPosicionX();
    float getPosicionY();

    // SET
    void setPosicion(float x, float y);

        // METODOS
    void recibirDanio(int cantidad);
    void curar(int cantidad);
    bool estaVivo();

    // INVENTARIO
    void recogerObjeto(Objeto objeto);
    void usarObjeto(int id);
    void mostrarInventario();
    bool tieneObjeto(int id);

    // MOVIMIENTO Y OBJETOS
    void limitarMovimiento();
    bool intentarRecogerObjeto(Objeto &objeto);
    bool intentarRecogerObjeto(ObjetoVisual &objetoVisual);
    void cambiarDireccion(int direccion);

    // HISTORIAL
    void registrarEvento(string evento);
    void mostrarHistorial();

    // MECANISMOS
    void activarMecanismo(Mecanismo &mecanismo);
    bool resolverMecanismo(Mecanismo &mecanismo);
    bool resolverAcertijo(Mecanismo &mecanismo, string respuesta);
    bool resolverCodigo(Mecanismo &mecanismo, string codigo);
    bool resolverSecuencia(Mecanismo &mecanismo, string secuencia);
    bool usarObjetoEnMecanismo(int idObjeto, Mecanismo &mecanismo);

    // IMAGENES
    bool cargarImagenes(string rutaFrente, string rutaAtras,
                        string rutaIzquierda, string rutaDerecha);
    void ajustarTamano(float ancho, float alto);

    // METODOS HEREDADOS
    void actualizar(float elapsed) override;
    void dibujar(sf::RenderWindow &w) override;
};

#endif
