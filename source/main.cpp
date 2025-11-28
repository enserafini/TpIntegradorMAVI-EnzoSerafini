#ifndef NDEBUG
#include <vld.h>

#endif
#include "Juego.h"
#include "raylib.h"

int main(void)
{
    InitWindow(1650, 750, "Trabajo Practico Integrador");
    InitAudioDevice();

    SetTargetFPS(60);
    Juego g1;

    while (!WindowShouldClose() && !g1.GetState())
    {
        BeginDrawing();
        g1.Actualizar();
        g1.Dibujar();
        


        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

