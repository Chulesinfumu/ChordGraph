# Pruebas

La prioridad de las pruebas es validar el núcleo C++.

Las pruebas disponibles se ejecutan con:

```bash
make test
```

Por ahora, `tests/cpp/grafo_test.cpp` comprueba la construcción del grafo y sus consultas: vértices, aristas dirigidas, frecuencia, cobertura por canción, separación de secciones, acceso a canciones y validaciones básicas del constructor.

Se utilizarán grafos y secuencias pequeños, diseñados para que las respuestas se puedan calcular manualmente. A medida que se implementen los módulos se añadirán pruebas de BFS, Dijkstra, sucesores, progresiones y comparación Jaccard.

Los scripts Python auxiliares tendrán comprobaciones puntuales de conversión y consistencia, no una suite de procesamiento extensa.
