
#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 850
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "BREAKOUT"

#include <cstdlib>
#include <ctime>

#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"

void run()
{
    srand(time(0));

    // DATI PALLINA
    int pallaX = 525;
    int pallaY = 780;
    int raggioPalla = 10;
    int pallinaInGioco = 0;

    // VITE
    int vite = 3;

    // VELOCITA' PALLINA
    int velocitaX = 5;
    int velocitaY = -5;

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

    // DATI BONUS
    int bonusX = 0;
    int bonusY = 0;
    int bonusAttivo = 0;
    int tipoBonus = 0;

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
        if (tasto == ' ' && pallinaInGioco == 0 && vite > 0)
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

        // MOVIMENTO BONUS
        if (bonusAttivo == 1)
        {
            int bonusYPrima = bonusY;
            bonusY = bonusY + 3;

            // RACCOLTA BONUS
            if (bonusYPrima + 8 <= tavolettaY &&
                bonusY + 8 >= tavolettaY &&
                bonusX + 8 >= tavolettaX &&
                bonusX - 8 <= tavolettaX + larghezzaTavoletta)
            {
                int centroTavoletta = tavolettaX + larghezzaTavoletta / 2;

                // BONUS VERDE
                if (tipoBonus == 1)
                {
                    if (larghezzaTavoletta < 220)
                    {
                        larghezzaTavoletta = larghezzaTavoletta + 20;
                    }
                }
                else
                {
                    // MALUS ROSSO
                    if (larghezzaTavoletta > 80)
                    {
                        larghezzaTavoletta = larghezzaTavoletta - 20;
                    }
                }

                tavolettaX = centroTavoletta - larghezzaTavoletta / 2;
                bonusAttivo = 0;
            }

            // BONUS NON RACCOLTO
            if (bonusY > limiteBasso)
            {
                bonusAttivo = 0;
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
                velocitaX = -3;
            }
            else if (distanzaDalCentro < -20)
            {
                velocitaX = -2;
            }
            else if (distanzaDalCentro <= 20)
            {
                velocitaX = 0;
            }
            else if (distanzaDalCentro <= 60)
            {
                velocitaX = 2;
            }
            else
            {
                velocitaX = 3;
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

                    // USCITA BONUS
                    if (mattoneColpito == 1 && bonusAttivo == 0)
                    {
                        if (rand() % 4 == 0)
                        {
                            bonusX = mattoneX + larghezzaMattone / 2;
                            bonusY = mattoneY + altezzaMattone / 2;
                            tipoBonus = rand() % 2 + 1;
                            bonusAttivo = 1;
                        }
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

        // PERDITA VITA
        if (pallinaInGioco == 1 && pallaY >= limiteBasso - raggioPalla)
        {
            pallinaInGioco = 0;
            vite = vite - 1;

            velocitaX = 5;
            velocitaY = -5;

            int centroTavoletta = tavolettaX + larghezzaTavoletta / 2;

            larghezzaTavoletta = 140;
            tavolettaX = centroTavoletta - larghezzaTavoletta / 2;

            bonusAttivo = 0;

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

        // VITE
        if (vite == 3)
        {
            DrawString(970, 45, "VITE: 3", "Consolas", 24, Red, true);
        }
        else if (vite == 2)
        {
            DrawString(970, 45, "VITE: 2", "Consolas", 24, Red, true);
        }
        else if (vite == 1)
        {
            DrawString(970, 45, "VITE: 1", "Consolas", 24, Red, true);
        }
        else
        {
            DrawString(970, 45, "VITE: 0", "Consolas", 24, Red, true);
        }

        // LINEA SOTTO IL TITOLO
        DrawRectangle(
            225, 125,
            650, 3,
            LightBlue,
            LightBlue
        );

        // CAMPO DI GIOCO
        DrawRectangle(
            225, 150,
            650, 675,
            Black,
            LightBlue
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

        // DISEGNO BONUS
        if (bonusAttivo == 1)
        {
            if (tipoBonus == 1)
            {
                DrawCircle(bonusX, bonusY, 8, Green);
            }
            else
            {
                DrawCircle(bonusX, bonusY, 8, Red);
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
        if (pallinaInGioco == 0 && vite > 0)
        {
            DrawString(
                550, 720,
                "PREMI SPAZIO PER INIZIARE",
                "Consolas", 20,
                White, true
            );
        }

        // GAME OVER
        if (vite == 0)
        {
            DrawString(
                550, 450,
                "GAME OVER",
                "Impact", 50,
                Red, true
            );
        }

        // MOSTRA IL DISEGNO
        Present();

        // ATTESA
        Wait(8);
    }
}
