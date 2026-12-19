# Plan experimental

Los experimentos servirán para evaluar los algoritmos y el modelo del grafo implementados en C++. Python podrá automatizar ejecuciones y generar tablas o figuras, pero no recalculará los algoritmos.

## E1. BFS frente a Dijkstra

Seleccionar pares de acordes de origen y destino y ejecutar ambos recorridos sobre el mismo grafo. Registrar:
- si ambos encuentran un camino;
- número de transiciones del camino;
- coste probabilístico del camino devuelto por cada recorrido;
- coincidencias y diferencias entre secuencias.

La interpretación debe recordar que BFS minimiza saltos y Dijkstra minimiza la suma de costes derivados de probabilidades locales.

## E2. Comparación por género

Si el corpus contiene metadatos de género fiables, crear subconjuntos o grafos separados y aplicar las mismas consultas. Comparar frecuencias absolutas y tasas normalizadas por el tamaño de cada subconjunto.

La selección de datos se hará mediante filtros sencillos y documentados; no se requiere un pipeline complejo.

## E3. Comparación por periodos

Solo se realizará si las fechas tienen cobertura y fiabilidad suficientes. Se informará del número de canciones por periodo y se utilizarán las mismas reglas de normalización y consultas.

## E4. Comportamiento del grafo

Registrar, cuando aporte valor, número de canciones, secuencias, vértices, aristas y apariciones. Se podrá medir el tiempo de ejecución de los algoritmos C++ en distintos tamaños de entrada.

## Visualizaciones

Se podrán generar tablas o figuras sencillas:
- ranking de sucesores;
- subgrafo de transiciones frecuentes;
- caminos devueltos por BFS y Dijkstra;
- comparativas por género/periodo;
- matriz de similitud entre canciones.

## Reproducibilidad

Cada ejecución guardará o documentará fuente y versión del corpus, filtros aplicados, parámetros, versión del código, compilador y comandos utilizados.
