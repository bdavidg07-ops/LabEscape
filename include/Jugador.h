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

    // IMAGEN DEL JUGADOR
    sf::Texture textura;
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

    void recogerObjeto(Objeto objeto);
    void usarObjeto(int id);
    void limitarMovimiento();
    bool intentarRecogerObjeto(Objeto &objeto);
    bool intentarRecogerObjeto(ObjetoVisual &objetoVisual);
    void registrarEvento(string evento);
    void mostrarHistorial();
    void activarMecanismo(Mecanismo &mecanismo);
    bool resolverMecanismo(Mecanismo &mecanismo);
    bool resolverAcertijo(Mecanismo &mecanismo, string respuesta);
    bool cargarImagen(string ruta);
    void ajustarTamano(float ancho, float alto);
    void mostrarInventario();
    bool tieneObjeto(int id);

    // METODOS HEREDADOS
    void actualizar(float elapsed) override;
    void dibujar(sf::RenderWindow &w) override;
};

#endif
