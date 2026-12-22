# Experimentos y resultados

Los experimentos se realizaron sobre la muestra de 3.000 canciones de Chordonomicon, salvo en las comparaciones por género y década, donde se construyó un grafo independiente para cada subconjunto. Las consultas se ejecutan en C++; el script Python de registro únicamente lanza el programa y guarda sus parámetros y su salida en JSON.

## Tamaño del grafo

| Medida | Resultado |
|---|---:|
| Canciones | 3.000 |
| Secciones | 12.625 |
| Vértices (acordes distintos) | 643 |
| Aristas dirigidas distintas | 5.903 |
| Apariciones de transiciones | 217.189 |
| Tiempo de construcción medido | 28,855 ms |

Todas las secciones de la muestra contienen al menos un acorde. Por tanto, el número de transiciones es la suma de las longitudes de las secciones menos una por sección: 229.814 − 12.625 = 217.189. El grafo contiene 5.903 de las 643² parejas dirigidas posibles, aproximadamente un 1,43 %. El tiempo corresponde a una ejecución en el equipo utilizado y no debe interpretarse como una medida de rendimiento general.

## Sucesores frecuentes

Se consultaron los sucesores de C, G, E y Bmin. Se muestran los cinco primeros destinos de cada consulta; la frecuencia cuenta apariciones y la cobertura cuenta canciones distintas.

| Origen | Destino | Frecuencia | Cobertura |
|---|---|---:|---:|
| C | G | 7.654 | 827 |
| C | D | 3.593 | 485 |
| C | F | 3.289 | 454 |
| C | Amin | 2.163 | 355 |
| C | Emin | 1.827 | 280 |
| G | D | 6.278 | 698 |
| G | C | 6.201 | 765 |
| G | Amin | 2.960 | 414 |
| G | F | 2.496 | 390 |
| G | A | 2.441 | 353 |
| E | A | 2.644 | 350 |
| E | B | 1.323 | 172 |
| E | D | 1.080 | 174 |
| E | Fsmin | 844 | 136 |
| E | Amin | 765 | 126 |
| Bmin | G | 1.277 | 192 |
| Bmin | A | 1.217 | 192 |
| Bmin | D | 752 | 147 |
| Bmin | Emin | 639 | 121 |
| Bmin | C | 509 | 99 |

Para C, la transición C → G destaca con 7.654 apariciones en 827 canciones. En G se observa que G → D tiene más apariciones que G → C, pero G → C aparece en más canciones. La frecuencia y la cobertura aportan, por tanto, información distinta.

## Comparación de BFS y Dijkstra

Se consultaron las mismas parejas de acordes con ambos algoritmos.

| Origen | Destino | Camino BFS | Camino Dijkstra | Coste Dijkstra |
|---|---|---|---|---:|
| C | F | C → F | C → F | 2,000633 |
| C | Bmin | C → Bmin | C → G → Bmin | 4,488618 |
| E | D | E → D | E → D | 2,288974 |
| Bmin | G | Bmin → G | Bmin → G | 1,570800 |

El caso C–Bmin muestra la diferencia entre criterios: BFS elige la transición directa porque contiene menos aristas, mientras que Dijkstra elige el camino a través de G porque tiene menor coste probabilístico. Un camino del grafo agregado no implica que toda la secuencia aparezca completa en una canción.

## Búsqueda de progresiones

| Progresión | Apariciones | Canciones distintas |
|---|---:|---:|
| E, A, E, A | 501 | 92 |
| Bmin, Fsmin, Bmin, Fsmin | 34 | 6 |

El número de apariciones puede superar el de canciones distintas porque una progresión puede repetirse varias veces en una misma canción. La búsqueda comprueba coincidencias consecutivas dentro de cada sección y no atraviesa sus límites.

## Comparación de canciones mediante Jaccard

Se compararon las canciones 503 y 1548. La primera contiene 7 transiciones dirigidas distintas y la segunda 30; no comparten ninguna. Por tanto:

