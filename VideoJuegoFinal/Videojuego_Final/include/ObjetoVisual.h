#ifndef OBJETOVISUAL_H
#define OBJETOVISUAL_H

#include "Entidad.h"
#include "Objeto.h"
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <string>

using namespace std;

class ObjetoVisual : public Entidad {
private:
    // INFORMACION DEL OBJETO
    Objeto objeto;

    // IMAGEN
    sf::Texture textura;
    sf::Sprite sprite;

    // POSICION
    float posicionX;
    float posicionY;

    // ESTADO DEL OBJETO
    bool recogido;

public:
    // CONSTRUCTOR
    ObjetoVisual(Objeto objeto);

    // GET
    Objeto& getObjeto();

    // SET
    void setPosicion(float x, float y);

    // METODOS
    bool cargarImagen(string ruta);
    void ajustarTamano(float ancho, float alto);

    bool estaRecogido();
    void recoger();

    // METODOS HEREDADOS
    void actualizar(float elapsed) override;
    void dibujar(sf::RenderWindow &w) override;
};

#endif