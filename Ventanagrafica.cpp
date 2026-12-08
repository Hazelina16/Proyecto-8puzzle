
#include "Ventanagrafica.h"
#include <bits/stdc++.h> 

Ventanagrafica::Ventanagrafica(int nivelinicial):ventana(sf::VideoMode({920, 600}), "8-PUZZLE"), puntuaciones("puntuaciones.txt"){
    fuentecargada = false; 
    if(nivelinicial == 2) {
        nivel =2; 
    } else {
        nivel =1; 
    }

    movimientos =0; 
    puntajeacumulado =0; 
    nombrejugador = "Player1"; 
    escribiendonombres = false;  
    modoactual = "manual";
    modoactualptr = nullptr; 

    fichapistafila =-1; 
    fichapistacol =-1; 
    indicepaso =0; 
    modoautoactivo = false; 

    mensajeestado = "USA w/a/s/d para mover tu ficha o haz clic en ella"; 
    textopista = "PRESIONA 'PISTA' PARA RECIBIR AYUDA";
    textoresumenpuntajes = "VISITA LAS PUNTUACIONES";

    ventana.setFramerateLimit(60); 
    srand((unsigned int) time(nullptr)); 
    
    cargarfuentesistema(); 
    calculargeometria(); 
    mezclarnuevojuego(); 
}

Ventanagrafica::~Ventanagrafica(){
    if(modoactualptr != nullptr){
        delete modoactualptr; 
        modoactualptr = nullptr; 
    }
}

void Ventanagrafica::registrarvictoriaenarchivo() {
    int puntosganados = puntuaciones.calcularpuntos(nivel, movimientos);
    puntajeacumulado = puntajeacumulado + puntosganados; 
    puntuaciones.guardarpuntos(nombrejugador, nivel, movimientos); 
    
    if(modoactualptr != nullptr){
        modoactualptr->mostrarinfo(); 
    }
    textoresumenpuntajes = "JUGADOR: " + nombrejugador + " | +" + std::to_string(puntosganados) + " pts (TOTAL: " + std::to_string(puntajeacumulado) + ")";
}

void Ventanagrafica::consultarpuntajestxt() {
    vector<Registro> registros = puntuaciones.cargarordenadas(); 
    int totalarchivo =0; 
    int partidadjugador =0; 

    for(size_t i=0; i<registros.size(); i++){
        if(registros[i].nombre == nombrejugador){
            totalarchivo = totalarchivo+registros[i].puntos;
            partidadjugador++;
        }
    }
    
    puntajeacumulado = totalarchivo; 
    textoresumenpuntajes = "JUGADOR: " + nombrejugador + " | PUNTAJE ACUMULADO: " + std::to_string(puntajeacumulado);
    mensajeestado = "Mostrando puntuaciones de " + nombrejugador + ".";
}

void Ventanagrafica::cargarfuentesistema(){
    if(fuente.openFromFile("C:/Windows/Fonts/newtimesromanitalic.ttf")){
        fuentecargada = true; 
    } else if(fuente.openFromFile("C:/Windows/Fonts/arial.ttf")){
        fuentecargada = true; 
    } else if (fuente.openFromFile("C:/Windows/Fonts/calibri.ttf")){
        fuentecargada = true; 
    }
}

void Ventanagrafica::calculargeometria(){
    areatablero = sf::FloatRect({55.f, 95.f}, {420.f, 420.f}); 
    cajanombre = sf::FloatRect({55.f, 68.f}, {420.f, 36.f}); 

    float xPanel = 525.f; 
    float anchobtn = 340.f; 
    float altobtn = 46.f; 
    float sep = 58.f; 
    float yini = 140.f; 

    btnnuevo = sf::FloatRect({xPanel, yini}, {anchobtn, altobtn}); 
    btnpista = sf::FloatRect({xPanel, yini + sep}, {anchobtn, altobtn}); 
    btnauto = sf::FloatRect({xPanel, yini + sep*2.f}, {anchobtn, altobtn}); 
    btnpaso = sf::FloatRect({xPanel, yini + sep*3.f}, {anchobtn, altobtn}); 
    btnnivel = sf::FloatRect({xPanel, yini + sep*4.f}, {anchobtn, altobtn});
    btnpuntajes = sf::FloatRect({xPanel, yini + sep*5.f}, {anchobtn, altobtn});
}

void Ventanagrafica::limpiarpista(){
    fichapistafila =-1; 
    fichapistacol =-1; 
}

void Ventanagrafica::mezclarnuevojuego(){
    tablero.mezclarnivel(nivel); 
    movimientos =0; 
    modoactual = " MANUAL "; 
    modoautoactivo =false; 
    rutasolucion.clear(); 
    indicepaso =0; 
    limpiarpista(); 
    textopista = "PRESIONA 'PISTA' PARA RECIBIR UNA"; 
    mensajeestado = "NUEVO JUEGO LISTO!"; 
}

