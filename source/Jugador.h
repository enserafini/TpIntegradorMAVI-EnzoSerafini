#pragma once
#include "raylib.h"
struct Jugador
{
	Sound salto;
	Vector2 posicion;
	Vector2 velocidad;
	Vector2 posicionAnterior;
	Texture2D textura;
	Color col;
	float ancho;
	float alto;
	float rotacion;
	float escala;
	float gravedad;
	bool enPlataforma;
	Jugador();
	~Jugador();
	void Actualizar();
	void Dibujar();
	void ChequearLimites();
	Rectangle GetHitbox();
};

