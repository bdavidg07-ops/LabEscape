#pragma once
#include<enemigo.h>
class Robot: public Enemigo{
private:
    int battery,speed;
public:
    Robot(int=1, int=1, int=0, int=0, int=0, int=50);
    void setBattery(int);
    int getBattery();
    void setSpeed(int);
    int getSpeed();

};