void Ventanagrafica::generarpistaAStar(){
    if(tablero.esmeta()){
        mensajeestado = "EL TABLERO YA HA SIDO RESUELTO"; 
        return; 
    }

    vector<Tablero> camino = solucionador.resolver(tablero); 
    if(camino.size() >=2){
        int fvsig = camino[1].getfilavacia(); 
        int cvsig = camino[1].getcolvacia(); 
        int nimficha = tablero.getvalor(fvsig, cvsig); 

        fichapistafila = fvsig; 
        fichapistacol = cvsig; 
        textopista = "PISTA: mueve la ficha [" + to_string(nimficha) + "] al espacio vacio"; 
    } else {
        limpiarpista(); 
        textopista = "PISTA: no se pudo generar una pista"; 
    }
}

void Ventanagrafica::iniciarresolucionauto(){
    if(tablero.esmeta()){
        modoautoactivo = false; 
        rutasolucion.clear(); 
        mensajeestado = "EL TABLERO YA HA SIDO RESUELTO"; 
        return; 
    }

    rutasolucion = solucionador.resolver(tablero, 150000); 
    if(rutasolucion.size() >= 2){
        indicepaso=1; 
        modoautoactivo=true; 
        modoactual = " AUTOMATICO "; 
        limpiarpista(); 
        int totalpasos = (int)rutasolucion.size()-1; 
        mensajeestado="SOLUCION ENCONTRADA EN " + to_string(totalpasos) + " PASOS"; 

    } else{ 
        modoautoactivo=false; 
        rutasolucion.clear(); 
        mensajeestado = "NO SE ENCONTRO SOLUCION DENTRO DEL LIMITE DE NODO"; 
    }
}

void Ventanagrafica::avanzarpasoauto(){
    if(!modoautoactivo || indicepaso >= rutasolucion.size()){
        mensajeestado = "YA NO QUEDAN PASOS"; 
        return; 
    }

    tablero = rutasolucion[indicepaso];
    movimientos++;
    int totalpasos = (int)rutasolucion.size() -1; 

    if(indicepaso + 1<rutasolucion.size()){
        indicepaso++; 
        mensajeestado="PASO " + to_string(movimientos) + " DE " + to_string(totalpasos); 
    } else{
        modoautoactivo = false;
        mensajeestado="SE RESOLVIO EN " + to_string(movimientos) + " MOVIMIENTOS"; 
        textopista="COMPLETADO"; 
    }
}

void Ventanagrafica::moverficha(int fila, int col){
    if(tablero.moverficha(fila, col)){
        movimientos++; 
        modoautoactivo = false; 
        rutasolucion.clear(); 
        limpiarpista(); 

        if(tablero.esmeta()){
            mensajeestado="FELICIDADES HAS GANADO!"; 
            if(modoactual == " MANUAL"){
                registrarvictoriaenarchivo(); 
            }
        } else {
            mensajeestado="MOVIMIENTO  " + to_string(movimientos); 
        }

    } else{
        mensajeestado = "SOLO PUEDES MOVER FICHAS AL COSTADO DEL ESPACIO VACIO"; 
    }
}

void Ventanagrafica::moverpordireccion(int dfila, int dcol){
    int fila = tablero.getfilavacia() + dfila;
    int col = tablero.getcolvacia() + dcol; 
    moverficha(fila, col); 
}

void Ventanagrafica::procesareventos(){
    while(const auto evento = ventana.pollEvent()){
        if(evento->is<sf::Event::Closed>()){
            ventana.close();
        }

        if(const auto* textoEvento = evento->getIf<sf::Event::TextEntered>()){
            if(escribiendonombres){
                char32_t c = textoEvento->unicode;
                if(c == 8){
                    if(!nombrejugador.empty()){
                        nombrejugador.pop_back();
                    }
                } else if(c == 13 || c == 10 ){
                    if(nombrejugador.empty()){
                        nombrejugador = "Player1";
                    }
                    escribiendonombres = false;
                    mensajeestado = "NOMBRE GUARDADO!";
                }else if (c >= 32 && c<127){
                    if(nombrejugador.size()<16){
                        nombrejugador.push_back((char) c);
                    }
                }
            }
        }

        if(const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()){
            if(clic->button == sf::Mouse::Button::Left){
                manejarclic((float)clic->position.x, (float)clic->position.y); 
            }
        }
        if(const auto* tecla= evento->getIf<sf::Event::KeyPressed>()){
            if(!escribiendonombres){
                manejartecla(tecla->code); 
            }
        }
    }
}

