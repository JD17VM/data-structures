#pragma once
#include "Punto.h"
#include <cmath>
#include <iostream>
using namespace std;


class Circuncirculo
{
public:
    Punto  centro;
    double radio;

    // Constructor: recibe los 3 vertices del triangulo
    Circuncirculo(const Punto& a, const Punto& b, const Punto& c)
    {
        // Trasladar al origen respecto a 'a'
        double ax = b.x - a.x;
        double ay = b.y - a.y;
        double bx = c.x - a.x;
        double by = c.y - a.y;

        double D = 2.0 * (ax * by - ay * bx);

        if (fabs(D) < 1e-10)
        {
            // Triangulo degenerado (puntos colineales)
            centro = Punto(0.0, 0.0);
            radio  = 1e18;
            return;
        }

        double ab2 = ax * ax + ay * ay;
        double bc2 = bx * bx + by * by;

        // ACTIVIDAD 1: formula del circuncentro
        double ux = (by * ab2 - ay * bc2) / D;
        double uy = (ax * bc2 - bx * ab2) / D;

        centro = Punto(a.x + ux, a.y + uy);
        radio  = sqrt(ux * ux + uy * uy);   // ACTIVIDAD 2: radio
    }

    // ACTIVIDAD 2: bool contiene(Punto p)
    // Retorna true si p esta estrictamente dentro del circuncirculo
    bool contiene(const Punto& p) const
    {
        double dx   = p.x - centro.x;
        double dy   = p.y - centro.y;
        double dist2 = dx * dx + dy * dy;
        return dist2 < (radio * radio - 1e-10);
    }

    void imprimir() const
    {
        cout << "Circuncentro: (" << centro.x << " , " << centro.y << ")" << endl;
        cout << "Radio       : "  << radio << endl;
    }
};
