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

int main() {

    Monomio m;

    m.coeficiente = 3;

    m.exponentes[0] = 1;
    m.exponentes[1] = 1;
    m.exponentes[2] = 0;

    double punto[3] = {1, 2, 3};

    double resultado = evaluarMonomio(m, punto);

    printf("Resultado del monomio: %.2f\n", resultado);

    return 0;
}