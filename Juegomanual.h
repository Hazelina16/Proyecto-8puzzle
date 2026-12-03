
#ifndef JUEGOMANUAL_H
#define JUEGOMANUAL_H

#include "Tablero.h"
#include "Puntuaciones.h"
#include "Modojuego.h"
#include <bits/stdc++.h>

using namespace std; 

class Juegomanual:public ModoJuego{
    public: 
        Juegomanual(int nivelinicial); 
        virtual ~Juegomanual();
        void mostrarinfo() const override; 
        int ejecutar(const string& nombrejugador, Puntuaciones& puntajes) override; 

};

#endif