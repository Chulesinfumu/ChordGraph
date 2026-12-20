# Contrato de datos y API pública de ChordGraph

**Versión:** 1.0  
**Estándar:** C++17  
**Estado:** contrato acordado para comenzar la implementación paralela de los algoritmos.

Este es el documento técnico de referencia para Manuel, Noemí y sus herramientas de desarrollo. El cargador, el grafo y los algoritmos deben respetar estas reglas. Si una implementación descubre un caso del corpus incompatible con ellas, debe documentarlo y acordar el cambio antes de introducir una interpretación distinta.

## 1. Fuente de datos y alcance

El corpus principal es **Chordonomicon: A Dataset of 666,000 Chord Progressions**.

- Dataset: https://huggingface.co/datasets/ailsntua/Chordonomicon
- Repositorio y herramientas: https://github.com/spyroskantarelis/chordonomicon
- Artículo: https://arxiv.org/abs/2410.22046

Utilizaremos una muestra reproducible del corpus, no necesariamente todos sus registros. El CSV original no se incorporará completo al repositorio.

El dataset está publicado bajo **CC BY-NC 4.0**. Hay que atribuir la fuente, indicar las modificaciones y respetar la condición de uso no comercial. La licencia Apache 2.0 del código del repositorio original no sustituye la licencia del dataset.

## 2. Campos de origen

Del CSV original solo necesitamos:

| Campo | Tratamiento |
|---|---|
| `id` | Identificador estable de la canción. |
| `chords` | Secuencia de acordes y marcadores de sección. Se transforma al formato de intercambio. |
| `main_genre` | Género principal, opcional. |
| `decade` | Década, opcional; se convierte a entero. |

No utilizaremos inicialmente `genres`, `release_date`, `rock_genre`, `artist_id`, `spotify_song_id` ni `spotify_artist_id`. El dataset publicado no proporciona los títulos de las canciones ni los nombres reales de los artistas.

La ausencia de género o década no invalida una canción ni impide incorporarla al grafo. Solo se excluirá de los experimentos que necesiten el metadato ausente.

## 3. Formato de intercambio: TSV

El fichero que leerá C++ será un **TSV UTF-8**, con una fila por sección. El CSV de Chordonomicon es el origen; el preprocesamiento lo convierte a este formato sencillo para evitar un parser CSV complejo en C++.

El encabezado debe ser exactamente:

```tsv
song_id	main_genre	decade	section_index	section_label	chords
```

Los campos están separados por tabuladores reales. Cada fila contiene:

| Campo | Tipo | Significado |
|---|---|---|
| `song_id` | entero de 64 bits | Identificador original de la canción. |
| `main_genre` | texto o vacío | Género principal. Vacío significa desconocido. |
| `decade` | entero o vacío | Década, por ejemplo `2000`. Vacío significa desconocida. |
| `section_index` | entero no negativo | Orden de la sección dentro de la canción, empezando en 0. |
| `section_label` | texto | Etiqueta sin los signos angulares, por ejemplo `verse_1`. |
| `chords` | secuencia de tokens | Acordes separados por espacios. Se conserva el orden original. |

### 3.1. Reglas de serialización

1. Todas las filas de una canción deben aparecer juntas y en el orden de la canción.
2. `section_index` empieza en 0 y aumenta de uno en uno para cada canción.
3. Los metadatos de una canción se repiten en todas sus filas y deben ser iguales.
4. Los campos opcionales ausentes se escriben vacíos; no se usarán textos como `null`, `unknown` o `N/A`.
5. Las etiquetas de sección se escriben sin `<` ni `>`: por ejemplo, `<chorus_2>` se convierte en `chorus_2`.
6. Una canción sin marcadores se representa con una única sección llamada `sin_etiqueta`.
7. Los acordes se separan por espacios. Cada token se conserva tal como aparece en la fuente; no se eliminan barras, sufijos ni diferencias de mayúsculas.
8. No se permiten tabuladores ni saltos de línea dentro de un campo. No se usan comillas ni reglas de escape.
9. Se permiten secciones sin acordes: su campo `chords` queda vacío y la sección se conserva, aunque no genere aristas.

Ejemplo de fichero:

```tsv
song_id	main_genre	decade	section_index	section_label	chords
101	pop	2000	0	intro_1	C G
101	pop	2000	1	verse_1	Am F
102	rock	1990	0	verse_1	C G
103			0	sin_etiqueta	G Am G F
```

### 3.2. Cargador C++

La función de carga acordada es:

