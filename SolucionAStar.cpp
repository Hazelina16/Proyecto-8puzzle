
#include "SolucionAStar.h"
#include <bits/stdc++.h>

using namespace std; 

//Estructura que representa un estado del tablero dentro de la busqueda de A*
struct Nodo{
    Tablero estado; //configuracion actual de la matriz 3x3
        int g;   //costo acumulado desde el estado inicial hasta este nodo
        int h;   //estimacion de la distancia manhattan hasta la meta
        int indicepadre;  //indice del nodo padre para reconstruir el camino

        //costo total estimado f(n)=g(n)+h(n)
        int f() const{
        return g+h; 
    }
};

//compara los nodos para la cola de prioridad y ordena de menor a mayor f()
struct compararnodo{
    bool operator()(const Nodo& a, const Nodo& b) const{
    return a.f() > b.f();
    }
};

//convierte la matriz 3x3 en una cadena de texto para identificar estados unicos
string serializar(const Tablero& t){
    string clave = " "; 
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            clave += char('0' + t.getvalor(i,j));
        }
    }
    return clave; 
}

//sobrecarga: usa la meta estandar
vector<Tablero> SolucionAStar::resolver(const Tablero& inicial, int limitenodos) const{
    int metadefecto[3][3] = {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };

    return resolver(inicial, metadefecto, limitenodos);
}

//ejecuta el algoritmo a* desde la matriz inicial hasta la meta respetando el numero de nodos
vector<Tablero> SolucionAStar::resolver(const Tablero& inicial, const int meta[3][3], int limitenodos) const{
    if(inicial.esmeta(meta)){
        vector<Tablero> caminodirecto;
        caminodirecto.push_back(inicial); 
        return caminodirecto; 
    }

    priority_queue<Nodo, vector<Nodo>, compararnodo> abierta;  //esta es la frontera de nodos por explorar
    set<string> cerrados;   //estados serializados (ya visitados)
    vector<Nodo> explorados;  //historial de nodos expandidos para trazar la ruta

    //configura e inserta el nodo raiz (estado inicial)
    Nodo raiz; 
    raiz.estado = inicial; 
    raiz.g = 0; 
    raiz.h = inicial.distanciaman(meta); 
    raiz.indicepadre = -1; 

    abierta.push(raiz); 

    //desplazamientos posibles
    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int expandidos = 0; 

    //ciclo principal de A* miestras haya candidatos y no se supere el limite de nodos
    while(!abierta.empty() && expandidos < limitenodos){
        Nodo actual = abierta.top();
        abierta.pop(); 

        //omite el nodo si su estado ya fue procesado anteriormente 
        string claveactual = serializar(actual.estado); 
        if(cerrados.count(claveactual) > 0){
            continue; 
        }

        //marca el estado como visitado y lo guarda en el historial
        cerrados.insert(claveactual);
        explorados.push_back(actual);
        int indiceactual = static_cast<int>(explorados.size()) -1; 
        expandidos++; 

        //reconstruye el camino desde la meta hasta la raiz si ya se ha alcanzado la meta
        if(actual.estado.esmeta(meta)){
            vector<Tablero> camino; 
            int cursor = indiceactual;
            while(cursor != -1){
                camino.push_back(explorados[cursor].estado);
                cursor = explorados[cursor].indicepadre; 
            }
        
            //invierte el vector para que se vaya del inicio a la meta en orden
            reverse(camino.begin(), camino.end()); 
            return camino; 
        }

        //obtiene la posicion actual del espacio vacio para generar vecinos validos
        int fv = actual.estado.getfilavacia(); 
        int cv = actual.estado.getcolvacia(); 

        //genera los 4 posibles movimientos vecinos
        for(int dir=0; dir<4; dir++){
            int filanueva = fv + df[dir]; 
            int colnueva = cv + dc[dir];

            Tablero siguiente = actual.estado; 
            if(siguiente.moverficha(filanueva, colnueva)){
                string clavesig = serializar(siguiente);
                if(cerrados.count(clavesig) > 0){
                    continue; 
                }

                //crea y encola el nodo hijo con su costo g y la heuristica h
                Nodo hijo; 
                hijo.estado = siguiente; 
                hijo.g = actual.g +1; 
                hijo.h = siguiente.distanciaman(meta); 
                hijo.indicepadre = indiceactual; 
                abierta.push(hijo); 


            }
        }
    }

    //si no se encontro solucion dentro del limite regresa un vector vacio
    vector<Tablero> vacio; 
    return vacio; 
}