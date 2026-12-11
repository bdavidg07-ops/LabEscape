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

    // RESPUESTA DEL ACERTIJO
    string solucion;

public:
    // CONSTRUCTORES
    Mecanismo();
    Mecanismo(int id, string nombre, string descripcion, string tipo);
    Mecanismo(int id, string nombre, string descripcion,
              string tipo, string solucion);

    // GET
    int getId();
    string getNombre();
    string getDescripcion();
    string getTipo();
    string getSolucion();

    bool estaActivo();
    bool estaResuelto();

    // SET
    void setNombre(string nombre);
    void setDescripcion(string descripcion);
    void setTipo(string tipo);
    void setSolucion(string solucion);

    // METODOS
    void activar();
    bool resolver();
    bool resolver(string respuesta);
    void reiniciar();
    void mostrarInformacion();
};

#endif