# ChordGraph

Proyecto de **Algoritmos y Estructuras de Datos I (AED1)**, Universidad de Murcia, curso 2026–2027.

ChordGraph utiliza un conjunto de progresiones de acordes para aplicar y estudiar estructuras y algoritmos de grafos.

## Modelo

- **Vértices:** acordes completos.
- **Aristas dirigidas:** transiciones entre acordes consecutivos dentro de una sección.
- **Frecuencia:** número de apariciones de una transición.
- **Cobertura:** número de canciones distintas que contienen esa transición.

Se conservan las secuencias originales por canción y sección, porque algunas consultas necesitan comprobar progresiones reales y no solo caminos del grafo agregado.

## Funcionalidades

1. Consultar los sucesores más frecuentes de un acorde.
2. Buscar caminos entre dos acordes mediante BFS y Dijkstra.
3. Buscar una progresión consecutiva en las canciones.
4. Comparar dos canciones mediante sus transiciones y la medida de Jaccard.

La especificación común de los datos y de la API C++ está en [el contrato de datos](docs/contrato_datos.md).

## Tecnologías

- **C++17:** grafo, cargador, consultas y algoritmos.
- **Python:** apoyo puntual para descargar/preparar el dataset y, si hace falta, organizar o representar resultados. Los algoritmos de grafos se implementan en C++.

No se pretende desarrollar una infraestructura de procesamiento de datos. Se utilizarán scripts pequeños únicamente cuando sean necesarios para la práctica.

## Dataset

El corpus elegido es [Chordonomicon](https://huggingface.co/datasets/ailsntua/Chordonomicon). Utilizaremos los campos necesarios para el proyecto y prepararemos una muestra en el formato TSV acordado. La fuente, licencia y transformación se describen en [fuentes de datos](docs/fuentes_datos.md).

## Estructura del repositorio

| Ruta | Contenido |
|---|---|
| `include/chordgraph/` | Interfaces C++ |
| `src/grafo/` | Construcción y consultas del grafo |
| `src/algoritmos/` | BFS y Dijkstra |
| `src/consultas/` | Sucesores, progresiones y comparación |
| `scripts/` | Scripts auxiliares, si son necesarios |
| `data/` | Datos de trabajo |
| `tests/cpp/` | Pruebas C++ |
| `docs/` | Contrato, organización y memoria |

## Pruebas actuales

Para compilar y ejecutar las pruebas disponibles:

```bash
make test
```

El ejecutable completo todavía está pendiente de integración. Las instrucciones para compilarlo y ejecutarlo se completarán cuando estén incorporados el cargador, los algoritmos y el programa principal.

## Organización

El trabajo se organiza mediante [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues). El reparto y el orden de las tareas están resumidos en [reparto del trabajo](docs/reparto_trabajo.md) y [hoja de ruta](docs/hoja_de_ruta.md).

## Estado

La estructura base del grafo está implementada y dispone de pruebas específicas. Quedan pendientes el cargador TSV, los algoritmos y consultas, la preparación de la muestra del corpus y la integración del programa completo.
