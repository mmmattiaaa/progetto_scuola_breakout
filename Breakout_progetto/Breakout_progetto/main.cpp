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

    // TIMER (conto alla rovescia di 3 minuti)
    int durataPartita = 180;
    int tempoRimasto = durataPartita;
    long inizioTimer = 0;

    // VELOCITA' PALLINA
    int velocitaX = 5;
    int velocitaY = -5;

    // DATI TAVOLETTA
    int larghezzaTavoletta = 140;
    int altezzaTavoletta = 24;
    int tavolettaX = 455;
    int tavolettaY = 790;

    // Ultima posizione del mouse
    int mousePrima = -1;

    // Pixel che la tavoletta deve ancora percorrere con le frecce
    int daSpostare = 0;

    // VELOCITA' TAVOLETTA
    int velocitaTavoletta = 12;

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
        // LastKey legge solo l'ultimo tasto, cosi' non si forma la coda
        char tasto = LastKey();

        if (tasto == Left)
        {
            daSpostare = -60;
        }

        if (tasto == Right)
        {
            daSpostare = 60;
        }

        // La tavoletta scorre un po' alla volta invece di fare un salto
        if (daSpostare < 0)
        {
            tavolettaX = tavolettaX - velocitaTavoletta;
            daSpostare = daSpostare + velocitaTavoletta;
        }

        if (daSpostare > 0)
        {
            tavolettaX = tavolettaX + velocitaTavoletta;
            daSpostare = daSpostare - velocitaTavoletta;
        }

        // PARTENZA PALLINA
        if (tasto == ' ' && pallinaInGioco == 0 && vite > 0 && tempoRimasto > 0)
        {
            // Il timer parte al primo lancio
            if (inizioTimer == 0)
            {
                inizioTimer = time(0);
            }

            // Direzione casuale: a sinistra o a destra
            velocitaX = rand() % 3 + 2;

            if (rand() % 2 == 0)
            {
                velocitaX = -velocitaX;
            }

            velocitaY = -5;
            pallinaInGioco = 1;
        }

        // MOVIMENTO CON IL MOUSE (la tavoletta segue il mouse quando si muove)
        int mouse = MouseX();

        if (mouse != -1 && mouse != mousePrima)
        {
            tavolettaX = mouse - larghezzaTavoletta / 2;
            daSpostare = 0;
        }

        mousePrima = mouse;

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
                // Al centro la pallina non va in verticale
                if (velocitaX < 0)
                {
                    velocitaX = -1;
                }
                else
                {
                    velocitaX = 1;
                }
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

            int centroTavoletta = tavolettaX + larghezzaTavoletta / 2;

            larghezzaTavoletta = 140;
            tavolettaX = centroTavoletta - larghezzaTavoletta / 2;

            bonusAttivo = 0;

            pallaX = tavolettaX + larghezzaTavoletta / 2;
            pallaY = tavolettaY - raggioPalla;
        }

        // CONTO ALLA ROVESCIA (si ferma se finiscono le vite)
        if (inizioTimer != 0 && vite > 0 && tempoRimasto > 0)
        {
            tempoRimasto = durataPartita - (time(0) - inizioTimer);

            // TEMPO SCADUTO
            if (tempoRimasto <= 0)
            {
                tempoRimasto = 0;
                pallinaInGioco = 0;
                bonusAttivo = 0;
            }
        }

        // Scrittura del tempo nel formato minuti:secondi
        // minuti = tempo / 60, secondi = resto della divisione (% 60)
        char testoTempo[] = "0:00";
        testoTempo[0] = '0' + tempoRimasto / 60;
        testoTempo[2] = '0' + (tempoRimasto % 60) / 10;
        testoTempo[3] = '0' + tempoRimasto % 10;

        // PULIZIA SCHERMO
        Clear(MakeColor(12, 12, 38));

        // Bordi morbidi per forme e scritte
        UseAntiAliasing();

        // SFONDO: STELLE
        DrawCircle(60, 70, 2, White);
        DrawCircle(150, 180, 1, White);
        DrawCircle(90, 300, 2, LightGray);
        DrawCircle(170, 430, 1, White);
        DrawCircle(50, 540, 2, White);
        DrawCircle(130, 800, 2, LightGray);
        DrawCircle(960, 60, 1, White);
        DrawCircle(1040, 170, 2, White);
        DrawCircle(930, 290, 1, LightGray);
        DrawCircle(1020, 420, 2, White);
        DrawCircle(950, 580, 1, White);
        DrawCircle(1050, 720, 2, LightGray);

        // SFONDO: PIANETI
        DrawCircle(105, 670, 45, MakeColor(90, 60, 150));
        DrawCircle(90, 655, 12, MakeColor(120, 90, 180));
        DrawCircle(995, 225, 28, MakeColor(40, 100, 150));

        // TITOLO E SOTTOTITOLO
        DrawString(550, 8, "BREAKOUT", "Impact", 42, LightBlue, true);
        DrawString(550, 108, "DISTRUGGI TUTTI I MATTONCINI!", "Consolas", 12, White, true);

        // RIQUADRO DEL TEMPO (un rettangolo con due cerchi ai lati)
        DrawCircle(262, 65, 37, DarkGray);
        DrawCircle(328, 65, 37, DarkGray);
        DrawRectangle(262, 28, 66, 74, DarkGray);

        // RIQUADRO DELLE VITE
        DrawCircle(772, 65, 37, DarkGray);
        DrawCircle(838, 65, 37, DarkGray);
        DrawRectangle(772, 28, 66, 74, DarkGray);

        // TEMPO (rosso negli ultimi 30 secondi)
        Color coloreTempo = White;

        if (tempoRimasto <= 30)
        {
            coloreTempo = LightRed;
        }

        DrawString(295, 32, "TEMPO", "Consolas", 11, LightGray, true);
        DrawString(295, 52, testoTempo, "Consolas", 24, coloreTempo, true);

        // VITE: un pallino rosso per ogni vita rimasta
        DrawString(805, 32, "VITE", "Consolas", 11, LightGray, true);

        if (vite >= 1)
        {
            DrawCircle(775, 76, 10, LightRed);
        }

        if (vite >= 2)
        {
            DrawCircle(805, 76, 10, LightRed);
        }

        if (vite >= 3)
        {
            DrawCircle(835, 76, 10, LightRed);
        }

        // CAMPO DI GIOCO
        DrawRectangle(225, 150, 650, 675, Black, LightBlue);

        // DISEGNO MATTONCINI
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                int mattoneX = 262 + c * (larghezzaMattone + spazioMattoni);
                int mattoneY = 180 + r * (altezzaMattone + spazioMattoni);

                if (mattoncini[r][c] == 1)
                {
                    // Colore in base alla riga
                    Color colore = Yellow;

                    if (r == 0)
                    {
                        colore = Red;
                    }
                    else if (r == 2 || r == 4)
                    {
                        colore = Green;
                    }
                    else if (r == 3)
                    {
                        colore = LightBlue;
                    }

                    // Mattoncino con i lati tondi
                    DrawCircle(mattoneX + 11, mattoneY + 11, 11, colore);
                    DrawCircle(mattoneX + 43, mattoneY + 11, 11, colore);
                    DrawRectangle(mattoneX + 11, mattoneY, 32, 22, colore);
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
        DrawCircle(pallaX, pallaY, raggioPalla, White);

        // DISEGNO TAVOLETTA con le estremita' tonde
        int raggioBordo = altezzaTavoletta / 2;

        DrawCircle(tavolettaX + raggioBordo, tavolettaY + raggioBordo, raggioBordo, LightBlue);
        DrawCircle(tavolettaX + larghezzaTavoletta - raggioBordo, tavolettaY + raggioBordo, raggioBordo, LightBlue);
        DrawRectangle(tavolettaX + raggioBordo, tavolettaY, larghezzaTavoletta - altezzaTavoletta, altezzaTavoletta, LightBlue);

        // MESSAGGIO DI PARTENZA
        if (pallinaInGioco == 0 && vite > 0 && tempoRimasto > 0)
        {
            DrawString(550, 720, "PREMI SPAZIO PER INIZIARE", "Consolas", 16, White, true);
        }

        // FINE PARTITA
        if (vite == 0)
        {
            DrawString(550, 440, "GAME OVER", "Impact", 44, Red, true);
        }
        else if (tempoRimasto == 0)
        {
            DrawString(550, 440, "TEMPO SCADUTO", "Impact", 44, Red, true);
        }

        // MOSTRA IL DISEGNO
        Present();

        // ATTESA
        Wait(8);
    }
}