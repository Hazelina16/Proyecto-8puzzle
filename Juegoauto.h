
#ifndef JUEGO_AUTO_H
#define JUEGO_AUTO_H
#include "Tablero.h"
#include "SolucionAStar.h"

using namespace std; 

class Juegoauto{
    public: 
    //Mezcla el tablero y muestra la solucion paso a paso
    //Regresa la cantidad de movimientos de la solucion
    int iniciar(int nivel); 
};

#endif