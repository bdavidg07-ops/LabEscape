#ifndef habitacion_h
#define habitacion_h

#include <iostream>
#include <string>
using namespace std;

class Habitacion{
    //atributos
    private:
        int id;
        string nombre, descripcion;
        bool spawn, salida, desafio, desafiocompletado, visitada;
    //Metodos
    public:
        //Constructores
        Habitacion(int,string,string,bool,bool,bool,bool,bool);
        Habitacion(const Habitacion&);
        //Getters
        int getId();
        string getNombre();
        string getDescripcion();
        bool EsSpawn(); //saber si es spawn
        bool EsSalida(); //saber si es salida
        bool getDesafio(); //¿Tiene desafio?
        bool getDesafioCompletado(); //¿Desafio completado?
        bool getVisitada(); //¿Visitada? EXCLUSIVO BFS Y DFS
        //Setters
        void setId(int);
        void setNombre(string);
        void setDescripcion(string);
        void setSpawn(bool);
        void setSalida(bool);
        void setDesafio(bool);
        void setDesafioCompletado(bool);
        void setVisitada(bool);
        //
        void mostrarInformacion();
};

#endif