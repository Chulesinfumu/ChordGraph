# Fuente de datos

## Corpus elegido: Chordonomicon

Utilizaremos **Chordonomicon: A Dataset of 666,000 Chord Progressions**.

- [Dataset en Hugging Face](https://huggingface.co/datasets/ailsntua/Chordonomicon)
- [Repositorio de los autores](https://github.com/spyroskantarelis/chordonomicon)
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

Se han seleccionado 3000 canciones de chordonomicon_v2.csv
mediante un muestreo aleatorio con semilla 42.

El fichero generado contiene 12625 secciones.

| Metadato | Disponible | No disponible |
|---|---:|---:|
| Genero | 1557 | 1443 |
| Decada | 1877 | 1123 |

Se conservan las etiquetas originales de los acordes y su
orden dentro de cada seccion.

Se ha comprobado manualmente la conversion de las canciones
503 y 1548. Tambien se ha repetido la generacion de la muestra
y se ha comprobado que ambos ficheros son identicos.

Para regenerar la muestra se utiliza:

    python3 scripts/preparar_muestra.py data/raw/chordonomicon_v2.csv data/processed/muestra.tsv --cantidad 3000 --semilla 42

SHA-256 del CSV original:

9d2f4ccdc876a4e816712f128e4772b2af558c2a2923cce5be3a0364fbad9a8d

La ausencia de metadatos en algunas canciones debera tenerse
en cuenta en los experimentos por genero y decada.
