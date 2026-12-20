# Reparto del trabajo

## Criterio general

La práctica se centra en el diseño, implementación y comprensión de un **grafo y sus algoritmos en C++**. El dataset es el caso de uso para probarlos. Python se utilizará solo como ayuda puntual para inspeccionar, convertir o filtrar los datos y presentar resultados. No dedicaremos una parte importante del proyecto a construir una infraestructura de procesamiento Python.

Cada integrante tiene tareas propias y un responsable claro. La idea es trabajar en paralelo, como en la organización de la práctica de ALF: cada uno desarrolla, prueba y documenta sus módulos. No se establece una revisión cruzada obligatoria ni se condiciona la finalización de una tarea a que la otra persona revise o apruebe su código.

## Reparto principal: C++

### Manuel

1. **Grafo y cargador (#1).** Implementar en C++17 los vértices, listas de adyacencia, aristas, frecuencias, cobertura y carga del formato acordado.
2. **BFS (#2).** Implementar el recorrido que minimiza el número de transiciones y la reconstrucción del camino.
3. **Comparación de canciones (#8).** Calcular en C++ las transiciones comunes/exclusivas y la similitud de Jaccard.

### Noemí

1. **Consulta de sucesores (#5).** Obtener en C++ los sucesores directos ordenados por frecuencia, mostrando frecuencia y cobertura.
2. **Búsqueda de progresiones reales (#6).** Buscar en C++ subsecuencias consecutivas dentro de las canciones originales y devolver canción y posición.
3. **Dijkstra (#7).** Implementar en C++ el camino de menor coste basado en probabilidades de transición.

Cada uno tiene tres bloques de C++. Manuel se ocupa de la estructura común y BFS; Noemí desarrolla tres funcionalidades algorítmicas sobre la interfaz pública del grafo, incluyendo Dijkstra y la búsqueda en secuencias. La consulta P1 es más acotada; la búsqueda P3 y Dijkstra aportan el trabajo algorítmico más sustancial de su parte.

## Preparación del dataset: trabajo auxiliar y acotado

No queremos convertir la práctica en un proyecto de ingeniería de datos. El corpus elegido es Chordonomicon. Se utilizarán herramientas existentes y asistencia de IA para preparar una muestra reproducible y manejable. Solo se escribirán scripts pequeños cuando sean necesarios para repetir la conversión o los filtros.

### Manuel — inspección y metadatos (#13)

- Inspeccionar Chordonomicon, el corpus seleccionado.
- Registrar versión, licencia, formato, tamaño y limitaciones.
- Examinar la cobertura real de género y década y generar estadísticas básicas.
- Preparar, si los datos lo permiten, una selección sencilla por género o periodo.
- Mantener la relación entre identificador de canción y metadatos.

### Noemí — secuencias y normalización (#4)

- Extraer una muestra manejable y reproducible de Chordonomicon.
- Separar las secuencias por marcadores de sección, preservando el orden original y los índices de sección.
- Aplicar las reglas cerradas en el contrato: acordes completos como etiquetas originales, sin fusionar calidades ni inversiones.
- Generar el TSV definido en `docs/contrato_datos.md`.
- Utilizar IA para ayudar con la conversión si resulta útil, comprobando siempre el resultado con ejemplos concretos.

### Decisiones compartidas sobre los datos (#3)

- Corpus seleccionado: Chordonomicon.
- Modelo de canción, secciones y acordes acordado.
- Formato TSV y API C++ definidos en `docs/contrato_datos.md` y en `include/chordgraph/`.
- El issue #3 queda cerrado; ahora cada integrante puede desarrollar su tarea sobre ese contrato.

La preparación se dará por terminada cuando tengamos datos correctos y suficientes para probar el grafo. No se exigirá un pipeline sofisticado, una base de datos compleja ni automatizaciones innecesarias.

## Cómo evitar bloqueos entre tareas

- El issue #3 ya ha fijado el formato mínimo y la interfaz pública en el contrato y las cabeceras de `include/chordgraph/`.
- Manuel implementa las cabeceras y el cargador en #1. Noemí puede desarrollar sus algoritmos utilizando esas firmas y los casos sintéticos, sin esperar al dataset definitivo.
- Cada responsable puede crear sus propios casos de prueba sintéticos y desarrollar su módulo de forma independiente.
- Los módulos se integrarán cuando estén listos; las dependencias serán de interfaz y formato, no de revisiones o aprobaciones personales.

Es normal que ambos necesiten comprender las entradas, salidas y funcionamiento general de los otros componentes para utilizar el programa y hacer los experimentos. Eso no implica que deban compartir la implementación ni revisar cada cambio de código.

## Tareas comunes

- **#3 — Contrato de datos:** única decisión inicial que requiere acuerdo de ambos.
- **#10 — Integración:** conectar módulos usando las interfaces fijadas y resolver incompatibilidades.
- **#11 — Experimentos:** acordar qué se mide y ejecutar los análisis previstos.
- **#12 — Memoria:** cada uno redacta las partes de sus módulos; ambos participan en introducción, resultados y conclusiones.

## Mapa de issues

| Issue | Trabajo | Responsable |
|---|---|---|
| [#1](https://github.com/Chulesinfumu/ChordGraph/issues/1) | Grafo dirigido y cargador C++ | Manuel |
| [#2](https://github.com/Chulesinfumu/ChordGraph/issues/2) | BFS en C++ | Manuel |
| [#3](https://github.com/Chulesinfumu/ChordGraph/issues/3) | Contrato de datos e interfaz común | Ambos |
| [#4](https://github.com/Chulesinfumu/ChordGraph/issues/4) | Preparación mínima y normalización de secuencias | Noemí |
| [#5](https://github.com/Chulesinfumu/ChordGraph/issues/5) | P1: sucesores frecuentes en C++ | Noemí |
| [#6](https://github.com/Chulesinfumu/ChordGraph/issues/6) | P3: progresiones reales en C++ | Noemí |
| [#7](https://github.com/Chulesinfumu/ChordGraph/issues/7) | Dijkstra en C++ | Noemí |
| [#8](https://github.com/Chulesinfumu/ChordGraph/issues/8) | P4: comparación de canciones en C++ | Manuel |
| [#9](https://github.com/Chulesinfumu/ChordGraph/issues/9) | Lanzar experimentos y visualizar resultados | Manuel |
| [#10](https://github.com/Chulesinfumu/ChordGraph/issues/10) | Integración técnica y prueba completa | Manuel, con aportación de cada autor en su módulo |
| [#11](https://github.com/Chulesinfumu/ChordGraph/issues/11) | Experimentos y análisis | Ambos, con apartados diferenciados |
| [#12](https://github.com/Chulesinfumu/ChordGraph/issues/12) | Reproducibilidad y memoria | Ambos |
| [#13](https://github.com/Chulesinfumu/ChordGraph/issues/13) | Inspección y metadatos básicos del corpus | Manuel |

## Orden de resolución

La secuencia detallada y oficial está en [docs/hoja_de_ruta.md](hoja_de_ruta.md). Resumen:

1. #3 — contrato de entrada y API pública.
2. En paralelo: #1 grafo C++, #4 muestra/normalización y #13 metadatos.
3. En paralelo, tras publicarse la API: #2 BFS, #5 sucesores, #6 progresiones, #7 Dijkstra y #8 Jaccard.
4. #10 — integración y pruebas de extremo a extremo.
5. #9 — comandos de ejecución y visualización auxiliar.
6. #11 — experimentos y análisis.
7. #12 — documentación final y memoria.

Los issues #4 y #13 pueden avanzar a la vez. Los algoritmos se desarrollan primero con ejemplos sintéticos; no tienen que esperar al dataset real.

## Comunicación y comprensión

No se exige revisión cruzada ni aprobación del otro para cerrar un issue. Cada responsable se ocupa de implementar, probar y documentar su propio trabajo.

Cuando una tarea o un experimento utilice el módulo de la otra persona, será necesario entender su interfaz, qué calcula, qué datos recibe y cómo interpretar el resultado. Se compartirán las explicaciones necesarias para integrar y defender el proyecto, sin convertirlo en una dependencia permanente entre desarrolladores.

## Criterio de finalización

El proyecto estará listo cuando el grafo y los algoritmos principales estén implementados y probados en C++, se puedan ejecutar las cuatro funcionalidades sobre datos de ejemplo y del corpus, y otra persona pueda reproducir los experimentos siguiendo la documentación.
