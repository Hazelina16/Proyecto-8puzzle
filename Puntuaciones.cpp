
#include "Puntuaciones.h"
#include <bits/stdc++.h>

using namespace std; 


//Convierte el nombre a minusculas
string minusculas(const string& texto){
    string resultado = texto; 
    for(size_t i=0; i<resultado.size(); i++){
        resultado[i] = static_cast<char>(tolower(static_cast<unsigned char>(resultado[i]))); 
    }
    return resultado; 
}

//Compara los nombres de los jugadores ignorando mayusculas
bool compararnombre(const string& a, const string& b){
    return minusculas(a) == minusculas(b); 
}

//Ordena los puntajes de mayor a menor, y luego por nombre si empatan 
bool compararmaymen(const Registro& a, const Registro& b){
    if(a.puntos != b.puntos){
        return a.puntos > b.puntos; 
    }

    return minusculas(a.nombre) < minusculas(b.nombre); 
}

Puntuaciones::Puntuaciones(const string& nombrearchivo){
    archivo = nombrearchivo; 
}

//Obtiene la fecha actual del sistema (AAAA-MM-DD)
string Puntuaciones::obtenerfecha() const{
    time_t tiempoactual = time(0); 
    tm* tiempo = localtime(&tiempoactual);

    if(tiempo== 0){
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


//Calcula los puntos obtenidos en base al nivel y el numero de movimientos
int Puntuaciones::calcularpuntos(int nivel, int movimientos) const {
    int base = 100; 
    if (nivel == 2){
        base = 200;
    }

    int penalizacion = movimientos * 5; 
    int total = base - penalizacion; 

    if(total < 10){
        total = 10; 
    }

    return total; 
}


//Lee el archivo de puntuaciones con los registros almacenados
vector<Registro> Puntuaciones::leerarchivo() const{
    vector<Registro> lista; 

    ifstream entrada(archivo); 
    if(!entrada.is_open()){
        return lista; 
    }

    Registro reg; 
    while(entrada >> reg.nombre >> reg.nivel >> reg.movimientos >> reg.puntos >> reg.fecha){
        lista.push_back(reg); 
    }

    entrada.close(); 
    return lista; 
}

//Escribe en el archivo todos los registros de puntuaciones
void Puntuaciones::escribirarchivo(const vector<Registro>& lista) const{
    ofstream salida(archivo); 
    if(!salida.is_open()){
        cout << "No fue posible abrir el archivo." << endl;
        return; 
    }

    for (size_t i=0; i<lista.size(); i++){
        salida << lista[i].nombre << " " << lista[i].nivel << " " << lista[i].movimientos 
               << " " << lista[i].puntos << " " << lista[i].fecha << endl;
    }

    salida.close(); 
}

//Guarda y acumulas los puntos para el mismo jugador respetando los niveles
void Puntuaciones::guardarpuntos(const string& nombre, int nivel, int movimientos){
    if(movimientos < 0){
        return;
    }

    string nombrelimpio = nombre; 
    if(nombrelimpio.empty()){
        nombrelimpio = "Anonimo";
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
        if(compararnombre(lista[i].nombre, nombrelimpio) && lista[i].nivel == nivel){
            lista[i].puntos = lista[i].puntos +puntos; 
            lista[i].movimientos = lista[i].movimientos + movimientos; 
            lista[i].fecha = fechahoy;
            encontrado = true;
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

//Muestra en pantalla los mejores puntajes
void Puntuaciones::mostrartop(int limite) const{
    vector<Registro> lista = cargarordenadas(); 

    cout << "TABLA DE PUNTUACIONES (+ a -)" << endl;
    if(lista.empty()){
        cout << "Todavia no hay puntuaciones guardadas. " << endl;
        return; 
    }

    for(size_t i=0; i<lista.size() && i<static_cast<size_t>(limite); i++){
        cout << i+1 << ". " << lista[i].nombre << " | Nivel: " << lista[i].nivel 
             << " | Movimientos: " << lista[i].movimientos 
             << " | Puntos: " << lista[i].puntos 
             << " | Fecha: " << lista[i].fecha << endl;
    }
}

