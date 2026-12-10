
#ifndef JUGADOR_H
#define JUGADOR_H

#include "Entidad.h"
#include "Inventario.h"

class Jugador : public Entidad {
private:
    int vida;
    int vidaMaxima;
    float posicionX;
    float posicionY;

    Inventario inventario;

public:
    // CONSTRUCTOR
    Jugador();

    // GET
    int getVida();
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

    // METODOS HEREDADOS
    void actualizar(float elapsed) override;
    void dibujar(sf::RenderWindow &w) override;
};

#endif
