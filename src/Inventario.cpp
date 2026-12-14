
#include "../include/Inventario.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Inventario::Inventario() {
    // El inventario comienza vacio.
}

// METODOS

// Agregar un objeto completo
bool Inventario::agregarObjeto(Objeto objeto) {

    int id = objeto.getId();

    // Comprobar que no exista el identificador
    if (objetos.find(id) != objetos.end()) {
        return false;
    }

    objetos.insert({id, objeto});

    return true;
}

// Sobrecarga: agregar mediante sus datos
bool Inventario::agregarObjeto(int id, string nombre,
                               string descripcion, string tipo) {

    Objeto nuevo(id, nombre, descripcion, tipo);

    return agregarObjeto(nuevo);
}

// Buscar un objeto
bool Inventario::buscarObjeto(int id) {

    return objetos.find(id) != objetos.end();
}

// Obtener un objeto
Objeto* Inventario::obtenerObjeto(int id) {

    auto it = objetos.find(id);

    if (it != objetos.end()) {
        return &(it->second);
    }

    return nullptr;
}

// Eliminar un objeto
bool Inventario::eliminarObjeto(int id) {

    auto it = objetos.find(id);

    if (it != objetos.end()) {
        objetos.erase(it);
        return true;
    }

    return false;
}

// Mostrar inventario
void Inventario::mostrarInventario() {

    if (objetos.empty()) {
        cout << "El inventario esta vacio." << endl;
        return;
    }

    cout << "\n=== INVENTARIO ===" << endl;

    for (auto it = objetos.begin(); it != objetos.end(); it++) {
        cout << "\n";
        it->second.mostrarInformacion();
    }
}
