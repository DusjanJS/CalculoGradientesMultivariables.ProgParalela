#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double coeficiente;
    int *exponentes;
} Monomio;

double evaluarDerivadaMonomio(Monomio m, int variable,
                              int numVariables, double punto[]) {

    int exponente = m.exponentes[variable];

    if (exponente == 0 || m.coeficiente == 0) {
        return 0;
    }

    double resultado = m.coeficiente * exponente;

    for (int i = 0; i < numVariables; i++) {

        int potencia = m.exponentes[i];

        if (i == variable) {
            potencia--;
        }

        if (potencia != 0) {
            resultado = resultado * pow(punto[i], potencia);
        }
    }

    return resultado;
}

double derivadaParcial(Monomio funcion[], int numMonomios,
                       int numVariables, int variable, double punto[]) {

    double resultado = 0;

    for (int i = 0; i < numMonomios; i++) {

        resultado += evaluarDerivadaMonomio(funcion[i], variable,
                                           numVariables, punto);
    }

    return resultado;
}

void calcularGradiente(Monomio funcion[], int numMonomios,
                       int numVariables, double punto[],
                       double gradiente[]) {

    for (int i = 0; i < numVariables; i++) {

        gradiente[i] = derivadaParcial(funcion, numMonomios,
                                      numVariables, i, punto);
    }
}

void liberarFuncion(Monomio funcion[], int numMonomios) {

    if (funcion != NULL) {

        for (int i = 0; i < numMonomios; i++) {
            free(funcion[i].exponentes);
        }

        free(funcion);
    }
}

int leerDatos(Monomio funcion[], int numMonomios,
              int numVariables, double punto[]) {

    for (int i = 0; i < numMonomios; i++) {

        funcion[i].exponentes = calloc(numVariables, sizeof(int));

        if (funcion[i].exponentes == NULL) {
            return 0;
        }

        printf("Coeficiente del monomio %d: ", i + 1);

        if (scanf("%lf", &funcion[i].coeficiente) != 1 ||
            !isfinite(funcion[i].coeficiente)) {
            return 0;
        }

        printf("Exponentes del monomio %d: ", i + 1);

        for (int j = 0; j < numVariables; j++) {

            if (scanf("%d", &funcion[i].exponentes[j]) != 1 ||
                funcion[i].exponentes[j] < 0) {
                return 0;
            }
        }
    }

    printf("Valores del punto: ");

    for (int i = 0; i < numVariables; i++) {

        if (scanf("%lf", &punto[i]) != 1 ||
            !isfinite(punto[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {

    int numVariables, numMonomios;

    printf("Numero de variables: ");

    if (scanf("%d", &numVariables) != 1 || numVariables <= 0) {
        return 1;
    }

    printf("Numero de monomios: ");

    if (scanf("%d", &numMonomios) != 1 || numMonomios <= 0) {
        return 1;
    }

    Monomio *funcion = calloc(numMonomios, sizeof(Monomio));
    double *punto = calloc(numVariables, sizeof(double));
    double *gradiente = calloc(numVariables, sizeof(double));

    if (funcion == NULL || punto == NULL || gradiente == NULL ||
        !leerDatos(funcion, numMonomios, numVariables, punto)) {

        printf("Error de memoria o datos incorrectos.\n");

        liberarFuncion(funcion, numMonomios);
        free(punto);
        free(gradiente);

        return 1;
    }

    calcularGradiente(funcion, numMonomios, numVariables,
                      punto, gradiente);

    printf("Gradiente: (");

    for (int i = 0; i < numVariables; i++) {

        printf("%.2f", gradiente[i]);

        if (i < numVariables - 1) {
            printf(", ");
        }
    }

    printf(")\n");

    liberarFuncion(funcion, numMonomios);
    free(punto);
    free(gradiente);

    return 0;
}