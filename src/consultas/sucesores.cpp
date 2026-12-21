#include "chordgraph/consultas.hpp"
#include <algorithm>

namespace chordgraph {

std::vector<SucesorFrecuente> consultarSucesores(
    const Grafo& grafo, IdAcorde origen) {

    std::vector<SucesorFrecuente> resultado;
    const Vertice* vertice = grafo.obtenerVertice(origen);

    // Si el acorde no existe, la consulta no tiene resultados.
    if (vertice == nullptr) {
        return resultado;
    }

    // Solo consultamos los adyacentes salientes del acorde.
    for (const Arista& arista : vertice->salientes) {
        resultado.push_back({arista.destino, arista.frecuencia,
                             arista.cobertura});
    }

    // Ordenamos por frecuencia y, si hay empate, por nombre de acorde.
    const std::vector<Vertice>& vertices = grafo.obtenerVertices();
    std::sort(resultado.begin(), resultado.end(),
        [&vertices](const SucesorFrecuente& a, const SucesorFrecuente& b) {
            if (a.frecuencia != b.frecuencia) {
                return a.frecuencia > b.frecuencia;
            }
            return vertices[a.destino].acorde < vertices[b.destino].acorde;
        });

    return resultado;
}

}
