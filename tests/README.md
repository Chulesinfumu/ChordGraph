# Pruebas

La suite se ejecuta desde la raíz del repositorio con:

```bash
make test
```

Incluye:

- construcción del grafo y estadísticas de sus aristas;
- validación del cargador TSV;
- BFS y comparación Jaccard;
- sucesores, progresiones reales y Dijkstra;
- pruebas Python del script de preparación de la muestra;
- prueba de extremo a extremo de los cinco comandos de la aplicación con `tests/fixtures/contrato_minimo.tsv`.

Las pruebas C++ utilizan grafos y canciones pequeños, con resultados que se pueden calcular manualmente. La prueba de integración comprueba que el programa carga el TSV y ejecuta cada funcionalidad desde la línea de comandos.

La muestra real de Chordonomicon se utilizará en una comprobación adicional cuando esté disponible. No se incluye en el repositorio.