`J(503,1548) = 0 / (7 + 30) = 0`.

El resultado no significa que las canciones no compartan acordes, sino que no comparten pares consecutivos dirigidos.

## Comparación por género y década

Se construyeron grafos independientes para los grupos pop, rock y las décadas 2000 y 2010.

| Grupo | Canciones | Secciones | Vértices | Aristas | Apariciones |
|---|---:|---:|---:|---:|---:|
| Pop | 354 | 1.660 | 226 | 1.466 | 26.348 |
| Rock | 270 | 1.169 | 238 | 1.370 | 21.168 |
| 2000 | 430 | 1.451 | 233 | 1.645 | 28.522 |
| 2010 | 818 | 3.939 | 316 | 2.328 | 60.883 |

Para comparar los sucesores de C se calculó la frecuencia de cada transición como porcentaje del total de transiciones salientes de C en cada grupo.

| Destino desde C | Pop | Rock | 2000 | 2010 |
|---|---:|---:|---:|---:|
| G | 27,07 % | 32,28 % | 34,78 % | 32,21 % |
| F | 12,54 % | 17,85 % | 13,47 % | 14,50 % |
| D | 13,60 % | 13,15 % | 13,11 % | 12,53 % |
| Amin | 12,93 % | 5,63 % | 7,64 % | 9,65 % |
| Emin | 7,34 % | 7,30 % | 6,98 % | 7,47 % |

G es el sucesor más frecuente de C en los cuatro grupos. La transición C → F tiene mayor peso relativo en rock que en pop (17,85 % frente a 12,54 %), mientras que C → Amin tiene mayor peso relativo en pop (12,93 % frente a 5,63 %).

En las décadas 2000 y 2010, C → G aparece 1.061 y 2.146 veces, respectivamente. Sin embargo, al normalizar por el total de transiciones salientes de C, su porcentaje baja del 34,78 % al 32,21 %. Esta comparación muestra la importancia de tener en cuenta el tamaño de los grupos.

Los resultados describen esta muestra concreta. La cobertura incompleta de metadatos, las diferencias de tamaño y las repeticiones dentro de las canciones limitan las generalizaciones a otros corpus o a toda la música.

## Repetición de las consultas

Para regenerar la muestra y repetir los experimentos:

1. Descarga el CSV original de Chordonomicon y comprueba su SHA-256 con el valor indicado en [fuentes_datos.md](fuentes_datos.md).
2. Genera el TSV con `scripts/preparar_muestra.py`, utilizando 3.000 canciones y la semilla 42.
3. Compila el programa con `make`.
4. Ejecuta las consultas indicadas en [primeros_pasos.md](primeros_pasos.md). Los argumentos de cada experimento son:

| Consulta | Argumentos |
|---|---|
| Resumen | `resumen` |
| Sucesores | `sucesores C`, y repetir con G, E y Bmin |
| BFS | `bfs C F`, `bfs C Bmin`, `bfs E D`, `bfs Bmin G` |
| Dijkstra | `dijkstra C F`, `dijkstra C Bmin`, `dijkstra E D`, `dijkstra Bmin G` |
| Progresiones | `progresion E A E A` y `progresion Bmin Fsmin Bmin Fsmin` |
| Jaccard | `comparar 503 1548` |

Para los subconjuntos, se filtra el TSV por `main_genre` o `decade`, conservando la cabecera y todas las secciones de las canciones seleccionadas. En cada grupo se ejecutan `resumen` y `sucesores C`. Los porcentajes se calculan dividiendo la frecuencia de cada sucesor por la suma de las frecuencias de todas las aristas salientes de C, no solo por la suma de los cinco destinos mostrados.

El script `scripts/ejecutar_consulta.py` puede guardar cada ejecución en JSON. Incluye la fecha, los argumentos, el código de salida, la salida del programa y la huella SHA-256 del TSV empleado. Los tiempos de ejecución y las fechas pueden variar entre equipos y ejecuciones.
