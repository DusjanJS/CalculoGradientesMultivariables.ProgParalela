#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <time.h>

int leerEnteroPositivo(const char *texto, int *valor) {
    char *fin; 
    errno = 0;
    long numero = strtol(texto, &fin, 10);

    if (errno != 0 || fin == texto || *fin != '\0' || numero <= 0 || numero > INT_MAX) 
        return 0; 

    *valor = (int) numero; 
    return 1; 
}

int main(int argc, char *argv[]) {
    if (argc != 4 && argc != 5) {
        fprintf(stderr, "Uso: %s variables monomios fichero [semilla]\n", argv[0]);
        return 1;
    }

    int numVariables, numMonomios; 

    if (!leerEnteroPositivo(argv[1], &numVariables) || !leerEnteroPositivo(argv[2], &numMonomios)) {
        fprintf(stderr, "dimensiones incorrectas. \n");
        return 1; 
    }

    unsigned int semilla = (unsigned int) time(NULL);

    if (argc == 5) {
        int semillaManual; 

        if (!leerEnteroPositivo(argv[4], &semillaManual)) {
            fprintf(stderr, "semilla incorrecta.\n");
            return 1; 
        }
        semilla = (unsigned int) semillaManual;
    }
    srand(semilla);

    FILE *salida = fopen(argv[3], "w");

    if (salida == NULL) {
        perror("error al crear el fichero.");
        return 1; 
    }
    fprintf(salida, "%d %d\n", numVariables, numMonomios);

    for (int i=0; i < numMonomios; i++) {
        int coeficiente = rand() % 21 - 10; 
        fprintf(salida, "%d", coeficiente);

        for (int j=0; j < numVariables; j++) {
            int exponente = rand() % 4; 
            fprintf(salida, " %d", exponente);
        }
        fprintf(salida,"\n" );
    }

    for (int i=0; i < numVariables; i++) {
        double coordenada = (90 + rand() %21) / 100.0;
        fprintf(salida, "%.2f", coordenada);

        if (i < numVariables -1) {
            fprintf(salida, " ");
        }
    }
    fprintf(salida, "\n");

    int errorEscritura = ferror(salida);

    if (fclose(salida) != 0 || errorEscritura) {
    fprintf(stderr, "Error al escribir el fichero.\n");
    return 1;
}

    printf("Fichero generado: %s\n", argv[3]);
    printf("Variables: %d\n", numVariables);
    printf("Monomios: %d\n", numMonomios);
    printf("Semilla: %u\n", semilla);

return 0;
}