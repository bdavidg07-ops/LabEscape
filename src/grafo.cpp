#include "grafo.h"

/*//Atributos
    private:
        vector<Habitacion*> habitaciones;
        vector<Puerta*> puertas;

        //Metodos
    public:
        //Constructor
        Grafo();
        Grafo(const Grafo&);
        //Setters
        void agregarHabitacion(Habitacion&);
        void agregarPuerta(Puerta&);
        Habitacion* buscarHabitacion(int); //id habitacion
        void DFS(int);
        void BFS(int);
};*/

Grafo::Grafo(){
    habitaciones.reserve(8);
}
Grafo::Grafo(const Grafo & otro): habitaciones(otro.habitaciones),puertas(otro.puertas){}

void Grafo::agregarHabitacion(Habitacion * habitacion){
    habitaciones.push_back(habitacion);
}

void Grafo::agregarPuerta(Puerta * puerta){
    if(habitaciones.size()>=8){
        puertas.push_back(puerta);
    }
}

Habitacion * Grafo::buscarHabitacion(int id){
    
    for (int i= 0; i < habitaciones.size(); i++)
    {
        if(habitaciones[i]->getId() == id){
            
            return habitaciones[i];
        }
    }
    return nullptr;

} // id habitacion