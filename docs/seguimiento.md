# Seguimiento del proyecto

## Gestión mediante GitHub Issues

Cada unidad de trabajo tendrá un issue con:
- objetivo;
- tareas concretas;
- dependencias;
- criterio de aceptación;
- responsable principal.

El estado del trabajo se actualizará en el issue correspondiente. Las decisiones que afecten a ambos módulos (por ejemplo, normalización o formato de intercambio) se documentarán además en `docs/`.

## Ramas y commits

Se recomienda crear una rama por tarea, con un nombre descriptivo, por ejemplo:

```text
feature/grafo-cpp
feature/pipeline-datos
feature/bfs
feature/dijkstra
```

Los commits deben describir el cambio realizado. Evitar acumular cambios no relacionados en un solo commit.

## Pull requests y revisión

Antes de integrar un cambio:
1. comprobar que compila o que los scripts se ejecutan;
2. añadir o actualizar pruebas;
3. describir decisiones y posibles limitaciones;
4. solicitar revisión del otro integrante;
5. resolver los comentarios y actualizar la documentación afectada.

## Integración frecuente

Se integrarán entregas pequeñas y funcionales. No se esperará al final para combinar el pipeline Python con el cargador C++.

## Definición de terminado

Una tarea se considera terminada cuando:
- cumple su criterio de aceptación;
- tiene pruebas adecuadas;
- no rompe el resto del proyecto;
- está documentada en el nivel necesario;
- ha sido revisada por la otra persona cuando afecta a interfaces o al núcleo.
