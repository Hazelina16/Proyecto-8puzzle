
#include "ModoJuego.h"
#include <bits/stdc++.h>

using namespace std; 

ModoJuego::ModoJuego(int nivelinicial, const string& titulomodo){
    if(nivelinicial != 1 && nivelinicial != 2){
        nivel = 1; 
    } else {
        nivel = nivelinicial; 
    }
    nombremodo = titulomodo; 
}

void ModoJuego::mostrarinfo() const {
    cout << "MODO DE JUEGO: " << nombremodo << endl; 
    cout << "NIVEL: " << nivel << endl; 
}

ModoJuego::~ModoJuego(){}