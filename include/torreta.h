#ifndef TORRETA_H
#define TORRETA_H
#include "enemigo.h"
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

class Torreta : public Enemigo{
private:
    sf::Texture texTorreta;
    sf::Sprite spTorreta;
    sf::Vector2f velTorreta;
    int lack;
public: 
    Torreta(int=1, int=1, int=0, int=0, int=0, int=2);
    void setLack(int);
    int getLack();
    void actualizar(float) override;
    void dibujar(sf::RenderWindow &w) override;
    sf::Sprite &getSprite();
};
#endif