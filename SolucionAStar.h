
#ifndef SOLUCIONASTAR_H
#define SOLUCIONASTAR_H 

#include "Tablero.h"
#include <bits/stdc++.h>

using namespace std; 

class SolucionAStar {
    public: 
        //regresa la lista de tableros desde el estado inicial hasta la meta
        //si no llega a encontrar solucion dentro del limite, regresa un vector que estara vacio
        vector<Tablero> resolver(const Tablero& inicial, int limitenodos = 50000) const;
        vector<Tablero> resolver(const Tablero& inicial, const int meta[3][3], int limitenodos = 50000) const; 
};

#endif