void Ventanagrafica::manejarclic(float x, float y){
    sf::Vector2f punto(x, y); 

    if(cajanombre.contains(punto)){
        escribiendonombres = true; 
        mensajeestado = "PRESIONA ENTER AL TERMINAR TU NOMBRE"; 
        return; 
    }else{
        escribiendonombres = false; 
    }
    if(btnnuevo.contains(punto)){
        mezclarnuevojuego(); 
        return;
    }
    if(btnpista.contains(punto)){
        generarpistaAStar(); 
        return;
    }
    if (btnauto.contains(punto)) {
        iniciarresolucionauto();
        return;
    }
    if (btnpaso.contains(punto) && modoautoactivo) {
        avanzarpasoauto();
        return;
    }
    if(btnnivel.contains(punto)){
        if(nivel==2){
            nivel ==2;
        } else {
            nivel==1;
        }
        mezclarnuevojuego();
        return;
    }
    if(btnpuntajes.contains(punto)){
        consultarpuntajestxt(); 
        return; 
    }

    if(areatablero.contains(punto)){
        float tamcelda = areatablero.size.x / 3.f;
        int col = (int)((x-areatablero.position.x) / tamcelda); 
        int fila = (int)((y-areatablero.position.y)/ tamcelda); 
        if(fila>=0 && fila<3 && col>=0 && col<3){
            moverficha(fila, col); 
        }
    }
}

void Ventanagrafica::manejartecla(sf::Keyboard::Key tecla){
    if(tecla == sf::Keyboard::Key::W || tecla == sf::Keyboard::Key::Up){
        moverpordireccion(-1, 0); 
    } else if (tecla == sf::Keyboard::Key::S || tecla == sf::Keyboard::Key::Down){
        moverpordireccion(1, 0); 
    } else if(tecla == sf::Keyboard::Key::A || tecla == sf::Keyboard::Key::Left){
        moverpordireccion(0, -1); 
    } else if(tecla == sf::Keyboard::Key::D || tecla == sf::Keyboard::Key::Right){
        moverpordireccion(0, 1); 
    } else if(tecla == sf::Keyboard::Key::H){
        generarpistaAStar(); 
    } else if(tecla == sf::Keyboard::Key::N){
        mezclarnuevojuego(); 
    }
}

void Ventanagrafica::dibujartextocentrado(const string& texto, float cx, float cy, unsigned int tamano, sf::Color color, bool negrita){
    if(!fuentecargada){
        return;
    }
    sf::Text txt(fuente, texto, tamano); 
    txt.setFillColor(color); 
    if(negrita){
        txt.setStyle(sf::Text::Bold); 
    }
    sf::FloatRect b=txt.getLocalBounds();
    txt.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f}); 
    txt.setPosition({cx, cy});
    ventana.draw(txt); 
}

void Ventanagrafica::dibujarboton(const sf::FloatRect& rect, const string& etiqueta, sf::Color colorfondo, bool habilitado){
    sf::RectangleShape caja(rect.size); 
    caja.setPosition(rect.position); 
    if(habilitado){
        caja.setFillColor(colorfondo);
    } else {
        caja.setFillColor(sf::Color(65, 72, 88)); 
    }
    caja.setOutlineThickness(2.f); 
    if(habilitado){
        caja.setOutlineColor(sf::Color(110, 125, 155));
    } else{
        caja.setOutlineColor(sf::Color(50, 56, 70)); 
    }
    ventana.draw(caja);

    float centrox = rect.position.x + rect.size.x /2.f; 
    float centroy = rect.position.y + rect.size.y /2.f; 

    sf::Color colorTexto; 
    if(habilitado){
        colorTexto = sf::Color::White; 
    } else {
        colorTexto = sf::Color(175, 185, 205); 
    }

    dibujartextocentrado(etiqueta, centrox, centroy, 18, colorTexto, true); 
}

