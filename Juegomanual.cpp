
#include "Juegomanual.h"
#include <bits/stdc++.h>

using namespace std; 

int Juegomanual::iniciar(int nivel, const string& nombrejugador){
    if(nivel !=1 && nivel !=2){
        nivel =1; 
    }

    Tablero tablero;
    tablero.mezclarnivel(nivel); 

    int movimientos =0; 

    cout << "MODO MANUAL NIVEL " <<  nivel << endl; 
    cout << "Ingresa fila y columna de la ficha a mover" << endl;
    cout << "Ingresa -1 para salir de la partida" << endl;

    while (!tablero.esmeta()){
        cout << "MOVIMIENTOS: " << movimientos << endl; 
        cout << "COL 0 COL 1 COL 2 " << endl;
        tablero.mostrarconsola(); 

        int fila = -1; 
        int columna = -1; 

        cout << "Fila de la ficha (0-2 o -1 para salir): "; 
        if (!(cin >> fila)){
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Intenta de nuevo. " << endl; 
            continue; 
        } else if (fila == -1){
            cout << "Saliendo del programa..." <<endl; 
            return -1; 
        }

        cout << " Columna de la ficha (0-2): " << endl; 
        if(!(cin >> columna)){
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Intenta de nuevo. " << endl; 
            continue; 
        } 
        
        if (tablero.moverficha(fila, columna)){
            movimientos++; 
        } else {
            cout << "Movimiento invalido. " << endl; 
        }
    }

    cout << "FELICIDADES " << nombrejugador << "! Has completado el nivel " << nivel << " en " << movimientos << " movimientos." << endl;
    tablero.mostrarconsola();
    return movimientos; 
    
}   