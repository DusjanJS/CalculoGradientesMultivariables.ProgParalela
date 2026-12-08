#ifndef GRADIENTE_H
#define GRADIENTE_H

#include "funcion.h"

void derivarMonomio(const Monomio *original, Monomio *derivado, int numVariables, int variable);
int derivarFuncion(const Funcion *original, Funcion *derivada, int variable);
 
int calcularGradiente(const Funcion *original, Funcion **gradiente);
void liberarGradiente(Funcion *gradiente, int numVariables);

#endif
