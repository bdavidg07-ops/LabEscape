#include "graphicInterface.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include<iostream>

Game *Game::instance = nullptr;
Game::Game(){}

Game &Game::create(const sf::VideoMode &videoMode, BaseScene *scene, const std::string &name){
	if(instance){
		std::cerr<<"ERROR: can't call create(), game already running."<<std::endl;
	}else{
		Game & g = getInstance();
		g.window.create(videoMode, name, sf::Style::Close);
		g.nextScene = nullptr;
		g.currentScene = scene;
		g.window.setFramerateLimit(60);
		g.clock.restart();
	}
	return getInstance();
}


Game &Game::getInstance(){
	if(!instance){
		instance = new Game();
	}
	return *instance;
}

void Game::run(){
	while(window.isOpen() && currentScene != nullptr) {
		while(const std::optional e = window.pollEvent()){
			if(e->is<sf::Event::Closed>()){
				window.close();
			}else{
				currentScene->process_event(*e);
			}
		}
		actualizar();
		dibujar();
		if(nextScene != nullptr){
			delete currentScene;
			currentScene = nextScene;
			nextScene = nullptr;
		}
	}
}




void Game::actualizar(){
	currentScene->actualizar(clock.getElapsedTime().asSeconds());
	clock.restart();
}


void Game::dibujar(){
	window.clear(sf::Color(0,0,0,255));
	currentScene->dibujar(window);
	window.display();
}

void Game::switchScene(BaseScene *scene){
	nextScene = scene;
}