#include "chordgraph/algoritmos.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace chordgraph {

namespace {

// Transformamos la probabilidad observada en un coste no negativo.
double costeArista(const Arista& arista, std::size_t total) {
    double probabilidad = static_cast<double>(arista.frecuencia) / total;
    return -std::log(probabilidad);
}

}

ResultadoDijkstra buscarCaminoDijkstra(
    const Grafo& grafo, IdAcorde origen, IdAcorde destino) {

    ResultadoDijkstra resultado{false, {}, std::nullopt};
    const std::vector<Vertice>& vertices = grafo.obtenerVertices();
    const std::size_t n = vertices.size();

    if (origen >= n || destino >= n) {
        return resultado;
    }

    if (origen == destino) {
        return {true, {origen}, 0.0};
    }

    const double infinito = std::numeric_limits<double>::infinity();

    // D: distancias provisionales; P: padres; S: escogidos.
    std::vector<double> D(n, infinito);
    std::vector<std::optional<IdAcorde>> P(n, std::nullopt);
    std::vector<bool> S(n, false);

    // Inicializacion segun los apuntes: origen escogido y costes directos.
    D[origen] = 0.0;
    P[origen] = origen;
    S[origen] = true;

    std::size_t total = grafo.frecuenciaSalienteTotal(origen);
    for (const Arista& arista : vertices[origen].salientes) {
        if (arista.destino != origen) {
            D[arista.destino] = costeArista(arista, total);
            P[arista.destino] = origen;
        }
    }

    // Repetimos como maximo n-1 veces.
    for (std::size_t paso = 1; paso < n; ++paso) {
        IdAcorde v = n;
        double minimo = infinito;

        // Seleccion lineal del vertice no escogido con menor distancia.
        // Si hay empate, conservamos el primer identificador encontrado.
        for (IdAcorde i = 0; i < n; ++i) {
            if (!S[i] && D[i] < minimo) {
                minimo = D[i];
                v = i;
            }
        }

        // Si no encontramos ninguno, los restantes son inalcanzables.
        if (v == n) {
            break;
        }

        S[v] = true;
        total = grafo.frecuenciaSalienteTotal(v);

        // Relajamos las aristas que salen de v.
        for (const Arista& arista : vertices[v].salientes) {
            IdAcorde w = arista.destino;
            if (!S[w]) {
                double nuevaDistancia = D[v] + costeArista(arista, total);
                if (nuevaDistancia < D[w]) {
                    D[w] = nuevaDistancia;
                    P[w] = v;
                }
            }
        }
    }

    if (!S[destino]) {
        return resultado;
    }

    // Recuperamos el camino desde el destino siguiendo los padres.
    IdAcorde v = destino;
    while (v != origen) {
        resultado.camino.push_back(v);
        v = *P[v];
    }
    resultado.camino.push_back(origen);
    std::reverse(resultado.camino.begin(), resultado.camino.end());

    resultado.encontrado = true;
    resultado.costeTotal = D[destino];
    return resultado;
}

}
