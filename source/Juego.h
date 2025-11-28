#pragma once
#include "Jugador.h"
const int MENU = 0;
const int JUGANDO = 1;
const int PERDER = 2;
const int GANAR = 3;

class Juego
{
private:
	Sound boton;
	Sound muerte;
	Sound victoria;
	Texture2D plataforma;
	Texture2D enemigo;
	Texture2D lava;
	Texture2D meta;
	Texture2D jugar;
	Texture2D salir;
	Texture2D fondo;
	int estado;
	int contadorDeMuertes;
	bool cerrar;
	Jugador jugador;
	Rectangle plataformas[10];
	Rectangle metaHitbox;
	Rectangle lavaHitbox;
	Rectangle jugarHitbox;
	Rectangle salirHitbox;
	Rectangle enemigos[3];
	Vector2 velocidadEnemigo[3];
	int cantEnemigo;
	int cantidadPlataformas;
public:
	Juego();
	~Juego();
	void Actualizar();
	void Dibujar();
	void ChequearColisiones();
	void DibujoPro(Texture2D,Rectangle);
	void DibujarBoton();
	void EnemigosYPlataformas();
	bool GetState();
};

