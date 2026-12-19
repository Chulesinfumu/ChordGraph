# Arquitectura propuesta

## Principio de diseño

El núcleo computacional del proyecto se implementará en **C++17**. La estructura del grafo, las consultas, BFS, Dijkstra y las cuatro funcionalidades principales se ejecutarán en C++. Python se utilizará para preparar datos, automatizar ejecuciones, analizar resultados y generar visualizaciones. Un notebook podrá documentar análisis, pero no sustituirá la implementación C++ de los algoritmos.

## Componentes

1. **Perfil y metadatos (Python).** Se inspecciona el corpus, se evalúan sus metadatos y calidad, se documentan sus licencias y se preparan filtros reproducibles por género y periodo cuando los campos sean fiables. Este trabajo se comparte entre los scripts de perfil de corpus y el pipeline de secuencias.
2. **Extracción y normalización (Python).** Se extraen las anotaciones de acordes, se conserva cada canción como secuencia ordenada, se aplican las reglas acordadas y se exportan los datos al formato de intercambio.
3. **Carga y modelo C++.** El cargador C++ lee los ficheros preparados y construye el grafo y las estructuras necesarias para consultar secuencias originales.
4. **Grafo C++.** Grafo dirigido con listas de adyacencia. Cada arista mantiene, como mínimo, la frecuencia total y la cobertura por canciones.
5. **Algoritmos y consultas C++.** Consulta de sucesores, BFS, Dijkstra probabilístico, búsqueda de progresiones reales y comparación de canciones.
6. **Experimentación Python.** Scripts reproducibles que invocan el ejecutable C++, recogen salidas estructuradas y generan tablas o figuras. La lógica de algoritmos de grafos no debe trasladarse a Python.
7. **Pruebas y documentación.** Casos pequeños y controlados, pruebas automáticas y comandos documentados para repetir el flujo completo.

## Flujo de ejecución

`corpus original → perfil/filtros de metadatos (Python) + extracción/normalización (Python) → fichero(s) de intercambio → carga y análisis (C++) → resultados estructurados → análisis/visualización (Python)`

Los dos componentes Python se desarrollarán con responsabilidades diferenciadas y se validarán conjuntamente. Ambos deben generar datos compatibles con el contrato acordado en `docs/modelo_grafo.md`.

## Estructura prevista

- `include/chordgraph/`: interfaces públicas C++.
- `src/grafo/`: estructura del grafo y carga.
- `src/algoritmos/`: BFS y Dijkstra.
- `src/consultas/`: sucesores, progresiones y comparación.
- `scripts/`: perfilado del corpus, preprocesamiento, ejecución experimental y visualización Python.
- `tests/`: pruebas C++ y Python.
- `docs/`: decisiones, datos, experimentos, seguimiento y memoria.

## Estado

Esta arquitectura es una guía inicial. Los detalles del formato de intercambio, la normalización y la representación exacta de metadatos quedan pendientes de la tarea conjunta de contrato de datos (#3). No hay algoritmos implementados todavía.
