# Plan experimental

Los experimentos se ejecutarán sobre versiones identificadas del corpus y con los mismos criterios de normalización. Los scripts Python podrán automatizar ejecuciones y generar tablas/figuras, pero los algoritmos evaluados serán los implementados en C++.

## E1. BFS frente a Dijkstra

Seleccionar pares de acordes de origen y destino y ejecutar ambos recorridos sobre el mismo grafo. Registrar:
- si ambos encuentran un camino;
- número de transiciones del camino;
- coste probabilístico del camino devuelto por Dijkstra y, a efectos de comparación, del camino BFS;
- coincidencias y diferencias entre secuencias.

La interpretación debe recordar que BFS minimiza saltos y Dijkstra minimiza la suma de costes derivados de probabilidades locales.

## E2. Comparación por género

Construir grafos separados para los géneros que tengan metadatos suficientes. Aplicar las mismas consultas a cada grafo. Comparar frecuencias absolutas y tasas normalizadas por el tamaño del corpus o por el número de transiciones observadas, para evitar que un género parezca más representado solo por contener más canciones.

Indicar cómo se asignaron las canciones a géneros y cómo se trataron las canciones con etiquetas múltiples o desconocidas.

## E3. Comparación por periodos

Si las fechas son fiables y suficientes, separar el corpus en periodos definidos antes del análisis. Usar idéntica normalización y consultas, e informar del número de canciones y transiciones por periodo. Si los metadatos no lo permiten, se justificará la exclusión de este experimento.

## E4. Comportamiento y escalabilidad

Cuando el tamaño del corpus lo permita, registrar número de canciones, secuencias, vértices, aristas, apariciones y tiempos de ejecución. Comparar tamaños de entrada usando el mismo entorno y describiendo el protocolo de medida.

## Visualizaciones

Se podrán generar:
- ranking de sucesores más frecuentes;
- subgrafo de transiciones frecuentes;
- caminos devueltos por BFS y Dijkstra;
- comparativas por género o periodo;
- matriz de similitud entre canciones.

## Reproducibilidad

Cada ejecución guardará o documentará:
- fuente, versión, licencia y fecha de obtención del corpus;
- filtros y reglas de normalización;
- particiones por género/periodo;
- parámetros y pares de acordes consultados;
- versión del código, compilador y entorno;
- comandos usados y ubicación de resultados.

No se compararán resultados obtenidos con contratos de datos o reglas de normalización diferentes sin señalarlo expresamente.
