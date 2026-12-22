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
# Resumen: tamaño del grafo y tiempo de construcción
./build/chordgraph tests/fixtures/contrato_minimo.tsv resumen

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

## Guardar una consulta en JSON

El script `scripts/ejecutar_consulta.py` ejecuta el mismo programa C++ y guarda los parámetros y la salida en un fichero JSON. No calcula nada del grafo en Python.

```bash
python3 scripts/ejecutar_consulta.py \
    --salida results/ejecuciones/resumen.json \
    tests/fixtures/contrato_minimo.tsv resumen
```

Si se omite `--salida`, crea automáticamente un fichero con fecha y hora UTC dentro de `results/ejecuciones/`. Cada registro incluye la ruta del ejecutable y del TSV, la huella SHA-256 del TSV, la consulta, sus argumentos, el código de salida y las salidas estándar y de error.

También se puede seleccionar otro ejecutable con `--ejecutable`. El script solo utiliza la biblioteca estándar de Python 3; no requiere instalar paquetes adicionales.

Para utilizar la muestra real, sustituye la ruta del ejemplo por la ruta del TSV generado durante la preparación de Chordonomicon.

## Pruebas

Para compilar y ejecutar las pruebas unitarias y de integración:

```bash
make test
```

La suite incluye pruebas del grafo y cargador, BFS, las consultas y Dijkstra de Noemí, Jaccard y la ejecución del programa completo con el ejemplo sintético.

## Datos

El corpus elegido es Chordonomicon. Para reproducir los experimentos completos, descarga el CSV original desde [Hugging Face](https://huggingface.co/datasets/ailsntua/Chordonomicon) y guárdalo localmente como `data/raw/chordonomicon_v2.csv`. Comprueba que corresponde a la versión identificada en `docs/fuentes_datos.md` y genera la muestra mediante:

```bash
python3 scripts/preparar_muestra.py data/raw/chordonomicon_v2.csv data/processed/muestra.tsv --cantidad 3000 --semilla 42
```

El fichero resultante se escribe en `data/processed/muestra.tsv`. Para reproducir los resultados, utiliza esa ruta en los comandos de consulta. El fichero original y la muestra de trabajo no se incorporan al repositorio; el ejemplo sintético sí está disponible en `tests/fixtures/contrato_minimo.tsv`.

## Distribuciones de género y década

Con la muestra generada en la ruta indicada, ejecuta:

```bash
python3 scripts/visualizar_muestra.py
```

El script muestra los recuentos por género y década y, si Matplotlib está instalado, genera las gráficas PDF en `results/figures/`.
