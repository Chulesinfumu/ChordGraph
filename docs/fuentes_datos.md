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
