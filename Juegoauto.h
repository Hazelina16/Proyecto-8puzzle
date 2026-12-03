
#ifndef JUEGO_AUTO_H
#define JUEGO_AUTO_H


#include "Tablero.h"
#include "SolucionAStar.h"
#include "Puntuaciones.h"
#include "Modojuego.h"

using namespace std; 

class Juegoauto:public ModoJuego{
    public: 
    Juegoauto(int nivelinicial); 
    virtual ~Juegoauto();
    void mostrarinfo() const override;
    //Mezcla el tablero y muestra la solucion paso a paso
    //Regresa la cantidad de movimientos de la solucion
    int ejecutar(const string& nombrejugador, Puntuaciones& puntajes) override; 
};

#endif