
#include "Tablero.h"
#include "SolucionAStar.h"
#include <bits/stdc++.h>

using namespace std;

int main(){

    srand(static_cast<unsigned int>(time(0))); //evita advertencias del compilador

    Tablero juego;
    juego.mezclarnivel(2);  

    cout << "TABLERO NIVEL 2 INICIAL"<< endl; 
    juego.mostrarconsola();

    SolucionAStar solucionador;
    vector<Tablero> solucion = solucionador.resolver(juego); 
   
    if(solucion.empty()){
        cout << "No se encontro solucion dentro del limite de nodos" << endl;
    } else { 
        cout << "Solucion encontrada en" << (solucion.size() - 1) << "movimientos: "<<endl; 
        for(size_t i=0; i<solucion.size(); i++){
            cout<<"Movimiento: "<< i << endl;
            solucion[i].mostrarconsola(); 
        }
    }
    return 0; 
}