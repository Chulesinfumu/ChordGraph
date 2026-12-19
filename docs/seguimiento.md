# Seguimiento del proyecto

## Gestión mediante GitHub Issues

Cada issue identifica una tarea, su responsable, dependencias técnicas y criterios de aceptación. El responsable desarrolla y prueba el módulo de principio a fin.

## Trabajo independiente

- Cada integrante trabaja en sus issues y ramas sin esperar a que la otra persona revise o apruebe sus cambios.
- Los componentes que interactúan se coordinan mediante interfaces y formatos acordados, no mediante dependencia de revisiones cruzadas.
- Cada autor añade pruebas y documentación de su módulo.
- Las tareas compartidas se reservan para decisiones que necesariamente afectan a ambos: contrato de datos, integración y experimentos.

## Ramas y commits

Se recomienda crear una rama por tarea, con un nombre descriptivo, por ejemplo:

```text
feature/grafo-cpp
feature/bfs
feature/dijkstra
feature/dataset-sample
```

Los commits deben describir el cambio realizado. Evitar acumular cambios no relacionados en un solo commit.

## Integración

La integración comprobará que las interfaces acordadas son compatibles, que el proyecto compila y que se ejecutan los casos de prueba. No se establece una revisión cruzada obligatoria como requisito para cerrar cada tarea.

## Definición de terminado

Una tarea se considera terminada cuando:
- cumple su criterio de aceptación;
- tiene pruebas adecuadas para su alcance;
- no rompe la interfaz pública acordada;
- está documentada en el nivel necesario;
- puede utilizarse siguiendo las instrucciones del repositorio.

## Uso de IA y datos

La IA podrá ayudar a preparar o convertir el dataset y a elaborar scripts auxiliares. Se comprobarán los datos resultantes y se registrará la ayuda utilizada. La implementación y comprensión de los algoritmos C++ sigue siendo el objetivo académico principal.
