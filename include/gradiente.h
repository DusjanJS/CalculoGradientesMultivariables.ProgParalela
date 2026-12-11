#ifndef GRADIENTE_H
#define GRADIENTE_H

#include "funcion.h"

//Derivadas
void derivarMonomio(const Monomio *original, Monomio *derivado, int numVariables, int variable);
int derivarFuncion(const Funcion *original, Funcion *derivada, int variable);

//gradiente
int calcularGradiente(const Funcion *original, Funcion **gradiente);
void liberarGradiente(Funcion *gradiente, int numVariables);

//Evaluacion Numerica
double evaluarMonomio(const Monomio *m, int numVariables, const double *punto);
double evaluarFuncion(const Funcion *f, const double *punto);
int evaluarGradiente(const Funcion *gradiente, int numVariables, const double *punto, double **resultado);

//tabla de potencias
double *crearTablaPotencias(const double *punto, int numVariables);
double evaluarFuncionConTabla(const Funcion *f, const double *punto, const double *potencias);
double evaluarMonomioConTabla(const Monomio *m, int numVariables, const double *punto, const double *potencias);

#endif
