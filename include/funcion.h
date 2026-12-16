#ifndef FUNCION_H
#define FUNCION_H
#include <stdio.h>

typedef struct{
    double coeficiente; 
    int *exponentes; 
} Monomio; 

typedef struct{
    int numVariables;
    int numMonomios; 
    Monomio *monomios;
    int *bloqueExponentes;
} Funcion;

//Funcion
int crearFuncion(Funcion *f, int numVariables, int numMonomios);
void liberarFuncion(Funcion *f);
int leerFuncion(FILE *entrada, Funcion *f, double **punto);
void mostrarFuncion(const Funcion *f);

#endif

