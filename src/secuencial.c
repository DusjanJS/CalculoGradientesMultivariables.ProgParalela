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

int main() {

    Monomio m;

    m.coeficiente = 3;

    m.exponentes[0] = 1;
    m.exponentes[1] = 1;
    m.exponentes[2] = 0;

    double punto[3] = {1, 2, 3};

    Monomio derivada = derivarMonomio(m, 0);

    double resultado = evaluarMonomio(derivada, punto);

    printf("Coeficiente de la derivada: %.2f\n", derivada.coeficiente);

    for (int i = 0; i < 3; i++) {
        printf("Exponente de variable %d: %d\n",
               i + 1, derivada.exponentes[i]);
    }

    printf("Resultado de la derivada: %.2f\n", resultado);

    return 0;
}