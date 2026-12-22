# Arquitectura del programa

ChordGraph se organiza en dos partes:

1. **Preparación de datos:** selección de una muestra de Chordonomicon y conversión de sus canciones a un fichero TSV.
2. **Aplicación C++:** lectura y validación del TSV, construcción del grafo y ejecución de las consultas y algoritmos.

## Flujo de datos

`Chordonomicon → muestra TSV → cargador C++ → canciones y grafo → consultas y algoritmos → resultados`

## Componentes C++

- `grafo/`: vértices, listas de adyacencia, frecuencias, cobertura y acceso a las canciones.
- `algoritmos/`: BFS y Dijkstra.
- `consultas/`: sucesores, búsqueda de progresiones y comparación de canciones.
- `main.cpp`: interfaz de línea de comandos que conecta el cargador, el grafo y las operaciones disponibles.

## Herramientas auxiliares

Python se utiliza para preparar el TSV, generar las gráficas y facilitar la repetición de consultas. El script `scripts/ejecutar_consulta.py` ejecuta el programa C++ y registra en JSON los parámetros y resultados; no implementa de nuevo los algoritmos de grafos.

La estructura de datos y las interfaces públicas están definidas en el [contrato de datos](contrato_datos.md). Los comandos de compilación y ejecución se describen en [primeros pasos](primeros_pasos.md).

## Verificación

Las pruebas unitarias y de integración se ejecutan con `make test`. La misma suite se lanza automáticamente mediante GitHub Actions. Los casos de prueba utilizan un TSV sintético incluido en `tests/fixtures/`, de modo que se pueden ejecutar sin descargar el corpus.
