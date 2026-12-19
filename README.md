# ChordGraph

**Análisis de sucesiones armónicas de canciones mediante grafos.**

Proyecto de Algoritmos y Estructuras de Datos I (AED1), Universidad de Murcia, curso 2026–2027.

## Objetivo
Construir una herramienta que modele transiciones entre acordes de canciones reales mediante un grafo dirigido y ponderado, para descubrir patrones armónicos, estudiar progresiones y comparar composiciones, géneros y épocas.

## Modelo inicial
- **Vértices:** acordes musicales normalizados.
- **Aristas dirigidas:** transiciones entre acordes consecutivos.
- **Frecuencia:** número total de apariciones.
- **Cobertura:** número de canciones distintas que contienen la transición.
- **Procedencia:** canciones y posiciones donde aparece cada transición.

El grafo agregado permite analizar patrones del corpus. Las secuencias originales se conservarán aparte para distinguir progresiones reales de caminos que solo aparecen al combinar transiciones de canciones diferentes.

## Problemas principales
1. Consulta de acordes siguientes, ordenados por frecuencia y cobertura.
2. Búsqueda de progresiones entre acordes: BFS minimiza transiciones y Dijkstra minimiza costes basados en probabilidades.
3. Búsqueda de progresiones consecutivas en canciones reales y detección de patrones frecuentes.
4. Comparación de canciones por transiciones compartidas/exclusivas y similitud inicial de Jaccard.

## Experimentación
- Construir grafos separados por género y aplicar las mismas consultas.
- Repetir el análisis por periodos temporales si los metadatos lo permiten.
- Comparar BFS y Dijkstra sobre las mismas parejas de acordes.
- Representar transiciones frecuentes y progresiones encontradas.
- Estudiar tiempos de ejecución y tamaños de grafo cuando aporte valor.

## Tecnologías
- **C++:** representación del grafo y núcleo de algoritmos y consultas.
- **Python:** inspección, filtrado, normalización, experimentación y visualización.
- **GitHub:** issues, seguimiento, documentación y control de versiones.

El núcleo de los algoritmos de grafos se implementará en C++, según los requisitos de la actividad.

## Estructura
| Ruta | Contenido |
|---|---|
| `include/chordgraph/` | Interfaces C++ |
| `src/grafo/` | Grafo y carga de datos |
| `src/algoritmos/` | BFS, Dijkstra y auxiliares |
| `src/consultas/` | Consultas y análisis de canciones |
| `scripts/` | Procesamiento, experimentación y visualización Python |
| `data/raw/`, `data/processed/` | Datos originales y procesados (no subir corpus sin revisar licencias) |
| `data/samples/` | Muestras pequeñas reproducibles |
| `tests/` | Pruebas C++ y Python |
| `ejercicios/` | Casos didácticos pequeños |
| `docs/` | Diseño, decisiones, seguimiento y memoria |
| `results/` | Tablas y figuras |

## Preparación
Requisitos iniciales: compilador compatible con C++17, GNU Make y Python 3.

```bash
make
make test
```
Los objetivos del Makefile se ampliarán a medida que se implementen los módulos. Consulta [docs/arquitectura.md](docs/arquitectura.md) y [docs/primeros_pasos.md](docs/primeros_pasos.md).

## Organización
El trabajo se seguirá mediante [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues). Véanse [reparto](docs/reparto_trabajo.md), [seguimiento](docs/seguimiento.md), [problemas](docs/problemas.md) y [registro de IA](docs/uso_ia.md).

## Reproducibilidad y datos
Registrar fuente, versión, licencia, filtros, normalización, parámetros y comandos. No subir datasets completos sin comprobar licencias y tamaño.

## Estado
**Fase inicial: organización y diseño.** Los algoritmos y funcionalidades aún no están implementados.

## Referencias
- [Actividad del tema 4: Grafos (AED1)](https://aed-umu.github.io/aed-grafos-ejemplo/)
- [Repositorio de ejemplo de AED-UMU](https://github.com/AED-UMU/aed-grafos-ejemplo)
