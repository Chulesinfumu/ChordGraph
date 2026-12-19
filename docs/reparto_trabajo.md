# Reparto del trabajo

## Criterio general

El reparto se diseña para que los dos integrantes participen tanto en el **núcleo C++ de grafos** como en la **preparación del dataset**. No habrá una persona dedicada exclusivamente a Python ni otra dedicada exclusivamente a C++.

El proyecto mantiene esta separación:
- **C++17:** grafo dirigido, carga del modelo que utilizarán las consultas, BFS, Dijkstra y las funcionalidades P1–P4.
- **Python:** inspección de fuentes, preparación y validación de datos, filtros de metadatos, automatización de ejecuciones, análisis y visualización.

Los responsables principales impulsan cada módulo, pero ambos revisarán el código del otro, probarán el flujo completo y deberán poder explicar el proyecto entero.

## Reparto de C++ y algoritmos

### Manuel

1. **Infraestructura del grafo y cargador (#1).** Implementación en C++17 de vértices, listas de adyacencia, aristas, frecuencias, cobertura y carga del formato acordado.
2. **BFS (#2).** Recorrido en C++ para minimizar el número de transiciones y reconstrucción del camino.
3. **Comparación de canciones (#8).** Cálculo en C++ de transiciones compartidas/exclusivas y similitud Jaccard.

### Noemí

1. **Consulta de sucesores (#5).** Consulta C++ de sucesores directos ordenados por frecuencia, mostrando frecuencia y cobertura.
2. **Búsqueda de progresiones reales (#6).** Búsqueda en C++ de secuencias consecutivas dentro de las canciones originales, con canción y posición.
3. **Dijkstra (#7).** Recorrido C++ que minimiza el coste derivado de probabilidades de transición.

Así, cada integrante tiene tres bloques principales de implementación C++. Manuel asume la infraestructura común del grafo; Noemí asume Dijkstra y la búsqueda de progresiones sobre las secuencias conservadas. Las tareas tienen distinta naturaleza, por lo que la carga se revisará en las pruebas y la integración, no solo contando issues.

## Reparto de preparación del dataset

La preparación del corpus también se divide entre los dos; no será responsabilidad exclusiva de Noemí.

### Manuel — perfil y preparación de metadatos (#13)

- Inspeccionar fuentes candidatas y documentar formato, licencia y limitaciones.
- Crear scripts Python para perfilar el corpus: número de canciones, secuencias vacías/incompletas, duplicados, valores ausentes y cobertura de metadatos.
- Preparar y validar metadatos asociados a cada canción.
- Implementar filtros reproducibles por género y periodo cuando los metadatos sean fiables.
- Generar estadísticas y subconjuntos experimentales sin alterar el orden de las secuencias.

### Noemí — extracción y normalización de secuencias (#4)

- Inspeccionar fuentes candidatas y documentar formato, licencia y limitaciones.
- Extraer las anotaciones de acordes y conservar la secuencia ordenada de cada canción.
- Aplicar las reglas de normalización acordadas.
- Tratar anotaciones vacías, acordes no reconocidos y datos malformados.
- Exportar secuencias al formato de intercambio que leerá C++.
- Añadir pruebas Python y muestras reducidas reproducibles.

### Trabajo conjunto sobre los datos

- Elegir el corpus final después de comparar cobertura, calidad, metadatos, licencias y facilidad de reproducción.
- Decidir conjuntamente las reglas de normalización y el contrato de intercambio (#3).
- Validar que el filtrado de Manuel y la extracción/normalización de Noemí producen identificadores y secuencias coherentes.
- Ejecutar al menos una vez el pipeline completo entre ambos y revisar los resultados del otro.

No se fijará una fuente definitiva sin comprobar primero sus condiciones de uso y la estructura real de sus anotaciones.

## Trabajo conjunto transversal

1. **Contrato de datos (#3):** acordar representación canónica, metadatos, anomalías, procedencia y formato de intercambio.
2. **Integración y pruebas (#10):** integrar C++ y Python, crear pruebas con datos sintéticos y una muestra real permitida.
3. **Experimentación (#11):** ambos seleccionarán consultas, compararán BFS y Dijkstra, analizarán géneros/periodos y revisarán las conclusiones.
4. **Documentación y memoria (#12):** cada uno redactará las partes relacionadas con sus módulos y ambos revisarán la memoria completa.

## Mapa de issues

| Issue | Trabajo | Responsable principal |
|---|---|---|
| [#1](https://github.com/Chulesinfumu/ChordGraph/issues/1) | Grafo dirigido y cargador C++ | Manuel |
| [#2](https://github.com/Chulesinfumu/ChordGraph/issues/2) | BFS en C++ | Manuel |
| [#3](https://github.com/Chulesinfumu/ChordGraph/issues/3) | Contrato de datos y normalización acordada | Ambos |
| [#4](https://github.com/Chulesinfumu/ChordGraph/issues/4) | Extracción, limpieza y normalización de secuencias en Python | Noemí |
| [#5](https://github.com/Chulesinfumu/ChordGraph/issues/5) | P1: sucesores frecuentes en C++ | Noemí |
| [#6](https://github.com/Chulesinfumu/ChordGraph/issues/6) | P3: búsqueda real de progresiones en C++ | Noemí |
| [#7](https://github.com/Chulesinfumu/ChordGraph/issues/7) | Dijkstra probabilístico en C++ | Noemí |
| [#8](https://github.com/Chulesinfumu/ChordGraph/issues/8) | P4: comparación de canciones en C++ | Manuel |
| [#9](https://github.com/Chulesinfumu/ChordGraph/issues/9) | Automatización experimental y visualización Python | Manuel, con revisión de Noemí |
| [#10](https://github.com/Chulesinfumu/ChordGraph/issues/10) | Integración y pruebas de extremo a extremo | Ambos |
| [#11](https://github.com/Chulesinfumu/ChordGraph/issues/11) | Experimentos y análisis de resultados | Ambos |
| [#12](https://github.com/Chulesinfumu/ChordGraph/issues/12) | Reproducibilidad y memoria | Ambos |
| [#13](https://github.com/Chulesinfumu/ChordGraph/issues/13) | Perfil y preparación de metadatos del corpus en Python | Manuel |

## Orden recomendado

1. Cerrar #3 entre ambos: contrato de datos y normalización.
2. Avanzar en paralelo con #4 y #13 (preparación Python) y #1 (grafo/cargador C++), utilizando primero datos sintéticos acordados.
3. Cuando la API del grafo esté estable, implementar #2, #5, #7 y #8. #6 necesita que se conserven y puedan consultar las secuencias originales.
4. Integrar y probar el flujo completo en #10.
5. Ejecutar los experimentos en #11 y cerrar documentación/memoria en #12.

## Revisión cruzada y equilibrio

- Cada responsable debe incluir pruebas de su módulo y explicar sus decisiones al otro.
- Manuel revisará especialmente la búsqueda de progresiones y Dijkstra; Noemí revisará el modelo del grafo, BFS y la comparación de canciones.
- Ambos comprobarán el pipeline Python y el paso de datos hacia C++.
- Ambos compilarán, ejecutarán y verificarán las cuatro funcionalidades.
- Si una tarea resulta sensiblemente más costosa de lo previsto, se redistribuirá trabajo pendiente antes de seguir acumulando tareas en una sola persona.

## Estado de las asignaciones

El reparto y las responsabilidades están definidos en este documento y en los issues. La asignación formal de Noemí en GitHub queda pendiente de que su cuenta tenga permisos efectivos de colaboradora en el repositorio privado. Una vez que GitHub reconozca su acceso, se le podrán asignar #4, #5, #6 y #7, y añadirla a los issues conjuntos #3, #10, #11 y #12.

## Criterio de finalización

El proyecto estará listo cuando el flujo completo pueda reproducirse desde instrucciones documentadas, los algoritmos principales estén implementados en C++, existan pruebas con casos controlados y los experimentos presenten resultados verificables.
