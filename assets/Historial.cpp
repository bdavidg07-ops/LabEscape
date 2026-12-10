
#include "../include/Historial.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Historial::Historial() {
    // El historial comienza vacio.
}

// METODOS

// Registrar un nuevo evento
void Historial::registrarEvento(string evento) {
    eventos.push(evento);
}

// Obtener el evento mas reciente
string Historial::obtenerUltimoEvento() {
    if (!eventos.empty()) {
        return eventos.top();
    }

    return "No hay eventos registrados.";
}

// Eliminar el evento mas reciente
bool Historial::eliminarUltimoEvento() {
    if (!eventos.empty()) {
        eventos.pop();
        return true;
    }

    return false;
}

// Comprobar si el historial esta vacio
bool Historial::estaVacio() {
    return eventos.empty();
}

// Mostrar todos los eventos
void Historial::mostrarHistorial() {
    if (eventos.empty()) {
        cout << "El historial esta vacio." << endl;
        return;
    }

    stack<string> copia = eventos;

    cout << "\n=== HISTORIAL DEL JUEGO ===" << endl;

    while (!copia.empty()) {
        cout << "- " << copia.top() << endl;
        copia.pop();
    }
}
