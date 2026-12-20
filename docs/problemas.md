# Problemas de la práctica

ChordGraph aborda cuatro funcionalidades. Todas las operaciones sobre el grafo y las canciones se implementarán en C++.

## P1. Consultar sucesores

Dado un acorde, devolver sus acordes siguientes, ordenados por frecuencia. También se mostrará cuántas veces aparece cada transición y en cuántas canciones distintas.

## P2. Buscar caminos entre acordes

Dados un acorde de origen y otro de destino, comparar:

- **BFS:** camino con el menor número de transiciones.
- **Dijkstra:** camino con el menor coste calculado a partir de las probabilidades de transición.

Los caminos pertenecen al grafo agregado y no tienen por qué aparecer completos en una canción real.

## P3. Buscar progresiones reales

Dada una secuencia de acordes, localizar sus apariciones consecutivas en las secciones de las canciones. Se utilizarán las secuencias originales, no el grafo agregado.

## P4. Comparar canciones

Comparar las transiciones que aparecen en dos canciones e indicar cuáles comparten y cuáles son exclusivas. Como medida de similitud se utilizará Jaccard sobre los conjuntos de transiciones dirigidas.

Las firmas, estructuras y reglas exactas de estas operaciones están en [contrato_datos.md](contrato_datos.md).
