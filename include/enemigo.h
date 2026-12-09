#ifndef ENEMIGO_H
#define ENEMIGO_H
#pragma once
#include "Entidad.h"

class Enemigo: public Entidad{
protected:
    int healty, damage, x, y, radio;
public:
    Enemigo(int=1, int=1, int=0, int=0, int=0);
    void setHealty(int);
    void setDamage(int);
    void setCoordenadas(int, int);
    void setRadio(int);
    int getHealty();
    int getDamage();
    int getX();
    int getY();
    int getRadio();
    int recibirDaño();
};
#endif