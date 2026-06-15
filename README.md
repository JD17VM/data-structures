# Triangulación de Delaunay y Diagrama de Voronoi

Implementación del Algoritmo Bowyer-Watson para construir la Triangulación de Delaunay y su Diagrama de Voronoi dual.

---

## V. Análisis de Complejidad — Actividad 8 / Sección 2.4

Se ejecutó el programa sobre el archivo `ciudad.txt`, generado a partir de 250 puntos extraídos de la imagen aérea de la Plaza de Armas de Arequipa. A continuación se presentan los resultados obtenidos para distintos valores de `n`:

| n   | Triángulos | Aristas Voronoi | Vértices Voronoi | Tiempo (ms) |
|-----|-----------|----------------|-----------------|-------------|
| 50  | 85        | 121            | 79              | 0.360       |
| 100 | 181       | 263            | 176             | 1.174       |
| 150 | 279       | 409            | 274             | 2.381       |
| 200 | 371       | 543            | 366             | 3.889       |
| 250 | 466       | 683            | 456             | 5.609       |

### Observaciones

- La cantidad de triángulos crece linealmente con `n`, conforme predice la fórmula de Euler: `|T| ≈ 2n - 2 - k` (donde `k` = puntos en el convex hull).
- Las aristas Voronoi son aproximadamente `1.5n` (relación de Euler para grafos planares).
- El tiempo de ejecución crece polinomialmente cercano a `O(n²)` para el rango analizado, porque la búsqueda de vecinos Voronoi es `O(T²)`. Con una estructura espacial (k-d tree o R-tree) se reduciría a `O(n log n)` garantizado.
- Para `n = 250` el tiempo total es 5.6 ms, completamente viable en aplicaciones reales.

---

## 5.1 Análisis de Preguntas (Actividad 8, Fase 4)

**1. ¿Cómo afecta la densidad de puntos?**

A mayor densidad de puntos, mayor es la subdivisión del espacio: el número de regiones Voronoi crece linealmente con `n`, lo que permite representar áreas con mayor precisión. Sin embargo, también aumenta la carga computacional. Zonas con puntos muy próximos generan regiones pequeñas y circuncírculos pequeños, lo que reduce el número de triángulos inválidos por inserción y acelera cada paso individual.

**2. ¿Qué regiones generan más subdivisiones?**

Las regiones de la imagen donde los puntos están más concentrados (como las esquinas de la catedral y las columnas del portal en la Plaza de Armas) generan mayor cantidad de triángulos y aristas Voronoi. Los bordes arquitectónicos con muchos cambios de ángulo dan origen a circuncírculos pequeños y triángulos bien definidos. Las zonas homogéneas (interior de la plaza, techos planos) producen polígonos Voronoi grandes.

**3. ¿Cómo varía el número de triángulos?**

El número de triángulos sigue la relación de Euler: `|T| = 2n - 2 - h`, donde `h` es el número de puntos en el convex hull. Al pasar de `n=50` a `n=250` (5× más puntos), el número de triángulos también se multiplica aproximadamente 5× (85 → 466), lo que confirma la linealidad de la Triangulación de Delaunay con el número de puntos.

---

## VI. Reto de Investigación — Comparación de Algoritmos

Comparación del Algoritmo Bowyer-Watson con tres alternativas clásicas para construir la Triangulación de Delaunay:

| Algoritmo             | Ventajas                                             | Desventajas                                  | Comp. Temporal    | Comp. Espacial |
|-----------------------|------------------------------------------------------|----------------------------------------------|-------------------|---------------|
| Bowyer-Watson         | Simple, incremental, fácil de implementar            | O(n) peor caso por inserción                 | O(n log n) prom.  | O(n)          |
| Fortune's Algorithm   | O(n log n) garantizado, muy eficiente                | Complejo de implementar                      | O(n log n)        | O(n)          |
| Incremental Delaunay  | Flexible, admite actualizaciones dinámicas           | Puede ser O(n²) sin buen orden               | O(n log n) prom.  | O(n)          |
| Divide and Conquer    | O(n log n) garantizado, óptimo teórico               | Implementación muy compleja                  | O(n log n)        | O(n)          |

**Conclusión del reto:** Para implementaciones educativas o con `n` moderado (< 10 000 puntos), Bowyer-Watson es la elección natural por su claridad conceptual. Para producción con garantías de rendimiento, Fortune's Algorithm o Divide and Conquer son preferibles. Incremental Delaunay es adecuado cuando los puntos llegan en flujo continuo.

---

## VII. Discusión de Resultados

La implementación del Algoritmo Bowyer-Watson logró construir correctamente la Triangulación de Delaunay y el Diagrama de Voronoi dual para todos los conjuntos de puntos probados. Los resultados de la Actividad 1 confirman la fórmula del circuncentro: el valor `(12.5, 7.2)` coincide exactamente con el esperado por el PDF de la práctica.

La propiedad de Delaunay fue verificada implícitamente por el correcto funcionamiento del algoritmo: al eliminar los triángulos cuyos circuncírculos contienen al nuevo punto insertado, se garantiza que ningún punto queda dentro de ningún círculo circunscrito de los triángulos resultantes.

El mayor costo computacional se encuentra en la fase de construcción del Diagrama de Voronoi, donde se comparan todos los pares de triángulos para encontrar vecinos (`O(T²)`). Esta limitación podría superarse usando un grafo de adjacencia construido durante el paso de Bowyer-Watson, reduciendo ese costo a `O(T)`.

El archivo `ciudad.txt`, con puntos extraídos de la imagen aérea de la Plaza de Armas de Arequipa, demostró que el algoritmo escala bien: en menos de 6 ms procesa 250 puntos y genera 466 triángulos y 683 aristas Voronoi, resultado coherente con la complejidad teórica.
