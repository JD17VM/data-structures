#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <string>
#include <cmath>
#include <iomanip>
#include "Punto.h"
#include "Arista.h"
#include "Triangulo.h"
#include "Circuncirculo.h"
using namespace std;

// ============================================================
// ACTIVIDADES 3-6: Algoritmo Bowyer-Watson
// Construye la Triangulacion de Delaunay a partir de un
// conjunto de puntos usando insercion incremental.
// Complejidad promedio: O(n log n)
// ============================================================
vector<Triangulo> bowyerWatson(vector<Punto>& puntos, bool verbose)
{
    vector<Triangulo> triangulacion;
    if (puntos.empty()) return triangulacion;

    // Bounding box para crear el super-triangulo
    double minX = puntos[0].x, minY = puntos[0].y;
    double maxX = puntos[0].x, maxY = puntos[0].y;
    for (const Punto& p : puntos)
    {
        minX = min(minX, p.x);
        minY = min(minY, p.y);
        maxX = max(maxX, p.x);
        maxY = max(maxY, p.y);
    }

    double dx      = maxX - minX;
    double dy      = maxY - minY;
    double delta   = max(dx, dy);
    double midX    = (minX + maxX) / 2.0;
    double midY    = (minY + maxY) / 2.0;

    // PASO 1: Super-triangulo que contiene todos los puntos
    Punto st1(midX - 20.0 * delta, midY - delta);
    Punto st2(midX,                midY + 20.0 * delta);
    Punto st3(midX + 20.0 * delta, midY - delta);
    Triangulo superT(st1, st2, st3);
    triangulacion.push_back(superT);

    // PASO 2: Insertar puntos uno a uno
    for (const Punto& punto : puntos)
    {
        // ACTIVIDAD 4: Paso 3 - Encontrar triangulos invalidos
        vector<int> indiceMalos;
        for (int i = 0; i < (int)triangulacion.size(); i++)
        {
            if (triangulacion[i].circuncontieneAlPunto(punto))
                indiceMalos.push_back(i);
        }

        if (verbose)
        {
            cout << "  Punto insertado: (" << punto.x << "," << punto.y << ")"
                 << "  ->  Triangulos eliminados: " << indiceMalos.size() << endl;
        }

        // ACTIVIDAD 5: Paso 5 - Construir la cavidad poligonal
        // Aristas que forman la frontera de la cavidad
        // (aparecen solo en 1 triangulo malo => no son internas)
        vector<Arista> frontera;
        for (int idx : indiceMalos)
        {
            vector<Arista> aristas = {
                triangulacion[idx].aristaAB(),
                triangulacion[idx].aristaBC(),
                triangulacion[idx].aristaCA()
            };

            for (const Arista& arista : aristas)
            {
                int conteo = 0;
                for (int idx2 : indiceMalos)
                {
                    vector<Arista> otras = {
                        triangulacion[idx2].aristaAB(),
                        triangulacion[idx2].aristaBC(),
                        triangulacion[idx2].aristaCA()
                    };
                    for (const Arista& otra : otras)
                    {
                        if (arista == otra) conteo++;
                    }
                }
                // Si aparece exactamente 1 vez es arista de frontera
                if (conteo == 1)
                    frontera.push_back(arista);
            }
        }

        // PASO 4: Eliminar triangulos invalidos (de mayor a menor indice)
        sort(indiceMalos.rbegin(), indiceMalos.rend());
        for (int idx : indiceMalos)
            triangulacion.erase(triangulacion.begin() + idx);

        // ACTIVIDAD 6: Paso 6 - Retriangular la cavidad
        for (const Arista& arista : frontera)
        {
            Triangulo nuevoTriangulo(arista.p1, arista.p2, punto);
            triangulacion.push_back(nuevoTriangulo);
        }
    }

    // PASO 7: Eliminar triangulos que tocan el super-triangulo
    triangulacion.erase(
        remove_if(triangulacion.begin(), triangulacion.end(),
            [&](const Triangulo& t)
            {
                return t.comparteVertice(superT);
            }),
        triangulacion.end()
    );

    return triangulacion;
}


