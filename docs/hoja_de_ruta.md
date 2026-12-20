# Hoja de ruta y orden de resolución de los issues

Esta es la secuencia oficial de trabajo de ChordGraph. Los números de issue de GitHub no representan por sí solos el orden de ejecución; para verlo fácilmente, cada título lleva un prefijo de fase y paso.

## Resumen del orden

| Orden | Issue | Tarea | Responsable | ¿Se puede hacer en paralelo? |
|---|---|---|---|---|
| 1 | [#3](https://github.com/Chulesinfumu/ChordGraph/issues/3) | Contrato de entrada y API pública del grafo (**completado**) | Manuel y Noemí | Base común ya fijada |
| 2A | [#1](https://github.com/Chulesinfumu/ChordGraph/issues/1) | Grafo dirigido, API C++ y cargador | Manuel | Sí, tras #3 |
| 2B | [#4](https://github.com/Chulesinfumu/ChordGraph/issues/4) | Muestra del corpus y normalización mínima | Noemí | Sí, tras #3 |
| 2C | [#13](https://github.com/Chulesinfumu/ChordGraph/issues/13) | Inspección y metadatos básicos | Manuel | Sí, tras #3; en paralelo con #4 |
| 3A | [#2](https://github.com/Chulesinfumu/ChordGraph/issues/2) | BFS en C++ | Manuel | Sí, tras publicar la API de #1 |
| 3B | [#5](https://github.com/Chulesinfumu/ChordGraph/issues/5) | Consulta de sucesores en C++ | Noemí | Sí, tras publicar la API de #1 |
| 3C | [#6](https://github.com/Chulesinfumu/ChordGraph/issues/6) | Búsqueda de progresiones reales en C++ | Noemí | Sí, con secuencias sintéticas y API de #3/#1 |
| 3D | [#7](https://github.com/Chulesinfumu/ChordGraph/issues/7) | Dijkstra probabilístico en C++ | Noemí | Sí, tras publicar la API de #1 |
| 3E | [#8](https://github.com/Chulesinfumu/ChordGraph/issues/8) | Comparación de canciones y Jaccard en C++ | Manuel | Sí, con canciones sintéticas |
| 4 | [#10](https://github.com/Chulesinfumu/ChordGraph/issues/10) | Integración C++ y pruebas de extremo a extremo | Manuel (integración); cada autor mantiene su módulo | Después de los módulos |
| 5 | [#9](https://github.com/Chulesinfumu/ChordGraph/issues/9) | Comandos de ejecución y visualización auxiliar | Manuel | Después de estabilizar la ejecución |
| 6 | [#11](https://github.com/Chulesinfumu/ChordGraph/issues/11) | Experimentos y análisis de resultados | Manuel y Noemí, con partes diferenciadas | Después de #10 y #9 |
| 7 | [#12](https://github.com/Chulesinfumu/ChordGraph/issues/12) | Documentación final y memoria | Manuel y Noemí, con partes diferenciadas | Se prepara durante el proyecto y se cierra al final |

## Fase 1 — Acordar la base común (**completada**)

**Issue #3: contrato de entrada y API pública.** El contrato está documentado en [docs/contrato_datos.md](contrato_datos.md), y las firmas están reflejadas en las cabeceras de `include/chordgraph/`.

Se han fijado estas dos cosas:
1. El formato de entrada TSV, con una fila por sección y metadatos opcionales.
2. La API C++ para consultar vértices, aristas salientes, frecuencia, cobertura y secuencias originales.

El contrato incluye un caso sintético con resultados esperados para desarrollar y probar los módulos en paralelo.

## Fase 2 — Grafo y datos en paralelo

Con #3 cerrado, se puede avanzar en tres tareas independientes:

- **Manuel (#1):** implementa el grafo y el cargador en C++. Debe publicar pronto la cabecera/API para que Noemí no tenga que esperar al final del cargador.
- **Noemí (#4):** prepara una muestra manejable de Chordonomicon y convierte las secuencias al TSV acordado. Se permite asistencia de IA y herramientas existentes; no hay que construir un pipeline general.
- **Manuel (#13):** inspecciona metadatos básicos y prepara la información por canción. Es un análisis auxiliar y acotado, no un proyecto de ingeniería de datos.

Los issues #4 y #13 se pueden desarrollar en paralelo. Se seleccionará una muestra real manejable y se comprobará manualmente; no es necesario integrar cuatro corpus completos.

## Fase 3 — Algoritmos C++ en paralelo

Cuando la API pública del grafo esté publicada, los algoritmos pueden desarrollarse con grafos y secuencias sintéticos. No es necesario esperar al dataset real.

**Manuel:**
- #2 BFS: mínimo número de aristas.
- #8 comparación de canciones: transiciones compartidas/exclusivas y similitud Jaccard.

**Noemí:**
- #5 consulta de sucesores: frecuencia y cobertura.
- #6 búsqueda de progresiones consecutivas en canciones reales.
- #7 Dijkstra: mínimo coste derivado de probabilidades.

Cada responsable implementa, prueba y documenta sus propios módulos. No se exige revisión ni aprobación cruzada para cerrar un issue.

## Fase 4 — Integrar

**Issue #10.**

Manuel coordina la incorporación de los módulos al programa. Cada autor entrega su módulo usando la API acordada y se ocupa de corregir los problemas de su propio código. Se comprueba que las cuatro funcionalidades funcionan desde el programa principal.

La integración no significa que una persona tenga que revisar todo el código de la otra; se trata de comprobar que las interfaces encajan y que el proyecto compila y se ejecuta.

## Fase 5 — Preparar ejecución y visualizaciones

**Issue #9.**

Cuando la interfaz de ejecución esté estable, se preparan comandos sencillos para repetir consultas y guardar resultados. Python se utilizará solo si facilita lanzar el programa o representar las salidas. Los algoritmos siguen ejecutándose en C++.

## Fase 6 — Experimentar

**Issue #11.**

Se realizan las comparaciones previstas:
- BFS frente a Dijkstra.
- Transiciones por género, si hay metadatos fiables.
- Periodos temporales, solo si los datos lo permiten.
- Estadísticas del tamaño del grafo y tiempos de ejecución cuando sean útiles.

Cada integrante prepara los resultados de sus funcionalidades y ambos redactan las conclusiones generales.

## Fase 7 — Documentar y entregar

**Issue #12.**

Cada persona documenta los módulos que ha implementado. Se completa la memoria, el registro de uso de IA y las instrucciones de compilación, ejecución, pruebas y reproducción de experimentos.

## Reparto de responsabilidades

| Área | Manuel | Noemí |
|---|---|---|
| Grafo C++ | Estructura, listas de adyacencia, frecuencias, cobertura y cargador | Utiliza la API pública en sus algoritmos |
| Algoritmos C++ | BFS | Sucesores, progresiones reales y Dijkstra |
| Consultas C++ | Comparación de canciones/Jaccard | Consulta y búsqueda en secuencias |
| Dataset | Inspección y metadatos básicos (#13) | Muestra, extracción y normalización (#4) |
| Experimentos | BFS, Jaccard, ejecución y medidas de rendimiento | Sucesores, progresiones y Dijkstra |
| Documentación | Grafo, cargador, BFS, Jaccard y ejecución | Sucesores, progresiones, Dijkstra y normalización |

## Reglas para trabajar sin bloqueos

- El issue #3 fija el contrato inicial; después cada persona puede avanzar en sus tareas sin esperar revisiones.
- La API pública de #1 debe estar disponible pronto, aunque el cargador real aún no esté acabado.
- Los módulos de algoritmos se prueban primero con casos sintéticos.
- Cada responsable es dueño de la implementación, pruebas y documentación de sus issues.
- La integración se limita a hacer encajar las interfaces y verificar el ejecutable.
- Si aparece una incompatibilidad, se acuerda el cambio concreto del contrato; no se establece una revisión cruzada permanente.

## Criterio de finalización

La práctica estará lista cuando el grafo y los algoritmos estén implementados y probados en C++, las cuatro funcionalidades se puedan ejecutar sobre datos de ejemplo y del corpus, y el profesor pueda compilar, ejecutar y reproducir las experimentaciones siguiendo las instrucciones del repositorio.
