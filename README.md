# progetto_scuola_breakout

Progetto di informatica realizzato in C++ utilizzando la libreria grafica [Immediate2D](https://github.com/npiegdon/immediate2d).

## **DESCRIZIONE DEL PROGETTO**

Breakout è un videogioco in cui il giocatore deve utilizzare una tavoletta per far rimbalzare una pallina e distruggere tutti i mattoncini presenti nella parte superiore dello schermo.

Il gioco riprende le meccaniche del classico Breakout e prevede alcune funzionalità aggiuntive, come bonus, malus, vite e diverse modalità di gioco, che renderanno ogni partita più varia e divertente.

## **OBIETTIVO DEL GIOCO**

L'obiettivo è distruggere tutti i mattoncini utilizzando la tavoletta per impedire alla pallina di cadere nella parte inferiore dello schermo.

- **VITTORIA:** distruggere tutti i mattoncini presenti.
- **SCONFITTA:** perdere tutte le vite oppure terminare il tempo a disposizione.

## **COMANDI DI GIOCO**

La tavoletta potrà essere controllata in due modi:

| Comando | Azione |
|:---|:---|
| Mouse | Sposta la tavoletta seguendo il movimento del mouse |
| Freccia sinistra | Sposta la tavoletta verso sinistra |
| Freccia destra | Sposta la tavoletta verso destra |

## **BONUS E MALUS**

Durante la partita potranno comparire bonus e malus quando la pallina colpisce e distrugge un mattoncino.

Questi oggetti potranno essere raccolti utilizzando la tavoletta e modificheranno alcune caratteristiche del gioco.

- **BONUS:** aumenta la larghezza della tavoletta di 10 pixel.
- **MALUS:** riduce la larghezza della tavoletta di 10 pixel.

Queste funzionalità renderanno il gioco meno prevedibile e aggiungeranno un ulteriore livello di sfida.

## **VITE E TEMPO**

Durante la partita saranno presenti anche un sistema di vite e un timer.

- **VITE:** il giocatore avrà un numero limitato di vite. Ogni volta che la pallina cade, perderà una vita.
- **TIMER:** sarà presente un conto alla rovescia che indicherà il tempo rimasto per completare la partita.

La partita terminerà quando il giocatore perderà tutte le vite oppure quando il tempo sarà terminato.

## **MODALITÀ DI GIOCO**

Prima di iniziare la partita sarà possibile scegliere tra tre livelli di difficoltà:

| Modalità | Caratteristiche |
|:---|:---|
| Facile | Pallina più lenta e 5 vite |
| Normale | Velocità normale e 3 vite |
| Difficile | Pallina più veloce e 2 vite |

La modalità scelta influenzerà la difficoltà della partita.

## **CARATTERISTICHE PREVISTE**

- Movimento automatico della pallina.
- Rimbalzi contro le pareti e la tavoletta.
- Mattoncini da distruggere.
- Controllo della tavoletta tramite mouse e tastiera.
- Bonus e malus durante la partita.
- Sistema di vite.
- Timer con conto alla rovescia.
- Tre modalità di gioco selezionabili.
- Gestione delle collisioni.
- Schermata finale di vittoria e sconfitta.

## **TECNOLOGIE UTILIZZATE**

| Tecnologia | Utilizzo |
|:---|:---|
| **C++** | Linguaggio di programmazione |
| **Immediate2D** | Libreria grafica utilizzata per il gioco |
| **Visual Studio** | Ambiente di sviluppo |
| **Git** | Gestione delle versioni |
| **GitHub** | Archiviazione online del progetto |

Il progetto utilizza esclusivamente la libreria Immediate2D per la parte grafica, senza ricorrere ad altre librerie grafiche.

## **SVILUPPO DEL PROGETTO**

Il videogioco viene realizzato poco alla volta, aggiungendo nuove funzionalità e correggendo gli eventuali errori durante lo sviluppo.

Le principali fasi di realizzazione comprendono:

- [x] Creazione della finestra di gioco.
- [x] Disegno della scritta, della pallina e della tavoletta.
- [x] Movimento della pallina.
- [x] Rimbalzo della pallina contro le pareti.
- [X] Controllo della tavoletta tramite mouse e tastiera.
- [X] Collisione tra pallina e tavoletta.
- [X] Creazione e distruzione dei mattoncini.
- [X] Collisioni tra pallina e mattoncini.
- [X] Inserimento dei bonus e dei malus.
- [X] Aggiunta del sistema di vite.
- [X] Inserimento del timer della partita.
- [X] Creazione del menu per scegliere la modalità di gioco.
- [X] Gestione della vittoria e della sconfitta.
- [X] Creazione di un sistema di punti.
- [X] Aggiunta di tasti per tornare al menù e per chiudere.
- [ ] Implementazione di diversi livelli.
- [ ] Sblocco dei livelli: il successivo si apre solo dopo aver vinto.
- [ ] Aggiunta di nuovi bonus e malus.
- [ ] Salvataggio del record di punti di ogni modalità.
- [ ] Aggiunta di suoni di note ad ogni collisione, vittoria, sconfitta, bonus, malus, vita persa e rimbalzo sul mattoncino.
- [ ] Prova del gioco e correzione degli ultimi errori.

## **OBIETTIVO DIDATTICO**

Il progetto nasce con lo scopo di mettere in pratica le conoscenze di programmazione C++ acquisite durante le lezioni scolastiche, attraverso la realizzazione di un videogioco interattivo.

Durante lo sviluppo vengono applicati principalmente:

- Variabili.
- Condizioni `if` ed `else`.
- Cicli `for` e `while`.
- Array.
- Operatori logici e matematici.
- Funzioni della libreria Immediate2D.

## **AGGIORNAMENTI DEL PROGETTO**

Il progetto viene sviluppato e aggiornato attraverso Git e GitHub.

Le modifiche vengono registrate tramite commit, mantenendo uno storico delle diverse fasi di realizzazione e dei progressi raggiunti.

---

**Progetto scolastico di Informatica – Classe 3ª superiore**
