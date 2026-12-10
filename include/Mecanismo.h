#ifndef MECANISMO_H
#define MECANISMO_H

#include <string>
using namespace std;

class Mecanismo {
private:
    int id;
    string nombre;
    string descripcion;
    string tipo;

    bool activo;
    bool resuelto;

public:
    // CONSTRUCTORES
    Mecanismo();
    Mecanismo(int id, string nombre, string descripcion, string tipo);

    // GET
    int getId();
    string getNombre();
    string getDescripcion();
    string getTipo();
    bool estaActivo();
    bool estaResuelto();

    // SET
    void setNombre(string nombre);
    void setDescripcion(string descripcion);
    void setTipo(string tipo);

    // METODOS
    void activar();
    bool resolver();
    void reiniciar();
    void mostrarInformacion();
};

#endif