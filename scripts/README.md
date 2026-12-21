# Scripts auxiliares

Esta carpeta contiene utilidades pequeñas para las tareas que no pertenecen a los algoritmos de grafos:

- `preparar_muestra.py`: convierte una muestra reproducible de Chordonomicon al TSV del contrato.
- `visualizar_muestra.py`: imprime los recuentos por género y década y genera las gráficas de distribución.
- `ejecutar_consulta.py`: ejecuta el programa C++ con una consulta o el resumen del grafo y guarda sus parámetros y resultados en JSON.

## Guardar una ejecución

Desde la raíz del repositorio:

```bash
python3 scripts/ejecutar_consulta.py \
    --salida results/ejecuciones/resumen.json \
    data/processed/muestra.tsv resumen
```

Los argumentos posteriores a la consulta son los mismos que acepta `build/chordgraph`. Se puede omitir `--salida` para crear un nombre basado en la fecha y hora UTC.

El registro JSON permite repetir la ejecución: guarda la ruta y la huella SHA-256 del TSV, el comando, los argumentos, el código de salida y la salida del programa. Los cálculos de grafos siguen realizándose exclusivamente en C++.

## Distribución de metadatos

Con la muestra en `data/processed/muestra.tsv`, ejecutar:

```bash
python3 scripts/visualizar_muestra.py
```

El script imprime los recuentos de canciones por género y década. Si Matplotlib está instalado, también genera `results/figures/generos.pdf` y `results/figures/decadas.pdf`; si no lo está, conserva los recuentos y omite las figuras. Los demás scripts utilizan solo la biblioteca estándar de Python 3.

No se construye un framework de experimentación ni una segunda implementación del grafo.
