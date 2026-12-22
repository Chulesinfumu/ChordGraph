# Fuente y preparación de los datos

## Corpus elegido

El corpus utilizado es **Chordonomicon: A Dataset of 666,000 Songs and their Chord Progressions**.

- [Dataset en Hugging Face](https://huggingface.co/datasets/ailsntua/Chordonomicon)
- [Repositorio y herramientas de los autores](https://github.com/spyroskantarelis/chordonomicon)
- [Artículo](https://arxiv.org/abs/2410.22046)

El dataset se distribuye bajo licencia **CC BY-NC 4.0**. Se indica su procedencia y las transformaciones efectuadas. La licencia del código del repositorio de los autores no sustituye a la licencia del dataset.

## Campos utilizados

Del CSV original se utilizan:

- `id`: identificador estable de la canción.
- `chords`: secuencia de acordes y marcadores de sección.
- `main_genre`: género principal, cuando está disponible.
- `decade`: década, cuando está disponible.

No se utilizan los campos de identificación de artistas ni se recuperan títulos. Las canciones se identifican mediante su ID original.

## Selección y transformación

Se ha seleccionado una muestra de **3.000 canciones** mediante muestreo aleatorio de reservorio, con semilla fija **42**. Después se conserva el orden original de las canciones seleccionadas y se separan las secuencias por sus marcadores de sección.

La muestra resultante contiene **12.625 secciones**. Los acordes mantienen la notación y el orden del corpus; no se agrupan calidades, inversiones ni repeticiones. Los valores ausentes de género o década se conservan como campos vacíos.

La conversión al formato TSV se realiza con:

```bash
python3 scripts/preparar_muestra.py \
    data/raw/chordonomicon_v2.csv \
    data/processed/muestra.tsv \
    --cantidad 3000 --semilla 42
```

El formato de intercambio y sus reglas se detallan en [contrato_datos.md](contrato_datos.md).

## Cobertura de metadatos

| Metadato | Con valor | Sin valor | Cobertura |
|---|---:|---:|---:|
| Género principal | 1.557 | 1.443 | 51,90 % |
| Década | 1.877 | 1.123 | 62,57 % |

Entre las categorías utilizadas en los experimentos, la muestra contiene 354 canciones de género pop y 270 de rock; por década, 430 canciones de 2000 y 818 de 2010. Los grupos no tienen el mismo tamaño, por lo que las comparaciones de transiciones utilizan frecuencias relativas cuando resulta pertinente y siempre indican el número de canciones de cada grupo.

## Reproducibilidad e integridad

La muestra se puede regenerar con el mismo CSV y la misma semilla. Durante el trabajo se repitió la selección y se comprobó que el resultado era idéntico. También se revisó manualmente la conversión de las canciones 503 y 1548.

SHA-256 del CSV original utilizado:

```text
9d2f4ccdc876a4e816712f128e4772b2af558c2a2923cce5be3a0364fbad9a8d
```

El CSV original y el TSV de trabajo no se incorporan al repositorio. El primero se descarga desde la fuente y el segundo se genera localmente mediante el script. Así se evita duplicar el dataset en el repositorio y se mantiene la posibilidad de reproducir el preprocesamiento.
