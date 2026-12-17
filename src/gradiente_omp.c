#include <stdlib.h>
#include <stdio.h>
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

static int monomioContribuye(const Monomio *m, int variable){
    return m->exponentes[variable] != 0 && m->coeficiente!= 0;
}

static int derivarFuncionMonomios(const Funcion *original, Funcion *derivada, int variable, int hilos){
    int numMonomios = original->numMonomios;
    int numVariables = original->numVariables;

    int *desplazamientos = calloc((size_t)hilos + 1, sizeof(int));
    if(desplazamientos == NULL)
        return 0;
    
    int error = 0;

    #pragma omp parallel num_threads(hilos)
    {
        int id = omp_get_thread_num();
        int numHilos = omp_get_num_threads();
        int inicio = (int)((long long)numMonomios * id/numHilos);
        int fin = (int)((long long)numMonomios * (id + 1) / numHilos);

        int validos = 0;
        for(int i = inicio; i < fin; i++){
            if(monomioContribuye(&original->monomios[i], variable))
                validos++;
        }

        desplazamientos[id + 1] = validos;

        #pragma omp barrier

        #pragma omp single
        {
            for(int h = 0; h < numHilos; h++){
                desplazamientos[h + 1] += desplazamientos[h];
            }

            if(!crearFuncion(derivada, numVariables, desplazamientos[numHilos]))
                error = 1;
        }

        if(!error){
            int posicion = desplazamientos[id];

            for(int i = inicio; i < fin; i++){
                if(monomioContribuye(&original->monomios[i], variable)){
                    derivarMonomio(&original->monomios[i], &derivada->monomios[posicion], numVariables, variable);
                    posicion++;
                }
            }
        }
    }

    free(desplazamientos);
    return !error;
}

int calcularGradienteMonomios(const Funcion *original, Funcion **gradiente){
    if(original == NULL || gradiente == NULL || original->numVariables <= 0)
        return 0;

    int numVariables = original->numVariables;
    int numMonomios = original->numMonomios;
    int hilos = omp_get_max_threads();

    size_t paso = ((size_t)numVariables + 15) / 16 * 16;

    *gradiente = calloc(numVariables, sizeof(Funcion));
    int *posiciones = calloc((size_t)hilos * paso, sizeof(int));

    if(*gradiente == NULL || posiciones == NULL){
        free(*gradiente);
        free(posiciones);
        *gradiente = NULL;
        return 0;
    }

    int error = 0;

    #pragma omp parallel num_threads(hilos)
    {
        int id = omp_get_thread_num();
        int numHilos = omp_get_num_threads();
        int inicio = (int)((long long)numMonomios * id / numHilos);
        int fin = (int)((long long)numMonomios * (id + 1) / numHilos);
        int *propias = posiciones + (size_t)id*paso;

        for(int i = inicio; i < fin; i++){
            const Monomio *m = &original->monomios[i];

            if(m->coeficiente == 0)
                continue;
            
            for(int j = 0; j < numVariables; j++){
                if(m->exponentes[j] != 0)
                    propias[j]++;
            }
        }

        #pragma omp barrier

        #pragma omp for schedule(static)
        for(int j = 0; j < numVariables; j++){
            int acumulado = 0;

            for(int h = 0; h < numHilos; h++){
                int cuenta = posiciones[(size_t)h * paso + j];
                posiciones[(size_t)h * paso + j] = acumulado;
                acumulado += cuenta;
            }

            if(!crearFuncion(&(*gradiente)[j], numVariables, acumulado)){
                #pragma omp atomic write
                error = 1;
            }
        }

        if(!error){
            for(int i = inicio; i < fin; i++){
                const Monomio *m = &original->monomios[i];

                if(m->coeficiente == 0)
                    continue;

                for(int j = 0; j < numVariables; j++){
                    if(m->exponentes[j] != 0){
                        derivarMonomio(m, &(*gradiente)[j].monomios[propias[j]], numVariables, j);
                        propias[j]++;
                    }
                }
            }
        }
    }

    free(posiciones);

    if(error){
        liberarGradiente(*gradiente, numVariables);
        *gradiente = NULL;
        return 0;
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

    *resultado = calloc(numVariables, sizeof(double));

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

