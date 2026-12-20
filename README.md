# ChordGraph

**Análisis de sucesiones armónicas mediante grafos dirigidos y ponderados.**

Proyecto de Algoritmos y Estructuras de Datos I (AED1), Universidad de Murcia, curso 2026–2027.

## Objetivo académico

El objetivo principal es diseñar, implementar y comprender una estructura de grafo y sus algoritmos en **C++**. El dataset musical sirve como caso real para aplicar las estructuras y los recorridos; su preparación no es el centro del trabajo.

## Modelo

- **Vértices:** acordes musicales completos.
- **Aristas dirigidas:** transiciones entre acordes consecutivos dentro de una sección.
- **Frecuencia:** número total de apariciones de una transición.
- **Cobertura:** número de canciones distintas que contienen esa transición.
- **Secuencias originales:** se conservan por canción y sección para comprobar progresiones reales.

La especificación de entrada, estructuras y API C++ está en el [contrato de datos y API pública](docs/contrato_datos.md). El grafo agregado permite analizar patrones del corpus, pero un camino del grafo no implica que la progresión completa aparezca en una canción concreta.

## Problemas principales

1. Consulta de acordes siguientes, ordenados por frecuencia y cobertura.
2. Búsqueda de caminos entre acordes con BFS (mínimo número de aristas) y Dijkstra (mínimo coste probabilístico).
3. Búsqueda de progresiones consecutivas en canciones reales.
4. Comparación de canciones por transiciones compartidas y similitud de Jaccard.

**La estructura del grafo y las cuatro funcionalidades se implementarán en C++.**

## Tecnologías y papel de cada una

- **C++17 — núcleo del proyecto:** representación del grafo, carga de datos, consultas, BFS, Dijkstra y operaciones sobre secuencias.
- **Python — apoyo puntual:** inspeccionar y convertir el dataset, realizar filtros sencillos, lanzar ejecuciones y generar tablas o visualizaciones.
- **IA — asistencia al trabajo auxiliar:** podrá ayudar a comprender formatos, preparar scripts de conversión y explorar los datos. Los resultados se comprobarán con muestras y pruebas; no se delegará en Python o en la IA la implementación de los algoritmos que se evalúan en AED1.

No se desarrollará un framework Python complejo. Se escribirán solo los scripts necesarios para que el preprocesamiento y los experimentos sean repetibles.

## Experimentación

- Comparar BFS y Dijkstra sobre las mismas parejas de acordes.
- Comparar transiciones frecuentes por género cuando haya metadatos suficientes.
- Analizar periodos temporales solo si las fechas del corpus son fiables.
- Medir tamaños y tiempos cuando aporte información al análisis.

Los recorridos y cálculos se ejecutarán en C++; Python podrá organizar y representar sus resultados.

## Estructura

| Ruta | Contenido |
|---|---|
| `include/chordgraph/` | Interfaces C++ |
| `src/grafo/` | Grafo y carga de datos |
| `src/algoritmos/` | BFS, Dijkstra y auxiliares |
| `src/consultas/` | Sucesores, progresiones y comparación |
| `scripts/` | Scripts auxiliares de datos y experimentación |
| `data/` | Datos locales y muestras permitidas |
| `tests/cpp/` | Pruebas del núcleo C++ |
| `tests/python/` | Pruebas puntuales de scripts |
| `docs/` | Diseño, decisiones, problemas y memoria |
| `results/` | Tablas y figuras |

## Preparación

Requisitos iniciales: compilador compatible con C++17 y GNU Make. Python 3 se necesitará únicamente para los scripts auxiliares que finalmente se mantengan.

```bash
make
make test
```

Consulta [la hoja de ruta y orden de issues](docs/hoja_de_ruta.md), [el contrato de datos y API](docs/contrato_datos.md), [la arquitectura](docs/arquitectura.md), [los primeros pasos](docs/primeros_pasos.md) y [el reparto](docs/reparto_trabajo.md).

## Organización

El trabajo se seguirá mediante [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues).

## Reproducibilidad y datos

Se documentarán la fuente, versión, licencia, transformaciones esenciales, parámetros y comandos. No se subirán datasets completos sin comprobar licencias y tamaño.

## Estado

**Fase de implementación inicial.** El contrato de datos y la API ya están definidos; los algoritmos y funcionalidades aún están pendientes de implementación.

## Referencias

- [Actividad del tema 4: Grafos (AED1)](https://aed-umu.github.io/aed-grafos-ejemplo/)
- [Repositorio de ejemplo de AED-UMU](https://github.com/AED-UMU/aed-grafos-ejemplo)
