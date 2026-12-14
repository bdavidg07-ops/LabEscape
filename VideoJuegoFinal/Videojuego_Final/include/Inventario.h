
#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "Objeto.h"
#include <unordered_map>
#include <string>

using namespace std;

class Inventario {
private:
    unordered_map<int, Objeto> objetos;

public:
    // CONSTRUCTOR
    Inventario();

    // METODOS
    bool agregarObjeto(Objeto objeto);
    bool agregarObjeto(int id, string nombre, string descripcion, string tipo);

    bool buscarObjeto(int id);
    Objeto* obtenerObjeto(int id);
    bool eliminarObjeto(int id);

    void mostrarInventario();
};

#endif
