#include "Juego.h"
#include "raylib.h"
#include "Jugador.h"
#include <string>
#include <iostream>
using namespace std;

Juego::Juego() {
	estado = MENU;
    cerrar = false;
    contadorDeMuertes = 0;
    boton = LoadSound("Sonidos/boton.mp3");
    muerte = LoadSound("Sonidos/muerte.mp3");
    victoria = LoadSound("Sonidos/victoria.mp3");
    plataforma = LoadTexture("Imagenes/plataforma.png");
    enemigo = LoadTexture("Imagenes/enemigo.png");
    lava = LoadTexture("Imagenes/lava2.png");
    meta = LoadTexture("Imagenes/portal.png");
    jugar = LoadTexture("Imagenes/jugar.png");
    salir = LoadTexture("Imagenes/salir.png");
    fondo = LoadTexture("Imagenes/fondito.png");
    cantEnemigo = 0;
    enemigos[cantEnemigo++] = {0,200,40,30};
    enemigos[cantEnemigo++] = { 700,350,40,30 };
    enemigos[cantEnemigo++] = { 1500,550,40,30 };
    for (int i = 0; i < cantEnemigo; i++) {
        velocidadEnemigo[i] = { 20.0f, 0.0f };
    }
    cantidadPlataformas = 0;
    metaHitbox = { float(GetScreenWidth()) - 100, 620, 60, 90 };
    lavaHitbox = { 0, 720, float(GetScreenWidth()), 30};
    plataformas[cantidadPlataformas++] = { 0, 700, 100, 20 };
    plataformas[cantidadPlataformas++] = { 200, 600, 70, 20 };
    plataformas[cantidadPlataformas++] = { 400, 450, 70, 20 };
    plataformas[cantidadPlataformas++] = {600, 600, 70, 20};
    plataformas[cantidadPlataformas++] = {800, 400, 70, 20};
    plataformas[cantidadPlataformas++] = {1000, 300, 70, 20};
    plataformas[cantidadPlataformas++] = { 1200, 600, 70, 20 };
    plataformas[cantidadPlataformas++] = { 1500, 700, float(GetScreenWidth()) - 1500, 20};
}


Juego::~Juego() {
    UnloadTexture(plataforma);
    UnloadTexture(enemigo);
    UnloadTexture(lava);
    UnloadTexture(meta);
    UnloadTexture(jugar);
    UnloadTexture(salir);
    UnloadTexture(fondo);
    UnloadSound(boton);
    UnloadSound(muerte);
    UnloadSound(victoria);
 
}


void Juego::Actualizar() {
	if (estado == JUGANDO) {
        jugador.posicionAnterior = jugador.posicion;
		jugador.Actualizar();

        for (int i = 0; i < cantEnemigo; i++) {
        enemigos[i].x += velocidadEnemigo[i].x;
        if (enemigos[i].x < 0) {
            enemigos[i].x = 0;
            velocidadEnemigo[i].x *= -1;
        }
        else if (enemigos[i].x + enemigos[i].width >= GetScreenWidth()) {
            enemigos[i].x = GetScreenWidth() - enemigos[i].width;
            velocidadEnemigo[i].x *= -1;
        }
        }
		ChequearColisiones();
    }

    else if (estado == PERDER || estado == GANAR) {
        if (IsKeyPressed(KEY_R)) {
            //restart
            jugador.posicion.x = 0.0f;
            jugador.posicion.y = 700 - jugador.alto;
            jugador.velocidad.y = 0.0f;
            jugador.enPlataforma = true;
            estado = JUGANDO;
        }
    }
}


void Juego::Dibujar() {

    if (estado == MENU)
    {
        // Escalo el fondo para que llene toda la ventana, tenga el tamaño que tenga
        Rectangle ubicacion = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
        DibujoPro(fondo, ubicacion);
        DibujarBoton();
        Vector2 mouseUbi = GetMousePosition();

        if (CheckCollisionPointRec(mouseUbi, jugarHitbox) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            PlaySound(boton);
            estado = JUGANDO;
            cout << "Click en boton jugar" << endl;

        }
        else if (CheckCollisionPointRec(mouseUbi, salirHitbox) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            PlaySound(boton);
            cerrar = true;
            cout << "Click en boton salir" << endl;
        }


    }
    else {
        Color bg;
        if (!jugador.enPlataforma) {
            bg = BLACK; //Cuando saltamos cambia de color el fondo (efecto)
        }
        else {
            bg = { 46,0,34,255 };
        }

        ClearBackground(bg);
        jugador.Dibujar();
        EnemigosYPlataformas();
        DrawText("Trabajo Practico Integrador Enzo Serafini", 0, 0, 25, DARKPURPLE);
        DrawText("Coordenadas: ", 0, 35, 25, DARKPURPLE);
        DrawText(TextFormat("X: %.2f", jugador.posicion.x), 0, 65, 25, DARKPURPLE);
        DrawText(TextFormat("Y: %.2f", jugador.posicion.y), 0, 85, 25, DARKPURPLE);
        DrawText(TextFormat("Contador De Muertes: %i", contadorDeMuertes), 0, 125, 25, DARKPURPLE);
        
        if (estado == PERDER) {
            char texto[] = { "Has perdido, presiona 'R' para reiniciar" };
            float tamanoTexto = MeasureText(texto, 30);
            DrawText(texto, (GetScreenWidth() - tamanoTexto) / 2, 30, 30, DARKPURPLE);
        }
        else if (estado == GANAR) {
            char texto1[] = { "Felicidades, llegaste a la meta!" };
            char texto2[] = { "Presione 'R' para volver a jugar" };
            float tamanoTexto1 = MeasureText(texto1, 30);
            float tamanoTexto2 = MeasureText(texto2, 30);
            DrawText(texto1, (GetScreenWidth() - tamanoTexto1) / 2, 30, 30, DARKPURPLE);
            DrawText(texto2, (GetScreenWidth() - tamanoTexto2) / 2, 70, 30, DARKPURPLE);
            contadorDeMuertes = 0;
            //Reinicio de contador al ganar, por si decide volver a jugar

        }


    }

    /*Para dibujar las texturas preferi usar DrawTexturePro para poder estirar las texturas al tamaño de sus hitbox
    en porcionDeTextura decido cuanto tomar de la imagen original, en ambos casos tomo la imagen completa
    con ubicacion ya tengo los rectangulos creados donde al recorrer el bucle me creara todos con sus respectivas posiciones dadas en el constructor
    el origen lo pongo en 0.0 ya que no pretendo hacer ninguna rotacion y aparte me permite que quede bien alineado con la hitbox y asi no tener fallos en
    las colisiones*/

}


