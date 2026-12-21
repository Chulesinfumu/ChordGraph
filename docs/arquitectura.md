# Organización del programa

ChordGraph se divide en dos partes sencillas:

1. **Preparación de datos:** descargar Chordonomicon, seleccionar una muestra y convertir las canciones al TSV acordado. Esta parte se realiza con un pequeño script Python.
2. **Programa C++:** leer el TSV, conservar las canciones y sus secciones, construir el grafo y ejecutar las consultas y algoritmos de la práctica.

## Flujo de datos

`Chordonomicon → muestra TSV → cargador C++ → canciones y grafo → consultas y algoritmos → resultados`

## Componentes C++

- `grafo/`: vértices, listas de adyacencia, frecuencias, cobertura y acceso a las canciones.
- `algoritmos/`: BFS y Dijkstra.
- `consultas/`: sucesores, búsqueda de progresiones y comparación de canciones.
- `main.cpp`: interfaz de línea de comandos que conecta el cargador, el grafo y las cuatro funcionalidades. También proporciona un resumen de tamaño del grafo y tiempo de construcción.

Python no implementa una segunda versión del grafo ni de sus algoritmos. Solo se utiliza para preparar los datos o facilitar la presentación de resultados. El script `scripts/ejecutar_consulta.py` lanza el ejecutable C++ y registra cada ejecución en JSON.

Las estructuras, el formato de entrada y las funciones públicas están definidos en [contrato_datos.md](contrato_datos.md).

## Ejecución y pruebas

El programa se compila con `make` y se ejecuta indicando el TSV y la consulta. Los comandos disponibles y sus argumentos están documentados en [primeros_pasos.md](primeros_pasos.md).

Las pruebas unitarias y de extremo a extremo se lanzan con `make test`. La suite se ejecuta automáticamente mediante GitHub Actions. La ejecución sobre el ejemplo sintético ha finalizado correctamente; queda la comprobación con el TSV real cuando esté disponible.

## Estado

Los módulos C++ de construcción, carga, algoritmos y consultas están incorporados. La interfaz CLI, el lanzador de experimentos en JSON, el resumen del grafo y el borrador técnico de la memoria también están preparados. Los experimentos reales y las conclusiones dependen de la muestra definitiva de Chordonomicon.
