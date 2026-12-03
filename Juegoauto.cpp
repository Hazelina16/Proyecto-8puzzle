
#include "Juegoauto.h"
#include <bits/stdc++.h>

using namespace std; 

//constructor: inicializa la clase base modojuego
Juegoauto::Juegoauto(int nivelinicial):ModoJuego(nivelinicial, "MODO AUTOMATICO"){}

//destructor
Juegoauto::~Juegoauto(){}

//muestra en consola el titulo del modo automatico 
void Juegoauto::mostrarinfo() const{
    cout << "MODO AUTOMATICO - NIVEL " << nivel << endl; 
}

//solicita al usuario los 9 valores de la matriz personalizada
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

//verifica que la matriz contenga exactamente los numeros del 0 al 8 sin repetir
bool matrizvalida(const int m[3][3]){
    bool vistos[9]; 
    for(int i=0; i<9; i++){
        vistos[i] = false; 
    }

    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            int val = m[i][j];
            if(val < 0 || val > 8){
                return false;
            }
            if(vistos[val]){
                return false; 
            }
            vistos[val] = true; 
        }
    }
    return true; 
}

//cuenta el numero de inversiones en el tablero para comprobrar solubilidad 
int contarinversiones( const int m[3][3]){
    int arreglo[9]; 
    int ind = 0; 
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            arreglo[ind] = m[i][j];
            ind++; 
        }
    }

    int inversiones =0; 
    for(int i=0; i<9; i++){
        for(int j= i+1; j<9; j++){
            if(arreglo[i] != 0 && arreglo[j] != 0 && arreglo[i] > arreglo[j]){
                inversiones++; 
            }
        }
    }
    return inversiones; 
}

//comprueba si es posible pasar del tablero inicial a la meta segun la paridad de inversiones 
bool tienensolucion(const Tablero& inicio, const int meta[3][3]){
    int matrizinicio[3][3];
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            matrizinicio[i][j] = inicio.getvalor(i, j); 
        }
    }

    int invinicio = contarinversiones(matrizinicio);
    int invmeta = contarinversiones(meta); 

    return (invinicio%2) == (invmeta%2); 
}

//imprime una matriz 3x3  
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

//configura inicio y meta, valida la solubilidad, ejecuta A* y muestra la secuencia de pasos 
int Juegoauto::ejecutar(const string& nombrejugador, Puntuaciones& puntajes){
    //si se llega a ingresar un numero invalido se ingresa al nivel 1 por default 
    if(nivel !=1 && nivel !=2){
        nivel =1;
    }

    int opcioninicio = 1; 
    int opcionmeta =1; 

    //'menu' de informacion y seleccion del modo
    cout << "MODO AUTOMATICO - NIVEL " << nivel << endl;
    cout << "ELIGE EL PUNTO DE INICIO: " << endl; 
    cout << "1. GENERADO AUTOMATICAMENTE" << endl; 
    cout << "2. INGRESALO MANUALMENTE " <<endl; 
    cin >> opcioninicio; 

    Tablero inicio; 
    if (opcioninicio == 2){
        int matrizinicio [3][3]; 
        leermatriz("CONFIGURA TU ESTADO INICIAL" , matrizinicio); 
        if(!matrizvalida(matrizinicio)){
            cout << "ERROR. POR FAVOR INGRESA NUMEROS SIN REPETIR." << endl;
            return -1; 
        }
        inicio = Tablero(matrizinicio); 
    } else {
        inicio.mezclarnivel(nivel); 
    }

    //meta por defecto
    int meta[3][3] = {
        {1,2,3},
        {4,5,6}, 
        {7,8,0}
    }; 

    //menu para la seleccion del modo de la meta
    cout << "ELIGE LA META: " << endl; 
    cout << "1. META AUTOMATICA" << endl;
    cout << "2. META PERSONALIZADA" << endl; 
    cin >> opcionmeta; 

    if (opcionmeta == 2){
        int metapersonalizada[3][3]; 
        leermatriz("CONFIGURA TU ESTADO META", metapersonalizada); 
        if(!matrizvalida(metapersonalizada)){
            cout << "ERROR. POR FAVOR INGRESA NUMERO SIN REPETIR." << endl; 
            return -1; 
        }
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                meta[i][j] = metapersonalizada[i][j]; 
            }
        }
    }

    //muestra el tablero inicial
    cout << "TABLERO INICIAL" << endl; 
    inicio.mostrarconsola(); 

    //muestra la meta deseada
    cout << "META DESEADA " << endl; 
    imprimirmatriz(meta); 

    //verifica que si haya una solucion entre el inicio y la meta
    if(!tienensolucion(inicio, meta)){
        cout << "LO SIENTO. NO ES POSIBLE LLEGAR A UNA SOLUCION." << endl;
        return -1;
    }

    //ejecuta el algoritmo A* 
    SolucionAStar solucionador; 
    vector<Tablero> pasos = solucionador.resolver(inicio, meta, 150000); 

    if (pasos.empty()){
        cout << "No se encontro ninguna solucion." <<endl;
        return -1; 
    }

    //imprime el total de movimientos y cada pasos desde el inicio
    int totalmovimientos = static_cast<int> (pasos.size()) -1; 
    cout << "Solucion encontrada en " << totalmovimientos << "movimientos." <<endl;

    for (size_t i=0; i<pasos.size(); i++){
        cout << "Paso: " << i << endl;
        pasos[i].mostrarconsola(); 
    }

    cout << "Tablero resuelto!" <<endl;
    return totalmovimientos; 
}