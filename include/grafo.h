#ifndef grafo_h
#define grafo_h

#include "puerta.h"
#include <vector>
#include <queue>
#include <stack>

class Grafo{
    //Atributos
    private:
        vector<Habitacion *> habitaciones;
        vector<Puerta *> puertas;
    
        //Metodos    
    public:
        //Constructor
        Grafo();
        Grafo(const Grafo&);
        //Setters
        void agregarHabitacion(Habitacion*);
        void agregarPuerta(Puerta*);
        Habitacion* buscarHabitacion(int); //id habitacion
        vector<Habitacion *> buscarVecinos(int);
        void DFS(int);
        void BFS(int);
        void reiniciarEstados();
};

#endif