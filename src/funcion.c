#include <stdio.h>
#include <stdlib.h>
#include "funcion.h"
#include <math.h>

int crearFuncion(Funcion *f, int numVariables, int numMonomios){
    if(f == NULL || numVariables <= 0 || numMonomios <= 0)
        return 0; 
    
    f->numVariables = numVariables; 
    f->numMonomios = numMonomios;
    f->monomios = calloc(numMonomios, sizeof(Monomio));
    if (f->monomios == NULL){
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

int leerFuncion(FILE *entrada, Funcion *f, double **punto){
    if(entrada == NULL || f == NULL || punto == NULL)
        return 0; 
    
    int numVariables; 
    int numMonomios; 
    if(fscanf(entrada, "%d %d", &numVariables, &numMonomios) != 2)
        return 0; 
    
    if(crearFuncion(f, numVariables, numMonomios) == 0){
        return 0; 
    }
    
    for(int i = 0; i < f->numMonomios; i++){
        if(fscanf(entrada, "%lf", &f->monomios[i].coeficiente) != 1 ||
        !isfinite(f->monomios[i].coeficiente)){
            liberarFuncion(f);
            return 0; 
        }

        for(int j = 0; j < f->numVariables; j++){
            if(fscanf(entrada, "%d", &f->monomios[i].exponentes[j]) != 1
            || f->monomios[i].exponentes[j] < 0){
                liberarFuncion(f);
                return 0; 
            }
        }
    }

    *punto = calloc(f->numVariables, sizeof(double));

    if(*punto == NULL){
        liberarFuncion(f);
        return 0; 
    }
    
    for(int i=0; i < f->numVariables; i++){
        if(fscanf(entrada, "%lf", &(*punto)[i]) != 1 || !isfinite((*punto)[i])){
            free(*punto);
            *punto = NULL;
            liberarFuncion(f);

            return 0; 
        }
    }
    return 1;
}

void mostrarFuncion(const Funcion *f) {
    if (f == NULL) {
        return;
    }
    int primero = 1;
    for (int i = 0; i < f->numMonomios; i++) {
        double coeficiente = f->monomios[i].coeficiente;
        if (coeficiente == 0) {
            continue;
        }
        if (coeficiente < 0) {
            if (primero == 1) {
                printf("-");
            } else {
                printf(" - ");
            }
            coeficiente = -coeficiente;
        } else if (primero == 0) {
            printf(" + ");
        }

        int tieneVariables = 0;
        for (int j = 0; j < f->numVariables; j++) {
            if (f->monomios[i].exponentes[j] > 0) {
                tieneVariables = 1;
                break;
            }
        }
        if (coeficiente != 1 || tieneVariables == 0) 
            printf("%g", coeficiente);
        
        for (int j = 0; j < f->numVariables; j++) {
            int exponente = f->monomios[i].exponentes[j];
            if (exponente > 0) {

                printf("x%d", j + 1);
                if (exponente > 1) 
                    printf("^%d", exponente);
                
            }
        }
        primero = 0;
    }
    if (primero == 1) {
        printf("0");
    }
    printf("\n");
}

