CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
OMPFLAGS = -fopenmp
LDLIBS = -lm

COMUNES = src/funcion.c src/gradiente.c
CABECERAS = include/funcion.h include/gradiente.h

ifeq ($(OS),Windows_NT)
    EXT = .exe
else
    EXT =
endif

.PHONY: all clean compilar_secuencial compilar_generador compilar_pruebas

all: compilar_secuencial compilar_generador compilar_pruebas

compilar_secuencial: secuencial$(EXT)

compilar_generador: generador$(EXT)

compilar_pruebas: test_gradiente$(EXT)

secuencial$(EXT): $(COMUNES) $(CABECERAS) src/secuencial.c
	$(CC) $(CFLAGS) $(OMPFLAGS) $(COMUNES) src/secuencial.c -o $@ $(LDLIBS)

generador$(EXT): herramientas/generador.c
	$(CC) $(CFLAGS) herramientas/generador.c -o $@

test_gradiente$(EXT): $(COMUNES) $(CABECERAS) pruebas/pruebas.c
	$(CC) $(CFLAGS) $(COMUNES) pruebas/pruebas.c -o $@ $(LDLIBS)

clean:
	rm -f secuencial$(EXT) generador$(EXT) test_gradiente$(EXT)