
#include "SolucionAStar.h"
#include <bits/stdc++.h>

using namespace std; 

namespace {
    struct Nodo{
        Tablero estado; 
        int g; 
        int h; 
        int indicepadre;

        int f() const{
            return g+h; 
        }
    };

    struct compararnodo{
        bool operator()(const Nodo& a, const Nodo& b) const{
            return a.f() > b.f();
        }
    };

    string serializar(const Tablero& t){
        string clave; 
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                clave += char('0' + t.getvalor(i,j));
            }
        }
        return clave; 
    }
}

vector<Tablero> SolucionAStar::resolver(const Tablero& inicial, int limitenodos) const{
    if(inicial.esmeta()){
        return {inicial}; 
    }

    priority_queue<Nodo, vector<Nodo>, compararnodo> abierta; 
    set<string> cerrados; 
    vector<Nodo> explorados; 

    Nodo raiz; 
    raiz.estado = inicial; 
    raiz.g = 0; 
    raiz.h = inicial.distanciaman(); 
    raiz.indicepadre = -1; 

    abierta.push(raiz); 

    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, 1, -1};
    int expandidos = 0; 

    while(!abierta.empty() && expandidos < limitenodos){
        Nodo actual = abierta.top();
        abierta.pop(); 

        string claveactual = serializar(actual.estado); 
        if(cerrados.count(claveactual)){
            continue; 
        }

        cerrados.insert(claveactual);
        explorados.push_back(actual);
        int indiceactual = static_cast<int>(explorados.size()) -1; 
        expandidos++; 

        if(actual.estado.esmeta()){
            vector<Tablero> camino; 
            int cursor = indiceactual;
            while(cursor != -1){
                camino.push_back(explorados[cursor].estado);
                cursor = explorados[cursor].indicepadre; 
            }
        
            reverse(camino.begin(), camino.end()); 
            return camino; 
        }

        int fila0 = actual.estado.getfilavacia(); 
        int col0 = actual.estado.getcolvacia(); 

        for(int dir=0; dir<4; dir++){
            int filanueva = fila0 + df[dir]; 
            int colnueva = col0 + dc[dir];

            Tablero siguiente = actual.estado; 
            if(siguiente.moverficha(filanueva, colnueva)){
                string clavesig = serializar(siguiente);
                if(cerrados.count(clavesig)){
                    continue; 
                }

                Nodo hijo; 
                hijo.estado = siguiente; 
                hijo.g = actual.g +1; 
                hijo.h = siguiente.distanciaman(); 
                hijo.indicepadre = indiceactual; 
                abierta.push(hijo); 


            }
        }
    }

    return {}; 
}