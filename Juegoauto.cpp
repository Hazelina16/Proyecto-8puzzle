
#include "Juegoauto.h"
#include <bits/stdc++.h>

using namespace std; 

int Juegoauto::iniciar(int nivel){
    if(nivel !=1 && nivel !=2){
        nivel =1;
    }

    Tablero tablero; 
    tablero.mezclarnivel(nivel); 

    cout << "MODO AUTOMATICO - NIVEL " << nivel << endl;
    cout << "Tablero inicial: " << endl; 
    tablero.mostrarconsola(); 

    SolucionAStar solucionador; 
    vector<Tablero> pasos = solucionador.resolver(tablero); 

    if (pasos.empty()){
        cout << "No se encontro ninguna solucion." <<endl;
        return -1; 
    }

    int totalmovimientos = static_cast<int> (pasos.size()) -1; 
    cout << "Solucion encontrada en " << totalmovimientos << "movimientos." <<endl;

    for (size_t i=0; i<pasos.size(); i++){
        cout << "Paso: " << i << endl;
        pasos[i].mostrarconsola(); 
    }

    cout << "Tablero resuelto!" <<endl;
    return totalmovimientos; 
}