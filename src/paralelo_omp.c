#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <errno.h>
#include <limits.h>
#include "funcion.h"
#include "gradiente_omp.h"

static int leerEnterosPositivo(const char *texto, int *valor){
    char *fin;

    errno = 0;

    long numero = strtol(texto, &fin, 10);

    if(errno != 0 || fin == texto || *fin != '\0' || numero <= 0 || numero > INT_MAX)
        return 0;

    *valor = (int) numero;

    return 1;
}

static void mostrarUso(const char *programa){
    printf("Uso: \n");

    printf("%s archivo variables hilos [--rendimiento]\n", programa);

    printf("%s archivo monomios hilos [--rendimiento]\n", programa);

    printf("%s archivo anidado hilosVariables hilosMonomios [--rendimiento]\n", programa);
}

int main(int argc, char *argv[]) {
    Funcion f = {0};

    double *punto = NULL;
    Funcion *gradiente = NULL;
    double *resultado = NULL;

    int hilosVariables = 1; 
    int hilosMonomios = 1; 
    int rendimiento = 0;

    if(argc<4){
        mostrarUso(argv[0]);
        return 1;
    }

    const char *archivo = argv[1];
    const char *estrategia = argv[2];

    int siguienteArgumento;

    if(strcmp(estrategia, "variables") == 0){
        if(!leerEnterosPositivo(argv[3], &hilosVariables)){
            mostrarUso(argv[0]);
            return 1;
        }

        siguienteArgumento = 4;
    }else if(strcmp(estrategia, "monomios") == 0){
        if(!leerEnterosPositivo(argv[3], &hilosMonomios)) { 
            mostrarUso(argv[0]);
            return 1;
        }

        siguienteArgumento = 4;
    }else if(strcmp(estrategia, "anidado") == 0){
        if(argc < 5 ||
           !leerEnterosPositivo(argv[3], &hilosVariables) ||
          !leerEnterosPositivo(argv[4], &hilosMonomios)){
          mostrarUso(argv[0]);
          return 1;
        }

        siguienteArgumento = 5;

    }else{
        mostrarUso(argv[0]);
        return 1;
    }

    if(argc > siguienteArgumento){
        if(argc == siguienteArgumento + 1 && strcmp(argv[siguienteArgumento], "--rendimiento") == 0)
            rendimiento = 1;
        else{
            mostrarUso(argv[0]);
            return 1;
        }
    }

    omp_set_dynamic(0);

    if(strcmp(estrategia, "anidado")== 0)
        omp_set_max_active_levels(2);
    else{
        omp_set_max_active_levels(1);

        if(strcmp(estrategia, "variables") == 0)
            omp_set_num_threads(hilosVariables);
        else
            omp_set_num_threads(hilosMonomios);
    }

    FILE *entrada = fopen(archivo, "r");

    if(entrada == NULL) {
        fprintf(stderr, "Error al abrir el archivo.\n");
        return 1;
    }

    int lecturaCorrecta = leerFuncion(entrada, &f, &punto);

    fclose(entrada);

    if(!lecturaCorrecta) { 
        fprintf(stderr, "Error al leer la funcion.\n");
        return 1;
    }

    int correcto;
    
    //Inicio de la derivación
    double inicio = omp_get_wtime();

    if(strcmp(estrategia, "variables") == 0)
        correcto = calcularGradienteVariables(&f, &gradiente);
    else if(strcmp(estrategia, "monomios") == 0)
        correcto = calcularGradienteMonomios(&f, &gradiente);
    else
        correcto = calcularGradienteAnidado(&f, &gradiente, hilosVariables, hilosMonomios);
    
    //Fin de la derivación e inicio de la evaluación
    double finDerivacion = omp_get_wtime();

    if(!correcto) {
        fprintf(stderr, "Error al calcular el gradiente.\n");

        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    if(strcmp(estrategia, "variables") == 0)
        correcto = evaluarGradienteVariables(gradiente, f.numVariables, punto, &resultado);
    else if(strcmp(estrategia, "monomios") == 0)
        correcto = evaluarGradienteMonomios(gradiente, f.numVariables, punto, &resultado);
    else
        correcto = evaluarGradienteAnidado(gradiente, f.numVariables, punto, &resultado, hilosVariables, hilosMonomios);

    //Fn de la evaluación
    double fin = omp_get_wtime();

    if(!correcto) {
        fprintf(stderr, "Error al evaluar el gradiente.\n");

        liberarGradiente(gradiente, f.numVariables);
        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    printf("Estrategia; %s\n", estrategia);
    printf("Variables; %d\n", f.numVariables);
    printf("Monomios; %d\n", f.numMonomios);

    printf("Hilos de variables: %d\n", hilosVariables);
    printf("Hilos de monomios: %d\n", hilosMonomios);

    printf("Hilos totales solicitados: %lld\n", (long long) hilosVariables * hilosMonomios);

    if(!rendimiento) {
        printf("\nFuncion original: \n");
        mostrarFuncion(&f);

        printf("\nPunto de evaluacion: (");

        for(int i = 0; i < f.numVariables; i++){
            printf("%.6g", punto[i]);

            if(i < f.numVariables - 1)
                printf(", ");
        }

        printf(")\n");

        printf("\nGradiente analitico: \n");

        for(int i = 0; i < f.numVariables; i++){
            printf("Derivada respecto a x%d: ", i+1);
            mostrarFuncion(&gradiente[i]);
            printf("\n");
        }
    }

    printf("\nGradiente numerico: (");

    for(int i = 0; i < f.numVariables; i++){
        printf("%.10g", resultado[i]);

        if(i < f.numVariables - 1)
            printf(", ");
    }

    printf(")\n");

    printf("\nTiempo de derivacion: %.9f segundos\n", finDerivacion - inicio);

    printf("\nTiempo de evaluacion: %.9f segundos\n", fin - finDerivacion);

    printf("\nTiempo total: %.9f segundos\n", fin - inicio);

    free(resultado);
    liberarGradiente(gradiente, f.numVariables);
    free(punto);
    liberarFuncion(&f);

    return 0;
}