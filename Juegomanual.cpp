
#include "Juegomanual.h"
#include "SolucionAStar.h"
#include <bits/stdc++.h>

using namespace std; 

Juegomanual::Juegomanual(int nivelinicial):ModoJuego(nivelinicial, "MODO MANUAL"){}

Juegomanual::~Juegomanual(){}

void Juegomanual::mostrarinfo() const{
    cout << "MODO MANUAL - NIVEL " << nivel << endl; 
    cout << "USE (w/a/s/d) PARA MOVER SU FICHA" << endl;
    cout << "USE (q) PARA TERMINAR LA PARTIDA" << endl;
    cout << "USE (n) PARA UN NUEVO JUEGO" << endl;
    cout << "USE (h) PARA UNA PISTA" << endl;
}

int Juegomanual::ejecutar(const string& nombrejugador, Puntuaciones& puntajes){
    if(nivel !=1 && nivel !=2){
        nivel =1; 
    }

    Tablero tablero;
    tablero.mezclarnivel(nivel); 

    int movimientos =0; 
    char dir = ' '; 
    
    while (!tablero.esmeta()){
        
        cout<< "TABLERO:" << endl;
        cout<< " " << endl;
        
        tablero.mostrarconsola(); 
        cout << "Movimiento: " <<endl; 
        cin >> dir;
         
        dir = static_cast<char>(tolower(dir)); 

        if (dir == 'q'){
            cout << "TERMINASTE LA PARTIDA..." << endl; 
            return -1; 
        } else if (dir == 'n'){
            tablero.mezclarnivel(nivel);
            movimientos = 0; 
            cout << "NUEVO JUEGO" << endl;
            continue; 
        } else if (dir == 'h'){
            SolucionAStar ayudante; 
            vector<Tablero> camino = ayudante.resolver(tablero);
             
            if(camino.size() >= 2){
                int fvactual = tablero.getfilavacia(); 
                int cvactual = tablero.getcolvacia(); 
                int fvsig = camino[1].getfilavacia(); 
                int cvsig = camino[1].getcolvacia(); 

                int fichafila = fvsig; 
                int fichacol = cvsig; 
                int fichanum = tablero.getvalor(fichafila, fichacol);

                string direcciontxt = ""; 
                if(fvsig < fvactual){
                    direcciontxt = "ABAJO (s)";
                } else if(fvsig > fvactual){
                    direcciontxt = "ARRIBA (w)";
                } else if (cvsig < cvactual){
                    direcciontxt = "DERECHA (d)";
                } else if (cvsig > cvactual){
                    direcciontxt = "IZQUIERDA (a)";
                }

                cout << "PISTA: mueve la ficha [" << to_string(fichanum) << "] hacia " << direcciontxt << endl;
            } else {
                cout << "No se pudo generar una pista" << endl;
            }
             continue; 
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