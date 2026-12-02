#include <stdio.h>
#include "funcion.h"

int main() {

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