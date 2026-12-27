#define IMM2D_WIDTH 1200
#define IMM2D_HEIGHT 800
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "BREAKOUT"
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"

void run()
{
    // DATI PALLINA
    int pallaX = 600;
    int pallaY = 430;
    int raggioPalla = 12;

    // VELOCITA' PALLINA
    int velocitaX = 5;
    int velocitaY = -4;

    // DATI TAVOLETTA
    int larghezzaTavoletta = 180;
    int altezzaTavoletta = 22;

    int tavolettaX = 510;
    int tavolettaY = 710;

    // LIMITI CAMPO
    int limiteSinistro = 40;
    int limiteDestro = 1160;
    int limiteAlto = 145;
    int limiteBasso = 760;

    // BUFFER
    UseDoubleBuffering(true);

    // CICLO DEL GIOCO
    while (true)
    {
        // MOVIMENTO PALLINA
        pallaX = pallaX + velocitaX;
        pallaY = pallaY + velocitaY;

        // RIMBALZO SINISTRA
        if (pallaX <= limiteSinistro + raggioPalla)
        {
            pallaX = limiteSinistro + raggioPalla;
            velocitaX = -velocitaX;
        }

        // RIMBALZO DESTRA
        if (pallaX >= limiteDestro - raggioPalla)
        {
            pallaX = limiteDestro - raggioPalla;
            velocitaX = -velocitaX;
        }

        // RIMBALZO IN ALTO
        if (pallaY <= limiteAlto + raggioPalla)
        {
            pallaY = limiteAlto + raggioPalla;
            velocitaY = -velocitaY;
        }

        // RIMBALZO IN BASSO TEMPORANEO
        if (pallaY >= limiteBasso - raggioPalla)
        {
            pallaY = limiteBasso - raggioPalla;
            velocitaY = -velocitaY;
        }

        // PULIZIA SCHERMO
        Clear(Black);

        // TITOLO
        DrawString(
            600, 0,
            "BREAKOUT",
            "Impact", 45,
            LightBlue, true
        );

        // SOTTOTITOLO
        DrawString(
            600, 80,
            "DISTRUGGI TUTTI I MATTONCINI!",
            "Consolas", 20,
            White, true
        );

        // CAMPO DI GIOCO
        DrawRectangle(
            40, 145,
            1120, 615,
            Transparent,
            DarkGray
        );

        // DISEGNO PALLINA
        DrawCircle(
            pallaX,
            pallaY,
            raggioPalla,
            White
        );

        // DISEGNO TAVOLETTA
        DrawRectangle(
            tavolettaX,
            tavolettaY,
            larghezzaTavoletta,
            altezzaTavoletta,
            LightBlue,
            White
        );

        // MOSTRA IL DISEGNO
        Present();

        // ATTESA
        Wait(12);
    }
}
