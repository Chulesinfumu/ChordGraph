# Borrador de memoria — ChordGraph

> Documento de trabajo. Debe revisarse entre los dos integrantes y adaptarse a la plantilla y a las indicaciones del profesor. Los apartados de resultados reales y conclusiones permanecen pendientes hasta ejecutar los experimentos con la muestra definitiva.

## 1. Introducción y objetivos

ChordGraph es un proyecto de Algoritmos y Estructuras de Datos I que utiliza progresiones de acordes musicales como ejemplo para modelar y resolver problemas mediante grafos.

El objetivo principal es construir un grafo dirigido cuyos vértices representan acordes completos y cuyas aristas representan transiciones entre acordes consecutivos. Sobre este modelo se implementan consultas de sucesores, búsqueda de caminos, localización de progresiones reales y comparación de canciones.

El proyecto se desarrolla principalmente en C++17. Python se utiliza como herramienta auxiliar para preparar los datos y facilitar la ejecución y el registro de resultados, sin duplicar en ese lenguaje los algoritmos de grafos.

## 2. Problemas planteados

La aplicación aborda cuatro funcionalidades:

- **P1. Sucesores frecuentes:** dado un acorde, consultar los acordes que aparecen directamente después, mostrando la frecuencia de la transición y el número de canciones distintas que la contienen.
- **P2. Caminos entre acordes:** calcular un camino entre dos acordes mediante BFS, que minimiza el número de transiciones, y Dijkstra, que minimiza un coste probabilístico.
- **P3. Búsqueda de progresiones reales:** localizar apariciones exactas y consecutivas de una secuencia de acordes dentro de las secciones originales de las canciones.
- **P4. Comparación de canciones:** comparar los conjuntos de transiciones dirigidas distintas de dos canciones y calcular su similitud mediante el índice de Jaccard.

Es importante distinguir P2 de P3: los caminos se calculan sobre el grafo agregado y pueden combinar transiciones observadas en canciones diferentes; P3 comprueba secuencias reales dentro de una canción y sección concretas.

## 3. Fuente y preparación de los datos

La fuente seleccionada es **Chordonomicon**, publicado por sus autores en Hugging Face y acompañado de un repositorio y un artículo descriptivo:

- Dataset: https://huggingface.co/datasets/ailsntua/Chordonomicon
- Repositorio: https://github.com/spyroskantarelis/chordonomicon
- Artículo: https://arxiv.org/abs/2410.22046

El dataset se distribuye bajo licencia CC BY-NC 4.0. La memoria debe atribuir la fuente, indicar las transformaciones efectuadas y respetar sus condiciones de uso no comercial.

Del corpus se utilizan los campos `id`, `chords`, `main_genre` y `decade`. No se utilizan nombres de artistas ni títulos de canciones.

La muestra documentada contiene 3.000 canciones seleccionadas mediante muestreo aleatorio reproducible con semilla 42 y convertidas en 12.625 secciones. El fichero de trabajo se exporta a TSV UTF-8, con una fila por sección y las columnas `song_id`, `main_genre`, `decade`, `section_index`, `section_label` y `chords`.

Los recuentos disponibles indican que 1.557 canciones tienen género (51,90 %) y 1.877 tienen década (62,57 %). Los valores ausentes se conservan como campos vacíos: no impiden incorporar la canción al grafo, pero sí limitan los análisis que necesitan ese metadato.

El CSV original queda fuera del repositorio. La versión utilizada está identificada en la documentación de fuentes mediante su huella SHA-256. La conversión se puede repetir con `scripts/preparar_muestra.py`.

**Pendiente:** completar las frecuencias concretas por género y década y verificar el TSV definitivo que entregue Noemí. Los recuentos por categoría no se incluyen todavía porque el fichero TSV no está disponible en el repositorio.

## 4. Modelo y representación del grafo

El grafo es dirigido, etiquetado y se representa mediante listas de adyacencia.

- Cada vértice representa una etiqueta completa de acorde. Se distinguen, por ejemplo, calidades e inversiones diferentes.
- Cada arista representa una transición entre dos acordes consecutivos dentro de una misma sección.
- La frecuencia cuenta todas las apariciones de la transición.
- La cobertura cuenta en cuántas canciones distintas aparece al menos una vez.

No se crean aristas entre el último acorde de una sección y el primero de la siguiente. Tampoco se presupone que una transición en un sentido implique la transición inversa.

Las canciones y sus secciones originales se conservan junto al grafo. Esta información es necesaria para poder localizar progresiones reales, porque el grafo agregado no conserva la procedencia completa de cada camino.

En C++, los vértices se almacenan en un vector y cada vértice contiene un vector de aristas salientes. Un diccionario relaciona las etiquetas de acorde con los identificadores internos; otro relaciona los identificadores originales de las canciones con sus posiciones en el vector de canciones.

## 5. Algoritmos y consultas

### 5.1. Sucesores frecuentes

La consulta recorre las aristas salientes del vértice de origen y devuelve sus destinos junto con frecuencia y cobertura. Los resultados se ordenan por frecuencia descendente y, en caso de empate, por etiqueta del acorde destino en orden lexicográfico.

### 5.2. BFS

