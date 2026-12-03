
#ifndef MODOJUEGO_H
#define MODOJUEGO_H

#include "Puntuaciones.h"
#include <bits/stdc++.h>

using namespace std; 

class ModoJuego {
    protected: 
        int nivel; 
        string nombremodo; 
    public: 
        ModoJuego(int nivelinicial, const string& titulomodo); 
        virtual ~ModoJuego(); 
        virtual void mostrarinfo() const; 
        virtual int ejecutar(const string& nombrejugador, Puntuaciones& puntajes) =0 ; 
};

#endif