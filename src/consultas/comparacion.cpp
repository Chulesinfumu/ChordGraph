#include "chordgraph/consultas.hpp"

#include <algorithm>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace chordgraph {
namespace {

using ParAcordes = std::pair<IdAcorde, IdAcorde>;

std::set<ParAcordes> obtenerTransiciones(
    const Cancion& cancion,
    const Grafo& grafo
) {
    std::set<ParAcordes> transiciones;

    for (const Seccion& seccion : cancion.secciones) {
        const std::vector<std::string>& acordes = seccion.acordes;

        for (std::size_t i = 1; i < acordes.size(); ++i) {
            const auto origen = grafo.buscarAcorde(acordes[i - 1]);
            const auto destino = grafo.buscarAcorde(acordes[i]);

            if (origen.has_value() && destino.has_value()) {
                transiciones.emplace(*origen, *destino);
            }
        }
    }

    return transiciones;
}

void ordenarTransiciones(
    std::vector<Transicion>& transiciones,
    const std::vector<Vertice>& vertices
) {
    std::sort(
        transiciones.begin(),
        transiciones.end(),
        [&vertices](const Transicion& primera, const Transicion& segunda) {
            const std::string& origenPrimera = vertices[primera.origen].acorde;
            const std::string& origenSegunda = vertices[segunda.origen].acorde;

            if (origenPrimera != origenSegunda) {
                return origenPrimera < origenSegunda;
            }

            return vertices[primera.destino].acorde
                 < vertices[segunda.destino].acorde;
        }
    );
}

} // namespace

std::optional<ResultadoComparacionCanciones> compararCanciones(
    const Grafo& grafo,
    IdCancion primera,
    IdCancion segunda
) {
    const Cancion* cancionPrimera = grafo.obtenerCancion(primera);
    const Cancion* cancionSegunda = grafo.obtenerCancion(segunda);

    if (cancionPrimera == nullptr || cancionSegunda == nullptr) {
        return std::nullopt;
    }

    const std::set<ParAcordes> transicionesPrimera =
        obtenerTransiciones(*cancionPrimera, grafo);
    const std::set<ParAcordes> transicionesSegunda =
        obtenerTransiciones(*cancionSegunda, grafo);

    ResultadoComparacionCanciones resultado{{}, {}, {}, 0.0};

    for (const ParAcordes& transicion : transicionesPrimera) {
        if (transicionesSegunda.find(transicion) != transicionesSegunda.end()) {
            resultado.comunes.push_back({transicion.first, transicion.second});
        } else {
            resultado.exclusivasPrimera.push_back(
                {transicion.first, transicion.second}
            );
        }
    }

    for (const ParAcordes& transicion : transicionesSegunda) {
        if (transicionesPrimera.find(transicion) == transicionesPrimera.end()) {
            resultado.exclusivasSegunda.push_back(
                {transicion.first, transicion.second}
            );
        }
    }

    const std::size_t tamanoUnion =
        resultado.comunes.size()
        + resultado.exclusivasPrimera.size()
        + resultado.exclusivasSegunda.size();

    if (tamanoUnion == 0) {
        resultado.jaccard = 1.0;
    } else {
        resultado.jaccard =
            static_cast<double>(resultado.comunes.size())
            / static_cast<double>(tamanoUnion);
    }

    const std::vector<Vertice>& vertices = grafo.obtenerVertices();
    ordenarTransiciones(resultado.comunes, vertices);
    ordenarTransiciones(resultado.exclusivasPrimera, vertices);
    ordenarTransiciones(resultado.exclusivasSegunda, vertices);

    return resultado;
}

} // namespace chordgraph
