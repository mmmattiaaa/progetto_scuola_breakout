# progetto_scuola_breakout

Progetto di informatica realizzato in C++ utilizzando la libreria grafica [Immediate2D](https://github.com/npiegdon/immediate2d).

## **DESCRIZIONE DEL PROGETTO**

Breakout è un videogioco in cui il giocatore deve utilizzare una tavoletta per far rimbalzare una pallina e distruggere tutti i mattoncini presenti nella parte superiore dello schermo.

Il gioco riprende le meccaniche del classico Breakout, aggiungendo alcune funzionalità extra come bonus e malus che rendono ogni partita più varia e divertente.

## **OBIETTIVO DEL GIOCO**

L'obiettivo è distruggere tutti i mattoncini utilizzando la tavoletta per impedire alla pallina di cadere nella parte inferiore dello schermo.

- **VITTORIA:** distruggere tutti i mattoncini presenti.
- **SCONFITTA:** non riuscire a prendere la pallina con la tavoletta, facendola cadere fuori dallo schermo.

## **COMANDI DI GIOCO**

La tavoletta può essere controllata in due modi:

| Comando | Azione |
|:---|:---|
| Mouse | Sposta la tavoletta seguendo il movimento del mouse |
| Freccia sinistra | Sposta la tavoletta verso sinistra |
| Freccia destra | Sposta la tavoletta verso destra |

## **BONUS E MALUS**

Durante la partita possono comparire bonus e malus quando la pallina colpisce e distrugge un mattoncino.

Questi oggetti possono essere raccolti utilizzando la tavoletta e modificano alcune caratteristiche del gioco.

- **BONUS:** aumenta la larghezza della tavoletta di 10 pixel.
- **MALUS:** riduce la larghezza della tavoletta di 10 pixel.

Queste funzionalità rendono il gioco meno prevedibile e aggiungono un ulteriore livello di sfida.

## **CARATTERISTICHE PRINCIPALI**

- Movimento automatico della pallina.
- Rimbalzi contro le pareti e la tavoletta.
- Mattoncini da distruggere.
- Controllo della tavoletta tramite mouse e tastiera.
- Bonus e malus durante la partita.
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

Il videogioco viene realizzato gradualmente, aggiungendo nuove funzionalità e correggendo eventuali errori durante le diverse fasi di sviluppo.

Le principali fasi di realizzazione comprendono:

- [X] Creazione della finestra di gioco.
- [X] Disegno della scritta, pallina e della tavoletta.
- [X] Movimento della pallina.
- [ ] Controllo della tavoletta tramite mouse e tastiera.
- [ ] Gestione degli urti tra pallina, pareti, tavoletta e mattoncini.
- [ ] Creazione e distruzione dei mattoncini.
- [ ] Inserimento dei bonus e dei malus.
- [ ] Gestione della vittoria e della sconfitta.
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
