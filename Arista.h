#pragma once
#include "Punto.h"
using namespace std;

class Arista
{
public:
    Punto p1;
    Punto p2;

    Arista(Punto p1, Punto p2)
        : p1(p1), p2(p2)
    {}

    // Dos aristas son iguales sin importar la dirección
    bool operator==(const Arista& otra) const
    {
        return (p1 == otra.p1 && p2 == otra.p2) ||
               (p1 == otra.p2 && p2 == otra.p1);
    }

    bool operator!=(const Arista& otra) const
    {
        return !(*this == otra);
    }
};
