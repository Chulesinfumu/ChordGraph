# ChordGraph

Proyecto de **Algoritmos y Estructuras de Datos I**, Universidad de Murcia, curso 2026–2027.

ChordGraph utiliza progresiones de acordes musicales para modelar un grafo dirigido y estudiar las transiciones entre acordes de canciones reales.

## Modelo

- **Vértices:** acordes completos, conservando calidades e inversiones.
- **Aristas dirigidas:** transiciones entre acordes consecutivos dentro de una sección.
- **Frecuencia:** número total de apariciones de una transición.
- **Cobertura:** número de canciones distintas que contienen esa transición.

Se conservan las secuencias originales por canción y sección para distinguir los caminos del grafo agregado de las progresiones que aparecen realmente en una canción.

## Funcionalidades

1. **Sucesores frecuentes:** consulta de los acordes que siguen a uno dado.
2. **Caminos:** BFS minimiza el número de transiciones y Dijkstra minimiza el coste probabilístico.
3. **Progresiones reales:** búsqueda de secuencias consecutivas dentro de las secciones originales.
4. **Comparación de canciones:** comparación de conjuntos de transiciones dirigidas mediante Jaccard.

## Datos

El corpus utilizado es [Chordonomicon](https://huggingface.co/datasets/ailsntua/Chordonomicon), publicado bajo licencia **CC BY-NC 4.0**. La muestra experimental contiene 3.000 canciones seleccionadas con semilla 42.

El CSV original y el TSV procesado no se incluyen en el repositorio. Para regenerar la muestra, descarga el CSV desde la fuente y sigue las instrucciones de [preparación de datos](docs/fuentes_datos.md).

## Compilar y ejecutar

Requisitos: compilador C++17 (por ejemplo, GCC), GNU Make y Python 3 para los scripts auxiliares.

Desde la raíz del repositorio:

```bash
make
./build/chordgraph --help
```

Ejemplos utilizando el fichero de prueba incluido:

```bash
./build/chordgraph tests/fixtures/contrato_minimo.tsv resumen
./build/chordgraph tests/fixtures/contrato_minimo.tsv sucesores C
./build/chordgraph tests/fixtures/contrato_minimo.tsv bfs C F
./build/chordgraph tests/fixtures/contrato_minimo.tsv dijkstra C F
./build/chordgraph tests/fixtures/contrato_minimo.tsv progresion G Am
./build/chordgraph tests/fixtures/contrato_minimo.tsv comparar 101 102
```

Las instrucciones completas, incluida la preparación del TSV y el registro de consultas en JSON, están en [primeros pasos](docs/primeros_pasos.md).

## Pruebas

Para compilar y ejecutar las pruebas unitarias y de integración:

```bash
make test
```

La suite también se ejecuta mediante GitHub Actions. Las pruebas utilizan ejemplos sintéticos con resultados esperados conocidos.

## Documentación

- [Arquitectura del programa](docs/arquitectura.md)
- [Problemas abordados](docs/problemas.md)
- [Contrato de datos y API C++](docs/contrato_datos.md)
- [Fuente y preparación de los datos](docs/fuentes_datos.md)
- [Experimentos y resultados](docs/experimentos.md)
- [Instrucciones de uso](docs/primeros_pasos.md)
- [Reparto del trabajo](docs/reparto_trabajo.md)
- [Uso de herramientas de IA](docs/uso_ia.md)
