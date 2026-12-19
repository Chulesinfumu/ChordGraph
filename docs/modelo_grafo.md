# Modelo de datos y del grafo

## Secuencias originales

Cada canción se conservará como una secuencia ordenada de acordes normalizados, asociada a un identificador de canción y a los metadatos disponibles (por ejemplo, género, fecha, fuente y licencia). Esta representación es necesaria para comprobar que una progresión aparece de forma consecutiva en una canción real.

No se debe deducir que una secuencia completa existe en una canción solo porque todas sus aristas estén presentes en el grafo agregado: cada transición podría proceder de una canción diferente.

## Grafo agregado

- **Vértices:** acordes normalizados.
- **Aristas:** transición dirigida entre dos acordes consecutivos.
- **Frecuencia** (f(A,B)): número total de apariciones de la transición (A → B) en el corpus.
- **Cobertura:** número de canciones distintas que contienen esa transición.
- **Procedencia:** canción y posición de la aparición, cuando se pueda recuperar de la fuente.

La estructura principal del grafo se implementará en C++ mediante listas de adyacencia. El detalle de almacenamiento interno se concretará durante la implementación.

## Normalización pendiente de acuerdo

Antes de generar el grafo se deberá acordar cómo representar, entre otros aspectos:
- nombres y equivalencias enarmónicas;
- acordes mayores, menores, séptimas y otras calidades presentes;
- inversiones, cifrado, tonalidad y posibles transposiciones;
- símbolos desconocidos, silencios y anotaciones no armónicas.

No se deben colapsar dos acordes que sean musicalmente distintos por comodidad de implementación. Las decisiones se documentarán y se probarán con ejemplos.

## Probabilidad de transición

Para el recorrido probabilístico se utilizará inicialmente:

[
P(B mid A) = \frac{f(A,B)}{\sum_X f(A,X)}
]

El coste de una transición será:

[
c(A,B) = -\log(P(B mid A))
]

Así, Dijkstra podrá buscar el camino de menor suma de costes, equivalente a maximizar el producto de probabilidades locales bajo un modelo de transiciones de primer orden. Es una estimación del modelo construido a partir del corpus; no garantiza que la progresión completa aparezca literalmente en una canción.

## Contrato de intercambio

El formato de los ficheros preparados por Python y consumidos por C++ se decidirá en una tarea conjunta. Como mínimo deberá permitir reconstruir:
- identificador estable de canción;
- secuencia ordenada de acordes;
- metadatos que realmente estén disponibles;
- procedencia y licencia de la fuente.

Se preferirá un formato de texto sencillo, versionado y documentado. Se incluirá una muestra pequeña para las pruebas. No se fijan aquí nombres de campos ni delimitadores antes de revisar los datasets.
