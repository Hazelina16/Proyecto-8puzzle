
#include "Juegomanual.h"
#include <bits/stdc++.h>

using namespace std; 

int Juegomanual::iniciar(int nivel, const string& nombrejugador, Puntuaciones& puntajes){
    if(nivel !=1 && nivel !=2){
        nivel =1; 
    }

    Tablero tablero;
    tablero.mezclarnivel(nivel); 

    int movimientos =0; 
    char dir = ' '; 

    cout << "MODO MANUAL" << endl; 
    cout << "Nivel " << nivel << endl; 
    cout << "Jugador: " <<nombrejugador << endl;
    cout << "MOVIMIENTOS: " << movimientos << endl; 
    cout << "Mueva su ficha con (w/a/s/d) o (q) para salir de la partida" << endl;
    puntajes.mostrartop(5); 

    while (!tablero.esmeta()){
        
        tablero.mostrarconsola(); 
        cout << "Movimiento: " <<endl; 
        cin >> dir; 
        
        dir = static_cast<char>(tolower(dir)); 

        if (dir == 'q'){
            cout << "Saliendo del programa..." << endl; 
            return -1; 
        }

        //guardan en variable mas cortas en donde se encuentra la ficha vacia 
        int fv = tablero.getfilavacia(); 
        int cv = tablero.getcolvacia();
        //estas variables copian la posicion de la ficha vacia
        //despues se suma o se resta para deslizar el hueco
        int fficha = fv; 
        int cficha = cv; 
        
        if (dir == 'w' || dir == 'W'){
            fficha = fv -1;
        } else if (dir == 's' || dir == 'S') {
            fficha = fv +1;
        } else if (dir == 'a' || dir == 'A'){
            cficha = cv -1; 
        } else if (dir == 'd' || dir == 'D'){
            cficha = cv +1; 
        } else {
            cout << "Movimiento invalido. Intenta de nuevo." << endl;
            continue; 
        }

        if (tablero.moverficha(fficha, cficha)){
            movimientos++; 
        } else {
            cout << "No se puede mover en esa direccion." <<endl;
        }
    }

    int puntosganados = puntajes.calcularpuntos(nivel, movimientos); 
    cout << "FELICIDADES " << nombrejugador << "! Has completado el nivel " << nivel << " en " << movimientos << " movimientos." << endl;
    cout << "Tu puntuacion es: " << puntosganados << endl;
    tablero.mostrarconsola();

    puntajes.guardarpuntos(nombrejugador, nivel, movimientos); 
    puntajes.mostrartop(10); 
    return movimientos; 

}   