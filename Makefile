CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
OMPFLAGS = -fopenmp
SRC_OMP = src/funcion.c src/gradiente.c src/gradiente_omp.c src/paralelo_omp.c
LDLIBS = -lm

COMUNES = src/funcion.c src/gradiente.c
CABECERAS = include/funcion.h include/gradiente.h

ifeq ($(OS),Windows_NT)
    EXT = .exe
else
    EXT =
endif

.PHONY: all clean compilar_secuencial compilar_generador compilar_pruebas compilar_paralelo

all: compilar_secuencial compilar_generador compilar_pruebas compilar_paralelo 

compilar_secuencial: secuencial$(EXT)

compilar_generador: generador$(EXT)

compilar_pruebas: test_gradiente$(EXT)

compilar_paralelo: paralelo_omp$(EXT)

secuencial$(EXT): $(COMUNES) $(CABECERAS) src/secuencial.c
	$(CC) $(CFLAGS) $(OMPFLAGS) $(COMUNES) src/secuencial.c -o $@ $(LDLIBS)

generador$(EXT): herramientas/generador.c
	$(CC) $(CFLAGS) herramientas/generador.c -o $@

test_gradiente$(EXT): $(COMUNES) $(CABECERAS) pruebas/pruebas.c
	$(CC) $(CFLAGS) $(COMUNES) pruebas/pruebas.c -o $@ $(LDLIBS)

paralelo_omp$(EXT): $(SRC_OMP) $(CABECERAS) include/gradiente_omp.h
	$(CC) $(CFLAGS) $(OMPFLAGS) $(SRC_OMP) -o $@ $(LDLIBS)

clean:
	rm -f secuencial$(EXT) generador$(EXT) test_gradiente$(EXT) paralelo_omp$(EXT)