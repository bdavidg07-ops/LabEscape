
#ifndef HISTORIAL_H
#define HISTORIAL_H

#include <stack>
#include <string>

using namespace std;

class Historial {
private:
    stack<string> eventos;

public:
    // CONSTRUCTOR
    Historial();

    // METODOS
    void registrarEvento(string evento);
    string obtenerUltimoEvento();
    bool eliminarUltimoEvento();
    bool estaVacio();
    void mostrarHistorial();
};

#endif