void Juego::ChequearColisiones() {
   
    
    if (CheckCollisionRecs(jugador.GetHitbox(), metaHitbox)) {
        PlaySound(victoria);
        estado = GANAR;
    }
    for (int i = 0; i < cantEnemigo; i++) {
        if (CheckCollisionRecs(jugador.GetHitbox(), enemigos[i])) {
            PlaySound(muerte);
            estado = PERDER;
            contadorDeMuertes++;
        }
    }
    for (int i = 0; i < cantidadPlataformas; i++) {
    if (CheckCollisionRecs(jugador.GetHitbox(), plataformas[i])) {
        float antIzq = jugador.posicionAnterior.x + jugador.ancho;
        float antDer = jugador.posicionAnterior.x;
        float antArr = jugador.posicionAnterior.y + jugador.alto;
        float antAba = jugador.posicionAnterior.y;

        float limIzq = plataformas[i].x;
        float limDer = plataformas[i].x + plataformas[i].width;
        float limArr = plataformas[i].y;
        float limAba = plataformas[i].y + plataformas[i].height;

        if (antArr <= limArr) {
            jugador.posicion.y = limArr - jugador.alto;
            jugador.velocidad.y = 0;
            jugador.enPlataforma = true;
        }
        else if (antAba >= limAba) {
            jugador.posicion.y = limAba;
            jugador.velocidad.y = 0;
        }
        else {
            if (antIzq <= limIzq) {
                jugador.posicion.x = limIzq - jugador.ancho;
            }
            else if (antDer >= limDer) {
                jugador.posicion.x = limDer;
            }
        }
        break;
    }
    }
    if (CheckCollisionRecs(jugador.GetHitbox(), lavaHitbox)) {
        PlaySound(muerte);
        estado = PERDER;
        contadorDeMuertes++;
    }
}


//Cree esta funcion para no repetir codigo y simplificar los DrawTexturePro
void Juego::DibujoPro(Texture2D textura,Rectangle ubicacion) {
    Vector2 origen = { 0.0f,0.0f };
    float rotacion = 0.0f;
    Rectangle pdt = { 0,0,(float)textura.width,(float)textura.height };
    DrawTexturePro(textura, pdt, ubicacion, origen, rotacion, WHITE);
}


void Juego::DibujarBoton() {
    float botonW = 150.0f;
    float botonH = 150.0f;
    float centroX = GetScreenWidth() / 2.0f;
    float centroY = GetScreenHeight() / 2.0f;
    float separacion = 50.0f;

    jugarHitbox = { centroX - botonW / 2, centroY - botonH - separacion / 2, botonW, botonH };
    salirHitbox = { centroX - botonW / 2, centroY + separacion / 2, botonW, botonH };
    DibujoPro(jugar, jugarHitbox);
    DibujoPro(salir, salirHitbox);
}


void Juego::EnemigosYPlataformas(){
    

    for (int i = 0; i < cantEnemigo; i++) {
        // hitbox 
        //DrawRectangleLinesEx(enemigos[i], 1, RED);
        DibujoPro(enemigo, enemigos[i]);
    }
    for (int i = 0; i < cantidadPlataformas; i++) {
        // hitbox
        //DrawRectangleLinesEx(plataformas[i], 1, GRAY);                                         
        DibujoPro(plataforma, plataformas[i]);
    }

    DibujoPro(meta, metaHitbox);
    DibujoPro(lava, lavaHitbox);

}


//Para que me devuelva el estado asi luego ponerlo como condicion en el GameLoop de main.cpp, si se toca el boton salir, tambien cerrara el juego
bool Juego::GetState() {
    return cerrar;
}