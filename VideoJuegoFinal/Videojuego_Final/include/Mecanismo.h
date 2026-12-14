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

    // DESAFIO DE CODIGO
    string codigoSeguridad;

    // DESAFIO DE SECUENCIA ELECTRICA
    string secuenciaCorrecta;

    // OBJETO NECESARIO PARA ACTIVAR EL MECANISMO
    int idObjetoNecesario;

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
    bool resolver(int idObjeto);
    bool resolver(string respuesta);
    void reiniciar();
    void mostrarInformacion();

    // DESAFIOS
   void establecerCodigo(string codigo);
   bool comprobarCodigo(string codigo);

   // DESAFIO DE SECUENCIA
   void establecerSecuencia(string secuencia);
   bool comprobarSecuencia(string secuencia);

   void establecerObjetoNecesario(int id);
   bool comprobarObjetoNecesario(int id);
};

#endif