vector<Arista> construirVoronoi(const vector<Triangulo>& triangulacion)
{
    vector<Arista> aristasVoronoi;

    for (size_t i = 0; i < triangulacion.size(); i++)
    {
        for (size_t j = i + 1; j < triangulacion.size(); j++)
        {
            const Triangulo& t1 = triangulacion[i];
            const Triangulo& t2 = triangulacion[j];

            // Verificar si comparten una arista (son vecinos)
            vector<Arista> ars1 = { t1.aristaAB(), t1.aristaBC(), t1.aristaCA() };
            vector<Arista> ars2 = { t2.aristaAB(), t2.aristaBC(), t2.aristaCA() };

            bool sonVecinos = false;
            for (const Arista& a1 : ars1)
            {
                for (const Arista& a2 : ars2)
                {
                    if (a1 == a2) { sonVecinos = true; break; }
                }
                if (sonVecinos) break;
            }

            if (sonVecinos)
            {
                // Arista Voronoi: une los circuncentros de ambos triangulos
                Punto cc1 = t1.circuncentro();
                Punto cc2 = t2.circuncentro();
                aristasVoronoi.push_back(Arista(cc1, cc2));
            }
        }
    }
    return aristasVoronoi;
}

// Cuenta vertices Voronoi unicos (circuncentros distintos)
int contarVerticesVoronoi(const vector<Arista>& aristas)
{
    vector<Punto> vertices;
    for (const Arista& a : aristas)
    {
        bool e1 = false, e2 = false;
        for (const Punto& v : vertices)
        {
            if (v == a.p1) e1 = true;
            if (v == a.p2) e2 = true;
        }
        if (!e1) vertices.push_back(a.p1);
        if (!e2) vertices.push_back(a.p2);
    }
    return (int)vertices.size();
}

vector<Punto> leerPuntos(const string& archivo, int limite = -1)
{
    vector<Punto> puntos;
    ifstream f(archivo);
    if (!f.is_open())
    {
        cerr << "  [!] No se pudo abrir: " << archivo << endl;
        return puntos;
    }
    double x, y;
    int cnt = 0;
    while (f >> x >> y)
    {
        if (limite != -1 && cnt >= limite) break;
        puntos.push_back(Punto(x, y));
        cnt++;
    }
    return puntos;
}