```cpp
bool cargarCancionesTSV(
    const std::string& ruta,
    std::vector<Cancion>& canciones,
    std::string& error
);
```

- Devuelve `true` si todo el fichero se ha leído y validado.
- Devuelve `false` si hay un error; `error` describe el problema e indica la línea cuando sea posible.
- Ante un error, no modifica el contenido previo de `canciones`.
- Rechaza encabezados o filas con un número de campos incorrecto, identificadores o índices inválidos, filas de una misma canción no contiguas, índices de sección no consecutivos o metadatos diferentes entre filas de una misma canción.
- El género vacío se convierte en `std::nullopt`; la década vacía también. Una década no vacía debe representar un entero válido.

El parser divide `chords` por espacios en blanco y conserva cada token literalmente.

## 4. Modelo de datos C++

Los tipos conceptuales acordados son:

```cpp
using IdAcorde = std::size_t;
using IdCancion = std::int64_t;

struct Seccion {
    std::string etiqueta;
    std::vector<std::string> acordes;
};

struct Cancion {
    IdCancion id;
    std::optional<std::string> generoPrincipal;
    std::optional<int> decada;
    std::vector<Seccion> secciones;
};

struct Arista {
    IdAcorde destino;
    std::size_t frecuencia;
    std::size_t cobertura;
};

struct Vertice {
    IdAcorde id;
    std::string acorde;
    std::vector<Arista> salientes;
};
```

La canción conserva las etiquetas de acordes originales en sus secciones. El grafo asigna a cada etiqueta un `IdAcorde` interno para construir las listas de adyacencia y ejecutar los algoritmos.

Los identificadores internos de acorde se asignan al encontrar por primera vez cada etiqueta, recorriendo canciones, secciones y acordes en el orden del fichero. Solo son válidos dentro de la instancia del grafo: no se guardan en el TSV ni se consideran identificadores persistentes.

## 5. Representación y normalización de acordes

Cada vértice representa un **acorde completo**, no solo su fundamental.

- Se mantienen diferenciados acordes como `C`, `Cmin`, `C7`, `Cmaj7` y `Cadd9`.
- Se mantienen diferenciadas las inversiones: `G`, `G/B` y `G/D`.
- Se conserva inicialmente la notación de Chordonomicon.
- No se convierten acordes a otra notación ni se agrupan por fundamental.
- Solo se unificarán variantes de escritura si se comprueba que representan exactamente el mismo acorde. No se fusionarán automáticamente acordes enarmónicos.

Para construir el grafo, la etiqueta completa se trata como una cadena opaca. No hace falta analizar teoría musical para identificar un vértice o una transición.

## 6. Construcción y estadísticas del grafo

El grafo es **dirigido** y utiliza **listas de adyacencia**.

- **Vértice:** una etiqueta de acorde distinta.
- **Arista:** transición dirigida entre dos acordes consecutivos dentro de una misma sección.
- **Frecuencia:** número total de veces que aparece esa transición en el corpus.
- **Cobertura:** número de canciones distintas que contienen esa transición al menos una vez.

Reglas de agregación:

1. Cada pareja ordenada `A → B` tiene como máximo una arista en la lista de adyacencia de `A`.
2. Cada aparición consecutiva de `A → B` incrementa la frecuencia, aunque se repita en la misma canción o sección.
3. La cobertura se incrementa como máximo una vez por canción para cada pareja `A → B`, aunque aparezca varias veces o en secciones distintas de esa canción.
4. Nunca se crea una transición entre el último acorde de una sección y el primero de la siguiente.
5. No se presupone que `A → B` implique `B → A`.
6. Si dos acordes consecutivos iguales aparecen en la entrada, se conserva la transición propia `A → A`; el cargador no elimina repeticiones.

Las secuencias originales se conservan para consultas que necesitan comprobar que una progresión aparece realmente en una canción. Un camino del grafo agregado no demuestra que la secuencia completa exista en una canción: sus aristas podrían proceder de canciones o secciones diferentes.

## 7. API pública del grafo

La clase `Grafo` ofrece acceso de solo lectura. Los algoritmos no modifican las canciones, vértices ni aristas.

Interfaz acordada:

```cpp
class Grafo {
public:
    explicit Grafo(const std::vector<Cancion>& canciones);

    const std::vector<Vertice>& obtenerVertices() const;
    const std::vector<Cancion>& obtenerCanciones() const;

    std::optional<IdAcorde> buscarAcorde(
        const std::string& etiqueta
    ) const;

    const Vertice* obtenerVertice(IdAcorde id) const;
    const Cancion* obtenerCancion(IdCancion id) const;

    std::size_t frecuenciaSalienteTotal(IdAcorde origen) const;
};
```

