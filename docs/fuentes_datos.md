# Fuentes de datos: evaluación pendiente

La selección final del corpus se hará tras inspeccionar estructura, cobertura, metadatos, licencia y facilidad de reproducción. No se debe descargar ni redistribuir un corpus completo antes de revisar sus condiciones.

## Candidatas para inspección

- **Chordonomicon:** candidata a corpus amplio de transcripciones armónicas.
- **ChoCo (Chord Corpus):** candidata con anotaciones de acordes y fuentes heterogéneas.
- **Isophonics:** candidata con anotaciones de canciones y metadatos asociados.
- **Chordify CASD:** candidata adicional que requiere revisar con detalle acceso, cobertura y condiciones de uso.

Estas candidatas no están todavía validadas ni seleccionadas. La descripción definitiva se basará en documentación oficial de cada fuente y en una muestra real.

## Trabajo de inspección y preparación

La inspección inicial se repartirá entre ambos para que los dos participen en la evaluación del dataset. La selección final se hará conjuntamente.

- Manuel será responsable de evaluar inicialmente Chordonomicon e Isophonics y de crear herramientas Python para perfilar la calidad del corpus y sus metadatos (issue #13).
- Noemí será responsable de evaluar inicialmente ChoCo y Chordify CASD y de desarrollar el pipeline Python que extrae, limpia, normaliza y exporta las secuencias (issue #4).
- Ambos compararán los resultados y validarán el corpus elegido, las reglas de normalización y el formato de intercambio (issue #3).

La distribución de fuentes es una división inicial para avanzar en paralelo, no una selección anticipada del dataset definitivo.

## Ficha que debe completarse para cada fuente

| Campo | Qué registrar |
|---|---|
| Nombre y URL oficial | Identificar claramente el recurso |
| Versión y fecha | Versión exacta descargada o consultada |
| Licencia y restricciones | Uso académico, redistribución, atribución |
| Tamaño | Canciones, anotaciones y formato |
| Representación | Cómo aparecen acordes, tiempos y secuencias |
| Metadatos | Género, año, artista u otros campos disponibles |
| Calidad | Valores ausentes, inconsistencias y duplicados |
| Transformación | Filtros y normalización aplicados |
| Reproducción | Instrucciones y muestra pequeña permitida |

## Política de datos del repositorio

No se incluirán datos protegidos o de gran tamaño sin autorización. El repositorio podrá contener scripts de descarga/procesamiento, referencias a las fuentes y muestras pequeñas cuando su licencia lo permita. Los ficheros locales de corpus y resultados generados están excluidos por `.gitignore`.
