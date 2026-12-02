# Compilazione, esecuzione e test della prova finale di API
SRC    := Sources/Progetto di Algoritmi e Strutture dati 2022-2023.c
CFLAGS := -Wall -Werror -std=gnu11 -O2

.PHONY: all run test clean

all: main

main:
	gcc $(CFLAGS) -o main "$(SRC)" -lm

run: main
	./main < esempi/input.txt

test: main
	./main < esempi/input.txt > esempi/ottenuto.txt
	diff esempi/output.txt esempi/ottenuto.txt && echo "Test superato"

clean:
	rm -f main main.exe esempi/ottenuto.txt
