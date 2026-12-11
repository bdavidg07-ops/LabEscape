#include <iostream>
#include <cstdlib>
#include "torreta.h"

Torreta::Torreta(int healty, int damage, int x, int y, int radio, int lack):Enemigo(healty,damage,x,y,radio),spTorreta(texTorreta){
    this->lack=lack;
    if(!texTorreta.loadFromFile("assets/images/Torreta.png"))
    return;
	spTorreta.setTexture(texTorreta);
	srand(time(0));
	spTorreta.setPosition({rand()%608, rand()%200});
}

void Torreta::setLack(int lack){
    this->lack=lack;
}

int Torreta::getLack(){
    return lack;
}

void Torreta::dibujar(sf::RenderWindow &w){
	w.draw(spTorreta);
}

sf::Sprite &Torreta::getSprite(){
	return spTorreta;
}