Comportamiento:

- `buscarAcorde` devuelve el identificador interno o `std::nullopt` si no existe.
- `obtenerVertice` y `obtenerCancion` devuelven un puntero constante o `nullptr` si el identificador no existe.
- `frecuenciaSalienteTotal` suma las frecuencias de todas las aristas salientes del vértice; devuelve 0 si no existe.
- `Vertice::salientes` contiene las aristas dirigidas del vértice.
- Los vectores devueltos son referencias constantes. No se permite modificar el grafo a través de la API.
- El constructor rechaza identificadores de canción duplicados o etiquetas de acorde vacías mediante `std::invalid_argument`.

Las aristas salientes se almacenarán ordenadas por etiqueta de acorde destino, en orden lexicográfico, para que los recorridos sean reproducibles.

## 8. API de consultas y algoritmos

Las operaciones se implementarán como funciones C++ que reciben `const Grafo&`. Los tipos de resultado y las firmas siguientes son el contrato para los issues de algoritmos y consultas.

### 8.1. P1 — Sucesores frecuentes

```cpp
struct SucesorFrecuente {
    IdAcorde destino;
    std::size_t frecuencia;
    std::size_t cobertura;
};

std::vector<SucesorFrecuente> consultarSucesores(
    const Grafo& grafo,
    IdAcorde origen
);
```

Devuelve solo sucesores directos. Orden: frecuencia descendente; en empate, etiqueta del acorde destino en orden lexicográfico. Si el origen no existe o no tiene sucesores, devuelve un vector vacío.

### 8.2. BFS — Camino con mínimo número de transiciones

```cpp
struct ResultadoBFS {
    bool encontrado;
    std::vector<IdAcorde> camino;
    std::size_t numeroTransiciones;
};

ResultadoBFS buscarCaminoBFS(
    const Grafo& grafo,
    IdAcorde origen,
    IdAcorde destino
);
```

El camino incluye origen y destino. BFS minimiza el número de aristas, no la frecuencia ni la probabilidad. Su implementación seguirá el recorrido en anchura de los apuntes (cola FIFO y array de visitados), añadiendo un array de padres para poder reconstruir el camino solicitado.

Esquema de implementación:
1. Inicializar `visitado` a `false` y `padre` sin predecesor.
2. Marcar el origen como visitado e introducirlo en una cola FIFO.
3. Mientras la cola no esté vacía, extraer el primer vértice y recorrer sus aristas salientes.
4. Cada destino no visitado se marca al descubrirlo, se registra su padre y se introduce en la cola.
5. Al terminar el recorrido alcanzable, reconstruir el camino desde el destino siguiendo `padre` hasta el origen.

- Si origen y destino existen y son iguales, devuelve `encontrado = true`, camino con ese único vértice y 0 transiciones.
- Si no existe un camino o alguno de los identificadores no es válido, devuelve `encontrado = false`, camino vacío y 0 transiciones.
- Ante varios caminos mínimos, el orden lexicográfico de las aristas salientes proporciona un desempate reproducible.

### 8.3. P3 — Búsqueda de progresiones en canciones reales

```cpp
struct CoincidenciaProgresion {
    IdCancion cancionId;
    std::string etiquetaSeccion;
    std::size_t posicion;
};

struct ResultadoBusquedaProgresion {
    std::vector<CoincidenciaProgresion> coincidencias;
    std::size_t numeroApariciones;
    std::size_t cancionesDistintas;
};

ResultadoBusquedaProgresion buscarProgresion(
    const Grafo& grafo,
    const std::vector<std::string>& progresion
);
```

- La coincidencia debe ser exacta, consecutiva y en el mismo orden.
- La búsqueda se realiza dentro de cada sección; nunca atraviesa fronteras entre secciones.
- `posicion` es el índice del primer acorde de la coincidencia dentro de la sección, empezando en 0.
- Se permiten coincidencias solapadas.
- `numeroApariciones` cuenta todas las coincidencias, incluso varias dentro de la misma canción.
- `cancionesDistintas` cuenta los identificadores de canción diferentes que contienen al menos una coincidencia.
- Una progresión con menos de dos acordes devuelve un resultado vacío.
- Las coincidencias se devuelven en orden de canción, sección y posición de aparición.

### 8.4. Dijkstra — Camino de menor coste probabilístico

```cpp
struct ResultadoDijkstra {
    bool encontrado;
    std::vector<IdAcorde> camino;
    std::optional<double> costeTotal;
};

ResultadoDijkstra buscarCaminoDijkstra(
    const Grafo& grafo,
    IdAcorde origen,
    IdAcorde destino
);
```

