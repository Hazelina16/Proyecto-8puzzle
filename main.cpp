
#include "Tablero.h"
#include "SolucionAStar.h"
#include "Juegomanual.h"
#include <bits/stdc++.h>

using namespace std;

int main(){

    srand(static_cast<unsigned int>(time(0))); //evita advertencias del compilador

    int nivel = 1; 
    cout << "ELIGE EL NIVEL: " << endl; 
    cout << "NIVEL 1 - FACIL" << endl;
    cout << "NIVEL 2 - DIFICIL" << endl;
    cout << "Ingresa el nivel (1 o 2): ";
    cin >> nivel;

    Juegomanual partida; 
    int totalmovimientos = partida.iniciar(nivel);

    if (totalmovimientos >= 0){
        cout << "Movimientos: " << totalmovimientos << endl; 
    }
    return 0; 
}
