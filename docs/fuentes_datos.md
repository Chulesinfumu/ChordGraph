# Fuente de datos

## Corpus elegido: Chordonomicon

Utilizaremos **Chordonomicon: A Dataset of 666,000 Chord Progressions**.

- [Dataset en Hugging Face](https://huggingface.co/datasets/ailsntua/Chordonomicon)
- [Repositorio y herramientas de los autores](https://github.com/spyroskantarelis/chordonomicon)
- [Artículo](https://arxiv.org/abs/2410.22046)

El dataset está publicado bajo licencia **CC BY-NC 4.0**. En la memoria indicaremos la fuente, la licencia y las transformaciones realizadas. La licencia del código del repositorio de los autores no sustituye a la del dataset.

## Campos que utilizaremos

Del CSV original solo necesitamos:

- `id`: identificador de la canción.
- `chords`: secuencia de acordes y marcadores de sección.
- `main_genre`: género principal, si está disponible.
- `decade`: década, si está disponible.

No necesitamos recuperar títulos ni nombres de artistas.

## Preparación

Prepararemos una muestra manejable y reproducible. El tratamiento será el mínimo necesario:

1. Descargar el CSV original.
2. Seleccionar las canciones que utilizaremos.
3. Separar las secuencias por sus marcadores de sección, conservando el orden.
4. Mantener los acordes tal como aparecen y los metadatos disponibles.
5. Exportar las secciones al TSV que leerá C++.

El formato exacto está definido en [contrato_datos.md](contrato_datos.md). No se construirá un pipeline general de procesamiento: bastará con un script pequeño que realice estos pasos y permita repetir la conversión.

## Reparto

- **Manuel (#13):** revisar la presencia de género y década y obtener estadísticas básicas que ayuden a escoger la muestra.
- **Noemí (#4):** preparar la muestra y convertirla al TSV acordado.

El CSV original no se incorporará al repositorio. Los datos de trabajo se mantendrán localmente; cualquier muestra que se quiera compartir se revisará antes para comprobar que su uso está permitido.

## Muestra utilizada

Se han seleccionado 3000 canciones de chordonomicon_v2.csv mediante un muestreo aleatorio con semilla 42.

El fichero generado contiene 12625 secciones.

| Metadato | Disponible | No disponible |
|---|---:|---:|
| Género | 1557 | 1443 |
| Década | 1877 | 1123 |

Se conservan las etiquetas originales de los acordes y su orden dentro de cada sección.

Se ha comprobado manualmente la conversión de las canciones 503 y 1548. También se ha repetido la generación de la muestra y se ha comprobado que ambos ficheros son idénticos.

Para regenerar la muestra se utiliza:

    python3 scripts/preparar_muestra.py data/raw/chordonomicon_v2.csv data/processed/muestra.tsv --cantidad 3000 --semilla 42

SHA-256 del CSV original:

`9d2f4ccdc876a4e816712f128e4772b2af558c2a2923cce5be3a0364fbad9a8d`

La ausencia de metadatos en algunas canciones deberá tenerse en cuenta en los experimentos por género y década.

## Inspección de metadatos (#13)

La ficha pública de Chordonomicon en Hugging Face muestra 679.807 registros. En la vista del dataset, `main_genre` aparece como una variable categórica con 12 valores distintos y `decade` como una variable numérica. Esto confirma que ambos campos permiten hacer agrupaciones, aunque no están disponibles para todas las canciones.

En la muestra reproducible de 3.000 canciones:

| Metadato | Con valor | Sin valor | Cobertura |
|---|---:|---:|---:|
| `main_genre` | 1557 | 1443 | 51,90 % |
| `decade` | 1877 | 1123 | 62,57 % |

Por tanto, casi la mitad de la muestra no se puede utilizar en comparaciones por género y algo más de un tercio no se puede utilizar en comparaciones por década. Esto no afecta a la inclusión de esas canciones en el grafo general: solo deben excluirse de los análisis que necesiten el metadato ausente.

### Criterios para los experimentos

- **Por género:** filtrar por igualdad exacta de `main_genre`. No usar `genres` como sustituto, porque el proyecto ha acordado trabajar con el género principal. Antes de comparar categorías, contar cuántas canciones aporta cada una.
- **Por década:** filtrar por el valor entero de `decade`. Las décadas ausentes se excluyen de este análisis, no se asignan a una década estimada.
- **Por género y década conjuntamente:** aplicar ambos filtros a la vez y registrar el número de canciones que queda después de la intersección. La cobertura individual de cada campo no permite deducir cuántas canciones tienen ambos metadatos simultáneamente.
- **Representación mínima:** para las comparaciones descriptivas se propone utilizar categorías con al menos 30 canciones en la muestra. Es un umbral operativo para evitar basar una comparación en unos pocos registros, no una garantía de representatividad estadística. Las categorías por debajo del umbral no se fusionarán artificialmente; se dejarán fuera de esa comparación y se indicará su tamaño.
- **Reproducibilidad:** cada tabla o figura debe indicar el filtro empleado y el número de canciones que lo cumplen. No se deben comparar frecuencias absolutas entre grupos sin indicar sus tamaños.

### Limitación pendiente de la inspección

La documentación existente registra la cobertura total de los dos metadatos, pero no conserva las frecuencias de cada género ni de cada década dentro de la muestra. El script `scripts/preparar_muestra.py` calcula esos recuentos al generar el TSV. Además, `scripts/visualizar_muestra.py` lee el TSV ya preparado, imprime las distribuciones exactas por género y década y genera las gráficas en PDF; no hace falta crear otro fichero de estadísticas.

El TSV de la muestra está excluido de Git y permanece en el equipo donde se preparó. Por ello, las frecuencias por categoría y década deberán copiarse del resultado de esa ejecución o recalcularse cuando se disponga del TSV. Hasta entonces no se fija una lista de géneros o décadas concretos para los experimentos, para no asumir una distribución que no se ha comprobado.

La vista pública del corpus se puede consultar en [Hugging Face Data Studio](https://huggingface.co/datasets/ailsntua/Chordonomicon/viewer/default/train). El CSV original tiene SHA-256 `9d2f4ccdc876a4e816712f128e4772b2af558c2a2923cce5be3a0364fbad9a8d`, por lo que la inspección debe referirse a esa versión del corpus.
