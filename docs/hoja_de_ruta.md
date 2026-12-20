# Orden de trabajo

El trabajo se organiza mediante los [issues de GitHub](https://github.com/Chulesinfumu/ChordGraph/issues). Este documento resume el orden y las dependencias principales.

## 1. Base común — completada

- [#3 — Contrato de entrada y API pública](https://github.com/Chulesinfumu/ChordGraph/issues/3): formato TSV, estructuras y funciones acordadas.

## 2. Grafo y datos — en curso

Se pueden desarrollar en paralelo:

- [#1 — Grafo y cargador C++](https://github.com/Chulesinfumu/ChordGraph/issues/1) — Manuel.
- [#4 — Muestra y conversión a TSV](https://github.com/Chulesinfumu/ChordGraph/issues/4) — Noemí.
- [#13 — Inspección de género y década](https://github.com/Chulesinfumu/ChordGraph/issues/13) — Manuel.

## 3. Algoritmos y consultas

Cuando estén disponibles las interfaces del grafo, se desarrollarán:

- [#2 — BFS](https://github.com/Chulesinfumu/ChordGraph/issues/2) — Manuel.
- [#5 — Sucesores frecuentes](https://github.com/Chulesinfumu/ChordGraph/issues/5) — Noemí.
- [#6 — Búsqueda de progresiones reales](https://github.com/Chulesinfumu/ChordGraph/issues/6) — Noemí.
- [#7 — Dijkstra](https://github.com/Chulesinfumu/ChordGraph/issues/7) — Noemí.
- [#8 — Comparación de canciones con Jaccard](https://github.com/Chulesinfumu/ChordGraph/issues/8) — Manuel.

Los módulos se pueden probar con ejemplos pequeños mientras se prepara la muestra real.

## 4. Integración y experimentos

- [#10 — Integración del programa C++](https://github.com/Chulesinfumu/ChordGraph/issues/10).
- [#9 — Ejecución y presentación de resultados](https://github.com/Chulesinfumu/ChordGraph/issues/9).
- [#11 — Experimentos y análisis](https://github.com/Chulesinfumu/ChordGraph/issues/11).

## 5. Entrega

- [#12 — Documentación final y memoria](https://github.com/Chulesinfumu/ChordGraph/issues/12).

Cada responsable se encarga de implementar y probar sus tareas. Las decisiones compartidas se coordinan cuando afectan al contrato, la integración o los experimentos.
