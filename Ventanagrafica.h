
#ifndef VENTANAGRAFICA_H
#define VENTANAGRAFICA_H

#include <SFML/Graphics.hpp> 
#include <bits/stdc++.h> 
#include "Tablero.h"
#include "SolucionAStar.h"
#include "ModoJuego.h"
#include "Puntuaciones.h"

using namespace std; 

class Ventanagrafica{
    private: 
        sf::RenderWindow ventana; 
        sf::Font fuente; 
        bool fuentecargada; 

        Tablero tablero; 
        SolucionAStar solucionador; 
        Puntuaciones puntuaciones; 
        ModoJuego* modoactualptr;

        int nivel; 
        int movimientos; 
        int puntajeacumulado;
        int fichapistafila; 
        int fichapistacol; 

        string nombrejugador;
        string modoactual; 
        string mensajeestado; 
        string textopista; 
        string textoresumenpuntajes;

        bool escribiendonombres; 
        bool modoautoactivo;  

        vector<Tablero> rutasolucion; 
        size_t indicepaso; 
        
        sf::FloatRect areatablero;
        sf::FloatRect cajanombre; 
        sf::FloatRect btnnuevo;
        sf::FloatRect btnpista;
        sf::FloatRect btnauto;
        sf::FloatRect btnpaso;
        sf::FloatRect btnnivel;
        sf::FloatRect btnpuntajes; 

        void cargarfuentesistema(); 
        void calculargeometria(); 
        void limpiarpista(); 
        void mezclarnuevojuego(); 
        void generarpistaAStar(); 
        void iniciarresolucionauto(); 
        void avanzarpasoauto(); 
        void moverficha(int fila, int cola); 
        void moverpordireccion(int dfila, int dcol); 
        void registrarvictoriaenarchivo();
         void consultarpuntajestxt();

        void procesareventos(); 
        void manejarclic(float x, float y); 
        void manejartecla(sf::Keyboard::Key tecla); 
        void dibujar(); 
        void dibujarboton(const sf::FloatRect& rect, const string& etiqueta, sf::Color colorfondo, bool habilitado = true);
        void dibujartextocentrado(const string& texto, float cx, float cy, unsigned int tamano, sf::Color color, bool negrita = false); 
        
    public: 
        Ventanagrafica(int nivelinicial); 
        ~Ventanagrafica(); 
        void ejecutar(); 
}; 

#endif