
#include "Juegoauto.h"
#include <bits/stdc++.h>

using namespace std; 

void leermatriz(const string& titulo, int destino[3][3]){
    cout << titulo << endl;
    cout << "ESCRIBE TU MATRIZ (0-8 donde 0 es el espacio en balnco): " << endl; 
    for (int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            cout << "FILA " << i << ", COLUMNA " << j << ":" << endl; 
            cin >> destino[i][j]; 
        }
    }
}



void imprimirmatriz(const int m[3][3]){
    for (int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            if(m[i][j] == 0){
                cout << "[ ]"; 
            } else {
                cout << "[" << m[i][j] << "]" << endl; 
            }
        } 
    }
}

int Juegoauto::iniciar(int nivel){
    if(nivel !=1 && nivel !=2){
        nivel =1;
    }

    int opcioninicio = 1; 
    int opcionmeta =1; 

    cout << "MODO AUTOMATICO - NIVEL " << nivel << endl;
    cout << "ELIGE EL PUNTO DE INICIO: " << endl; 
    cout << "1. GENERADO AUTOMATICAMENTE" << endl; 
    cout << "2. INGRESALO MANUALMENTE " <<endl; 
    cin >> opcioninicio; 

    Tablero inicio; 
    if (opcioninicio == 2){
        int matrizinicio [3][3]; 
        leermatriz("CONFIGURA TU ESTADO INICIAL" , matrizinicio); 
        inicio = Tablero(matrizinicio); 
    } else {
        inicio.mezclarnivel(nivel); 
    }

    int meta[3][3] = {
        {1,2,3},
        {4,5,6}, 
        {7,8,0}
    }; 

    cout << "ELIGE LA META: " << endl; 
    cout << "1. META AUTOMATICA" << endl;
    cout << "2. META PERSONALIZADA" << endl; 
    cin >> opcionmeta; 

    if (opcionmeta == 2){
        leermatriz("CONFIGURA TU ESTADO META", meta); 
    }

    cout << "TABLERO INICIAL" << endl; 
    inicio.mostrarconsola(); 

    cout << "META DESEADA " << endl; 
    imprimirmatriz(meta); 


    SolucionAStar solucionador; 
    vector<Tablero> pasos = solucionador.resolver(inicio, meta); 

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