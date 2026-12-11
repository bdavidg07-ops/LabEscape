#include "../include/Objeto.h"
#include <iostream>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
using namespace std;

// CONSTRUCTORES
Objeto::Objeto() {
    this->id = 0;
    this->nombre = "";
    this->descripcion = "";
    this->tipo = "";
    posicionX = 0;
    posicionY = 0;
}

Objeto::Objeto(int id, string nombre, string descripcion, string tipo) {
    this->id = id;
    this->nombre = nombre;
    this->descripcion = descripcion;
    this->tipo = tipo;
    posicionX = 0;
    posicionY = 0;
}

// GET
int Objeto::getId() {
    return id;
}

string Objeto::getNombre() {
    return nombre;
}

string Objeto::getDescripcion() {
    return descripcion;
}

string Objeto::getTipo() {
    return tipo;
}

float Objeto::getPosicionX() {
    return posicionX;
}

float Objeto::getPosicionY() {
    return posicionY;
}

// SET
void Objeto::setId(int id) {
    this->id = id;
}

void Objeto::setNombre(string nombre) {
    this->nombre = nombre;
}

void Objeto::setDescripcion(string descripcion) {
    this->descripcion = descripcion;
}

void Objeto::setTipo(string tipo) {
    this->tipo = tipo;
}

void Objeto::setPosicion(float x, float y) {
    posicionX = x;
    posicionY = y;
}

// METODOS
void Objeto::mostrarInformacion() {
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << endl;
    cout << "Descripcion: " << descripcion << endl;
    cout << "Tipo: " << tipo << endl;
}

// SOBRECARGA DE OPERADOR
bool Objeto::operator==(const Objeto &otro) {
    return this->id == otro.id;
}
