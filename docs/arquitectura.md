# Arquitectura propuesta

## Prioridad académica

ChordGraph es una práctica de AED1. La parte principal consiste en diseñar, implementar y comprender una estructura de grafo y sus algoritmos en **C++17**. El dataset musical permite dar un caso real a esas estructuras, pero su transformación no debe convertirse en el núcleo del proyecto.

## Componentes

1. **Entrada de datos.** Se escogerá un dataset manejable. Se usarán utilidades existentes y asistencia de IA para inspeccionar y convertir los datos. Solo se crearán scripts Python pequeños para repetir los pasos que realmente lo necesiten.
2. **Formato de intercambio.** Un formato de texto sencillo y documentado contendrá identificadores de canción, secuencias ordenadas de acordes y metadatos mínimos.
3. **Modelo C++.** C++ cargará los datos y construirá las estructuras que se utilizarán en las consultas. La representación principal será un grafo dirigido con listas de adyacencia.
4. **Algoritmos y consultas C++.** Consulta de sucesores, BFS, Dijkstra, búsqueda de progresiones reales y comparación de canciones.
5. **Herramientas auxiliares.** Python podrá lanzar el ejecutable C++, guardar sus resultados y generar alguna tabla o figura. No duplicará en Python la lógica de los algoritmos de grafos.
6. **Pruebas.** Las pruebas principales serán casos pequeños en C++ con resultados calculables a mano. Se añadirán comprobaciones puntuales al preprocesamiento solo si son necesarias.

## Flujo de ejecución

`corpus → conversión/normalización mínima (apoyada por IA cuando convenga) → fichero de entrada → carga y análisis en C++ → resultados → tablas o figuras auxiliares`

## Interfaz para trabajar en paralelo

El issue #3 fijará dos contratos pequeños:
- **Contrato de entrada:** cómo se codifican identificadores, secuencias de acordes y metadatos mínimos.
- **API del grafo:** operaciones públicas que necesitarán los algoritmos (consultar vértices y aristas salientes, frecuencias, cobertura y secuencias de canciones).

Manuel implementará la estructura interna del grafo y publicará pronto la cabecera de esa API en #1. Noemí podrá implementar los algoritmos asignados utilizando esa API y pruebas sintéticas sin esperar al cargador de datos real.

Las funciones de cada issue tendrán casos sintéticos propios, para que puedan desarrollarse y probarse en paralelo.

## Estructura

- `include/chordgraph/`: interfaces públicas C++.
- `src/grafo/`: estructura del grafo y carga.
- `src/algoritmos/`: BFS y Dijkstra.
- `src/consultas/`: sucesores, progresiones y comparación.
- `scripts/`: utilidades pequeñas de inspección, preparación y visualización.
- `tests/cpp/`: pruebas del núcleo y de los algoritmos.
- `tests/python/`: comprobaciones puntuales de scripts auxiliares.

## Uso de IA

Se puede utilizar IA para entender los formatos del corpus, preparar transformaciones pequeñas, explorar muestras, generar borradores de scripts y resolver dudas. Todo resultado de preprocesamiento se comprobará con muestras y recuentos. La implementación C++ de las estructuras y algoritmos deberá ser comprendida y defendible por sus responsables, y se registrará el uso de IA conforme a las indicaciones de la asignatura.

## Estado

Esta arquitectura es una guía inicial. El contrato de entrada y la API pública se fijarán en #3. Todavía no hay algoritmos implementados.
