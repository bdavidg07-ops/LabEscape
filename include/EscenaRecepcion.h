#ifndef ER_H
#define ER_H

#include "EscenaBase.h"
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>

class Reception : public BaseScene {
private:
    sf::Texture txFondo;
    sf::Sprite spFondo;

public:
    // CONSTRUCTOR
    Reception();

    // ACTUALIZAR ESCENA
    void actualizar(float elapsed) override;

    // DIBUJAR ESCENA
    void dibujar(sf::RenderWindow &w) override;
};

#endif
