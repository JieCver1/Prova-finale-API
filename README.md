# Prova finale di Algoritmi e Principi dell'Informatica (API) · A.A. 2022–2023

Progetto della prova finale del corso di **Algoritmi e Principi dell'Informatica** al Politecnico di Milano,
scritto in **C** senza librerie esterne (solo `stdio.h`, `string.h`, `stdlib.h`).

## Il problema

Un'autostrada è descritta come una sequenza di **stazioni di servizio**, ognuna identificata dalla sua distanza
dall'inizio dell'autostrada. In ogni stazione c'è un parco di **veicoli elettrici a noleggio**, ciascuno con una
propria **autonomia**. Con un veicolo noleggiato in una stazione si possono raggiungere le stazioni che distano al
massimo quanto la sua autonomia; arrivati, si cambia veicolo.

Il programma legge da standard input una sequenza di comandi, aggiorna l'autostrada e, su richiesta, **pianifica il
percorso con il minor numero di tappe** tra due stazioni, in entrambe le direzioni di marcia.

## Comandi

| Comando | Effetto | Risposta |
| :-- | :-- | :-- |
| `aggiungi-stazione d n a1 … an` | aggiunge una stazione a distanza `d` con `n` veicoli di autonomia `a1 … an` | `aggiunta` / `non aggiunta` (se esiste già) |
| `demolisci-stazione d` | rimuove la stazione a distanza `d` | `demolita` / `non demolita` |
| `aggiungi-auto d a` | aggiunge un veicolo di autonomia `a` alla stazione `d` | `aggiunta` / `non aggiunta` |
| `rottama-auto d a` | rimuove un veicolo di autonomia `a` dalla stazione `d` | `rottamata` / `non rottamata` |
| `pianifica-percorso s e` | cerca il percorso con meno tappe dalla stazione `s` alla stazione `e` | le distanze delle tappe in ordine di percorrenza, oppure `nessun percorso` |

## Scelte implementative

- **Albero rosso-nero** (implementato a mano) che contiene le stazioni ordinate per distanza: inserimento,
  cancellazione con ribilanciamento, ricerca, minimo/massimo, successore e predecessore. Così le operazioni sulle
  stazioni costano `O(log n)`.
- **Parco veicoli** di ogni stazione in un array, insieme all'autonomia massima disponibile (`super`): è l'unico
  valore che serve per la pianificazione, e viene ricalcolato solo quando si rottama proprio il veicolo con
  l'autonomia massima.
- **Pianificazione verso destra** (`s < e`): partendo dalla destinazione si cerca a ritroso, tra i predecessori,
  la stazione più lontana dall'arrivo che riesce comunque a raggiungere la tappa successiva, fino a tornare alla
  partenza.
- **Pianificazione verso sinistra** (`s > e`): per ogni stazione si calcola fin dove può arrivare (`limit`), poi
  si assegnano dei **livelli** (numero di tappe dalla partenza, in stile visita in ampiezza) e infine si ricostruisce
  il percorso livello per livello.

## Compilazione ed esecuzione

Serve solo `gcc` (o un altro compilatore C) e, facoltativamente, `make`.

```bash
make              # compila l'eseguibile ./main
make run          # esegue l'esempio in esempi/input.txt
make test         # confronta l'uscita con esempi/output.txt
```

Senza `make`:

```bash
gcc -Wall -Werror -std=gnu11 -O2 -o main "Sources/Progetto di Algoritmi e Strutture dati 2022-2023.c" -lm
./main < esempi/input.txt
```

## Esempio

Ingresso ([`esempi/input.txt`](esempi/input.txt)) e uscita ([`esempi/output.txt`](esempi/output.txt)), riga per riga:

| Comando | Risposta |
| :-- | :-- |
| `aggiungi-stazione 20 3 5 10 15` | `aggiunta` |
| `aggiungi-stazione 4 3 1 2 3` | `aggiunta` |
| `aggiungi-stazione 30 0` | `aggiunta` |
| `demolisci-stazione 3` | `non demolita` |
| `demolisci-stazione 4` | `demolita` |
| `pianifica-percorso 30 20` | `nessun percorso` |
| `aggiungi-auto 30 40` | `aggiunta` |
| `aggiungi-stazione 50 3 20 25 7` | `aggiunta` |
| `rottama-auto 20 8` | `non rottamata` |
| `rottama-auto 9999 5` | `non rottamata` |
| `rottama-auto 50 7` | `rottamata` |
| `pianifica-percorso 20 30` | `20 30` |
| `pianifica-percorso 20 50` | `20 30 50` |
| `pianifica-percorso 50 30` | `50 30` |
| `pianifica-percorso 50 20` | `50 30 20` |
| `aggiungi-auto 50 30` | `aggiunta` |
| `pianifica-percorso 50 20` | `50 20` |

## Struttura

```
Sources/
  Progetto di Algoritmi e Strutture dati 2022-2023.c   codice sorgente
esempi/
  input.txt                                            comandi di esempio
  output.txt                                           risposte attese
Makefile                                               compilazione, esecuzione e test
LICENSE                                                licenza MIT
```

## Licenza

Distribuito con licenza [MIT](LICENSE).