Para cada arista existente `A → B`:

```text
P(B | A) = frecuencia(A, B) / frecuenciaSalienteTotal(A)
coste(A, B) = -log(P(B | A))
```

Dijkstra minimiza la suma de esos costes. El resultado representa el modelo probabilístico de primer orden del grafo agregado; no garantiza que el camino completo aparezca en una canción real.

**Implementación siguiendo los apuntes:** se utilizarán los arrays `D` (distancias provisionales), `P` (padres) y `T` (visitados). Se inicializará `D` a infinito, salvo `D[origen] = 0`; `P` sin padre, salvo `P[origen] = origen`; y `T` a `false`. En cada iteración se seleccionará mediante un recorrido de los vértices el no visitado con menor `D`, se marcará en `T` y se relajarán sus aristas salientes hacia vértices no visitados. Si la menor distancia restante es infinita, se termina porque los demás vértices son inalcanzables. Finalmente se reconstruye el camino siguiendo `P` desde el destino hasta el origen. No se utilizará una cola de prioridad ni un heap en esta primera implementación: seguiremos la versión clásica presentada en las diapositivas 49–51. La complejidad será `O(|V|² + |E|)`, que en el análisis de los apuntes se expresa como `O(|V|²)` para listas de adyacencia.

- El camino incluye origen y destino.
- Si origen y destino existen y son iguales, devuelve camino de un vértice y coste 0.
- Si no hay camino o algún identificador no es válido, devuelve `encontrado = false`, camino vacío y coste `std::nullopt`.
- La selección del vértice con menor distancia se hará recorriendo los identificadores internos en orden ascendente; en igualdad se conserva el primero encontrado. La relajación solo actualiza cuando la nueva distancia es estrictamente menor, como en el pseudocódigo de los apuntes.
- El algoritmo calcula las distancias desde el origen a todos los vértices alcanzables y después reconstruye el camino al destino, siguiendo el enfoque SSSP de los apuntes.

### 8.5. P4 — Comparación de canciones mediante Jaccard

```cpp
struct Transicion {
    IdAcorde origen;
    IdAcorde destino;
};

struct ResultadoComparacionCanciones {
    std::vector<Transicion> comunes;
    std::vector<Transicion> exclusivasPrimera;
    std::vector<Transicion> exclusivasSegunda;
    double jaccard;
};

std::optional<ResultadoComparacionCanciones> compararCanciones(
    const Grafo& grafo,
    IdCancion primera,
    IdCancion segunda
);
```

Para cada canción se construye el conjunto de parejas dirigidas que aparecen consecutivamente dentro de sus secciones. Una transición repetida en la misma canción cuenta una sola vez para esta comparación.

- `comunes`: transiciones presentes en ambas canciones.
- `exclusivasPrimera`: transiciones presentes solo en la primera.
- `exclusivasSegunda`: transiciones presentes solo en la segunda.
- `jaccard = |comunes| / |unión de transiciones|`.
- Si ninguna canción tiene transiciones, ambos conjuntos son vacíos y se define Jaccard como **1.0** (conjuntos idénticos).
- Si solo uno de los conjuntos está vacío, Jaccard es 0.
- Si alguna canción no existe, la función devuelve `std::nullopt`.
- Las listas se devuelven ordenadas por etiqueta del acorde origen y, después, por la etiqueta del acorde destino.

Jaccard compara conjuntos de transiciones dirigidas; no mide por sí solo si dos progresiones completas tienen el mismo orden.

## 9. Ejemplo sintético con resultados esperados

Este ejemplo sirve para desarrollar y probar el cargador, el grafo y los algoritmos sin depender del corpus real.

```tsv
song_id	main_genre	decade	section_index	section_label	chords
101	pop	2000	0	intro_1	C G
101	pop	2000	1	verse_1	Am F
102	rock	1990	0	verse_1	C G
103			0	sin_etiqueta	G Am G F
```

Fichero disponible para pruebas: [tests/fixtures/contrato_minimo.tsv](../tests/fixtures/contrato_minimo.tsv).

### 9.1. Aristas agregadas esperadas

| Transición | Frecuencia | Cobertura |
|---|---:|---:|
| C → G | 2 | 2 |
| Am → F | 1 | 1 |
| G → Am | 1 | 1 |
| Am → G | 1 | 1 |
| G → F | 1 | 1 |

No se cuenta una transición `G → Am` entre `intro_1` y `verse_1` de la canción 101. La única aparición de esa arista procede de la canción 103.

