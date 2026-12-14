#ifndef puerta_h
#define puerta_h
#include "habitacion.h"
#include <string> 

class Puerta{
    //atributos
    private:
        int id;
        string nombre;
        bool estado, requieretarjeta; // TRUE PARA ABIERTA FALSE PARA CERRADA
        Habitacion * A;
        Habitacion * B;
    //Metodos
    public:
        //Constructores
        Puerta(int,string,bool,bool,Habitacion *,Habitacion *);
        Puerta(const Puerta &);
        //Getters
        int getId();
        string getNombre();
        bool getEstado(); //false para cerrada, true para abierta
        bool getRequiere();
        Habitacion* getHabA();
        Habitacion* getHabB();
        //Setters
        void setId(int);
        void setNombre(string);
        void setEstado(bool);
        void setRequiere(bool);
        void setHabA(Habitacion *);
        void setHabB(Habitacion *);
        //
        void mostrarInformacion();
};

#endif