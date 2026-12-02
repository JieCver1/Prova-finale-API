# Prova finale di API (A.A. 2022–2023)

Progetto finale del corso di **Algoritmi e Principi dell'Informatica** al Politecnico di Milano, scritto in **C**.

**Voto finale: 27/30**

## Cosa fa

Un'autostrada ha delle stazioni di servizio. In ogni stazione ci sono auto elettriche, ognuna con la sua
autonomia. Il programma legge dei comandi, aggiorna stazioni e auto, e trova il **percorso con meno tappe**
tra due stazioni.

| Comando | Cosa fa |
| :-- | :-- |
| `aggiungi-stazione d n a1 … an` | aggiunge una stazione al km `d` con `n` auto |
| `demolisci-stazione d` | toglie la stazione al km `d` |
| `aggiungi-auto d a` | aggiunge un'auto con autonomia `a` |
| `rottama-auto d a` | toglie un'auto con autonomia `a` |
| `pianifica-percorso s e` | stampa le tappe da `s` a `e`, oppure `nessun percorso` |

## Come funziona

- Le stazioni sono in un **albero rosso-nero** ordinato per km, così ricerca, aggiunta e rimozione sono veloci.
- Ogni stazione ricorda l'autonomia **più alta** tra le sue auto: è l'unico dato che serve per il percorso.

## Come usarlo

```bash
make        # compila
make run    # prova l'esempio
make test   # controlla che il risultato sia quello atteso
```

Senza `make`:

```bash
gcc -Wall -Werror -std=gnu11 -O2 -o main "Sources/Progetto di Algoritmi e Strutture dati 2022-2023.c" -lm
./main < esempi/input.txt
```

L'esempio completo è in [`esempi/input.txt`](esempi/input.txt), con le risposte in [`esempi/output.txt`](esempi/output.txt).

## Licenza

[MIT](LICENSE)
