# Orden de trabajo

El trabajo se organiza mediante los [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues). Este documento resume el estado y las dependencias principales.

## 1. Base común — completada

- [#3 — Contrato de entrada y API pública](https://github.com/Chulesinfumu/ChordGraph/issues/3): formato TSV, estructuras y funciones acordadas.

## 2. Grafo y datos — implementación lista, validación de la muestra pendiente

- [#1 — Grafo y cargador C++](https://github.com/Chulesinfumu/ChordGraph/issues/1) — Manuel: cerrado.
- [#4 — Muestra y conversión a TSV](https://github.com/Chulesinfumu/ChordGraph/issues/4) — Noemí: muestra de 3.000 canciones preparada; falta facilitar el TSV para la validación integrada y completar la entrega.
- [#13 — Inspección de género y década](https://github.com/Chulesinfumu/ChordGraph/issues/13) — Manuel: cobertura y criterios documentados; falta incorporar las frecuencias concretas por categoría cuando esté disponible el TSV.

## 3. Algoritmos y consultas — implementación completada

- [#2 — BFS](https://github.com/Chulesinfumu/ChordGraph/issues/2) — Manuel: cerrado.
- [#5 — Sucesores frecuentes](https://github.com/Chulesinfumu/ChordGraph/issues/5) — Noemí: cerrado.
- [#6 — Búsqueda de progresiones reales](https://github.com/Chulesinfumu/ChordGraph/issues/6) — Noemí: cerrado.
- [#7 — Dijkstra](https://github.com/Chulesinfumu/ChordGraph/issues/7) — Noemí: cerrado.
- [#8 — Comparación de canciones con Jaccard](https://github.com/Chulesinfumu/ChordGraph/issues/8) — Manuel: cerrado.

## 4. Integración y experimentos — integración sintética verificada

- [#10 — Integración del programa C++](https://github.com/Chulesinfumu/ChordGraph/issues/10): CLI para las cuatro funcionalidades y resumen del grafo implementados. `make test` ha pasado en GitHub Actions sobre el ejemplo sintético. Falta ejecutar sobre la muestra real.
- [#9 — Ejecución y presentación de resultados](https://github.com/Chulesinfumu/ChordGraph/issues/9): cerrado. El lanzador JSON, el registro de parámetros y el comando de resumen están incorporados. Las figuras se generarán solo si se utilizan en el análisis.
- [#11 — Experimentos y análisis](https://github.com/Chulesinfumu/ChordGraph/issues/11): protocolo documentado; ejecución real pendiente de la muestra y de los resultados de ambos integrantes.

## 5. Entrega

- [#12 — Documentación final y memoria](https://github.com/Chulesinfumu/ChordGraph/issues/12): existe un borrador técnico inicial; faltan revisión entre ambos, plantilla definitiva, resultados y conclusiones.

La integración se ha comprobado sobre el fichero sintético. Los experimentos y la validación final requieren el TSV definitivo, que se mantiene fuera del repositorio de acuerdo con la decisión de no publicar los datos de trabajo.
