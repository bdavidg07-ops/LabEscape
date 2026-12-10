#ifndef laboratorio_h
#define laboratorio_h

#include "grafo.h"

class Laboratorio{
    //Atributos
    private:
        Grafo mapa;
        Habitacion* habitacionActual;
    //Metodos
    public:
        //Constructor
        Laboratorio();
        Laboratorio(const Laboratorio &);
        //
        void crearMapa();
        void mostrarMapa();
        bool moverJugador(int); // id habitacion 
        Habitacion* getHabActual();
        Grafo& getMapa();
};

#endif