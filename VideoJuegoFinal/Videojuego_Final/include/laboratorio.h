#ifndef laboratorio_h
#define laboratorio_h

#include "grafo.h"

class Laboratorio{
    //Atributos
    private:
        Grafo mapa;
        Habitacion* habitacionActual;
        Habitacion R;
        Habitacion A;
        Habitacion L;
        Habitacion E;
        Habitacion Seg;
        Habitacion Serv;
        Habitacion C;
        Habitacion Ex;
        Puerta P1;
        Puerta P2;
        Puerta P3;
        Puerta P4;
        Puerta P5;
        Puerta P6;
        Puerta P7;
        Puerta P8;
        // Metodos
    public:
        //Constructor
        Laboratorio();
        //
        void crearMapa();
        void mostrarMapa();
        bool moverJugador(int); // id habitacion 
        Habitacion* getHabActual();
        Grafo& getMapa();
};

#endif