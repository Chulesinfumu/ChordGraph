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

No queremos convertir la práctica en un proyecto de ingeniería de datos. Se elegirá un corpus manejable y se utilizarán herramientas existentes y asistencia de IA para entender sus formatos y preparar los ficheros. Solo se escribirán scripts pequeños cuando sean necesarios para repetir la conversión o los filtros.

### Manuel — inspección y metadatos (#13)

- Evaluar inicialmente Chordonomicon e Isophonics.
- Registrar licencia, formato, tamaño y limitaciones.
- Examinar los metadatos disponibles y generar estadísticas básicas.
- Preparar, si los datos lo permiten, una selección sencilla por género o periodo.
- Mantener la relación entre identificador de canción y metadatos.

### Noemí — secuencias y normalización (#4)

- Evaluar inicialmente ChoCo y Chordify CASD.
- Extraer una muestra de secuencias de acordes del corpus finalmente elegido.
- Aplicar las reglas de normalización que se acuerden en #3.
- Convertir las secuencias a un formato de entrada sencillo para C++.
- Utilizar IA para ayudar con la conversión si resulta útil, comprobando siempre el resultado con ejemplos concretos.

### Decisiones compartidas sobre los datos (#3)

- Escoger el corpus definitivo tras revisar las candidatas y sus condiciones de uso.
- Acordar cómo se representa un acorde y qué metadatos mínimos se conservan.
- Fijar un formato simple de intercambio entre el preprocesamiento y el programa C++.
- Preparar una muestra pequeña que sirva para las pruebas.

La preparación se dará por terminada cuando tengamos datos correctos y suficientes para probar el grafo. No se exigirá un pipeline sofisticado, una base de datos compleja ni automatizaciones innecesarias.

## Cómo evitar bloqueos entre tareas

- El issue #3 fija desde el principio el formato mínimo de entrada y la interfaz pública que utilizarán los módulos.
- Manuel publicará pronto la cabecera/API del grafo en #1. Noemí podrá implementar sus algoritmos contra esa interfaz y contra grafos sintéticos sin esperar a que esté terminado el cargador o el dataset real.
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

## Orden recomendado

1. Acordar el contrato mínimo y la API en #3.
2. Manuel publica la interfaz del grafo en #1 y puede continuar su implementación.
3. Cada uno desarrolla su parte C++ con grafos/canciones sintéticos: Manuel #2 y #8; Noemí #5, #6 y #7.
4. En paralelo, se prepara solo la muestra de datos necesaria: Manuel #13 y Noemí #4.
5. Se integran los módulos y se ejecutan pruebas finales en #10.
6. Se realizan los experimentos y se redacta la memoria en #11 y #12.

## Comunicación y comprensión

No se exige revisión cruzada ni aprobación del otro para cerrar un issue. Cada responsable se ocupa de implementar, probar y documentar su propio trabajo.

Cuando una tarea o un experimento utilice el módulo de la otra persona, será necesario entender su interfaz, qué calcula, qué datos recibe y cómo interpretar el resultado. Se compartirán las explicaciones necesarias para integrar y defender el proyecto, sin convertirlo en una dependencia permanente entre desarrolladores.

## Criterio de finalización

El proyecto estará listo cuando el grafo y los algoritmos principales estén implementados y probados en C++, se puedan ejecutar las cuatro funcionalidades sobre datos de ejemplo y del corpus, y otra persona pueda reproducir los experimentos siguiendo la documentación.
