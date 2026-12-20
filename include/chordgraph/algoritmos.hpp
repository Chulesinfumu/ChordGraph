#pragma once

#include "grafo.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace chordgraph {

// BFS: cola FIFO + visitados, siguiendo el recorrido en anchura del Tema 4.
// Se mantiene el padre de cada vértice descubierto para reconstruir el camino.
struct ResultadoBFS {
    bool encontrado;
    std::vector<IdAcorde> camino;
    std::size_t numeroTransiciones;
};

ResultadoBFS buscarCaminoBFS(
    const Grafo& grafo,
    IdAcorde origen,
    IdAcorde destino
);

// Dijkstra clásico del Tema 4: arrays de distancias, padres y visitados;
// selección lineal del mínimo no visitado y relajación de aristas salientes.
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
