#pragma once

#include "grafo.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace chordgraph {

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