void Ventanagrafica::dibujar(){
    ventana.clear(sf::Color(172, 200, 255)); 
    dibujartextocentrado("8-PUZZLE", 460.f, 36.f, 28, sf::Color::White, true); 

    string info = "MODO: " + modoactual; 
    info = info + " | NIVEL: " + to_string(nivel); 
    info = info + "| MOVIMIENTOS: " + to_string(movimientos); 

    dibujartextocentrado(info, 460.f, 68.f, 16, sf::Color::White, false); 

    //tablero 
    sf::RectangleShape marco({areatablero.size.x + 20.f, areatablero.size.y +20.f}); 
    marco.setPosition({areatablero.position.x - 10.f, areatablero.position.y - 10.f}); 
    marco.setFillColor(sf::Color(222, 131, 155)); 
    marco.setOutlineThickness(2.f);
    marco.setOutlineColor(sf::Color(222, 131, 155));
    ventana.draw(marco);

    float tamcelda = areatablero.size.x/ 3.f; 
    float margen = 8.f; 

    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            int valor = tablero.getvalor(i, j); 
            float xcelda = areatablero.position.x + j*tamcelda + margen;
            float ycelda = areatablero.position.y + i*tamcelda + margen; 
            float lado = tamcelda - margen*2.f; 

            float radio = lado / 2.f; 
            sf::CircleShape ficha(radio); 
            ficha.setPosition({xcelda, ycelda}); 

            if(valor == 0){
                ficha.setFillColor(sf::Color(179, 186, 199));
                ficha.setOutlineThickness(1.f);
                ficha.setOutlineColor(sf::Color(179, 186, 199));
                ventana.draw(ficha); 
            } else{
                int esperado = i*3 + j + 1;

                //fichas
                sf::Color colorficha; 
                sf::Color colorlinea;
                if(valor == esperado){
                    colorficha = sf::Color(253, 248, 204);
                    colorlinea = sf::Color(253, 248, 204);
                } else { 
                    colorficha = sf::Color(255, 246, 156);
                    colorlinea = sf::Color(255, 246, 156);
                }

                if(i == fichapistafila && j == fichapistacol){
                    colorficha = sf::Color(201, 226, 255);
                    colorlinea = sf::Color(201, 226, 255);
                }
                
                ficha.setFillColor(colorficha); 
                ficha.setOutlineThickness(2.f); 
                ficha.setOutlineColor(colorlinea); 
                ventana.draw(ficha); 

                string textonumero = to_string(valor); 
                float centrofichax = xcelda + lado /2.f; 
                float centrofichay = ycelda + lado/2.f; 

                dibujartextocentrado(textonumero, centrofichax, centrofichay, 38, sf::Color(164, 164, 164), true); 
            }
        }
    }

    //panel derecho
    sf::RectangleShape panel({370.f, 440.f}); 
    panel.setPosition({510.f, 85.f});
    panel.setFillColor(sf::Color(222, 131, 155));
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(sf::Color(222, 131, 155));
    ventana.draw(panel);

    // caja para escribir el nombre del jugador
    sf::RectangleShape cuadronombre(cajanombre.size);
    cuadronombre.setPosition(cajanombre.position);
    cuadronombre.setFillColor(sf::Color(255, 224, 188));
    cuadronombre.setOutlineThickness(2.f);
    if (escribiendonombres) {
        cuadronombre.setOutlineColor(sf::Color(255, 224, 188));
    } else {
        cuadronombre.setOutlineColor(sf::Color(255, 224, 188));
    }
    ventana.draw(cuadronombre);

    std::string etiquetanombre = "JUGADOR: " + nombrejugador;
    if (escribiendonombres) {
        etiquetanombre = etiquetanombre + "_";
    }
    float centronombreX = cajanombre.position.x + cajanombre.size.x / 2.f;
    float centronombreY = cajanombre.position.y + cajanombre.size.y / 2.f;

    dibujartextocentrado(etiquetanombre, centronombreX, centronombreY, 16, sf::Color::White, true);

    dibujartextocentrado("CONTROLES", 695.f, 112.f, 18, sf::Color::White, true); 
    dibujarboton(btnnuevo, "NUEVO JUEGO (n)", sf::Color(168, 221, 255), true); 
    dibujarboton(btnpista, "PISTA (h)", sf::Color(218, 181, 236), true); 
    dibujarboton(btnauto, "RESOLVER AUTO (A*)", sf::Color(168, 221, 255), true); 
    dibujarboton(btnpaso,  "SIGUIENTE PASO AUTO: ", sf::Color(218, 181, 236), modoautoactivo);
    dibujarboton(btnnivel, "NIVEL ACTUAL: " + std::to_string(nivel), sf::Color(168, 221, 255), true);

    //barra inferior de estado
    sf::RectangleShape barra({825.f, 52.f});
    barra.setPosition({45.f, 535.f});
    barra.setFillColor(sf::Color(222, 131, 155));
    barra.setOutlineThickness(1.5f);
    barra.setOutlineColor(sf::Color(222, 131, 155));
    ventana.draw(barra);

    dibujartextocentrado(mensajeestado, 457.5f, 550.f, 15, sf::Color::White, true); 
    dibujartextocentrado(textopista, 457.5f, 572.f, 14, sf::Color::White, false); 
    ventana.display(); 
}

void Ventanagrafica::ejecutar(){
    while(ventana.isOpen()){
        procesareventos(); 
        dibujar(); 
    }
}
