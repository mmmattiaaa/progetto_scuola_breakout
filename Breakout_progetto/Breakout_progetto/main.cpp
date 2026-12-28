
#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 850
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "BREAKOUT"
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"

void run()
{
    // DATI PALLINA
    int pallaX = 550;
    int pallaY = 480;
    int raggioPalla = 14;

    // VELOCITA' PALLINA
    int velocitaX = 3;
    int velocitaY = -2;

    // DATI TAVOLETTA
    int larghezzaTavoletta = 140;
    int altezzaTavoletta = 24;

    int tavolettaX = 455;
    int tavolettaY = 790;

    // TRASCINAMENTO TAVOLETTA
    int trascinamentoTavoletta = 0;
    int distanzaMouseTavoletta = 0;

    // VELOCITA' TAVOLETTA
    int velocitaTavoletta = 5;

    // LIMITI CAMPO
    int limiteSinistro = 225;
    int limiteDestro = 875;
    int limiteAlto = 150;
    int limiteBasso = 825;

    // BUFFER
    UseDoubleBuffering(true);

    // CICLO DEL GIOCO
    while (true)
    {
        // POSIZIONE MOUSE
        int posizioneMouseX = MouseX();
        int posizioneMouseY = MouseY();

        // CLICK SULLA TAVOLETTA
        if (LeftMousePressed() && trascinamentoTavoletta == 0)
        {
            if (posizioneMouseX >= tavolettaX &&
                posizioneMouseX <= tavolettaX + larghezzaTavoletta &&
                posizioneMouseY >= tavolettaY &&
                posizioneMouseY <= tavolettaY + altezzaTavoletta)
            {
                trascinamentoTavoletta = 1;
                distanzaMouseTavoletta = posizioneMouseX - tavolettaX;
            }
        }

        // MOVIMENTO CON IL MOUSE
        if (LeftMousePressed() && trascinamentoTavoletta == 1)
        {
            if (posizioneMouseX != -1)
            {
                tavolettaX = posizioneMouseX - distanzaMouseTavoletta;
            }
        }

        // RILASCIO MOUSE
        if (LeftMousePressed() == false)
        {
            trascinamentoTavoletta = 0;
        }

        // MOVIMENTO CON LE FRECCE
        if (trascinamentoTavoletta == 0)
        {
            if (GetAsyncKeyState(VK_LEFT) & 0x8000)
            {
                tavolettaX = tavolettaX - velocitaTavoletta;
            }

            if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
            {
                tavolettaX = tavolettaX + velocitaTavoletta;
            }
        }

        // LIMITI TAVOLETTA
        if (tavolettaX < limiteSinistro)
        {
            tavolettaX = limiteSinistro;
        }

        if (tavolettaX > limiteDestro - larghezzaTavoletta)
        {
            tavolettaX = limiteDestro - larghezzaTavoletta;
        }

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
            550, 5,
            "BREAKOUT",
            "Impact", 50,
            LightBlue, true
        );

        // SOTTOTITOLO
        DrawString(
            550, 95,
            "DISTRUGGI TUTTI I MATTONCINI!",
            "Consolas", 21,
            White, true
        );

        // CAMPO DI GIOCO
        DrawRectangle(
            225, 150,
            650, 675,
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
        Wait(8);
    }
}
