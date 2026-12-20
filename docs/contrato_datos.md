# Contrato de datos de ChordGraph

**Estado:** decisiones conceptuales acordadas; formato físico de intercambio pendiente de concretar en la API de entrada.

Este documento es la referencia común para interpretar el corpus y representar las canciones en ChordGraph. Las implementaciones de Python y C++ deben respetar estas reglas. Si se propone cambiar alguna, debe actualizarse aquí y coordinarse entre ambos integrantes.

## 1. Fuente de datos

El corpus principal elegido es **Chordonomicon: A Dataset of 666,000 Chord Progressions**.

- Repositorio del proyecto y herramientas: https://github.com/spyroskantarelis/chordonomicon
- Dataset publicado: https://huggingface.co/datasets/ailsntua/Chordonomicon
- Artículo: https://arxiv.org/abs/2410.22046

La versión consultada en Hugging Face contiene aproximadamente 680.000 registros. El fichero original no se incorporará completo al repositorio de ChordGraph. Se documentará cómo obtenerlo y cómo generar nuestra muestra de trabajo mediante un script reproducible.

La licencia indicada para el dataset es **CC BY-NC 4.0**. Debemos atribuir la fuente, indicar las modificaciones realizadas y respetar la restricción de uso no comercial. La licencia Apache 2.0 del repositorio de código original no debe confundirse con la licencia del dataset.

## 2. Campos que utilizaremos

Del CSV de origen conservaremos estos campos:

| Campo | Uso en ChordGraph |
|---|---|
| `id` | Identificador estable de la canción dentro del corpus. |
| `chords` | Secuencia textual de acordes con marcadores de sección. Es la fuente de la estructura musical. |
| `main_genre` | Género principal, si está disponible. |
| `decade` | Década de publicación, si está disponible. |

No utilizaremos inicialmente `genres`, `release_date`, `rock_genre`, `artist_id`, `spotify_song_id` ni `spotify_artist_id`. No disponemos de títulos de canciones ni de nombres reales de artistas en el conjunto publicado y no los inventaremos.

Los metadatos de género y década son incompletos. Una canción sin estos valores sigue siendo válida para construir el grafo y participar en los análisis generales. Solo se excluirá de un experimento concreto cuando ese experimento requiera el metadato ausente.

## 3. Modelo conceptual de canción y sección

Cada canción conserva su identificador, los metadatos disponibles y una lista ordenada de secciones.

Representación conceptual en C++:

```cpp
struct Seccion {
    string etiqueta;
    vector<string> acordes;
};

struct Cancion {
    int id;
    optional<string> generoPrincipal;
    optional<int> decada;
    vector<Seccion> secciones;
};
```

Este fragmento expresa el modelo conceptual, no fija todavía los nombres definitivos de los tipos ni la API pública.

### 3.1. Etiquetas y orden de las secciones

Los marcadores del campo `chords` identifican secciones y apariciones, por ejemplo:

- `<intro_1>`
- `<verse_1>`
- `<verse_2>`
- `<chorus_1>`
- `<bridge_1>`
- `<solo_1>`
- `<outro_1>`

Se conservará la etiqueta completa de cada aparición. No se agruparán todas las estrofas o todos los estribillos en una única sección.

Las secciones se almacenarán en el mismo orden en el que aparecen en el campo original `chords`. No se reordenarán por tipo ni por número.

### 3.2. Canciones sin marcadores de sección

Si una canción no contiene marcadores, no se descartará. Toda su secuencia se representará como una única sección con la etiqueta reservada `sin_etiqueta`.

### 3.3. Fronteras entre secciones

Las transiciones del grafo se construirán únicamente entre acordes consecutivos de una misma sección.

**No se creará una arista entre el último acorde de una sección y el primero de la siguiente.** Por tanto, las fronteras entre secciones actúan como límites de secuencia.

Esta regla se aplicará tanto al cálculo de frecuencia como al de cobertura de las transiciones.

## 4. Representación de los acordes

