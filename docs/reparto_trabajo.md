# Reparto del trabajo

## Criterio general

El reparto busca que ambos integrantes participen en el núcleo de AED1 y que la carga quede equilibrada. **C++ será el lenguaje de implementación de las funcionalidades principales**: la estructura del grafo, las consultas, los recorridos y los algoritmos de los cuatro problemas. Python se reservará para preparar datos y apoyar la experimentación, el análisis y la visualización.

Cada tarea tiene una persona responsable de impulsarla, pero no significa que la otra persona no pueda participar. En las tareas compartidas se tomarán las decisiones entre ambos. Se realizará revisión cruzada del código antes de integrar.

## Responsabilidades principales

### Manuel — infraestructura del grafo, recorridos e integración experimental

- Diseñar e implementar en C++ la representación del grafo dirigido con listas de adyacencia, los vértices, las aristas y sus estadísticas.
- Implementar en C++ la carga del conjunto de datos preparado, según el contrato acordado.
- Implementar BFS en C++ para minimizar el número de transiciones.
- Implementar en C++ la búsqueda de progresiones reales sobre las secuencias originales conservadas.
- Preparar scripts Python de apoyo para ejecutar baterías experimentales, recoger resultados y producir visualizaciones.
- Revisar la interfaz del grafo y ayudar a integrar los módulos desarrollados por Noemí.

### Noemí — corpus, consultas y algoritmos probabilísticos

- Inspeccionar las fuentes candidatas, sus metadatos, formatos, cobertura y licencias.
- Diseñar e implementar en Python el pipeline de filtrado, normalización y exportación de secuencias.
- Implementar en C++ la consulta de sucesores directos ordenados por frecuencia y cobertura.
- Implementar en C++ Dijkstra con los costes derivados de probabilidades de transición.
- Implementar en C++ la comparación de canciones mediante transiciones y similitud de Jaccard.
- Revisar el cargador y los recorridos de Manuel, y participar en las pruebas e integración.

## Trabajo conjunto obligatorio

1. **Contrato de datos y normalización.** Ambos decidirán la representación canónica de acordes, los metadatos que se conservan, el tratamiento de anomalías y el formato que intercambia Python con C++. No se implementarán módulos dependientes de un formato todavía no acordado.
2. **Integración.** Los módulos se integrarán en una interfaz de ejecución coherente. Ambos deberán poder explicar el flujo completo desde el corpus hasta los resultados.
3. **Pruebas.** Se diseñarán casos pequeños a mano para validar frecuencias, cobertura, caminos, progresiones y similitud. Cada autor probará su módulo y el otro realizará revisión cruzada.
4. **Experimentos.** Se decidirán conjuntamente las consultas, particiones por género/periodo y métricas que se van a comparar.
5. **Memoria y presentación.** Ambos revisarán la descripción del modelo, los algoritmos, las decisiones, los resultados y las limitaciones.

## Mapa de tareas e issues

| Issue | Trabajo | Responsable principal |
|---|---|---|
| #1 | Contrato de datos y normalización de acordes | Manuel y Noemí |
| #2 | Inspección del corpus y pipeline Python | Noemí |
| #3 | Grafo y cargador C++ | Manuel |
| #4 | P1: sucesores frecuentes en C++ | Noemí |
| #5 | P2: BFS en C++ | Manuel |
| #6 | P2: Dijkstra probabilístico en C++ | Noemí |
| #7 | P3: búsqueda real de progresiones en C++ | Manuel |
| #8 | P4: comparación de canciones en C++ | Noemí |
| #9 | Scripts Python de experimentación y visualización | Manuel |
| #10 | Integración y pruebas de extremo a extremo | Manuel y Noemí |
| #11 | Experimentos por género, periodo y algoritmo | Manuel y Noemí |
| #12 | Reproducibilidad, documentación y memoria | Manuel y Noemí |

## Dependencias y orden recomendado

- **Primero:** issue #1. La normalización y el formato de intercambio condicionan el resto.
- **En paralelo después del contrato:** #2 y #3. Noemí inspecciona y prepara los datos; Manuel desarrolla el modelo C++ y el cargador con una muestra acordada.
- **Sobre la interfaz del grafo:** #4, #5 y #6 pueden avanzar una vez definida y probada la API básica. #7 necesita también disponer de las secuencias originales.
- **#8** necesita identificadores y secuencias de canciones, además de las transiciones que se compararán.
- **Después:** #9 y #10 permiten ejecutar las funciones de forma reproducible. #11 y #12 cierran la evaluación y la memoria.

Las dependencias son orientativas: se pueden abrir ramas y preparar pruebas antes, pero no se integrarán decisiones incompatibles con el contrato conjunto.

## Revisión cruzada y equilibrio

- El responsable principal prepara la implementación y sus pruebas.
- La otra persona revisa diseño, casos límite y claridad; no se hará una integración que solo comprenda su autor.
- Ambos deben ser capaces de compilar el proyecto, ejecutar los ejemplos y explicar los cuatro problemas.
- Si una tarea resulta sensiblemente más costosa de lo previsto, se redistribuirá el trabajo pendiente en los issues compartidos.

## Criterio de finalización

El proyecto estará listo cuando el flujo completo pueda reproducirse desde instrucciones documentadas, los algoritmos principales estén implementados en C++, existan pruebas con casos controlados y los experimentos presenten resultados verificables.
