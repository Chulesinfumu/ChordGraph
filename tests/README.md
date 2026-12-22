# Pruebas

Desde la raíz del repositorio, ejecutar:

```bash
make test
```

La suite compila y ejecuta:

- pruebas de construcción del grafo, frecuencias y coberturas;
- pruebas del cargador TSV, tanto con entradas válidas como con entradas incorrectas;
- pruebas de BFS, incluidos caminos mínimos, destinos inalcanzables e identificadores inválidos;
- pruebas de comparación Jaccard y sus casos particulares;
- pruebas de sucesores, progresiones reales y Dijkstra;
- pruebas Python del script de preparación de la muestra y comprobaciones sintácticas de los scripts auxiliares;
- pruebas de integración de los comandos de la aplicación: resumen, sucesores, BFS, Dijkstra, progresiones y comparación.

Las pruebas utilizan canciones y grafos sintéticos con resultados esperados conocidos. El fichero de prueba se encuentra en `tests/fixtures/contrato_minimo.tsv`, por lo que la suite puede ejecutarse sin descargar el corpus.
