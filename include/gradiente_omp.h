#ifndef GRADIENTE_OMP_H
#define GRADIENTE_OMP_H

#include "gradiente.h"

// Paralelizacion por variables
int calcularGradienteVariables(const Funcion *original, Funcion **gradiente);
int evaluarGradienteVariables(const Funcion *gradiente, int numVariables, const double *punto, double **resultado);

//Paralelizacion por monomios
int calcularGradienteMonomios(const Funcion *original, Funcion **gradiente);
int evaluarGradienteMonomios(const Funcion *gradiente, int numVariables, const double *punto, double **resultado);

//Paralelismo anidado
int calcularGradienteAnidado(const Funcion *original, Funcion **gradiente, int hilosVariables, int hilosMonomios);
int evaluarGradienteAnidado(const Funcion *gradiente, int numVariables, const double *punto, double **resultado, int hilosVariables, int hilosMonomios);

#endif