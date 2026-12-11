#include <stdlib.h>
#include <omp.h>
#include "gradiente_omp.h"

int calcularGradienteVariables(const Funcion *original, Funcion **gradiente) {
    if (original == NULL || gradiente == NULL || original->numVariables <= 0)
        return 0; 

    int numVariables = original->numVariables;

    *gradiente = calloc(numVariables, sizeof(Funcion));

    if(*gradiente == NULL){
        return 0;
    }

    int error = 0;

    #pragma omp parallel for schedule(static) reduction(|:error)
    for(int i = 0; i < numVariables; i++){
        if(!derivarFuncion(original, &(*gradiente)[i], i)){
            error = 1;
        }
    }

    if(error){
        liberarGradiente(*gradiente, numVariables);
        *gradiente = NULL;
        return 0;
    }

    return 1;
}

int evaluarGradienteVariables(const Funcion *gradiente, int numVariables, const double *punto, double **resultado){
    if(gradiente == NULL || punto == NULL || resultado == NULL || numVariables <= 0)
       return 0;
      
    
    *resultado = calloc(numVariables, sizeof(double));

    if(*resultado == NULL)
       return 0;
    

    double *potencias = crearTablaPotencias(punto, numVariables);

    #pragma omp parallel for schedule(static)
    for(int i = 0; i < numVariables; i++)
        (*resultado)[i] = evaluarFuncionConTabla(&gradiente[i], punto, potencias);

    free(potencias);

    return 1;

}         

static int derivarFuncionMonomios(const Funcion *original, Funcion *derivada, int variable, int hilos){
    if(!crearFuncion(derivada, original->numVariables, original->numMonomios)){
        return 0;
    }

    #pragma omp parallel for schedule(static) num_threads(hilos)
    for(int i = 0; i < original -> numMonomios; i++){
        derivarMonomio(&original->monomios[i], &derivada->monomios[i], original->numVariables, variable);
    }

    return 1;
}

int calcularGradienteMonomios(const Funcion *original, Funcion **gradiente){
    if(original == NULL || gradiente == NULL || original->numVariables <= 0)
        return 0;

    int numVariables = original->numVariables;
    int hilos = omp_get_max_threads();

    *gradiente = calloc(numVariables, sizeof(Funcion));

    if(*gradiente == NULL)
            return 0;

    for(int i = 0; i < numVariables; i++){
        if(!derivarFuncionMonomios(original, &(*gradiente)[i], i, hilos)){
            liberarGradiente(*gradiente, numVariables);
            *gradiente = NULL;
            return 0;
        }
    }

    return 1;
}

static double evaluarFuncionMonomios(const Funcion *f, const double *punto, const double *potencias, int hilos){
    double resultado = 0.0;

    #pragma omp parallel for schedule(static) num_threads(hilos) reduction(+:resultado)
    for(int i = 0; i < f->numMonomios; i++){
        resultado += evaluarMonomioConTabla(&f->monomios[i], f->numVariables, punto, potencias);
    }

    return resultado;
}

int evaluarGradienteMonomios(const Funcion *gradiente, int numVariables, const double *punto, double **resultado){
    if(gradiente == NULL || punto == NULL || resultado == NULL || numVariables <= 0)
        return 0;

    int hilos = omp_get_max_threads();

    *resultado = calloc(numVariables, sizeof(double));

    if(*resultado == NULL)
        return 0;

    double *potencias = crearTablaPotencias(punto, numVariables);

    for(int i = 0; i < numVariables; i++){
        (*resultado)[i] = evaluarFuncionMonomios(&gradiente[i], punto, potencias, hilos);
    }

    free(potencias);

    return 1;
}

int calcularGradienteAnidado(const Funcion *original, Funcion **gradiente, int hilosVariables, int hilosMonomios){
    if(original == NULL || gradiente == NULL || original->numVariables <= 0 || hilosVariables<= 0 || hilosMonomios <= 0)
        return 0;
    
    int numVariables = original->numVariables;

    *gradiente = calloc(numVariables, sizeof(Funcion));

    if(*gradiente == NULL)
        return 0;
    
    int error = 0; 

    #pragma omp parallel for schedule(static) num_threads(hilosVariables) reduction(|:error)
    for(int i = 0; i < numVariables; i++){
        if(!derivarFuncionMonomios(original, &(*gradiente)[i], i, hilosMonomios))
            error = 1;
    }

    if(error) { 
        liberarGradiente(*gradiente, numVariables);
        *gradiente = NULL;
        return 0;
    }

    return 1;
}

int evaluarGradienteAnidado(const Funcion *gradiente, int numVariables, const double *punto, double **resultado, int hilosVariables, int hilosMonomios){
    if(gradiente == NULL || punto == NULL || resultado == NULL || numVariables <= 0 || hilosVariables <= 0 || hilosMonomios <= 0)
        return 0;

    *resultado = calloc(numVariables, sizeof(Funcion));

    if(*resultado == NULL)
        return 0;

    double *potencias = crearTablaPotencias(punto, numVariables);

    #pragma omp parallel for schedule(static) num_threads(hilosVariables)
    for(int i = 0; i < numVariables; i++){
        (*resultado)[i] = evaluarFuncionMonomios(&gradiente[i], punto, potencias, hilosMonomios);
    }

    free(potencias);

    return 1;
}