BFS utiliza una cola FIFO y recorre las aristas salientes. Un vector de marcas permite distinguir los vértices no visitados y almacenar el padre desde el que se descubre cada vértice. Al alcanzar el destino, el camino se reconstruye siguiendo los padres desde el destino hasta el origen.

El criterio de optimización es minimizar el número de aristas, sin considerar sus frecuencias. La implementación sigue el esquema de búsqueda primero en anchura explicado en el Tema 4.

### 5.3. Dijkstra

La probabilidad de transición desde un acorde A hasta un acorde B se estima mediante:

`P(B|A) = frecuencia(A,B) / frecuenciaSalienteTotal(A)`

El coste de la arista se define como:

`coste(A,B) = -log(P(B|A))`

De este modo, las transiciones más probables tienen menor coste. Dijkstra minimiza la suma de los costes de las aristas del camino.

La implementación sigue la versión clásica de los apuntes, con los vectores D (distancias), P (padres) y S (vértices escogidos), selección lineal del vértice no escogido con menor distancia y relajación de sus aristas salientes. No se utiliza una cola de prioridad.

### 5.4. Búsqueda de progresiones

La búsqueda compara la progresión solicitada con ventanas consecutivas de acordes en cada sección. Las coincidencias deben ser exactas y respetar el orden. Se permiten apariciones solapadas, pero no se atraviesan límites entre secciones.

El resultado indica canción, etiqueta de sección y posición inicial de cada aparición, además del número total de apariciones y de canciones distintas que contienen la progresión.

### 5.5. Comparación de canciones con Jaccard

Para cada canción se construye el conjunto de parejas dirigidas distintas que aparecen consecutivamente dentro de sus secciones. Las repeticiones de una misma transición dentro de una canción cuentan una sola vez.

Se calculan las transiciones comunes y las exclusivas de cada canción. La similitud es:

`J(A,B) = |A ∩ B| / |A ∪ B|`

Si ambos conjuntos están vacíos se define Jaccard como 1; si solo uno está vacío, el resultado es 0. La medida compara conjuntos de transiciones y no representa el orden completo de las progresiones.

## 6. Integración y ejecución

La aplicación se compila con GNU Make y un compilador compatible con C++17:

```bash
make
```

El ejecutable `build/chordgraph` recibe la ruta del TSV y un comando. Los comandos disponibles son `resumen`, `sucesores`, `bfs`, `dijkstra`, `progresion` y `comparar`.

El comando `resumen` informa del número de canciones, secciones, acordes distintos, transiciones dirigidas distintas, apariciones de transiciones y tiempo de construcción del grafo.

El script `scripts/ejecutar_consulta.py` permite guardar cada ejecución en JSON. Registra la fecha UTC, la ruta y la huella SHA-256 del TSV utilizado, el comando y sus argumentos, el código de salida y las salidas estándar y de error. El script no realiza cálculos de grafos.

## 7. Pruebas

Las pruebas se ejecutan mediante:

```bash
make test
```

La suite incluye pruebas del grafo y el cargador TSV, BFS, Jaccard, las consultas implementadas por Noemí, Dijkstra, las pruebas Python de preparación de datos, la comprobación sintáctica de los scripts auxiliares y comprobaciones de extremo a extremo de la interfaz de línea de comandos y del recuento de metadatos.

La integración se ha ejecutado automáticamente mediante GitHub Actions sobre el fichero sintético `tests/fixtures/contrato_minimo.tsv`. La ejecución de CI correspondiente al commit `fc5033aedc2a6e66aa8bc9a3df497efe3fe8e9c7` finalizó correctamente.

Esta verificación demuestra que el programa compila y que las operaciones funcionan conjuntamente sobre el ejemplo sintético. No sustituye a la validación con la muestra real de Chordonomicon, que permanece pendiente.

## 8. Experimentos y resultados

Los experimentos se describen en [experimentos.md](../experimentos.md). Se prevé comparar BFS y Dijkstra sobre parejas de acordes comunes, estudiar sucesores frecuentes, buscar progresiones reales y comparar canciones mediante Jaccard. Los análisis por género y década se realizarán solo cuando los metadatos estén disponibles y se informará siempre del tamaño de cada grupo.

**Pendiente:** ejecutar las consultas sobre el TSV definitivo, seleccionar ejemplos reales, guardar los JSON de ejecución e incorporar las tablas o figuras que ayuden a interpretar los resultados. No se incluyen cifras experimentales ni conclusiones sobre el corpus real hasta disponer de esas ejecuciones.

## 9. Conclusiones

Pendiente de redactar después de los experimentos. Las conclusiones deberán distinguir los resultados observados en la muestra de las limitaciones del dataset y del modelo de grafo agregado.

## 10. Reparto del trabajo y uso de IA

El reparto de responsabilidades se documenta en [reparto_trabajo.md](../reparto_trabajo.md). La memoria final identificará qué módulos desarrolló cada integrante y cómo se integraron.

El uso de herramientas de IA se registra en [uso_ia.md](../uso_ia.md). La declaración final debe describir de forma transparente las tareas en las que se utilizó asistencia y las comprobaciones realizadas por los integrantes.
