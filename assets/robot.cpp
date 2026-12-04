#include<robot.h>

Robot::Robot(int healty, int damage, int x, int y, int radio, int battery):Enemigo(healty,damage,x,y,radio){
    this->battery=battery;
}

void Robot::setBattery(int battery){
    this->battery=battery;
}

int Robot::getBattery(){
    return battery;
}

void Robot::setSpeed(int speed){
    this->speed=speed;
}

int Robot::getSpeed(){
    return speed;
}