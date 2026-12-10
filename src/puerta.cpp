#include "puerta.h"
Puerta::Puerta(int id,string nombre,bool estado,bool requieretarjeta,Habitacion *A,Habitacion *B): id(id),nombre(nombre),estado(estado),requieretarjeta(requieretarjeta),A(A),B(B){}
Puerta::Puerta(const Puerta & otro) : id(otro.id), nombre(otro.nombre), estado(otro.estado),requieretarjeta(otro.requieretarjeta), A(otro.A), B(otro.B) {}

int Puerta::getId(){
    return id;
}
string Puerta::getNombre(){
    return nombre;
}
bool Puerta::getEstado(){
    return estado;
} // false para cerrada, true para abierta
bool Puerta::getRequiere(){
    return requieretarjeta;
}
Habitacion *Puerta::getHabA(){
    return A;
}
Habitacion *Puerta::getHabB(){
    return B;
}

void Puerta::setId(int id){
    this -> id = (id < 0 ? 0:id);
}
void Puerta::setNombre(string nombre){
    this -> nombre = nombre;
}
void Puerta::setEstado(bool estado){
    this -> estado = estado;
}
void Puerta::setRequiere(bool requieretarjeta){
    this -> requieretarjeta = requieretarjeta;
}
void Puerta::setHabA(Habitacion * A){
    this -> A = A;
}
void Puerta::setHabB(Habitacion * B){
    this -> B = B;
}
void Puerta::mostrarInformacion(){
    cout<<"Informacion de la puerta "<<endl;
    cout<<"Nombre: "<<nombre<<endl<<" ID: "<<id<<endl<<"Estado: "<<(estado ? "Abierta":"Cerrada")<<endl<<""<<(requieretarjeta ? "SI requiere Tarjeta":"NO requiere tarjeta")<<endl;
    cout<<"Enlaza "<<A->getNombre()<<"<--->"<<B->getNombre()<<endl;
    A->mostrarInformacion();
    cout<<endl;
    B->mostrarInformacion();
}
int main(){
    Habitacion x(1,"Pelon House","La casa del pelonchito monito", false,false,false,false,true);
    Habitacion y(x);
    y.setNombre("Blue Cat");
    y.setDescripcion("Donde el pelonchito hace sus calvoaventuras.");
    Habitacion * A = &x;
    Habitacion * B = &y;
    Puerta test(1,"Pointer Rojo con remix y centenarios atrás",true,false,A,B);
    test.mostrarInformacion();
}