#include <stdio.h>
#include <stdlib.h>
#include "funcion.h"

int crearFuncion(Funcion *f, int numVariables, int numMonomios){
    if(f == NULL || numVariables <= 0 || numMonomios <= 0)
        return 0; 
    f->numVariables = numVariables;
    f->numMonomios = numMonomios;
    f->monomios = calloc(numMonomios, sizeof(Monomio));
    if (f->monomios == NULL) {
    liberarFuncion(f);
    return 0;
}
    for(int i=0;i < numMonomios; i++){
        f->monomios[i].exponentes = calloc(numVariables, sizeof(int));
           if (f->monomios[i].exponentes == NULL) {
            f->numMonomios = i;
            liberarFuncion(f);

        return 0;
    }
}
    return 1; 

}

void liberarFuncion(Funcion *f){
    if(f == NULL){
        return;
    }
    if(f->monomios != NULL){
        for(int i =0; i < f->numMonomios; i++){
            free(f->monomios[i].exponentes);
    }
        free(f->monomios);
    }
    f->monomios = NULL;
    f->numVariables = 0;
    f->numMonomios = 0;
}

