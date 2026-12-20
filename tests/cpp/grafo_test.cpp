#include "chordgraph/grafo.hpp"

#include <cassert>
#include <stdexcept>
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
                {"verse_1", {"C", "G", "C"}},
                {"chorus_1", {"C", "G"}},
                {"bridge_1", {"F", "Am"}}
            }
        },
        {
            102,
            std::string("rock"),
            1990,
            {
                {"verse_1", {"C", "G"}}
            }
        },
        {
            103,
            std::nullopt,
            std::nullopt,
            {
                {"verse_1", {"E", "F"}},
                {"outro_1", {"C"}}
            }
        },
        {
            104,
            std::nullopt,
            std::nullopt,
            {
                {"verse_1", {"A", "G", "A", "C"}}
            }
        }
    };

    const Grafo grafo(canciones);

    assert(grafo.obtenerCanciones().size() == 4);
    assert(grafo.obtenerVertices().size() == 6);

    const auto idA = grafo.buscarAcorde("A");
    const auto idC = grafo.buscarAcorde("C");
    const auto idG = grafo.buscarAcorde("G");
    const auto idF = grafo.buscarAcorde("F");
    const auto idAm = grafo.buscarAcorde("Am");
    const auto idE = grafo.buscarAcorde("E");

    assert(idA.has_value());
    assert(idC.has_value());
    assert(idG.has_value());
    assert(idF.has_value());
    assert(idAm.has_value());
    assert(idE.has_value());
    assert(!grafo.buscarAcorde("D").has_value());

    const Arista* cAG = grafo.obtenerArista(*idC, *idG);
    assert(cAG != nullptr);
    assert(cAG->frecuencia == 3);
    assert(cAG->cobertura == 2);

    const Arista* gAC = grafo.obtenerArista(*idG, *idC);
    assert(gAC != nullptr);
    assert(gAC->frecuencia == 1);
    assert(gAC->cobertura == 1);

    const Arista* fAAm = grafo.obtenerArista(*idF, *idAm);
    assert(fAAm != nullptr);
    assert(fAAm->frecuencia == 1);
    assert(fAAm->cobertura == 1);

    const Arista* eAF = grafo.obtenerArista(*idE, *idF);
    assert(eAF != nullptr);
    assert(eAF->frecuencia == 1);
    assert(eAF->cobertura == 1);

    assert(grafo.obtenerArista(*idC, *idC) == nullptr);
    assert(grafo.obtenerArista(*idF, *idC) == nullptr);
    assert(grafo.obtenerArista(*idF, *idE) == nullptr);
    assert(grafo.obtenerArista(999, *idC) == nullptr);

    assert(grafo.frecuenciaSalienteTotal(*idC) == 3);
    assert(grafo.frecuenciaSalienteTotal(*idAm) == 0);
    assert(grafo.frecuenciaSalienteTotal(999) == 0);

    const Vertice* verticeC = grafo.obtenerVertice(*idC);
    assert(verticeC != nullptr);
    assert(verticeC->acorde == "C");
    assert(grafo.obtenerVertice(999) == nullptr);

    const Vertice* verticeA = grafo.obtenerVertice(*idA);
    assert(verticeA != nullptr);
    assert(verticeA->salientes.size() == 2);
    assert(grafo.obtenerVertice(verticeA->salientes[0].destino)->acorde == "C");
    assert(grafo.obtenerVertice(verticeA->salientes[1].destino)->acorde == "G");

    const Cancion* cancion101 = grafo.obtenerCancion(101);
    assert(cancion101 != nullptr);
    assert(cancion101->generoPrincipal.has_value());
    assert(*cancion101->generoPrincipal == "pop");
    assert(grafo.obtenerCancion(999) == nullptr);

    const Grafo grafoVacio(std::vector<Cancion>{});
    assert(grafoVacio.obtenerVertices().empty());
    assert(grafoVacio.obtenerCanciones().empty());

    bool detectoIdDuplicado = false;
    try {
        const std::vector<Cancion> duplicadas{
            {7, std::nullopt, std::nullopt, {{"verse_1", {"C", "G"}}}},
            {7, std::nullopt, std::nullopt, {{"verse_1", {"G", "C"}}}}
        };
        const Grafo grafoInvalido(duplicadas);
        (void)grafoInvalido;
    } catch (const std::invalid_argument&) {
        detectoIdDuplicado = true;
    }
    assert(detectoIdDuplicado);

    bool detectoAcordeVacio = false;
    try {
        const std::vector<Cancion> invalidas{
            {8, std::nullopt, std::nullopt, {{"verse_1", {"C", ""}}}}
        };
        const Grafo grafoInvalido(invalidas);
        (void)grafoInvalido;
    } catch (const std::invalid_argument&) {
        detectoAcordeVacio = true;
    }
    assert(detectoAcordeVacio);

    return 0;
}
