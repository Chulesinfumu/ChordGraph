# Primeros pasos

## Requisitos

- Git.
- Compilador C++ compatible con C++17 (por ejemplo, GCC).
- GNU Make.
- Python 3 para los scripts auxiliares.
- Dependencias Python que se indiquen en el futuro fichero de requisitos.

## Obtener el proyecto

```bash
git clone https://github.com/Chulesinfumu/ChordGraph.git
cd ChordGraph
```

## Estado actual

El repositorio está en fase de diseño y organización. Todavía no contiene una aplicación C++ ni un pipeline de datos funcional. El Makefile y los comandos de ejecución se completarán conforme se incorporen los módulos.

Cuando estén implementados, el flujo previsto será:

1. Obtener el corpus siguiendo las instrucciones y licencias indicadas en `docs/fuentes_datos.md`.
2. Ejecutar el preprocesamiento Python con los parámetros documentados.
3. Compilar la aplicación C++ con GNU Make.
4. Ejecutar las consultas/algoritmos sobre los datos procesados.
5. Ejecutar las pruebas automáticas.
6. Generar tablas y figuras con los scripts Python.

## Reproducir un experimento

Cada experimento deberá indicar el comando exacto, la fuente y versión del corpus, los filtros, el formato de entrada, los parámetros y la carpeta de salida. Se mantendrá una muestra pequeña permitida para comprobar el funcionamiento sin descargar el corpus completo.

No se deben dar por válidos resultados de una ejecución si no se puede reconstruir qué datos y parámetros los produjeron.
