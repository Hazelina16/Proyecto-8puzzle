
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
        ModoJuego* modoactual =0;  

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
            modoactual = new Juegomanual(nivel); 
        } else if (modo == 2){
            modoactual = new Juegoauto(nivel); 
        } else {
            cout << "Modo no valido. Intenta de nuevo." << endl;
        }

        if(modoactual != 0){
            modoactual->mostrarinfo(); 
            modoactual->ejecutar(nombrejugador, tablapuntaje);
            delete modoactual; 
            modoactual=0; 
        }

        cout << "Deseas seguir jugando? (s/n)"<< endl;
        cin >> res; 
        res = static_cast<char>(tolower(res)); 
        if(res != 's' && res != 'n'){
            cout << "Opcion no valida. Saliendo del programa..." << endl;
            res = 'n'; 
        }

    } while (res == 's'); 
    
    cout << "Saliendo del programa..." << endl;
    return 0; 
}
