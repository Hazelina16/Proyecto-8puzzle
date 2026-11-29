
#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H
#include <bits/stdc++.h>

using namespace std; 

struct Registro{
    string nombre; 
    int nivel;
    int movimientos; 
    int puntos; 
};

class Puntuaciones{
    private:
        string archivo;
    public: 
        Puntuaciones(const string& nombrearchivo = "puntuaciones.txt"); 

        int calcularpuntos(int nivel, int movimientos) const; 
        void guardarpuntos(const string& nombre, int nivel, int movimientos); 
        vector<Registro> cargarordenadas() const; 
        void mostrartop(int limite = 10) const; 
};

#endif