
#include "Puntuaciones.h"
#include <bits/stdc++.h>

using namespace std; 

bool compararmaymen(const Registro& a, const Registro& b){
    if(a.puntos != b.puntos){
        return a.puntos > b.puntos; 
    }

    return a.nombre < b.nombre; 
}

Puntuaciones::Puntuaciones(const string& nombrearchivo){
    archivo = nombrearchivo; 
}

string Puntuaciones::obtenerfecha() const{
    time_t tiempoactual = time(0); 
    tm* tiempo = localtime(&tiempoactual);

    if(tiempoactual == 0){
        return "Fecha desconocida"; 
    }

    int anio = 1900 + tiempo->tm_year;
    int mes = 1 + tiempo->tm_mon; 
    int dia = tiempo->tm_mday;

    string mestexto = to_string(mes);
    if(mes < 10){
        mestexto = "0" + mestexto; 
    }

    string diatexto = to_string(dia);
    if(dia<10){
        diatexto = "0" + diatexto; 
    }

    return to_string(anio) + "-" + mestexto + "-" + diatexto;
}

int Puntuaciones::calcularpuntos(int nivel, int movimientos) const {
    int base = 100; 
    if (nivel == 2){
        base = 100;
    }

    int penalizacion = movimientos * 5; 
    int total = base - penalizacion; 

    if(total < 10){
        total = 10; 
    }

    return total; 
}

vector<Registro> Puntuaciones::leerarchivo() const{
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
    return lista; 
}

void Puntuaciones::escribirarchivo(const vector<Registro>& lista) const{
    ofstream salida(archivo); 
    if(!salida.is_open()){
        cout << "No fue posible abrir el archivo." << endl;
        return; 
    }

    for (size_t i=0; i<lista.size(); i++){
        salida << lista[i].nombre << " " << lista[i].nivel << " " << lista[i].movimientos << " " << lista[i].puntos << endl;
    }

    salida.close(); 
}

void Puntuaciones::guardarpuntos(const string& nombre, int nivel, int movimientos){
    if(movimientos < 0){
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

    int puntos = calcularpuntos(nivel, movimientos);
    string fechahoy = obtenerfecha();

    vector<Registro> lista = leerarchivo();
    bool encontrado = false;
    for(size_t i=0; i<lista.size(); i++){
        if(lista[i].nombre == nombrelimpio && lista[i].nivel == nivel){
            encontrado = true;
            if(puntos > lista[i].puntos){
                lista[i].movimientos = movimientos;
                lista[i].puntos = puntos;
                lista[i].fecha = fechahoy;
            }
            break;
        }
    }
    if(!encontrado){
        Registro reg;
        reg.nombre = nombrelimpio;
        reg.nivel = nivel;
        reg.movimientos = movimientos;
        reg.puntos = puntos;
        reg.fecha = fechahoy;
        lista.push_back(reg);
    }
    escribirarchivo(lista);
}

vector<Registro> Puntuaciones::cargarordenadas() const{
    vector<Registro> lista = leerarchivo(); 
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

    for(size_t i=0; i<lista.size() && i<limite; i++){
        cout << i+1 << ". " << lista[i].nombre << " | Nivel: " << lista[i].nivel << " | Movimientos: " << lista[i].movimientos 
             << " | Puntos: " << lista[i].puntos 
             << " | Fecha: " << lista[i].fecha << endl;
    }
}

