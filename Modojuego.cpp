
#include "ModoJuego.h"
#include <bits/stdc++.h>

using namespace std; 

//constructor de la clase base
ModoJuego::ModoJuego(int nivelinicial, const string& titulomodo){
    if(nivelinicial != 1 && nivelinicial != 2){
        nivel = 1; 
    } else {
        nivel = nivelinicial; 
    }
    nombremodo = titulomodo; 
}

//muestra en consola el nombre del modo activo y el nivel seleccionado
void ModoJuego::mostrarinfo() const {
    cout << "MODO DE JUEGO: " << nombremodo << endl; 
    cout << "NIVEL: " << nivel << endl; 
}

//destructor virtual 
ModoJuego::~ModoJuego(){}