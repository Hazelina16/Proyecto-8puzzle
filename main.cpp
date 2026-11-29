
#include "Tablero.h"
#include "SolucionAStar.h"
#include "Juegomanual.h"
#include "Juegoauto.h"
#include "Puntuaciones.h"
#include <bits/stdc++.h>

using namespace std;

int main(){

    srand(static_cast<unsigned int>(time(0))); //evita advertencias del compilador

    string nombrejugador; 
    cout << "Escribe tu nombre: " << endl;
    cin >> nombrejugador; 

    Puntuaciones tablapuntaje("puntuaciones.txt"); 
    char res = 's'; 

    do{
        int nivel =1; 
        int modo =1; 

        cout << "8-PUZZLE" <<endl;
        cout << "ELIGE TU NIVEL! " << endl;
        cout << "NIVEL 1 - FACIL" << endl;
        cout << "NIVEL 2 - DIFICL" <<endl; 
        cin >> nivel; 
        cout << "ELIGE EL MODO" << endl; 
        cout << "1 . MANUAL " << endl;
        cout << "2 . AUTOMATICO " << endl;
        cin >> modo; 

        if(modo == 1){
            Juegomanual juegomanual;
            juegomanual.iniciar(nivel, nombrejugador, tablapuntaje);
        } else if (modo == 2){
            Juegoauto juegoauto; 
            juegoauto.iniciar(nivel); 
            tablapuntaje.mostrartop(10); 
        } else {
            cout << "Modo no valido. Intenta de nuevo." << endl;
        }

        cout << "Deseas seguir jugando? (s/n)"<< endl;
        cin >> res; 
        res = static_cast<char>(tolower(res)); 

    } while (res == 's'); 
    
    cout << "Saliendo del programa..." << endl;
    return 0; 
}
