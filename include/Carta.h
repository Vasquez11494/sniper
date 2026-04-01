#ifndef CARTA_H
#define CARTA_H

#include <string>

struct Carta
{
    int valor;
    std::string palo;
    std::string codigo;

    Carta * siguiente;
};


#endif