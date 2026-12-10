#include "laboratorio.h"

Laboratorio::Laboratorio():R(0, "Recepcion","La recepcion principal del laboratorio.",true, false, false, false, false),A(1, "Almacen","Almacen donde se encuentran herramientas y suministros.",false, false, false, false, false),L(2, "Laboratorio quimico", "Zona de experimentos quimicos del laboratorio.", false, false, true, false, false), E(3, "Enfermeria", "Area medica para recuperacion y suministros de salud.", false, false, false, false, false), Seg(4, "Seguridad", "Centro de vigilancia y control de acceso.", false, false, false, false, false), Serv(5, "Servidores", "Sala de servidores donde se puede restaurar la energia.", false, false, true, false, false), C(6, "Control central", "Centro principal de control del laboratorio.", false, false, true, false, false), Ex(7, "Salida de emergencia", "Ultima salida disponible para escapar del laboratorio.", false, true, false, false, false),P1(1, "Puerta Recepcion-Almacen", true, false, &R, &A),P2(2, "Puerta Almacen-Enfermeria", true, false, &A, &E),P3(3, "Puerta Almacen-Laboratorio", true, false, &A, &L),P4(4, "Puerta Enfermeria-Seguridad", true, false, &E, &Seg),P5(5, "Puerta Laboratorio-Servidores", true, true, &L, &Serv),P6(6, "Puerta Seguridad-Control", true, false, &Seg, &C),P7(7, "Puerta Servidores-Control", true, false, &Serv, &C),P8(8, "Puerta Control-Salida", false, true, &C, &Ex)
{
    
    crearMapa();

}

void Laboratorio::crearMapa(){
    //HABITACIONES
    mapa.agregarHabitacion(&R);
    mapa.agregarHabitacion(&A);
    mapa.agregarHabitacion(&L);
    mapa.agregarHabitacion(&E);
    mapa.agregarHabitacion(&Seg);
    mapa.agregarHabitacion(&Serv);
    mapa.agregarHabitacion(&C);
    mapa.agregarHabitacion(&Ex);
    
    //PUERTAS
    mapa.agregarPuerta(&P1);
    mapa.agregarPuerta(&P2);
    mapa.agregarPuerta(&P3);
    mapa.agregarPuerta(&P4);
    mapa.agregarPuerta(&P5);
    mapa.agregarPuerta(&P6);
    mapa.agregarPuerta(&P7);
    mapa.agregarPuerta(&P8);
    habitacionActual = &R;
}
void Laboratorio::mostrarMapa(){
    cout<<"Mostrando el mapa del laboratorio."<<endl;
    mapa.DFS(0);
    mapa.reiniciarEstados();
}
bool Laboratorio::moverJugador(int id){
    Habitacion* p = mapa.buscarHabitacion(id);
    if(p == nullptr){
        return false;
    }
    vector<Habitacion*> v = mapa.buscarVecinos(habitacionActual->getId());
    for (int i = 0; i < v.size(); i++)
    {
        if (id == Ex.getId() && id == v[i]->getId() && Ex.EsSalida() && Ex.getDesafioCompletado())
        {
            habitacionActual = v[i];
            cout << "Dirigiendote a ";
            habitacionActual->mostrarInformacion();
            cout << endl;
            cout << "FELICIDADES, LOGRASTE ESCAPAR." << endl;
            return true;
        }
        else if (id == Ex.getId() && id == v[i]->getId() && Ex.EsSalida() && !Ex.getDesafioCompletado())
        {
            cout << "Dirigiendote a ";
            habitacionActual->mostrarInformacion();
            cout << endl;
            cout << "Ya casi lo logras, solo necesitas resolver un último desafío." << endl;
            return false;
        }
        else if(id == v[i]->getId()){
            habitacionActual=v[i];
            cout<<"Dirigiendote a ";habitacionActual->mostrarInformacion();cout<<endl;
            return true;
        } 
    }
    return false;
    
} // id habitacion
Habitacion * Laboratorio::getHabActual(){
    return habitacionActual;
}
Grafo & Laboratorio::getMapa(){
    return mapa;
}

int main(){
    Laboratorio lab;
    cout << lab.getHabActual()->getNombre() << endl;
    bool exito = lab.moverJugador(7);
    cout<<exito<<endl;
    lab.moverJugador(1); // Almacen
    lab.moverJugador(2); // Laboratorio químico
    lab.moverJugador(5); // Servidores

}