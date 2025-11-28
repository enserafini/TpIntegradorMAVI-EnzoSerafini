#include "Jugador.h"
#include "raylib.h"

Jugador::Jugador() {
	salto = LoadSound("Sonidos/salto.mp3");
	textura = LoadTexture("Imagenes/personaje.png");
	gravedad = 1.0f;
	rotacion = 0.0f;
	escala = 0.1f;
	alto = textura.height * escala;
	ancho = textura.width * escala;
	posicion = { 0, 700 - alto };
	col = WHITE;
	velocidad = { 5.0f,0.0f };
	enPlataforma = true;
}

Jugador::~Jugador() {
	UnloadTexture(textura);
	UnloadSound(salto);
}


void Jugador::Dibujar() {
	DrawTextureEx(textura, posicion, rotacion, escala , col);
	/*DrawRectangleLinesEx(GetHitbox(), 1, RED);*/

}

void Jugador::Actualizar() {
	if (IsKeyDown(KEY_A)) {
		posicion.x -= velocidad.x;
	}
	if (IsKeyDown(KEY_D)) {
		posicion.x += velocidad.x;
	}
	
	if (IsKeyPressed(KEY_SPACE) && enPlataforma) {
		PlaySound(salto);
		velocidad.y = -20.0f;
		enPlataforma = false;
	}
	//Hice esto para que mi personaje no salte en el aire cuando cae de una plataforma, ya que parandose encima de ella se setea como true y
	//podia saltar de nuevo
	if (velocidad.y > 0) {
		enPlataforma = false;
	}
	posicion.y += velocidad.y;
	velocidad.y += gravedad;

	ChequearLimites();
	
}

void Jugador::ChequearLimites() {
	float limIzq = 0;
	float limDer = GetScreenWidth() - ancho;

	if (posicion.x <= limIzq) {
		posicion.x = limIzq;
	}
	if (posicion.x >= limDer) {
		posicion.x = limDer;
	}
}

Rectangle Jugador::GetHitbox() {
	return Rectangle{ posicion.x, posicion.y, float(ancho), float(alto) };
}
