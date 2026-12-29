
#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 850
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "BREAKOUT"
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"

void run()
{
    // DATI PALLINA
    int pallaX = 525;
    int pallaY = 780;
    int raggioPalla = 10;
    int pallinaInGioco = 0;

    // VELOCITA' PALLINA
    int velocitaX = 4;
    int velocitaY = -4;

    // DATI TAVOLETTA
    int larghezzaTavoletta = 140;
    int altezzaTavoletta = 24;
    int tavolettaX = 455;
    int tavolettaY = 790;

    // TRASCINAMENTO TAVOLETTA
    int trascinamentoTavoletta = 0;
    int distanzaMouseTavoletta = 0;

    // VELOCITA' TAVOLETTA
    int velocitaTavoletta = 75;

    // LIMITI CAMPO
    int limiteSinistro = 225;
    int limiteDestro = 875;
    int limiteAlto = 150;
    int limiteBasso = 825;

    // DATI MATTONCINI
    int larghezzaMattone = 54;
    int altezzaMattone = 22;
    int spazioMattoni = 4;

    int mattoncini[6][10] =
    {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
    };

    // BUFFER
    UseDoubleBuffering(true);

    // CICLO DEL GIOCO
    while (true)
    {
        // MOVIMENTO CON LE FRECCE
        char tasto = LastBufferedKey();

        if (trascinamentoTavoletta == 0)
        {
            if (tasto == Left)
            {
                tavolettaX = tavolettaX - velocitaTavoletta;
            }

            if (tasto == Right)
            {
                tavolettaX = tavolettaX + velocitaTavoletta;
            }
        }

        // PARTENZA PALLINA
        if (tasto == ' ' && pallinaInGioco == 0)
        {
            pallinaInGioco = 1;
        }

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

        // LIMITI TAVOLETTA
        if (tavolettaX < limiteSinistro)
        {
            tavolettaX = limiteSinistro;
        }

        if (tavolettaX > limiteDestro - larghezzaTavoletta)
        {
            tavolettaX = limiteDestro - larghezzaTavoletta;
        }

        // POSIZIONE PRECEDENTE PALLINA
        int pallaXPrima = pallaX;
        int pallaYPrima = pallaY;

        // PARTENZA PALLINA
        if (pallinaInGioco == 0)
        {
            pallaX = tavolettaX + larghezzaTavoletta / 2;
            pallaY = tavolettaY - raggioPalla;
        }
        else
        {
            // MOVIMENTO PALLINA
            pallaX = pallaX + velocitaX;
            pallaY = pallaY + velocitaY;
        }

        // COLLISIONE PALLINA E TAVOLETTA
        if (pallinaInGioco == 1 &&
            velocitaY > 0 &&
            pallaYPrima + raggioPalla <= tavolettaY &&
            pallaY + raggioPalla >= tavolettaY &&
            pallaX + raggioPalla >= tavolettaX &&
            pallaX - raggioPalla <= tavolettaX + larghezzaTavoletta)
        {
            pallaY = tavolettaY - raggioPalla;

            // CENTRO TAVOLETTA
            int centroTavoletta = tavolettaX + larghezzaTavoletta / 2;
            int distanzaDalCentro = pallaX - centroTavoletta;

            // DIREZIONE PALLINA
            if (distanzaDalCentro < -60)
            {
                velocitaX = -2;
            }
            else if (distanzaDalCentro < -20)
            {
                velocitaX = -1;
            }
            else if (distanzaDalCentro <= 20)
            {
                velocitaX = 0;
            }
            else if (distanzaDalCentro <= 60)
            {
                velocitaX = 1;
            }
            else
            {
                velocitaX = 2;
            }

            // RIMBALZO PALLINA
            velocitaY = -velocitaY;
        }

        // COLLISIONE MATTONCINI
        int mattoneColpito = 0;

        for (int r = 0; r < 6 && mattoneColpito == 0 && pallinaInGioco == 1; r++)
        {
            for (int c = 0; c < 10 && mattoneColpito == 0; c++)
            {
                int mattoneX = 262 + c * (larghezzaMattone + spazioMattoni);
                int mattoneY = 180 + r * (altezzaMattone + spazioMattoni);

                if (mattoncini[r][c] == 1)
                {
                    // COLPISCE DAL BASSO
                    if (velocitaY < 0 &&
                        pallaYPrima - raggioPalla >= mattoneY + altezzaMattone &&
                        pallaY - raggioPalla <= mattoneY + altezzaMattone &&
                        pallaX + raggioPalla >= mattoneX &&
                        pallaX - raggioPalla <= mattoneX + larghezzaMattone)
                    {
                        mattoncini[r][c] = 0;
                        pallaY = mattoneY + altezzaMattone + raggioPalla;
                        velocitaY = -velocitaY;
                        mattoneColpito = 1;
                    }

                    // COLPISCE DALL'ALTO
                    else if (velocitaY > 0 &&
                        pallaYPrima + raggioPalla <= mattoneY &&
                        pallaY + raggioPalla >= mattoneY &&
                        pallaX + raggioPalla >= mattoneX &&
                        pallaX - raggioPalla <= mattoneX + larghezzaMattone)
                    {
                        mattoncini[r][c] = 0;
                        pallaY = mattoneY - raggioPalla;
                        velocitaY = -velocitaY;
                        mattoneColpito = 1;
                    }

                    // COLPISCE DA SINISTRA
                    else if (velocitaX > 0 &&
                        pallaXPrima + raggioPalla <= mattoneX &&
                        pallaX + raggioPalla >= mattoneX &&
                        pallaY + raggioPalla >= mattoneY &&
                        pallaY - raggioPalla <= mattoneY + altezzaMattone)
                    {
                        mattoncini[r][c] = 0;
                        pallaX = mattoneX - raggioPalla;
                        velocitaX = -velocitaX;
                        mattoneColpito = 1;
                    }

                    // COLPISCE DA DESTRA
                    else if (velocitaX < 0 &&
                        pallaXPrima - raggioPalla >= mattoneX + larghezzaMattone &&
                        pallaX - raggioPalla <= mattoneX + larghezzaMattone &&
                        pallaY + raggioPalla >= mattoneY &&
                        pallaY - raggioPalla <= mattoneY + altezzaMattone)
                    {
                        mattoncini[r][c] = 0;
                        pallaX = mattoneX + larghezzaMattone + raggioPalla;
                        velocitaX = -velocitaX;
                        mattoneColpito = 1;
                    }
                }
            }
        }

        // RIMBALZO SINISTRA
        if (pallinaInGioco == 1 && pallaX <= limiteSinistro + raggioPalla)
        {
            pallaX = limiteSinistro + raggioPalla;
            velocitaX = -velocitaX;
        }

        // RIMBALZO DESTRA
        if (pallinaInGioco == 1 && pallaX >= limiteDestro - raggioPalla)
        {
            pallaX = limiteDestro - raggioPalla;
            velocitaX = -velocitaX;
        }

        // RIMBALZO IN ALTO
        if (pallinaInGioco == 1 && pallaY <= limiteAlto + raggioPalla)
        {
            pallaY = limiteAlto + raggioPalla;
            velocitaY = -velocitaY;
        }

        // RITORNO SULLA TAVOLETTA
        if (pallinaInGioco == 1 && pallaY >= limiteBasso - raggioPalla)
        {
            pallinaInGioco = 0;
            velocitaX = 7;
            velocitaY = -6;

            pallaX = tavolettaX + larghezzaTavoletta / 2;
            pallaY = tavolettaY - raggioPalla;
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

        // DISEGNO MATTONCINI
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                int mattoneX = 262 + c * (larghezzaMattone + spazioMattoni);
                int mattoneY = 180 + r * (altezzaMattone + spazioMattoni);

                if (mattoncini[r][c] == 1)
                {
                    if (r == 0)
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, Red, White);
                    }
                    else if (r == 1)
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, Yellow, White);
                    }
                    else if (r == 2)
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, Green, White);
                    }
                    else if (r == 3)
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, LightBlue, White);
                    }
                    else if (r == 4)
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, Green, White);
                    }
                    else
                    {
                        DrawRectangle(mattoneX, mattoneY, larghezzaMattone, altezzaMattone, Yellow, White);
                    }
                }
            }
        }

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

        // MESSAGGIO DI PARTENZA
        if (pallinaInGioco == 0)
        {
            DrawString(
                550, 720,
                "PREMI SPAZIO PER INIZIARE",
                "Consolas", 20,
                White, true
            );
        }

        // MOSTRA IL DISEGNO
        Present();

        // ATTESA
        Wait(8);
    }
}
