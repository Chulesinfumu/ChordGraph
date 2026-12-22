# Uso de herramientas de inteligencia artificial

Durante el desarrollo de ChordGraph se ha utilizado ChatGPT como herramienta de apoyo, tal y como permite el enunciado de la actividad. La asistencia se ha empleado para resolver dudas, proponer y revisar código, preparar pruebas, depurar errores y organizar la documentación.

## Uso por parte de Manuel

ChatGPT se utilizó como apoyo para crear la estructura inicial del repositorio y desarrollar propuestas de código para la estructura del grafo, el cargador TSV, BFS y la comparación de canciones mediante Jaccard. También se utilizó para integrar las funcionalidades en el ejecutable principal, preparar pruebas unitarias y de integración, y detectar y corregir errores.

Además, ayudó a preparar el lanzador de consultas en JSON, el resumen del grafo, el recuento de metadatos y borradores de documentación. Las explicaciones de los algoritmos se contrastaron con el material docente del Tema 4 y con la implementación C++.

## Uso por parte de Noemí

ChatGPT se utilizó como apoyo para resolver dudas de programación y Git y para obtener propuestas de código para la consulta de sucesores, la búsqueda de progresiones y Dijkstra. También se empleó para preparar y revisar los scripts auxiliares de conversión y visualización, plantear casos de prueba y ayudar a interpretar los resultados experimentales.

La muestra, las conversiones y las consultas se ejecutaron en el equipo local. La conversión se comprobó con registros del CSV original y se repitió la generación para verificar su reproducibilidad.

## Comprobación y responsabilidad de los integrantes

Las propuestas de código se revisaron teniendo en cuenta el contrato de datos, la implementación y los apuntes de la asignatura. Los algoritmos se probaron con ejemplos sintéticos cuyos resultados podían calcularse de antemano. La suite completa se ejecutó mediante `make test`, tanto en el equipo de trabajo como en GitHub Actions.

Los resultados numéricos de los experimentos proceden de las ejecuciones del programa sobre la muestra seleccionada, no de respuestas generadas por la IA. Los integrantes son responsables de revisar, comprender y poder explicar el código y las decisiones incorporadas al proyecto.
