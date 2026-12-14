#include "habitacion.h"
#include <iostream>
#include<string>

using namespace std;

Habitacion::Habitacion(int id,string nombre,string descripcion,bool spawn,bool salida,bool desafio,bool desafiocompletado,bool visitada):id(id), nombre(nombre),descripcion(descripcion),
                                                spawn(spawn),salida(salida),desafio(desafio),desafiocompletado(desafiocompletado), visitada(visitada){}

Habitacion::Habitacion(const Habitacion &otro) : id(otro.id), nombre(otro.nombre), descripcion(otro.descripcion),
                                                 spawn(otro.spawn), salida(otro.salida), desafio(otro.desafio), desafiocompletado(otro.desafiocompletado), visitada(otro.visitada) {}

// Getters
int Habitacion::getId(){
    return id;
}
string Habitacion::getNombre(){ 
    return nombre;
}
string Habitacion::getDescripcion(){
    return descripcion;
} 
bool Habitacion::EsSpawn() {// saber si es spawn 
    return spawn;
}
bool Habitacion::EsSalida(){
    return salida;
}                                        // saber si es salida
bool Habitacion::getDesafio(){
    return desafio;
}                                      // ¿Tiene desafio?
bool Habitacion::getDesafioCompletado(){
    return desafiocompletado;
}                            // ¿Desafio completado?
bool Habitacion::getVisitada(){
    return visitada;
}                                     // ¿Visitada?
void Habitacion::setId(int id){
    this->id = (id < 0 ? 0:id);
} 
void Habitacion::setNombre(string nombre){
    this->nombre = nombre;
} 
void Habitacion::setDescripcion(string descripcion){
    this->descripcion = descripcion;
} 
void Habitacion::setSpawn(bool spawn){
    this->spawn = spawn;
} 
void Habitacion::setSalida(bool salida){
    this->salida = salida;
} 
void Habitacion::setDesafio(bool desafio){
    this -> desafio = desafio;
} 
void Habitacion::setDesafioCompletado(bool desafiocompletado){
    this -> desafiocompletado = desafiocompletado;
} 
void Habitacion::setVisitada(bool visitada){
    this->visitada = visitada;
} 
void Habitacion::mostrarInformacion(){
    cout<<"Habitacion: "<<nombre<<endl<<"Descripcion: "<<descripcion<<endl;
    /*if(visitada){
        cout<<"Visitada."<<endl;
    }
    else{
        cout<<"No visitada."<<endl;
    }*/
}
