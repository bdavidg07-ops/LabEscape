#include "robot.h"

Robot::Robot(int healty, int damage, int x, int y, int radio, int battery, int speed):Enemigo(healty,damage,x,y,radio), spRobot(texRobot){
    this->battery=battery;
    this->speed=speed;
    if(!texRobot.loadFromFile("assets/images/Robot.png"))
    return;
	spRobot.setTexture(texRobot);
	srand(time(0));
	spRobot.setPosition({rand()%608, rand()%200});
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

void Robot::dibujar(sf::RenderWindow &w){
	w.draw(spRobot);
}

sf::Sprite &Robot::getSprite(){
	return spRobot;
}