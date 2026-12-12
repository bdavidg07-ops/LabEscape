#ifndef OBJETO_H
#define OBJETO_H

#include <string>
using namespace std;

class Objeto {
private:
    int id;
    string nombre;
    string descripcion;
    string tipo;

    // POSICION EN EL ESCENARIO
    float posicionX;
    float posicionY;

public:
    // CONSTRUCTORES
    Objeto();
    Objeto(int id, string nombre, string descripcion, string tipo);

    // GET
    int getId();
    string getNombre();
    string getDescripcion();
    string getTipo();
    float getPosicionX();
    float getPosicionY();

    // SET
    void setId(int id);
    void setNombre(string nombre);
    void setDescripcion(string descripcion);
    void setTipo(string tipo);
    void setPosicion(float x, float y);

    // METODOS
    void mostrarInformacion();

    // SOBRECARGA DE OPERADOR
    bool operator==(const Objeto &otro);
};

#endif
