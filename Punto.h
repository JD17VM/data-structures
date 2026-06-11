#pragma once
#include <cmath>
using namespace std;


class Punto
{
public:
    double x;
    double y;

    Punto(double x = 0.0, double y = 0.0)
    {
        this->x = x;
        this->y = y;
    }

    bool operator==(const Punto& otro) const
    {
        return fabs(x - otro.x) < 1e-9 && fabs(y - otro.y) < 1e-9;
    }

    bool operator!=(const Punto& otro) const
    {
        return !(*this == otro);
    }

    double distancia(const Punto& otro) const
    {
        double dx = x - otro.x;
        double dy = y - otro.y;
        return sqrt(dx * dx + dy * dy);
    }
};
