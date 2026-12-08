#include <stdio.h>
#include <stdlib.h>
#include "funcion.h"
#include "gradiente.h"

int probarMemoria(void){

    Funcion f = {0};

    if (crearFuncion(&f, 3, 4) == 0) {
        printf("Error al crear la funcion.\n");
        return 1;
    }

    printf("Funcion creada correctamente.\n");
    printf("Variables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    liberarFuncion(&f);

    printf("Funcion liberada correctamente.\n");
    printf("Variables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    return 0;
}

int probarLectura(FILE *entrada) {

    Funcion f = {0};
    double *punto = NULL;

    if (leerFuncion(entrada, &f, &punto) == 0) {
        printf("Error al leer la funcion.\n");
        return 1;
    }

    printf("\nFuncion leida correctamente.\n");
    printf("Variables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    for (int i = 0; i < f.numMonomios; i++) {

        printf("\nMonomio %d:\n", i + 1);
        printf("Coeficiente: %g\n", f.monomios[i].coeficiente);

        printf("Exponentes: ");

        for (int j = 0; j < f.numVariables; j++) {
            printf("%d ", f.monomios[i].exponentes[j]);
        }

        printf("\n");
    }

    printf("\nPunto de evaluacion: ");

    for (int i = 0; i < f.numVariables; i++) {
        printf("%g ", punto[i]);
    }

    printf("\n");
    printf("\nExpresion matematica: ");
    mostrarFuncion(&f);
    Funcion *gradiente = NULL;

    if(calcularGradiente(&f, &gradiente) == 0) {
        printf("Error al calcular el gradiente. \n");

        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    printf("\nGradiente analitico: \n");

    for(int i = 0; i<f.numVariables; i++){

        printf("Derivada respecto a x%d: ", i + 1);

        mostrarFuncion(&gradiente[i]);
    }

    liberarGradiente(gradiente, f.numVariables);
    gradiente = NULL;

    free(punto);
    liberarFuncion(&f);

    return 0;
    }

int probarDerivacion(void) {

    Funcion original = {0};
    Funcion derivada = {0};

    if (crearFuncion(&original, 3, 1) == 0) {
        return 1;
    }

    if (crearFuncion(&derivada, 3, 1) == 0) {
        liberarFuncion(&original);
        return 1;
    }

    original.monomios[0].coeficiente = 5;
    original.monomios[0].exponentes[0] = 3;
    original.monomios[0].exponentes[1] = 2;
    original.monomios[0].exponentes[2] = 4;

    printf("\nFuncion original: ");
    mostrarFuncion(&original);

    for (int i = 0; i < original.numVariables; i++) {

        derivarMonomio(&original.monomios[0],
                      &derivada.monomios[0],
                      original.numVariables, i);

        printf("Derivada respecto a x%d: ", i + 1);
        mostrarFuncion(&derivada);
    }

    liberarFuncion(&original);
    liberarFuncion(&derivada);

    return 0;
}

int main(int argc, char *argv[]) {

    FILE *entrada = stdin;

    if (argc > 1) {

        entrada = fopen(argv[1], "r");

        if (entrada == NULL) {
            printf("Error al abrir el fichero.\n");
            return 1;
        }
    }

    if (probarMemoria() != 0) {
        if (entrada != stdin) {
            fclose(entrada);
        }
        return 1;
    }

    if (entrada == stdin) {
        printf("\nIntroduce los datos de la funcion:\n");
    }

    int resultado = probarLectura(entrada);

    if (entrada != stdin) {
        fclose(entrada);
    }

    return resultado;
}