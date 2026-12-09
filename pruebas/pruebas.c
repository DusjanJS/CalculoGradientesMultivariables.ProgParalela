#include <stdio.h>
#include <stdlib.h>
#include "funcion.h"
#include "gradiente.h"

int probarMemoria(void) {

    Funcion f = {0};

    if (crearFuncion(&f, 3, 4) == 0) {
        printf("Error al crear la funcion.\n");
        return 1;
    }

    printf("Funcion creada correctamente.\n");
    printf("Variables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    int correcta = f.numVariables == 3 && f.numMonomios == 4
                   && f.monomios != NULL;

    liberarFuncion(&f);

    if (!correcta || f.monomios != NULL ||
        f.numVariables != 0 || f.numMonomios != 0) {

        printf("Error en la prueba de memoria.\n");
        return 1;
    }

    printf("Funcion liberada correctamente.\n");

    return 0;
}

int probarDerivacion(void) {

    Funcion original = {0};
    Funcion derivada = {0};

    int exponentes[] = {3, 2, 4};
    int correcta = 1;

    if (crearFuncion(&original, 3, 1) == 0) {
        return 1;
    }

    if (crearFuncion(&derivada, 3, 1) == 0) {
        liberarFuncion(&original);
        return 1;
    }

    original.monomios[0].coeficiente = 5;

    for (int i = 0; i < 3; i++) {
        original.monomios[0].exponentes[i] = exponentes[i];
    }

    printf("\nPrueba de derivacion de un monomio:\n");
    mostrarFuncion(&original);

    for (int i = 0; i < 3; i++) {

        derivarMonomio(&original.monomios[0],
                      &derivada.monomios[0], 3, i);

        printf("Derivada respecto a x%d: ", i + 1);
        mostrarFuncion(&derivada);

        if (derivada.monomios[0].coeficiente !=
            5 * exponentes[i]) {

            correcta = 0;
        }

        for (int j = 0; j < 3; j++) {

            if (derivada.monomios[0].exponentes[j] !=
                exponentes[j] - (j == i)) {

                correcta = 0;
            }
        }
    }

    liberarFuncion(&original);
    liberarFuncion(&derivada);

    printf("Prueba de derivacion: %s\n",
           correcta ? "OK" : "ERROR");

    return correcta ? 0 : 1;
}

int probarLectura(FILE *entrada) {

    Funcion f = {0};

    double *punto = NULL;
    Funcion *gradiente = NULL;
    double *resultado = NULL;

    if (leerFuncion(entrada, &f, &punto) == 0) {
        printf("Error al leer la funcion.\n");
        return 1;
    }

    printf("\nFuncion leida correctamente.\n");
    printf("Variables: %d\n", f.numVariables);
    printf("Monomios: %d\n", f.numMonomios);

    for (int i = 0; i < f.numMonomios; i++) {

        printf("\nMonomio %d:\n", i + 1);
        printf("Coeficiente: %g\n",
               f.monomios[i].coeficiente);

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

    printf("\n\nExpresion matematica: ");
    mostrarFuncion(&f);

    // Construccion del gradiente analitico

    if (calcularGradiente(&f, &gradiente) == 0) {

        printf("Error al calcular el gradiente.\n");

        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    printf("\nGradiente analitico:\n");

    for (int i = 0; i < f.numVariables; i++) {

        printf("Derivada respecto a x%d: ", i + 1);
        mostrarFuncion(&gradiente[i]);
    }

    // Evaluacion individual de los monomios

    printf("\nEvaluacion de los monomios originales:\n");

    for (int i = 0; i < f.numMonomios; i++) {

        double valor = evaluarMonomio(&f.monomios[i],
                                      f.numVariables,
                                      punto);

        printf("Monomio %d: %.15g\n", i + 1, valor);
    }

    // Evaluacion de la funcion original

    printf("\nValor de la funcion: %.15g\n",
           evaluarFuncion(&f, punto));

    // Evaluacion numerica del gradiente

    if (evaluarGradiente(gradiente, f.numVariables,
                         punto, &resultado) == 0) {

        printf("Error al evaluar el gradiente.\n");

        liberarGradiente(gradiente, f.numVariables);
        free(punto);
        liberarFuncion(&f);

        return 1;
    }

    printf("\nGradiente numerico: (");

    for (int i = 0; i < f.numVariables; i++) {

        printf("%.15g", resultado[i]);

        if (i < f.numVariables - 1) {
            printf(", ");
        }
    }

    printf(")\n");

    // Liberacion de memoria

    free(resultado);
    liberarGradiente(gradiente, f.numVariables);
    free(punto);
    liberarFuncion(&f);

    return 0;
}

int main(int argc, char *argv[]) {

    if (argc > 2) {
        fprintf(stderr, "Uso: %s [fichero]\n", argv[0]);
        return 1;
    }

    if (probarMemoria() != 0 || probarDerivacion() != 0) {
        return 1;
    }

    FILE *entrada = stdin;

    if (argc == 2) {

        entrada = fopen(argv[1], "r");

        if (entrada == NULL) {
            perror("Error al abrir el fichero");
            return 1;
        }

    } else {

        printf("\nIntroduce variables, monomios, "
               "coeficientes, exponentes y punto:\n");
    }

    int resultado = probarLectura(entrada);

    if (entrada != stdin) {
        fclose(entrada);
    }

    return resultado;
}