int main()
{
    cout << "=========================================================" << endl;
    cout << "  TRIANGULACION DE DELAUNAY - BOWYER-WATSON" << endl;
    cout << "  Diagramas de Voronoi | Estructuras de Datos Avanzados" << endl;
    cout << "=========================================================" << endl;

    // ----------------------------------------------------------
    // ACTIVIDAD 1: Circuncentro
    // ----------------------------------------------------------
    cout << "\n--- ACTIVIDAD 1: Circuncentro ---" << endl;
    {
        // Triangulo de ejemplo con circuncentro conocido
        Punto pA(0, 0), pB(25, 0), pC(0, 14.4);
        Triangulo tEj(pA, pB, pC);
        Punto cc = tEj.circuncentro();
        cout << "Triangulo: (" << pA.x << "," << pA.y << ") "
             << "(" << pB.x << "," << pB.y << ") "
             << "(" << pC.x << "," << pC.y << ")" << endl;
        cout << "Circuncentro: (" << cc.x << " , " << cc.y << ")" << endl;
    }

    // ----------------------------------------------------------
    // ACTIVIDAD 2: Circuncirculo
    // ----------------------------------------------------------
    cout << "\n--- ACTIVIDAD 2: Circuncirculo ---" << endl;
    {
        Punto pA(0, 0), pB(25, 0), pC(0, 14.4);
        Circuncirculo circ(pA, pB, pC);
        circ.imprimir();

        Punto pDentro(5, 5);
        Punto pFuera(30, 30);
        cout << "Punto (5,5)   contiene: " << (circ.contiene(pDentro) ? "SI" : "NO") << endl;
        cout << "Punto (30,30) contiene: " << (circ.contiene(pFuera)  ? "SI" : "NO") << endl;
    }

    // ----------------------------------------------------------
    // ACTIVIDADES 3-6: Triangulacion Delaunay desde puntos.txt
    // ----------------------------------------------------------
    cout << "\n--- ACTIVIDADES 3-6: Triangulacion de Delaunay ---" << endl;
    {
        vector<Punto> puntos = leerPuntos("puntos.txt");
        if (puntos.empty())
        {
            cout << "  Usando puntos internos del PDF..." << endl;
            puntos = { Punto(10,20), Punto(35,42), Punto(70,11),
                       Punto(15,60), Punto(80,75), Punto(55,30), Punto(40,90) };
        }

        cout << "Puntos leidos: " << puntos.size() << endl;
        vector<Triangulo> tri = bowyerWatson(puntos, true);

        cout << "\nTriangulacion completada." << endl;
        cout << "Numero de triangulos Delaunay: " << tri.size() << endl;

        cout << "\nListado de triangulos:" << endl;
        for (size_t i = 0; i < tri.size(); i++)
        {
            cout << "  T" << i+1 << ": ("
                 << tri[i].a.x << "," << tri[i].a.y << ") - ("
                 << tri[i].b.x << "," << tri[i].b.y << ") - ("
                 << tri[i].c.x << "," << tri[i].c.y << ")" << endl;
        }

        // ACTIVIDAD 7
        cout << "\n--- ACTIVIDAD 7: Diagrama de Voronoi ---" << endl;
        vector<Arista> voronoi = construirVoronoi(tri);
        int nVertices = contarVerticesVoronoi(voronoi);

        cout << "Numero de regiones (sitios): " << puntos.size() << endl;
        cout << "Numero de vertices Voronoi : " << nVertices      << endl;
        cout << "Numero de aristas Voronoi  : " << voronoi.size() << endl;

        cout << "\nAristas Voronoi generadas:" << endl;
        for (size_t i = 0; i < voronoi.size(); i++)
        {
            cout << "  V" << i+1 << ": ("
                 << fixed << setprecision(2)
                 << voronoi[i].p1.x << "," << voronoi[i].p1.y << ") -- ("
                 << voronoi[i].p2.x << "," << voronoi[i].p2.y << ")" << endl;
        }
    }

    // ----------------------------------------------------------
    // ACTIVIDAD 8: Analisis experimental con ciudad.txt
    // SECCION 2.4: Tabla de complejidad
    // ----------------------------------------------------------
    cout << "\n--- ACTIVIDAD 8 / 2.4: Analisis de Complejidad ---" << endl;
    cout << "\nArchivo: ciudad.txt" << endl;
    cout << left
         << setw(8)  << "n"
         << setw(16) << "Triangulos"
         << setw(18) << "Aristas Voronoi"
         << setw(16) << "Vertices Voronoi"
         << "Tiempo(ms)" << endl;
    cout << string(75, '-') << endl;

    vector<int> ns = {50, 100, 150, 200, 250};
    for (int n : ns)
    {
        vector<Punto> ptsN = leerPuntos("ciudad.txt", n);
        if (ptsN.empty()) continue;

        auto t0 = chrono::high_resolution_clock::now();
        vector<Triangulo> tri = bowyerWatson(ptsN, false);
        vector<Arista>    vor = construirVoronoi(tri);
        auto t1 = chrono::high_resolution_clock::now();

        double ms = chrono::duration<double, milli>(t1 - t0).count();
        int vv    = contarVerticesVoronoi(vor);

        cout << left
             << setw(8)  << n
             << setw(16) << tri.size()
             << setw(18) << vor.size()
             << setw(16) << vv
             << fixed << setprecision(3) << ms << endl;
    }

    cout << "\n=========================================================" << endl;
    cout << "  Fin de la ejecucion." << endl;
    cout << "=========================================================" << endl;

    return 0;
}
