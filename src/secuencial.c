#include <stdio.h>
#include <math.h>

typedef struct {
    double coeficiente;
    int exponentes[3];
} Monomio;

double evaluarMonomio(Monomio m, double punto[]) {

    double resultado = m.coeficiente;

    for (int i = 0; i < 3; i++) {
        resultado = resultado * pow(punto[i], m.exponentes[i]);
    }

    return resultado;
}

Monomio derivarMonomio(Monomio m, int variable) {

    if (m.exponentes[variable] == 0) {
        m.coeficiente = 0;
    } else {
        m.coeficiente = m.coeficiente * m.exponentes[variable];
        m.exponentes[variable]--;
    }

    return m;
}

double derivadaParcial(Monomio funcion[], int numMonomios,
                       int variable, double punto[]) {

    double resultado = 0;

    for (int i = 0; i < numMonomios; i++) {

        Monomio derivada = derivarMonomio(funcion[i], variable);

        resultado = resultado + evaluarMonomio(derivada, punto);
    }

    return resultado;
}

void calcularGradiente(Monomio funcion[], int numMonomios,
                       int numVariables, double punto[],
                       double gradiente[]) {

    for (int i = 0; i < numVariables; i++) {

        gradiente[i] = derivadaParcial(funcion, numMonomios,
                                      i, punto);
    }
}

int main() {

    Monomio funcion[4] = {
        {3, {1, 1, 0}},
        {4, {0, 1, 1}},
        {2, {1, 0, 0}},
        {5, {0, 0, 0}}
    };

    double punto[3] = {1, 2, 3};
    double gradiente[3];

    int numMonomios = 4;
    int numVariables = 3;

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

    return 0;
}