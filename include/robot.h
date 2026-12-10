#pragma once
#ifndef ROBOT_H
#define ROBOT_H
#include"enemigo.h"
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

class Robot: public Enemigo{
private:
    int battery,speed;
    sf::Texture texRobot;
    sf::Sprite spRobot;
    sf::Vector2f velRobot;
public:
    Robot(int=1, int=1, int=0, int=0, int=0, int=50,int=4);
    void setBattery(int);
    int getBattery();
    void setSpeed(int);
    int getSpeed();
    void actualizar(float) override;
    void dibujar(sf::RenderWindow &w) override;
    sf::Sprite &getSprite();
};
#endif