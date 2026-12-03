#ifndef GRADIENTE_H
#define GRADIENTE_H
#include "funcion.h"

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





#endif