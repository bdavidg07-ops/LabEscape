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
    //if(habitaciones.size()>=8){
        puertas.push_back(puerta);
    //}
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

vector<Habitacion*>Grafo::buscarVecinos(int inicial){
    vector<Habitacion*> vecinos;
    Habitacion* p = buscarHabitacion(inicial);
    if(p != nullptr){
        for (int i = 0; i < puertas.size(); i++)
        {
            if (puertas[i]->getHabA() == p)
            {
                vecinos.push_back(puertas[i]->getHabB());
            }
            else if (puertas[i]->getHabB() == p)
            {
                vecinos.push_back(puertas[i]->getHabA());
            }
        }
        return vecinos;
    }
    return vecinos;
}

void Grafo::DFS(int id){
    Habitacion* p = buscarHabitacion(id);
    if(p == nullptr || p->getVisitada()){
        return;
    }
    p->setVisitada(true);
    cout<<p->getNombre()<<" <-------> ";
    vector<Habitacion *> vecinos = buscarVecinos(id);
    for(int i = 0; i< vecinos.size(); i++){
        if(!vecinos[i]->getVisitada()){
            DFS(vecinos[i]->getId());
        }
    }
}

void Grafo::BFS(int id){
    Habitacion* p = buscarHabitacion(id);
    if(p == nullptr){
        return;
    }
    queue<Habitacion*> habitaciones;
    p->setVisitada(true);
    habitaciones.push(p);
    vector<Habitacion*> v;
    while(!habitaciones.empty()){
        cout << habitaciones.front()->getNombre() << " <---------> " << endl;
        v = buscarVecinos(habitaciones.front()->getId());
        for (int i = 0; i < v.size(); i++)
        {
            if(!v[i]->getVisitada()){
                v[i]->setVisitada(true);
                habitaciones.push(v[i]);
            }
        }
        habitaciones.pop();
    }
}

void Grafo::reiniciarEstados(){
    cout<<endl<<"Reiniciando estados de las Habitaciones a no visitados."<<endl;
    for(int i = 0; i < habitaciones.size(); i++){
        habitaciones[i]->setVisitada(false);
    }
}

int main(){
    Grafo grafo;
    Habitacion a(1,"a","",false,false,false,false,false);
    Habitacion b(a);
    Habitacion c(a);
    Habitacion d(a);
    b.setNombre("b"); b.setId(2);
    c.setNombre("c"); c.setId(3);
    d.setNombre("d"); d.setId(4);
    Puerta p1( 1 ,"enlace 1",false,false,&a,&b );
    Puerta p2( 2 ,"enlace 2",false,false,&b,&c );
    Puerta p3( 3 ,"enlace 3",false,false,&c,&d );
    grafo.agregarPuerta(&p1);grafo.agregarPuerta(&p2);grafo.agregarPuerta(&p3);
    grafo.agregarHabitacion(&a);
    grafo.agregarHabitacion(&b);
    grafo.agregarHabitacion(&c);
    grafo.agregarHabitacion(&d);
    grafo.DFS(1);
    grafo.reiniciarEstados();
    grafo.BFS(1);
    return 0;
}