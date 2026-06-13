#pragma once
#include "Punto.h"
#include "Arista.h"
#include "Circuncirculo.h"
using namespace std;


class Triangulo
{
public:
    Punto a;
    Punto b;
    Punto c;

    Triangulo(Punto a, Punto b, Punto c)
        : a(a), b(b), c(c)
    {}

    Punto circuncentro() const
    {
        Circuncirculo cc(a, b, c);
        return cc.centro;
    }

    bool circuncontieneAlPunto(const Punto& p) const
    {
        Circuncirculo cc(a, b, c);
        return cc.contiene(p);
    }

    Arista aristaAB() const { return Arista(a, b); }
    Arista aristaBC() const { return Arista(b, c); }
    Arista aristaCA() const { return Arista(c, a); }

    bool comparteVertice(const Triangulo& t) const
    {
        return (a == t.a || a == t.b || a == t.c ||
                b == t.a || b == t.b || b == t.c ||
                c == t.a || c == t.b || c == t.c);
    }

    bool operator==(const Triangulo& t) const
    {
        return a == t.a && b == t.b && c == t.c;
    }
};
