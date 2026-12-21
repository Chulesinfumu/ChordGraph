# Primeros pasos

## Requisitos

- Git.
- Compilador C++ compatible con C++17, como GCC.
- GNU Make.
- Python 3 para las pruebas y los scripts auxiliares de preparación del dataset.

## Descargar el repositorio

```bash
git clone https://github.com/Chulesinfumu/ChordGraph.git
cd ChordGraph
```

## Compilar

Desde la carpeta raíz del proyecto:

```bash
make
```

El ejecutable se genera en `build/chordgraph`.

Para consultar todos los comandos disponibles:

```bash
./build/chordgraph --help
```

## Ejecutar las consultas

Todos los comandos reciben primero la ruta del fichero TSV:

```bash
./build/chordgraph <datos.tsv> <consulta> <argumentos>
```

Ejemplos con el fichero sintético incluido en el repositorio:

```bash
# P1: sucesores frecuentes de C
./build/chordgraph tests/fixtures/contrato_minimo.tsv sucesores C

# P2: camino con menos transiciones
./build/chordgraph tests/fixtures/contrato_minimo.tsv bfs C F

# P2: camino de menor coste probabilístico
./build/chordgraph tests/fixtures/contrato_minimo.tsv dijkstra C F

# P3: buscar la progresión G -> Am
./build/chordgraph tests/fixtures/contrato_minimo.tsv progresion G Am

# P4: comparar las canciones 101 y 102
./build/chordgraph tests/fixtures/contrato_minimo.tsv comparar 101 102
```

Los nombres de acordes deben escribirse exactamente como aparecen en el TSV. La progresión se indica pasando cada acorde como un argumento separado. Los identificadores de P4 son los identificadores originales de las canciones.

Para utilizar la muestra real, sustituye la ruta del ejemplo por la ruta del TSV generado durante la preparación de Chordonomicon.

## Pruebas

Para compilar y ejecutar las pruebas unitarias y de integración:

```bash
make test
```

La suite incluye pruebas del grafo y cargador, BFS, las consultas y Dijkstra de Noemí, Jaccard y la ejecución del programa completo con el ejemplo sintético.

## Datos

El corpus elegido es Chordonomicon. Se preparará una muestra en TSV siguiendo [el contrato de datos](contrato_datos.md). El fichero original y la muestra de trabajo no se incorporan al repositorio; el ejemplo sintético sí está disponible en `tests/fixtures/contrato_minimo.tsv`.
