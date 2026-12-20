# Arquitectura propuesta

## Prioridad académica

ChordGraph es una práctica de AED1. La parte principal consiste en diseñar, implementar y comprender una estructura de grafo y sus algoritmos en **C++17**. El dataset musical permite modelar un problema real, pero su transformación no debe convertirse en el núcleo del proyecto.

## Componentes

1. **Entrada de datos.** Chordonomicon es la fuente principal. Se prepara una muestra reproducible mediante un script pequeño.
2. **Formato de intercambio.** El preprocesamiento produce un TSV UTF-8 con una fila por sección y campos para canción, metadatos opcionales, orden y secuencia de acordes.
3. **Modelo C++.** C++ carga las canciones, conserva las secciones originales y construye un grafo dirigido con listas de adyacencia.
4. **Algoritmos y consultas C++.** Consulta de sucesores, BFS, Dijkstra, búsqueda de progresiones reales y comparación de canciones con Jaccard.
5. **Herramientas auxiliares.** Python puede lanzar el ejecutable, guardar resultados y generar tablas o figuras. No duplicará en Python la lógica de los algoritmos.
6. **Pruebas.** Las pruebas principales serán casos pequeños en C++ con resultados calculables a mano.

## Flujo de ejecución

`Chordonomicon → preparación de muestra → TSV por secciones → cargador C++ → grafo y secuencias originales → consultas y algoritmos C++ → resultados`

## Contrato de trabajo en paralelo

El contrato de entrada y la API pública están definidos en [contrato_datos.md](contrato_datos.md). Ese documento es la referencia común para ambos integrantes y sus herramientas.

- Manuel implementa la estructura del grafo y el cargador, y mantiene las cabeceras públicas.
- Noemí implementa sucesores, búsqueda de progresiones y Dijkstra utilizando las operaciones y tipos acordados.
- BFS y comparación Jaccard se desarrollan en sus respectivos módulos.
- Los algoritmos pueden probarse con los datos sintéticos del contrato antes de incorporar la muestra real.

La interfaz es de solo lectura para los algoritmos. Las secuencias originales se conservan por canción y sección; las operaciones que necesitan coincidencias reales no deben inferirlas a partir de caminos del grafo agregado.

## Estructura

- `include/chordgraph/`: interfaces públicas C++.
- `src/grafo/`: estructura del grafo y carga.
- `src/algoritmos/`: BFS, Dijkstra y auxiliares.
- `src/consultas/`: sucesores, progresiones y comparación.
- `scripts/`: utilidades pequeñas de inspección, preparación y visualización.
- `tests/cpp/`: pruebas del núcleo y de los algoritmos.
- `tests/python/`: comprobaciones puntuales de scripts auxiliares.

## Uso de IA

Se puede utilizar IA para entender formatos, inspeccionar muestras, preparar transformaciones pequeñas y resolver dudas. Todo resultado de preprocesamiento se comprobará con ejemplos y recuentos. La implementación C++ de las estructuras y algoritmos deberá ser comprendida y defendible por sus responsables, y se registrará el uso de IA conforme a las indicaciones de la asignatura.

## Estado

Contrato de datos y API definidos. El núcleo C++, el cargador y los algoritmos todavía están pendientes de implementación.
