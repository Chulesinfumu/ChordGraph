# Arquitectura propuesta

## Principio de diseño

El núcleo computacional del proyecto se implementará en **C++17**. Las operaciones que construyen o recorren grafos y las cuatro funcionalidades principales se ejecutarán en C++. Python se utilizará como apoyo: inspección y preparación de corpus, automatización de experimentos, análisis de resultados y visualización. Un notebook podrá documentar análisis, pero no sustituirá la implementación C++ de los algoritmos.

## Componentes

1. **Datos de entrada.** Los scripts Python inspeccionan las fuentes, aplican filtros documentados y normalizan los acordes. Conservan las secuencias por canción y sus metadatos. El contrato de intercambio entre Python y C++ se cerrará conjuntamente antes de implementar el cargador.
2. **Carga y modelo C++.** El cargador C++ lee el formato acordado y construye el grafo y las estructuras necesarias para consultar secuencias originales.
3. **Grafo C++.** Grafo dirigido con listas de adyacencia. Cada arista mantiene, como mínimo, la frecuencia total y la cobertura por canciones; se conservará la procedencia cuando el formato del corpus lo permita.
4. **Algoritmos y consultas C++.** Consulta de sucesores, BFS, Dijkstra probabilístico, búsqueda de progresiones reales y comparación de canciones.
5. **Herramientas Python.** Scripts reproducibles para preparar datos, lanzar ejecuciones, recoger resultados y generar tablas o figuras. La lógica de algoritmos de grafos no debe trasladarse a Python.
6. **Pruebas y documentación.** Casos pequeños y controlados, pruebas automáticas y comandos documentados para repetir el flujo completo.

## Flujo de ejecución

`corpus original → preparación/normalización (Python) → fichero(s) de intercambio → carga y análisis (C++) → resultados estructurados → análisis/visualización (Python)`

La implementación podrá ajustar los nombres y límites de los módulos, pero no debe romper esta separación de responsabilidades.

## Estructura prevista

- `include/chordgraph/`: interfaces públicas C++.
- `src/grafo/`: estructura del grafo y carga.
- `src/algoritmos/`: BFS y Dijkstra.
- `src/consultas/`: sucesores, progresiones y comparación.
- `scripts/`: preprocesamiento, ejecución experimental y visualización Python.
- `tests/`: pruebas C++ y Python.
- `docs/`: decisiones, datos, experimentos, seguimiento y memoria.

## Estado

Esta arquitectura es una guía inicial. Los detalles del formato de intercambio, la normalización y la representación exacta de metadatos quedan pendientes de la tarea conjunta de contrato de datos. No hay algoritmos implementados todavía.
