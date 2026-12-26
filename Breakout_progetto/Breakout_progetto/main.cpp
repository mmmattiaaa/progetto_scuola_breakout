#define IMM2D_WIDTH 1200
#define IMM2D_HEIGHT 800
#define IMM2D_SCALE 1

#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"

void run()
{
    Clear(Black);

    // TITOLO
    DrawString(600, 25, "BREAKOUT", "Arial", 36, White, true);

    // LINEA SOTTO IL TITOLO
    DrawLine(50, 85, 1150, 85, 2, DarkGray);

    // PALLINA
    int pallaX = 600;
    int pallaY = 700;
    int raggioPalla = 12;

    // TAVOLETTA
    int larghezzaTavoletta = 200;
    int altezzaTavoletta = 22;

    int tavolettaX = 500;
    int tavolettaY = 750;

    // DISEGNO DELLA PALLINA
    DrawCircle(
        pallaX,
        pallaY,
        raggioPalla,
        White
    );

    // DISEGNO DELLA TAVOLETTA
    DrawRectangle(
        tavolettaX,
        tavolettaY,
        larghezzaTavoletta,
        altezzaTavoletta,
        LightBlue,
        White
    );
}