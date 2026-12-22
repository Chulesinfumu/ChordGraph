# Experimentos

Los experimentos servirán para mostrar qué aportan el grafo y los algoritmos. Los cálculos de grafos se ejecutan en C++; el script Python de ejecución solo lanza el programa y registra sus resultados.

## Preparación común

1. Compilar y comprobar la suite con `make test`.
2. Ejecutar `build/chordgraph <datos.tsv> resumen` y guardar el resultado. Se registran el número de canciones, secciones, acordes distintos, transiciones dirigidas distintas, apariciones de transiciones y tiempo de construcción del grafo.
3. Registrar la ruta o versión del TSV utilizado. La muestra debe ser la misma en todas las consultas comparables.

Para guardar cualquier ejecución en JSON:

```bash
python3 scripts/ejecutar_consulta.py \
    --salida results/ejecuciones/nombre.json \
    data/processed/muestra.tsv <consulta> <argumentos>
```

El JSON conserva el comando, sus argumentos, la fecha UTC, la ruta y la huella SHA-256 del TSV, el código de salida y la salida completa del programa.

## Comparaciones previstas

### 1. BFS y Dijkstra

Seleccionar varios pares de acordes presentes en el grafo y alcanzables desde el mismo origen. Para cada pareja, ejecutar ambos algoritmos y comparar:

- secuencia de acordes del camino;
- número de transiciones;
- coste probabilístico calculado por Dijkstra.

BFS minimiza el número de aristas; Dijkstra minimiza la suma de `-log(P(destino | origen))`. No se espera que produzcan siempre el mismo camino. Se anotarán los pares consultados para poder repetirlos.

### 2. Sucesores frecuentes

Elegir varios acordes de origen presentes en el grafo y guardar la lista de sucesores, su frecuencia y su cobertura. Se priorizarán acordes con suficientes apariciones salientes y se evitará interpretar como tendencia una transición basada en muy pocos registros.

### 3. Progresiones reales

Probar progresiones cortas y comprensibles, incluyendo alguna secuencia observada en el propio corpus. Registrar las apariciones, las canciones distintas, las secciones y las posiciones. La búsqueda se hace sobre las secciones originales, no sobre caminos reconstruidos del grafo agregado.

### 4. Comparación de canciones

Elegir pares de canciones con metadatos conocidos para poder interpretar el resultado. Comparar, cuando el tamaño de la muestra lo permita, pares del mismo género y de géneros distintos. Guardar las transiciones comunes, las exclusivas y el valor Jaccard. La medida compara conjuntos de transiciones dirigidas y no conserva el orden global de las progresiones.

### 5. Género y década

Aplicar filtros sobre `main_genre` y `decade` solo cuando ambos campos estén disponibles en los registros analizados. Toda tabla o figura debe indicar el número de canciones de cada grupo. No se combinarán automáticamente géneros ni se estimarán décadas ausentes. Se excluirán de cada análisis únicamente los registros cuyo metadato necesario falte.

## Resultados

Hemos realizado los experimentos sobre una muestra de 3000
canciones, seleccionada utilizando la semilla 42.

- Secciones: 12625.
- Acordes distintos: 643.
- Transiciones dirigidas distintas: 5903.
- Apariciones de transiciones: 217189.
- Tiempo de construcción del grafo: 28,855 ms.

### BFS y Dijkstra

| Origen | Destino | BFS | Dijkstra | Coste Dijkstra |
|---|---|---|---|---:|
| C | F | C-F | C-F | 2,000633 |
| C | Bmin | C-Bmin | C-G-Bmin | 4,488618 |
| E | D | E-D | E-D | 2,288974 |
| Bmin | G | Bmin-G | Bmin-G | 1,570800 |

El caso de C a Bmin nos permite comprobar que el camino con
menos transiciones no siempre es el de menor coste.

### Progresiones

| Progresión | Apariciones | Canciones distintas |
|---|---:|---:|
| E A E A | 501 | 92 |
| Bmin Fsmin Bmin Fsmin | 34 | 6 |

### Comparación de canciones

Hemos comparado las canciones 503 y 1548. Como no tienen
ninguna transición dirigida en común, el índice de Jaccard
obtenido es 0.

### Comparación por género y década

| Grupo | Canciones | Vértices | Aristas |
|---|---:|---:|---:|
| Pop | 354 | 226 | 1466 |
| Rock | 270 | 238 | 1370 |
| 2000 | 430 | 233 | 1645 |
| 2010 | 818 | 316 | 2328 |

En los cuatro grupos, G es el sucesor más frecuente de C.
Para comparar los grupos hemos utilizado frecuencias
relativas, ya que no todos tienen el mismo número de canciones.

Los resultados completos se guardan localmente en
results/ejecuciones/ y se analizan en la memoria.

## Limitaciones

- El corpus no proporciona títulos ni nombres reales de artistas en los campos utilizados; las canciones se identificarán mediante su ID.
- La ausencia de género o década limita los análisis por esos metadatos.
- El grafo agrega transiciones de distintas canciones y secciones. Un camino de BFS o Dijkstra no demuestra que la secuencia completa exista en una canción real.
- Jaccard compara conjuntos de transiciones distintas y no representa el orden completo ni la repetición de cada transición.
- Los resultados describen la muestra seleccionada y no deben presentarse como una distribución representativa de toda la música.
