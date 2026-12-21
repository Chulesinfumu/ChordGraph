#pragma once

#include "grafo.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace chordgraph {

// BFS (BPA): cola FIFO y array marca que codifica visitado y padre,
// siguiendo el bosque de expansión de la diapositiva 37 del Tema 4.
// Minimiza el número de transiciones, no su frecuencia ni su probabilidad.
struct ResultadoBFS {
    bool encontrado;
    std::vector<IdAcorde> camino;
    std::size_t numeroTransiciones;
};

ResultadoBFS buscarCaminoBFS( //Búsqueda primero en anchura, camino más corto etre dos acordes
    const Grafo& grafo,
    IdAcorde origen,
    IdAcorde destino
);

// Dijkstra clásico del Tema 4: arrays D, P y S; inicialización con costes
// directos desde el origen, selección lineal y relajación de aristas salientes.
// No se usa cola de prioridad en esta versión.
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

} // namespace chordgraph
