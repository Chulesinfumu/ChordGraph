# ChordGraph

Proyecto de **Algoritmos y Estructuras de Datos I (AED1)**, Universidad de Murcia, curso 2026–2027.

ChordGraph utiliza progresiones de acordes para aplicar y estudiar estructuras y algoritmos de grafos.

## Modelo

- **Vértices:** acordes completos.
- **Aristas dirigidas:** transiciones entre acordes consecutivos dentro de una sección.
- **Frecuencia:** número total de apariciones de una transición.
- **Cobertura:** número de canciones distintas que contienen esa transición.

Se conservan las secuencias originales por canción y sección, porque algunas consultas necesitan comprobar progresiones reales y no solo caminos del grafo agregado.

## Funcionalidades

1. **P1:** consultar los sucesores más frecuentes de un acorde.
2. **P2:** comparar caminos entre dos acordes mediante BFS y Dijkstra.
3. **P3:** buscar una progresión consecutiva en las canciones.
4. **P4:** comparar dos canciones mediante sus transiciones y la medida de Jaccard.

Las reglas de representación y las interfaces C++ están en [el contrato de datos](docs/contrato_datos.md).

## Tecnologías

- **C++17:** grafo, cargador, consultas, algoritmos e interfaz de ejecución.
- **Python:** preparación del dataset y utilidades auxiliares para experimentos.

## Dataset

El corpus elegido es [Chordonomicon](https://huggingface.co/datasets/ailsntua/Chordonomicon). Utilizaremos los campos necesarios para el proyecto y prepararemos una muestra en TSV. La fuente, licencia y transformación se describen en [fuentes de datos](docs/fuentes_datos.md).

## Compilar y ejecutar

```bash
make
./build/chordgraph --help
```

Ejemplo de consulta:

```bash
./build/chordgraph tests/fixtures/contrato_minimo.tsv sucesores C
```

Los comandos para P1–P4 están explicados en [primeros pasos](docs/primeros_pasos.md).

## Pruebas

```bash
make test
```

La suite incluye pruebas unitarias de los módulos y pruebas de integración de la aplicación con el ejemplo sintético.

## Organización

El trabajo se coordina mediante [GitHub Issues](https://github.com/Chulesinfumu/ChordGraph/issues). El reparto y el orden de las tareas están resumidos en [reparto del trabajo](docs/reparto_trabajo.md) y [hoja de ruta](docs/hoja_de_ruta.md).
