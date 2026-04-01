#ifndef REGLAS_H
#define REGLAS_H

#include "Carta.h"
#include <iostream>
#include <cmath> // Para la funcion abs (distancia)

using namespace std;

// Regla 7: Cambia el sentido segun el Rey o el As
void actualizarSentido(Carta* tope, int &sentido) {
    if (tope->valor == 13) sentido = 2; // 13 (K) -> Descendente
    if (tope->valor == 1) sentido = 1;  // 1 (A) -> Ascendente
}

// Evalua si una carta puede entrar en una pila especifica
bool puedeColocarse(Carta* nueva, Carta* tope, int sentido) {
    if (sentido == 1) return nueva->valor > tope->valor; // Ascendente
    return nueva->valor < tope->valor;                 // Descendente
}

#endif