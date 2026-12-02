
#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H
#include <bits/stdc++.h>

using namespace std; 

struct Registro{
    string nombre;
    string fecha;  
    int nivel;
    int movimientos; 
    int puntos; 
};

class Puntuaciones{
    private:
        string archivo;
        string obtenerfecha() const;
        vector<Registro> leerarchivo() const; 
        void escribirarchivo(const vector<Registro>& lista) const; 
    public: 
        Puntuaciones(const string& nombrearchivo = "puntuaciones.txt"); 

        int calcularpuntos(int nivel, int movimientos) const; 
        void guardarpuntos(const string& nombre, int nivel, int movimientos); 
        vector<Registro> cargarordenadas() const; 
        void mostrartop(int limite = 10) const; 
};

#endif