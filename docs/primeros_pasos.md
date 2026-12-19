# Primeros pasos

## Requisitos

- Git.
- Compilador C++ compatible con C++17 (por ejemplo, GCC).
- GNU Make.
- Python 3 solo para los scripts auxiliares que se mantengan finalmente.

## Obtener el proyecto

```bash
git clone https://github.com/Chulesinfumu/ChordGraph.git
cd ChordGraph
```

## Estado actual

El repositorio está en fase de diseño y organización. Todavía no contiene una aplicación C++ ni un conjunto de datos preparado.

## Flujo previsto

1. Elegir un corpus manejable y comprobar sus condiciones de uso.
2. Preparar una muestra pequeña de secuencias y metadatos con las herramientas necesarias; se podrá utilizar IA para ayudar a interpretar el formato y generar transformaciones.
3. Comprobar manualmente varias canciones y sus secuencias normalizadas.
4. Compilar la aplicación C++ con GNU Make.
5. Ejecutar consultas y algoritmos sobre el grafo y las secuencias.
6. Ejecutar las pruebas C++.
7. Generar tablas o figuras auxiliares solo cuando aporten valor a los experimentos.

No se pretende desarrollar un pipeline Python genérico ni una plataforma de datos. Los scripts que se conserven serán pequeños, estarán documentados y permitirán repetir las transformaciones necesarias.

## Reproducir un experimento

Cada experimento deberá indicar la fuente y versión del corpus, las transformaciones aplicadas, los parámetros, la versión del código y los comandos utilizados. Se mantendrá una muestra pequeña permitida para comprobar el funcionamiento sin descargar el corpus completo.
