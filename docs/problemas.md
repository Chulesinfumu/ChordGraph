# Problemas que resolverá ChordGraph

El alcance funcional se concentra en cuatro problemas. El núcleo de las soluciones se implementará en C++.

## P1. Consulta de transiciones armónicas

**Entrada:** un acorde.

**Resultado:** sus acordes sucesores directos, ordenados por frecuencia descendente. Para cada transición se mostrarán el número de apariciones y la cantidad de canciones distintas que la contienen. Se podrá definir un criterio secundario de desempate estable.

**Estructura:** listas de adyacencia con frecuencia y cobertura por arista.

## P2. Búsqueda de progresiones entre dos acordes

**Entrada:** acorde de origen y acorde de destino.

Se compararán dos criterios:
- **BFS:** encuentra un camino con el menor número de transiciones, sin tener en cuenta las frecuencias.
- **Dijkstra:** encuentra el camino de menor coste probabilístico, usando (P(B|A)=f(A,B)/sum_X f(A,X)) y coste (-log(P(B|A))).

Se mostrarán la secuencia encontrada y sus métricas. Los resultados se interpretarán como caminos del grafo agregado, no necesariamente como progresiones literales de una canción.

## P3. Búsqueda de progresiones reales

**Entrada:** una secuencia de acordes; opcionalmente, una longitud para explorar patrones frecuentes.

Se localizarán canciones y posiciones donde la secuencia aparece de forma consecutiva y en el mismo orden. Para patrones frecuentes se indicará claramente el criterio de frecuencia y si se cuenta por aparición o por canción.

Esta funcionalidad consultará las secuencias originales conservadas; no basta con recorrer el grafo agregado.

## P4. Comparación de canciones

**Entrada:** dos identificadores de canción.

Se compararán las transiciones dirigidas que aparecen en cada canción y se mostrarán las compartidas y las exclusivas. Como medida inicial se utilizará Jaccard:

[
J(A,B)=\frac{|E_A\cap E_B|}{|E_A\cup E_B|}
]

La primera versión tratará las transiciones como conjuntos (presencia/ausencia). Si se estudian también las multiplicidades, se documentará como una medida complementaria y no se mezclará con el Jaccard de conjuntos.

## Interpretación común

Una transición frecuente no demuestra por sí sola que exista una progresión completa frecuente. P1 y P2 trabajan sobre el grafo agregado; P3 comprueba secuencias reales; P4 compara conjuntos de transiciones de canciones. Los resultados y sus limitaciones deben explicarse en la memoria.
