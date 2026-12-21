# Orden de trabajo

El trabajo se organiza mediante los [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues). Este documento resume el estado y las dependencias principales.

## 1. Base común — completada

- [#3 — Contrato de entrada y API pública](https://github.com/Chulesinfumu/ChordGraph/issues/3): formato TSV, estructuras y funciones acordadas.

## 2. Grafo y datos — implementación completada, validación de muestra pendiente

- [#1 — Grafo y cargador C++](https://github.com/Chulesinfumu/ChordGraph/issues/1) — Manuel: cerrado.
- [#4 — Muestra y conversión a TSV](https://github.com/Chulesinfumu/ChordGraph/issues/4) — Noemí: muestra preparada; pendiente completar/compartir la entrega y validación final.
- [#13 — Inspección de género y década](https://github.com/Chulesinfumu/ChordGraph/issues/13) — Manuel: análisis general y cobertura documentados; faltan distribuciones detalladas por categoría cuando esté disponible el TSV.

## 3. Algoritmos y consultas — implementación completada

- [#2 — BFS](https://github.com/Chulesinfumu/ChordGraph/issues/2) — Manuel: cerrado.
- [#5 — Sucesores frecuentes](https://github.com/Chulesinfumu/ChordGraph/issues/5) — Noemí: cerrado.
- [#6 — Búsqueda de progresiones reales](https://github.com/Chulesinfumu/ChordGraph/issues/6) — Noemí: cerrado.
- [#7 — Dijkstra](https://github.com/Chulesinfumu/ChordGraph/issues/7) — Noemí: cerrado.
- [#8 — Comparación de canciones con Jaccard](https://github.com/Chulesinfumu/ChordGraph/issues/8) — Manuel: cerrado.

## 4. Integración y experimentos — en curso

- [#10 — Integración del programa C++](https://github.com/Chulesinfumu/ChordGraph/issues/10): interfaz CLI y prueba de integración añadidas; pendiente ejecutar y verificar la suite completa en el equipo.
- [#9 — Ejecución y presentación de resultados](https://github.com/Chulesinfumu/ChordGraph/issues/9): depende de verificar la interfaz CLI; se abordará después.
- [#11 — Experimentos y análisis](https://github.com/Chulesinfumu/ChordGraph/issues/11): requiere la integración y la muestra real.

## 5. Entrega

- [#12 — Documentación final y memoria](https://github.com/Chulesinfumu/ChordGraph/issues/12): se irá completando con la implementación, los experimentos y las conclusiones.

Los módulos pueden probarse con ejemplos pequeños mientras se prepara la muestra real. La ejecución sobre el dataset completo de trabajo se realizará cuando esté disponible el TSV definitivo.
