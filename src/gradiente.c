#include <stdlib.h>
#include <stdio.h>
#include "gradiente.h"

void derivarMonomio(const Monomio *original, Monomio *derivado, int numVariables, int variable){
    int exponente = original->exponentes[variable];
    if(exponente == 0){
        derivado->coeficiente = 0; 
        for(int i=0; i < numVariables; i++){
            derivado->exponentes[i] = 0; 
        }
            return;
    }
    derivado->coeficiente = original->coeficiente * exponente; 
    for(int i=0; i < numVariables; i++)
        derivado->exponentes[i] = original->exponentes[i];
    
    derivado->exponentes[variable]--;
}

int derivarFuncion(const Funcion *original, Funcion *derivada, int variable){
    if(original == NULL || derivada == NULL){
        return 0; 
    }
    if(variable < 0 || variable >= original->numVariables){
        return 0; 
    }
    if(crearFuncion(derivada, original->numVariables, original->numMonomios) == 0){
        return 0; 
    }
    for(int i = 0; i < original->numMonomios; i++){
        derivarMonomio(&original->monomios[i],
                       &derivada->monomios[i],
                       original->numVariables,
                       variable);
    }
    return 1; 
}

int calcularGradiente(const Funcion *original, Funcion **gradiente){
    if(original == NULL || gradiente == NULL){
        return 0;
    }

    if(original->numVariables <= 0){
        return 0;
    }

    *gradiente = calloc(original->numVariables, sizeof(Funcion));

    if(*gradiente == NULL){
        return 0;
    }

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
    if(gradiente == NULL){
        return;
    }

    for(int i=0; i<numVariables; i++){
        liberarFuncion(&gradiente[i]);
    }

    free(gradiente);
}
