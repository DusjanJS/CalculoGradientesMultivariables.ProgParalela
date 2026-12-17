#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "funcion.h"
#include <math.h>

int crearFuncion(Funcion *f, int numVariables, int numMonomios){
    if(f == NULL || numVariables <= 0 || numMonomios < 0)
        return 0; 

    *f = (Funcion){0};


    if(numMonomios == 0){
        f->numVariables = numVariables;
        return 1;
    }


    if((size_t)numMonomios > SIZE_MAX / sizeof(Monomio))
        return 0;
    
    if((size_t)numMonomios > SIZE_MAX / sizeof(int) / numVariables)
        return 0;
    
    f->numVariables = numVariables; 
    f->numMonomios = numMonomios;

    f->monomios = calloc(numMonomios, sizeof(Monomio));


    if (f->monomios == NULL){
        liberarFuncion(f);
        return 0;
    }

    f->bloqueExponentes = calloc((size_t)numMonomios * numVariables, sizeof(int));

    if(f->bloqueExponentes == NULL){
        liberarFuncion(f);
        return 0;
    }

    for(int i=0;i < numMonomios; i++)
        f->monomios[i].exponentes = f->bloqueExponentes + (size_t)i * numVariables;
    
    return 1; 
    
}


void liberarFuncion(Funcion *f){
    if(f == NULL)
        return;

    free(f->bloqueExponentes);
    free(f->monomios);

    f->bloqueExponentes = NULL;
    f->monomios = NULL;
    f->numVariables = 0;
    f->numMonomios = 0;
}

int leerFuncion(FILE *entrada, Funcion *f, double **punto){
    if(entrada == NULL || f == NULL || punto == NULL)
        return 0; 
    
    int numVariables, numMonomios; 

    if(fscanf(entrada, "%d %d", &numVariables, &numMonomios) != 2)
        return 0; 

    if(numVariables <= 0 || numMonomios <= 0)
        return 0;
    
    if(!crearFuncion(f, numVariables, numMonomios))
        return 0; 
    
    for(int i = 0; i < f->numMonomios; i++){
        if(fscanf(entrada, "%lf", &f->monomios[i].coeficiente) != 1 ||
        !isfinite(f->monomios[i].coeficiente)){
            liberarFuncion(f);
            return 0; 
        }

        for(int j = 0; j < f->numVariables; j++){
            if(fscanf(entrada, "%d", &f->monomios[i].exponentes[j]) != 1 || f->monomios[i].exponentes[j] < 0){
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
    if (f == NULL) 
        return;
    
    int primero = 1;

    for (int i = 0; i < f->numMonomios; i++) {
        double coeficiente = f->monomios[i].coeficiente;
        if (coeficiente == 0) 
            continue;

    if (coeficiente < 0) {
        printf("%s", primero ? "-" : " - ");
        coeficiente = -coeficiente;
    } else if (!primero)
        printf(" + ");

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
    if (primero == 1) 
        printf("0");

    printf("\n");
}