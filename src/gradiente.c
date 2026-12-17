#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gradiente.h"
#include <math.h> 
#define MAX_POTENCIA_TABLA 16

void derivarMonomio(const Monomio *original, Monomio *derivado, int numVariables, int variable){
    int exponente = original->exponentes[variable];

    if(exponente == 0){
        derivado->coeficiente = 0; 
        memset(derivado->exponentes ,0, (size_t)numVariables * sizeof(int));
        
        return;
    }
    
    derivado->coeficiente = original->coeficiente * exponente; 
    memcpy(derivado->exponentes, original->exponentes, (size_t)numVariables * sizeof(int));
    
    derivado->exponentes[variable]--;
}

int derivarFuncion(const Funcion *original, Funcion *derivada, int variable){
    if(original == NULL || derivada == NULL)
        return 0; 
    
    if(variable < 0 || variable >= original->numVariables)
        return 0; 
    
    int numMonomiosValidos = 0;

    for(int i = 0; i < original->numMonomios; i++){
        if(original->monomios[i].exponentes[variable] != 0 && original->monomios[i].coeficiente != 0)
            numMonomiosValidos++;
    }

    if(!crearFuncion(derivada, original->numVariables, numMonomiosValidos))
        return 0;

    int posicion = 0;
    
    for(int i = 0; i < original->numMonomios; i++){
        if(original->monomios[i].exponentes[variable] != 0 && original->monomios[i].coeficiente != 0){
            derivarMonomio(&original->monomios[i], &derivada->monomios[posicion], original->numVariables, variable);
            posicion++;
        }
    }
    return 1; 
}

int calcularGradiente(const Funcion *original, Funcion **gradiente){
    if(original == NULL || gradiente == NULL)
        return 0;

    if(original->numVariables <= 0)
        return 0; 

    *gradiente = calloc(original->numVariables, sizeof(Funcion));

    if(*gradiente == NULL)
        return 0;

    for(int i=0; i < original->numVariables; i++){
        if(derivarFuncion(original, &(*gradiente)[i], i) == 0){
            liberarGradiente(*gradiente, i);
            *gradiente = NULL;
            return 0;
        }
    }
    return 1;
}

void liberarGradiente(Funcion *gradiente, int numVariables){
    if(gradiente == NULL)
        return;

    for(int i=0; i<numVariables; i++)
        liberarFuncion(&gradiente[i]);

    free(gradiente);
}

double *crearTablaPotencias(const double *punto, int numVariables) {
    if (punto == NULL || numVariables <= 0)
        return NULL;

    int columnas = MAX_POTENCIA_TABLA + 1;

    double *potencias = calloc(numVariables, columnas * sizeof(double));

    if (potencias == NULL)
        return NULL;

    for (int i = 0; i < numVariables; i++) {
        size_t fila = (size_t)i * columnas;

        potencias[fila] = 1.0;

        for (int j = 1; j <= MAX_POTENCIA_TABLA; j++)
            potencias[fila + j] = pow(punto[i], j);
    }

    return potencias;
}

double evaluarMonomioConTabla(const Monomio *m, int numVariables, const double *punto, const double *potencias) {
    if (m->coeficiente == 0)
        return 0.0;

    double resultado = m->coeficiente;
    int columnas = MAX_POTENCIA_TABLA + 1;

    for (int i = 0; i < numVariables; i++) {
        int exponente = m->exponentes[i];

        if (exponente == 0)
            continue;

        if (potencias != NULL && exponente <= MAX_POTENCIA_TABLA)
            resultado *= potencias[(size_t)i * columnas + exponente];
        else
            resultado *= pow(punto[i], exponente);
    }

    return resultado;
}

double evaluarMonomio(const Monomio *m, int numVariables, const double *punto) {
    return evaluarMonomioConTabla(m, numVariables, punto, NULL);
}

double evaluarFuncionConTabla(const Funcion *f, const double *punto,
                              const double *potencias) {
    double resultado = 0.0;

    for (int i = 0; i < f->numMonomios; i++)
        resultado += evaluarMonomioConTabla(&f->monomios[i],
                     f->numVariables, punto, potencias);

    return resultado;
}

double evaluarFuncion(const Funcion *f, const double *punto) {
    return evaluarFuncionConTabla(f, punto, NULL);
}

int evaluarGradiente(const Funcion *gradiente, int numVariables,
                     const double *punto, double **resultado) {
    if (gradiente == NULL || punto == NULL ||
        resultado == NULL || numVariables <= 0)
        return 0;

    *resultado = calloc(numVariables, sizeof(double));

    if (*resultado == NULL)
        return 0;

    double *potencias = crearTablaPotencias(punto, numVariables);

    for (int i = 0; i < numVariables; i++)
        (*resultado)[i] = evaluarFuncionConTabla(&gradiente[i],
                                                punto, potencias);

    free(potencias);

    return 1;
}