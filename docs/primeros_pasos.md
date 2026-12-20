# Primeros pasos

## Requisitos

- Git.
- Compilador C++ compatible con C++17, como GCC.
- GNU Make.
- Python 3 para el script auxiliar de preparación del dataset, cuando esté disponible.

## Descargar el repositorio

```bash
git clone https://github.com/Chulesinfumu/ChordGraph.git
cd ChordGraph
```

## Estado del proyecto

La estructura base del grafo C++ y una prueba específica ya están incorporadas. Todavía faltan el cargador TSV, los algoritmos, las consultas y el programa principal.

Por ahora, las pruebas disponibles se pueden compilar y ejecutar con:

```bash
make test
```

Cuando esté integrado el programa completo, añadiremos aquí el comando definitivo para compilarlo y ejecutarlo.

## Datos

El corpus elegido es Chordonomicon. Se descargará y se preparará una muestra en TSV siguiendo [el contrato de datos](contrato_datos.md). El fichero original no se necesita para ejecutar las pruebas pequeñas del grafo.
