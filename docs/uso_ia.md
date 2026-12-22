# Registro de uso de herramientas de IA

La memoria de la actividad incluirá una descripción fiel del uso de herramientas de IA, conforme al enunciado y a las indicaciones del profesorado.

## Usos previstos

La IA podrá utilizarse como apoyo especialmente en tareas auxiliares:
- entender la estructura y el formato de los datasets;
- preparar o adaptar conversiones pequeñas de datos;
- identificar campos y metadatos;
- generar borradores de scripts de filtrado o visualización;
- explicar errores y ayudar a interpretar resultados.

El núcleo académico de la práctica —estructura del grafo, representación, consultas, BFS, Dijkstra y demás algoritmos en C++— debe ser comprendido por quien lo implemente. La asistencia de IA no sustituye la comprensión, las decisiones de diseño ni las pruebas.

## Qué registrar

Para cada uso relevante:
- fecha;
- herramienta utilizada;
- tarea para la que se utilizó;
- tipo de ayuda recibida;
- partes del resultado que se conservaron o modificaron;
- comprobaciones realizadas para validar el resultado.

## Plantilla de registro

| Fecha | Herramienta | Tarea | Ayuda recibida | Uso final y verificación |
|---|---|---|---|---|
| 2026-12-21 | ChatGPT | Integración de la aplicación C++ | Borrador de interfaz CLI, prueba de integración y actualización de instrucciones | Se incorporó `src/main.cpp`, que conecta el cargador y las cuatro funcionalidades; se añadió una prueba CLI con el TSV sintético y se actualizó la documentación. La ejecución local de la compilación y de la suite queda pendiente de comprobar en el equipo del proyecto. |
| 2026-12-21 | ChatGPT | Utilidades y verificación de experimentos | Lanzador JSON, resumen del grafo, recuento de metadatos y pruebas de integración | Se añadieron `scripts/ejecutar_consulta.py`, el comando `resumen` y recuentos en `scripts/visualizar_muestra.py`. Los registros guardan SHA-256 del TSV. GitHub Actions ejecutó `make test` con éxito sobre el TSV sintético, incluyendo la prueba del resumen de metadatos; queda validar con la muestra real. |
| 2026-12-21 | ChatGPT | Borrador técnico de la memoria | Redacción inicial de los apartados basados en la documentación y el código del repositorio | Se incorporó `docs/memoria/borrador.md`. Es un borrador de trabajo: los datos reales, los resultados experimentales y las conclusiones están marcados como pendientes y los integrantes deben revisarlo y adaptarlo a las indicaciones del profesor. |

## Criterios

- No atribuir a los integrantes código o decisiones generadas por una herramienta sin indicarlo.
- No presentar una propuesta de IA como una decisión validada sin revisarla.
- Comprobar las conversiones de datos con muestras concretas y recuentos.
- Probar los algoritmos C++ con casos pequeños cuyo resultado se conozca.
- Mantener un registro suficiente para redactar la declaración de uso de IA en la memoria.


## Trabajo y validación de Noemí

Se ha utilizado ChatGPT como apoyo para obtener propuestas
de código de sucesores, progresiones y Dijkstra, preparar
los datos, desarrollar pruebas y revisar la documentación.

Se ha comprobado el funcionamiento mediante pruebas
unitarias, la revisión de registros del corpus original
y la ejecución del programa completo.

También se ha utilizado como apoyo para organizar los
experimentos, realizar las gráficas e interpretar los
resultados obtenidos en el equipo local.
