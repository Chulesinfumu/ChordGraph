#include "chordgraph/algoritmos.hpp"

#include <algorithm>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace chordgraph {

ResultadoBFS buscarCaminoBFS(
    const Grafo& grafo,
    IdAcorde origen,
    IdAcorde destino
) {
    const std::size_t numeroVertices = grafo.obtenerVertices().size();

    if (origen >= numeroVertices || destino >= numeroVertices) {
        return {false, {}, 0};
    }

    std::vector<std::optional<IdAcorde>> marca(numeroVertices);
    std::queue<IdAcorde> pendientes;

    marca[origen] = origen;
    pendientes.push(origen);

    bool encontrado = (origen == destino);

    while (!pendientes.empty() && !encontrado) {
        const IdAcorde actual = pendientes.front();
        pendientes.pop();

        const Vertice* vertice = grafo.obtenerVertice(actual);
        if (vertice == nullptr) {
            continue;
        }

        for (const Arista& arista : vertice->salientes) {
            const IdAcorde vecino = arista.destino;

            if (vecino >= numeroVertices || marca[vecino].has_value()) {
                continue;
            }

            marca[vecino] = actual;
            pendientes.push(vecino);

            if (vecino == destino) {
                encontrado = true;
                break;
            }
        }
    }

    if (!encontrado) {
        return {false, {}, 0};
    }

    std::vector<IdAcorde> camino;
    IdAcorde actual = destino;

    while (actual != origen) {
        camino.push_back(actual);

        if (!marca[actual].has_value()) {
            return {false, {}, 0};
        }

        actual = *marca[actual];
    }

    camino.push_back(origen);
    std::reverse(camino.begin(), camino.end());

    const std::size_t numeroTransiciones = camino.size() - 1;
    return {true, std::move(camino), numeroTransiciones};
}

} // namespace chordgraph
