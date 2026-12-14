#include "../include/Mecanismo.h"
#include <iostream>

using namespace std;

// CONSTRUCTORES
Mecanismo::Mecanismo() {
    id = 0;
    nombre = "";
    descripcion = "";
    tipo = "";
    activo = false;
    resuelto = false;
    solucion = "";
    codigoSeguridad = "";
    secuenciaCorrecta = "";
    idObjetoNecesario = 0;
}

Mecanismo::Mecanismo(int id, string nombre,
                     string descripcion, string tipo) {
    this->id = id;
    this->nombre = nombre;
    this->descripcion = descripcion;
    this->tipo = tipo;
    activo = false;
    resuelto = false;
    solucion = "";
    codigoSeguridad = "";
    secuenciaCorrecta = "";
    idObjetoNecesario = 0;
}

Mecanismo::Mecanismo(int id, string nombre,
                     string descripcion, string tipo,
                     string solucion) {

    this->id = id;
    this->nombre = nombre;
    this->descripcion = descripcion;
    this->tipo = tipo;
    this->solucion = solucion;

    activo = false;
    resuelto = false;
    codigoSeguridad = "";
    secuenciaCorrecta = "";
    idObjetoNecesario = 0;
}

// GET
int Mecanismo::getId() { 
    return id; 
}

string Mecanismo::getNombre() { 
    return nombre; 
}

string Mecanismo::getDescripcion() { 
    return descripcion; }

string Mecanismo::getTipo() { 
    return tipo; 
}

bool Mecanismo::estaActivo() { 
    return activo; 
}

bool Mecanismo::estaResuelto() { 
    return resuelto; 
}

string Mecanismo::getSolucion() {
    return solucion;
}

// SET
void Mecanismo::setNombre(string nombre) {
    this->nombre = nombre;
}

void Mecanismo::setDescripcion(string descripcion) {
    this->descripcion = descripcion;
}

void Mecanismo::setTipo(string tipo) {
    this->tipo = tipo;
}

void Mecanismo::setSolucion(string solucion) {
    this->solucion = solucion;
}
// METODOS

void Mecanismo::activar() {
    if (!resuelto) {
        activo = true;
    }
}

bool Mecanismo::resolver(int idObjeto) {

    if (tipo != "Acceso") {
        return false;
    }

    if (!activo || resuelto) {
        return false;
    }

    // Comprobar que tenga un objeto configurado
    if (idObjetoNecesario == 0) {
        return false;
    }

    // Comprobar que sea el objeto correcto
    if (idObjeto != idObjetoNecesario) {
        return false;
    }

    resuelto = true;
    activo = false;

    return true;
}

void Mecanismo::reiniciar() {
    activo = false;
    resuelto = false;
}
void Mecanismo::mostrarInformacion() {
    cout << "\n=== MECANISMO ===" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << endl;
    cout << "Descripcion: " << descripcion << endl;
    cout << "Tipo: " << tipo << endl;
    cout << "Activo: " << (activo ? "Si" : "No") << endl;
    cout << "Resuelto: " << (resuelto ? "Si" : "No") << endl;
}

bool Mecanismo::resolver(string respuesta) {

    if (tipo != "Acertijo") {
        return false;
    }

    if (!activo || resuelto || solucion.empty()) {
        return false;
    }

    if (respuesta == solucion) {
        resuelto = true;
        activo = false;
        return true;
    }

    return false;
}

// DESAFIO DE CODIGO
void Mecanismo::establecerCodigo(string codigo) {
    if (!codigo.empty()) {
        codigoSeguridad = codigo;
    }
}

bool Mecanismo::comprobarCodigo(string codigo) {
    if (codigoSeguridad.empty()) {
        return false;
    }

    if (tipo != "Codigo") {
        return false;
    }

    if (!activo || resuelto) {
        return false;
    }

    if (codigo == codigoSeguridad) {
        resuelto = true;
        activo = false;
        return true;
    }

    return false;
}

// DESAFIO DE SECUENCIA ELECTRICA

void Mecanismo::establecerSecuencia(string secuencia) {
    secuenciaCorrecta = secuencia;
}

bool Mecanismo::comprobarSecuencia(string secuencia) {

    if (tipo != "Secuencia") {
        return false;
    }

    if (!activo || resuelto || secuenciaCorrecta.empty()) {
        return false;
    }

    if (secuencia == secuenciaCorrecta) {
        resuelto = true;
        activo = false;
        return true;
    }

    return false;
}

void Mecanismo::establecerObjetoNecesario(int id) {
    if (id > 0) {
        idObjetoNecesario = id;
    }
}

bool Mecanismo::comprobarObjetoNecesario(int id) {

    if (idObjetoNecesario == 0) {
        return true;
    }

    return idObjetoNecesario == id;
}