### 9.2. Resultados esperados de las operaciones

- **P1, sucesores de C:** un resultado, G, con frecuencia 2 y cobertura 2.
- **P3, progresión C–G–Am:** 0 apariciones. Aunque el grafo agregado contiene C → G y G → Am, la progresión completa no aparece en ninguna sección de una canción.
- **P3, progresión G–Am:** 1 aparición, canción 103, sección `sin_etiqueta`, posición 0.
- **BFS, de C a F:** camino C → G → F, con 2 transiciones.
- **P4, comparación de canciones 101 y 102:** la primera tiene {C → G, Am → F}; la segunda {C → G}. Común = {C → G}; exclusiva de 101 = {Am → F}; exclusiva de 102 = vacío; Jaccard = 1/2 = 0,5.

## 10. Criterios de implementación y límites

- Núcleo, cargador, consultas y algoritmos se implementan en C++17.
- Python solo prepara el TSV, automatiza ejecuciones o genera representaciones; no sustituye la lógica de grafos.
- Las pruebas principales deben usar grafos y canciones sintéticos con resultados calculables a mano.
- No se requiere interpretar semánticamente los acordes, consultar Spotify, identificar artistas ni recuperar títulos.
- No se implementa todavía un modelo alternativo que fusione fundamentales, calidades o inversiones.
- No se crean aristas entre secciones y no se infieren progresiones reales a partir del grafo agregado.
- La selección y tamaño de la muestra experimental definitiva se documentarán aparte; este contrato no fija un número de canciones.

## 11. Organización de cabeceras

La API se reflejará en las cabeceras públicas de `include/chordgraph/`:

- `grafo.hpp`: tipos `Cancion`, `Seccion`, `Vertice`, `Arista` y clase `Grafo`.
- `cargador.hpp`: función `cargarCancionesTSV`.
- `consultas.hpp`: sucesores, búsqueda de progresiones y comparación de canciones.
- `algoritmos.hpp`: BFS y Dijkstra.

Manuel mantiene la estructura central y el cargador (#1). Noemí implementa las operaciones que tiene asignadas utilizando estas interfaces y pruebas sintéticas. La existencia de este contrato permite desarrollar los módulos en paralelo; no exige revisión cruzada de cada cambio.


## 12. Correspondencia con los algoritmos del Tema 4

La implementación de los algoritmos de grafos debe seguir lo máximo posible los pseudocódigos y estructuras explicados en los apuntes **Tema 4: Grafos**. Las ampliaciones necesarias para las consultas concretas del proyecto se mantendrán pequeñas y explícitas.

### 12.1. Representación del grafo

La estructura será un vector de vértices, cada uno con su lista de aristas salientes. Conceptualmente corresponde al array de listas de adyacencia de los apuntes: la lista del vértice `v` contiene las aristas que salen de `v`. Se mantiene el recorrido de vecinos salientes del grafo dirigido.

### 12.2. BFS

Se seguirá el algoritmo de recorrido en anchura de las diapositivas 22–24: cola FIFO, array de visitados, marcar el vértice al descubrirlo y recorrer sus vecinos salientes. Para el problema del proyecto se añade el array de padres/predecesores, necesario para reconstruir el camino mínimo en número de aristas. No se sustituirá BFS por otro algoritmo.

### 12.3. Dijkstra

Se seguirá la versión clásica de las diapositivas 49–51 con arrays de distancias provisionales `D`, padres `P` y visitados `T`; selección del menor `D` mediante recorrido lineal de los vértices; y relajación de cada vecino saliente no visitado. No se utilizará inicialmente la versión optimizada con cola de prioridad, aunque los apuntes la mencionen como mejora posible.

El coste específico de ChordGraph se obtiene de las frecuencias del corpus mediante `-log(P(B|A))`. Como `P(B|A)` puede valer 1 cuando existe un único sucesor observado, el coste puede ser 0. Los apuntes presentan Dijkstra para pesos positivos; aquí se admite este caso límite de peso cero. No hay pesos negativos y Dijkstra sigue siendo correcto para pesos no negativos. No se sumará una constante artificial al coste porque cambiaría el significado probabilístico del camino.

### 12.4. Operaciones específicas del proyecto

La consulta de sucesores, la búsqueda de progresiones reales y la comparación Jaccard son operaciones diseñadas para ChordGraph, no pseudocódigos de recorrido del Tema 4. Se apoyarán en la representación de listas de adyacencia y en las secuencias originales, sin reemplazar BFS ni Dijkstra.

