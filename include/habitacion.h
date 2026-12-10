#ifndef habitacion_h
#define habitacion_h

#include <string>
using namespace std;

class habitacion{
    //atributos
    private:
        int id;
        string nombre, descripcion;
        bool spawn, salida, desafio, desafiocompletado, visitada;
    //Metodos
    public:
        //Constructores
        habitacion(int=0,string="test",string="Prueba",bool,bool,bool,bool,bool=false);
        habitacion(const habitacion&);
        //Destructor
        ~habitacion();
        //Getters
        int getId();
        string getNombre();
        string getDescripcion();
        bool EsSpawn(); //saber si es spawn
        bool EsSalida(); //saber si es salida
        bool getDesafio(); //¿Tiene desafio?
        bool getDesafioCompletado(); //¿Desafio completado?
        bool getVisitada(); //¿Visitada?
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