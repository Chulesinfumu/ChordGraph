# Organización del programa

ChordGraph se divide en dos partes sencillas:

1. **Preparación de datos:** descargar Chordonomicon, seleccionar una muestra y convertir las canciones al TSV acordado. Esta parte se puede hacer con un pequeño script Python.
2. **Programa C++:** leer el TSV, conservar las canciones y sus secciones, construir el grafo y ejecutar las consultas y algoritmos de la práctica.

## Flujo de datos

`Chordonomicon → muestra TSV → cargador C++ → canciones y grafo → consultas y algoritmos → resultados`

## Componentes C++

- `grafo/`: vértices, listas de adyacencia, frecuencias, cobertura y acceso a las canciones.
- `algoritmos/`: BFS y Dijkstra.
- `consultas/`: sucesores, búsqueda de progresiones y comparación de canciones.

Python no implementará una segunda versión del grafo ni de sus algoritmos. Solo se utilizará para preparar los datos o facilitar la presentación de resultados.

Las estructuras, el formato de entrada y las funciones públicas están definidos en [contrato_datos.md](contrato_datos.md). Ese documento es la referencia común; aquí solo se resume cómo se conectan las partes.

## Estado actual

La estructura base del grafo está implementada. El cargador TSV, los algoritmos, las consultas restantes y el programa ejecutable se completarán en las siguientes tareas.
