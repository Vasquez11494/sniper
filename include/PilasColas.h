#ifndef PILAS_COLAS_H
#define PILAS_COLAS_H

#include "Carta.h"

void apilar(Carta *&pilaActual, Carta *cartaNueva)
{
    cartaNueva->siguiente = pilaActual;
    pilaActual = cartaNueva;
}

void CartaAlFinal(Carta *&primeraFila, Carta *&ultimaFila, Carta *cartaNueva)
{
    cartaNueva->siguiente = nullptr;

    if (primeraFila == nullptr)
    {
        primeraFila = cartaNueva;
        ultimaFila = cartaNueva;
    }
    else
    {
        ultimaFila->siguiente = cartaNueva;
        ultimaFila = cartaNueva;
    }
}

Carta *QuitarElPrimero(Carta *&primerafila, Carta *&ultimaFila)
{
    if (primerafila == nullptr)
        return nullptr;

    Carta *CartaASacar = primerafila;
    primerafila = primerafila->siguiente;

    if (primerafila == nullptr)
    {
        ultimaFila = nullptr;
    }
    CartaASacar->siguiente = nullptr;

    return CartaASacar;
}
#endif