Cada acorde completo será una entidad diferenciada y, en el grafo, corresponderá a un vértice.

Se conservarán las diferencias entre calidades y extensiones. Por ejemplo, `C`, `Cmin`, `C7`, `Cmaj7` y `Cadd9` no se fusionarán por compartir fundamental.

También se conservarán las inversiones como acordes diferentes. Por ejemplo, `G`, `G/B` y `G/D` serán etiquetas distintas.

Inicialmente mantendremos la notación de acordes proporcionada por Chordonomicon. No convertiremos el corpus a otra notación ni reduciremos los acordes a sus fundamentales.

Solo se podrán unificar variantes de escritura cuando se haya comprobado que representan exactamente el mismo acorde. No se fusionarán automáticamente acordes enarmónicos ni acordes musicalmente distintos.

Para el grafo, la etiqueta completa se tratará como una cadena (`string`). No es necesario interpretar musicalmente cada símbolo para identificar vértices y construir transiciones.

## 5. Construcción conceptual del grafo

- **Vértices:** acordes completos distintos presentes en las secuencias.
- **Aristas:** transiciones dirigidas entre dos acordes consecutivos dentro de una misma sección.
- **Frecuencia:** número total de apariciones de una transición en el corpus.
- **Cobertura:** número de canciones distintas que contienen esa transición al menos una vez.

Si una transición aparece varias veces en una canción, todas sus apariciones cuentan para la frecuencia, pero esa canción solo cuenta una vez para la cobertura.

Las secuencias originales por canción y sección deben conservarse. No se puede concluir que una progresión completa aparece en una canción únicamente porque todas sus aristas estén presentes en el grafo agregado: podrían proceder de canciones o secciones diferentes.

## 6. Metadatos ausentes y conversiones

- Un campo `main_genre` vacío se interpretará como género desconocido, no como una categoría de género.
- Un campo `decade` vacío se interpretará como década desconocida.
- Los valores de década del CSV, que pueden aparecer como números con parte decimal (por ejemplo, `2000.0`), se convertirán a enteros cuando sean válidos.
- No se asignarán valores por inferencia ni se descartarán canciones por carecer de metadatos.
- El identificador `id` debe conservar su identidad y no se reutilizará para otra canción.

## 7. Ejemplo de interpretación

Entrada de ejemplo en el campo `chords`:

```text
<intro_1> C G
<verse_1> Am F C G
<chorus_1> F G C
```

Interpretación:

- Sección `intro_1`: `C → G`
- Sección `verse_1`: `Am → F → C → G`
- Sección `chorus_1`: `F → G → C`

Se contabilizan las transiciones internas de cada sección. No se contabilizan `G → Am` entre introducción y estrofa ni `G → F` entre estrofa y estribillo.

## 8. Preparación de la muestra y reproducibilidad

El CSV original se mantendrá fuera del repositorio por su tamaño. El repositorio contendrá:

- un script que genere la muestra a partir del fichero original;
- la muestra definitiva utilizada por el proyecto, si su tamaño y las condiciones de la licencia lo permiten;
- instrucciones para descargar la fuente, ejecutar el script y reproducir la muestra;
- la procedencia, licencia y criterios de selección de los registros.

La muestra provisional de 1.000 filas se ha utilizado para inspeccionar el formato y detectar casos límite. No se considera automáticamente la muestra experimental definitiva. La selección definitiva deberá ser reproducible y procurar variedad suficiente para los experimentos por género y década.

## 9. Decisiones aún pendientes

Este documento cierra la interpretación de los datos y el modelo conceptual. No fija todavía:

- el formato físico intermedio que producirá el preprocesamiento y leerá el cargador C++;
- los nombres definitivos de las clases, estructuras, métodos y firmas de la API pública;
- el tratamiento detallado de cualquier token excepcional que aparezca al inspeccionar el corpus completo.

Estas cuestiones se concretarán en el contrato de entrada y la API pública del grafo. Cualquier decisión nueva deberá ser compatible con las reglas ya establecidas en este documento o justificar explícitamente su modificación.
