#ifndef FUNCION_H
#define FUNCION_H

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

#endif

