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

int main() {

    Monomio funcion[4] = {
        {3, {1, 1, 0}},
        {4, {0, 1, 1}},
        {2, {1, 0, 0}},
        {5, {0, 0, 0}}
    };

    double punto[3] = {1, 2, 3};

    int numMonomios = 4;
    int variable = 0;

    double resultado = derivadaParcial(funcion, numMonomios,
                                      variable, punto);

    printf("Derivada parcial de la variable %d: %.2f\n",
           variable + 1, resultado);

    return 0;
}