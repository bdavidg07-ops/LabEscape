
#pragma once

class Enemigo{
protected:
    int healty, damage, x, y, z, radio;
public:
    Enemigo(int=1, int=1, int=0, int=0, int=0, int=0);
    void setHealty(int);
    void setDamage(int);
    void setCoordenadas(int, int, int);
    void setRadio(int);
    int getHealty();
    int getDamage();
    int getX();
    int getY();
    int getZ();
    int getRadio();
    int recibirDaño();
};