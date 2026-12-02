#include <iostream>
#include<enemigo.h>

Enemigo::Enemigo(int healty, int damage, int x, int y, int z, int radio){
    this->damage=damage;
    this->healty=healty;
    this->radio=radio;
    this->x=x;
    this->y=y;
    this->z=z;
}

void Enemigo::setDamage(int damage){
    this->damage=damage;
}

void Enemigo::setHealty(int healty){
    this->healty=healty;
}

void Enemigo::setRadio(int radio){
    this->radio=radio;
}

void Enemigo::setCoordenadas(int x, int y, int z){
    this->x=x;
    this->y=y;
    this->z=z;
}

int Enemigo::getDamage(){
    return damage;
}

int Enemigo::getHealty(){
    return healty;
}

int Enemigo::getRadio(){
    return radio;
}

int Enemigo::getX(){
    return x;
}

int Enemigo::getY(){
    return y;
}

int Enemigo::getZ(){
    return z;
}