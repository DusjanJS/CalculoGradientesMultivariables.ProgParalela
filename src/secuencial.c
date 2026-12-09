#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include "funcion.h"
#include "gradiente.h"
#include <string.h>

int main(int argc, char *argv[]) {

    Funcion f = {0};

    double *punto = NULL;
    Funcion *gradiente = NULL;
    double *resultado = NULL;

    FILE *entrada = stdin;
    int rendimiento = 0;

    if (argc == 3 && strcmp(argv[2], "--rendimiento") == 0) {
    rendimiento = 1;

    } else if (argc > 2) {
        fprintf(stderr, "Uso: %s [fichero] [--rendimiento]\n", argv[0]);

    return 1;
    }

    if (argc >= 2) {
        entrada = fopen(argv[1], "r");

        if (entrada == NULL) {
            perror("Error al abrir el fichero");
            return 1;
        }

    } else {

        printf("Introduce variables, monomios, coeficientes, exponentes y punto:\n");
    }

    int lecturaCorrecta = leerFuncion(entrada, &f, &punto);

    if (entrada != stdin) 
        fclose(entrada);

    if (lecturaCorrecta == 0) {
        fprintf(stderr, "Error al leer la funcion.\n");
        return 1;
    }

    double inicio = omp_get_wtime();

    if (calcularGradiente(&f, &gradiente) == 0) {

        fprintf(stderr, "Error al calcular el gradiente.\n");
        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    double finDerivacion = omp_get_wtime();

    if (evaluarGradiente(gradiente, f.numVariables, punto, &resultado) == 0) {

        fprintf(stderr, "Error al evaluar el gradiente.\n");

        liberarGradiente(gradiente, f.numVariables);
        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    double fin = omp_get_wtime();

    printf("\nVariables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    if (rendimiento == 0) {
        printf("\nFuncion original: ");
        mostrarFuncion(&f);
        printf("\nPunto de evaluacion: (");

    for (int i = 0; i < f.numVariables; i++) {
        printf("%.15g", punto[i]);

        if (i < f.numVariables - 1) {
            printf(", ");
        }
    }

    printf(")\n");
    printf("\nGradiente analitico:\n");

    for (int i = 0; i < f.numVariables; i++) {
        printf("Derivada respecto a x%d: ", i + 1);
        mostrarFuncion(&gradiente[i]);
    }
}

    printf("\nGradiente numerico: (");

    for (int i = 0; i < f.numVariables; i++) {
        printf("%.15g", resultado[i]);

        if (i < f.numVariables - 1)
            printf(", ");
    }

    printf(")\n");
    
    printf("\nTiempo de derivacion: %.9f s\n",
           finDerivacion - inicio);

    printf("Tiempo de evaluacion: %.9f s\n",
           fin - finDerivacion);

    printf("Tiempo total de calculo: %.9f s\n",
           fin - inicio);

    free(resultado);
    liberarGradiente(gradiente, f.numVariables);
    free(punto);
    liberarFuncion(&f);

    return 0;
}