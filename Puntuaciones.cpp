
#include "Puntuaciones.h"
#include <bits/stdc++.h>

using namespace std; 

bool compararmaymen(const Registro& a, const Registro& b){
    if(a.puntos != b.puntos){
        return a.puntos > b.puntos; 
    }

    return a.movimientos < b.movimientos; 
}

Puntuaciones::Puntuaciones(const string& nombrearchivo){
    archivo = nombrearchivo; 
}

int Puntuaciones::calcularpuntos(int nivel, int movimientos) const {
    int base = 100; 
    if (nivel == 2){
        base == 100;
    }

    int penalizacion = movimientos * 5; 
    int total = base - penalizacion; 

    if(total < 10){
        total = 10; 
    }

    return total; 
}

void Puntuaciones::guardarpuntos(const string& nombre, int nivel, int movimientos){
    if(movimientos < 0){
        return;
    }

    int puntos = calcularpuntos(nivel, movimientos); 

    ofstream salida(archivo, ios::app); 
    if(!salida.is_open()){
        cout << "No fue posible abrir el archivo." << endl;
        return; 
    }

    string nombrelimpio = nombre; 
    if(nombrelimpio.empty()){
        nombrelimpio = "Jugador";
    }

    for (size_t i=0; i<nombrelimpio.size(); i++){
        if(nombrelimpio[i] == ' '){
            nombrelimpio[i] = '_';
        }
    }

    salida << nombrelimpio << " " << nivel << " " << movimientos << " " << puntos << endl;
    salida.close(); 
}

vector<Registro> Puntuaciones::cargarordenadas() const{
    vector<Registro> lista; 

    ifstream entrada(archivo); 
    if(!entrada.is_open()){
        return lista; 
    }

    Registro reg; 
    while(entrada >> reg.nombre >> reg.nivel >> reg.movimientos >> reg.puntos){
        lista.push_back(reg); 
    }

    entrada.close(); 
    sort(lista.begin(), lista.end(), compararmaymen); 

    return lista; 
}

void Puntuaciones::mostrartop(int limite) const{
    vector<Registro> lista = cargarordenadas(); 

    cout << "TABLA DE PUNTUACIONES (+ a -)" << endl;
    if(lista.empty()){
        cout << "Todavia no hay puntuaciones guardadas. " << endl;
        return; 
    }

    int maxmostrar = static_cast<int>(lista.size());
    if(limite > 0 && limite < maxmostrar){
        maxmostrar = limite; 
    }

    for (int i=0; i<maxmostrar; i++){
        cout << (i + 1) << ". " << lista[i].nombre << "| NIVEL " << lista[i].nivel << "| MOVMIENTOS: " << lista[i].movimientos << "| PUNTOS: " << lista[i].puntos << endl;
    }
}

