# Interfaces públicas C++

Las cabeceras públicas de ChordGraph se rigen por [el contrato de datos y API](../../docs/contrato_datos.md).

- `grafo.hpp`: tipos de canción, sección, vértice, arista y clase `Grafo`.
- `cargador.hpp`: lectura del TSV.
- `consultas.hpp`: sucesores, búsqueda de progresiones y comparación Jaccard.
- `algoritmos.hpp`: BFS y Dijkstra.

Las cabeceras fijan firmas y tipos compartidos. Las implementaciones se incorporan en los módulos correspondientes; no se deben cambiar las firmas de forma unilateral.
