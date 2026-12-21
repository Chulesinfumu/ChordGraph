#include "chordgraph/consultas.hpp"
#include "chordgraph/grafo.hpp"

#include <cassert>
#include <cmath>
#include <optional>
#include <string>
#include <vector>

using namespace chordgraph;

int main() {
    const std::vector<Cancion> canciones{
        {101, std::nullopt, std::nullopt, {{"verse", {"C", "G", "C", "G"}}}},
        {102, std::nullopt, std::nullopt, {{"verse", {"C", "G", "D"}}}},
        {103, std::nullopt, std::nullopt, {{"verse", {"G", "C"}}}},
        {104, std::nullopt, std::nullopt, {{"verse", {"C", "G"}}}},
        {105, std::nullopt, std::nullopt, {{"verse", {"G", "C"}}}},
        {106, std::nullopt, std::nullopt, {{"verse", {"A"}}}},
        {107, std::nullopt, std::nullopt, {{"intro", {"A"}}, {"verse", {"B"}}}},
        {108, std::nullopt, std::nullopt, {{"verse", {"Z", "A", "B"}}}},
        {109, std::nullopt, std::nullopt, {{"verse", {"A", "Z", "B"}}}},
        {110, std::nullopt, std::nullopt, {{"verse", {"C", "G", "C", "G"}}}}
    };

    const Grafo grafo(canciones);

    const auto parcial = compararCanciones(grafo, 101, 102);
    assert(parcial.has_value());
    assert(parcial->comunes.size() == 1);
    assert(parcial->exclusivasPrimera.size() == 1);
    assert(parcial->exclusivasSegunda.size() == 1);
    assert(std::abs(parcial->jaccard - (1.0 / 3.0)) < 1e-12);

    const auto transicionComun = grafo.buscarAcorde("C");
    const auto transicionDestino = grafo.buscarAcorde("G");
    assert(transicionComun.has_value());
    assert(transicionDestino.has_value());
    assert(parcial->comunes[0].origen == *transicionComun);
    assert(parcial->comunes[0].destino == *transicionDestino);

    const auto identidad = compararCanciones(grafo, 101, 110);
    assert(identidad.has_value());
    assert(identidad->jaccard == 1.0);
    assert(identidad->comunes.size() == 2);
    assert(identidad->exclusivasPrimera.empty());
    assert(identidad->exclusivasSegunda.empty());

    const auto mismaCancion = compararCanciones(grafo, 101, 101);
    assert(mismaCancion.has_value());
    assert(mismaCancion->jaccard == 1.0);
    assert(mismaCancion->comunes.size() == 2);
    assert(mismaCancion->exclusivasPrimera.empty());
    assert(mismaCancion->exclusivasSegunda.empty());

    const auto mismaMusica = compararCanciones(grafo, 101, 102);
    assert(mismaMusica.has_value());

    const auto inversas = compararCanciones(grafo, 104, 105);
    assert(inversas.has_value());
    assert(inversas->comunes.empty());
    assert(inversas->exclusivasPrimera.size() == 1);
    assert(inversas->exclusivasSegunda.size() == 1);
    assert(inversas->jaccard == 0.0);

    const auto ambasVacias = compararCanciones(grafo, 106, 107);
    assert(ambasVacias.has_value());
    assert(ambasVacias->comunes.empty());
    assert(ambasVacias->exclusivasPrimera.empty());
    assert(ambasVacias->exclusivasSegunda.empty());
    assert(ambasVacias->jaccard == 1.0);

    const auto soloUnaVacia = compararCanciones(grafo, 106, 108);
    assert(soloUnaVacia.has_value());
    assert(soloUnaVacia->comunes.empty());
    assert(soloUnaVacia->exclusivasPrimera.empty());
    assert(soloUnaVacia->exclusivasSegunda.size() == 2);
    assert(soloUnaVacia->jaccard == 0.0);

    const auto noExistenCancion = compararCanciones(grafo, 999, 101);
    assert(!noExistenCancion.has_value());

    const auto separadasPorSeccion = compararCanciones(grafo, 107, 106);
    assert(separadasPorSeccion.has_value());
    assert(separadasPorSeccion->jaccard == 1.0);
    assert(separadasPorSeccion->comunes.empty());

    const auto ordenadas = compararCanciones(grafo, 108, 109);
    assert(ordenadas.has_value());
    assert(ordenadas->exclusivasPrimera.size() == 2);
    const auto idA = grafo.buscarAcorde("A");
    const auto idZ = grafo.buscarAcorde("Z");
    const auto idB = grafo.buscarAcorde("B");
    assert(idA.has_value() && idZ.has_value() && idB.has_value());
    assert(ordenadas->exclusivasPrimera[0].origen == *idA);
    assert(ordenadas->exclusivasPrimera[0].destino == *idB);
    assert(ordenadas->exclusivasPrimera[1].origen == *idZ);
    assert(ordenadas->exclusivasPrimera[1].destino == *idA);

    return 0;
}
