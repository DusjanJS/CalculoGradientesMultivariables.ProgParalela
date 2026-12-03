#ifndef FUNCION_H
#define FUNCION_H
#include <stdint.h>
#include <stdio.h>

typedef struct{
    double coeficiente; 
    int *exponentes; 
} Monomio; 

typedef struct{
    int numVariables;
    int numMonomios; 
    Monomio *monomios;
} Funcion;

int crearFuncion(Funcion *f, int numVariables, int numMonomios);
void liberarFuncion(Funcion *f);
int leerFuncion(FILE *entrada, Funcion *f, double **punto);
void mostrarFuncion(const Funcion *f);

#endif

