#include "chordgraph/algoritmos.hpp"
#include "chordgraph/grafo.hpp"

#include <cassert>
#include <optional>
#include <string>
#include <vector>

using namespace chordgraph;

int main() {
    const std::vector<Cancion> canciones{
        {
            101,
            std::string("pop"),
            2000,
            {
                {"verse_1", {"C", "G", "Am", "F"}}
            }
        },
        {
            102,
            std::string("rock"),
            1990,
            {
                {"verse_1", {"C", "D", "F"}}
            }
        },
        {
            103,
            std::nullopt,
            std::nullopt,
            {
                {"verse_1", {"X", "Y"}}
            }
        }
    };

    const Grafo grafo(canciones);

    const auto idC = grafo.buscarAcorde("C");
    const auto idG = grafo.buscarAcorde("G");
    const auto idD = grafo.buscarAcorde("D");
    const auto idF = grafo.buscarAcorde("F");
    const auto idX = grafo.buscarAcorde("X");
    const auto idY = grafo.buscarAcorde("Y");

    assert(idC.has_value());
    assert(idG.has_value());
    assert(idD.has_value());
    assert(idF.has_value());
    assert(idX.has_value());
    assert(idY.has_value());

    const ResultadoBFS caminoMinimo = buscarCaminoBFS(grafo, *idC, *idF);
    assert(caminoMinimo.encontrado);
    assert(caminoMinimo.numeroTransiciones == 2);
    assert(caminoMinimo.camino.size() == 3);
    assert(caminoMinimo.camino[0] == *idC);
    assert(caminoMinimo.camino[1] == *idD);
    assert(caminoMinimo.camino[2] == *idF);

    const ResultadoBFS mismoVertice = buscarCaminoBFS(grafo, *idC, *idC);
    assert(mismoVertice.encontrado);
    assert(mismoVertice.numeroTransiciones == 0);
    assert(mismoVertice.camino.size() == 1);
    assert(mismoVertice.camino[0] == *idC);

    const ResultadoBFS noAlcanzable = buscarCaminoBFS(grafo, *idC, *idX);
    assert(!noAlcanzable.encontrado);
    assert(noAlcanzable.camino.empty());
    assert(noAlcanzable.numeroTransiciones == 0);

    const ResultadoBFS direccionIncorrecta = buscarCaminoBFS(grafo, *idF, *idC);
    assert(!direccionIncorrecta.encontrado);
    assert(direccionIncorrecta.camino.empty());

    const ResultadoBFS componenteDesconectado = buscarCaminoBFS(grafo, *idY, *idX);
    assert(!componenteDesconectado.encontrado);
    assert(componenteDesconectado.camino.empty());

    const IdAcorde idInvalido = grafo.obtenerVertices().size() + 10;
    const ResultadoBFS origenInvalido = buscarCaminoBFS(grafo, idInvalido, *idC);
    assert(!origenInvalido.encontrado);
    assert(origenInvalido.camino.empty());

    const ResultadoBFS destinoInvalido = buscarCaminoBFS(grafo, *idC, idInvalido);
    assert(!destinoInvalido.encontrado);
    assert(destinoInvalido.camino.empty());

    const Grafo grafoVacio(std::vector<Cancion>{});
    const ResultadoBFS sinVertices = buscarCaminoBFS(grafoVacio, 0, 0);
    assert(!sinVertices.encontrado);
    assert(sinVertices.camino.empty());

    return 0;
}
