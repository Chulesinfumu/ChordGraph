#include "chordgraph/consultas.hpp"
#include "chordgraph/algoritmos.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace chordgraph;

int main() {
    // Mismo criterio de frecuencia y cobertura que el contrato.
    Grafo grafo({
        {101, "pop", 2000, {{"intro", {"C", "G", "C", "G"}},
                             {"verse", {"Am", "F"}}}},
        {102, "rock", 1990, {{"verse", {"C", "G", "F"}}}},
        {103, std::nullopt, std::nullopt, {{"verse", {"G", "Am", "G", "F"}}}},
        {104, std::nullopt, std::nullopt, {{"verse", {"A", "A", "A"}}}},
        {105, std::nullopt, std::nullopt, {{"verse", {"Z"}}}}
    });

    IdAcorde C = *grafo.buscarAcorde("C");
    IdAcorde G = *grafo.buscarAcorde("G");
    IdAcorde Am = *grafo.buscarAcorde("Am");
    IdAcorde F = *grafo.buscarAcorde("F");
    IdAcorde Z = *grafo.buscarAcorde("Z");
    IdAcorde inexistente = grafo.obtenerVertices().size();

    auto sucesores = consultarSucesores(grafo, C);
    assert(sucesores.size() == 1);
    assert(sucesores[0].destino == G);
    assert(sucesores[0].frecuencia == 3 && sucesores[0].cobertura == 2);
    sucesores = consultarSucesores(grafo, G);
    assert(sucesores.size() == 3);
    assert(sucesores[0].destino == F); // frecuencia 2
    assert(sucesores[1].destino == Am); // empate: Am antes que C
    assert(sucesores[2].destino == C);
    assert(consultarSucesores(grafo, Z).empty());
    assert(consultarSucesores(grafo, inexistente).empty());
    std::cout << "Sucesores: OK\n";

    auto prog = buscarProgresion(grafo, {"C", "G"});
    assert(prog.numeroApariciones == 3 && prog.cancionesDistintas == 2);
    assert(prog.coincidencias[0].cancionId == 101);
    assert(prog.coincidencias[0].etiquetaSeccion == "intro");
    assert(prog.coincidencias[0].posicion == 0);
    assert(prog.coincidencias[1].posicion == 2);
    assert(prog.coincidencias[2].cancionId == 102);
    assert(buscarProgresion(grafo, {"G", "Am", "F"}).numeroApariciones == 0);
    assert(buscarProgresion(grafo, {"A", "A"}).numeroApariciones == 2);
    assert(buscarProgresion(grafo, {"A"}).numeroApariciones == 0);
    assert(buscarProgresion(grafo, {}).numeroApariciones == 0);
    std::cout << "Progresiones: OK\n";

    auto camino = buscarCaminoDijkstra(grafo, C, F);
    assert(camino.encontrado);
    assert((camino.camino == std::vector<IdAcorde>{C, G, F}));
    assert(std::abs(*camino.costeTotal - std::log(2.0)) < 1e-10);
    auto cero = buscarCaminoDijkstra(grafo, C, G);
    assert(cero.encontrado && *cero.costeTotal == 0);
    assert(buscarCaminoDijkstra(grafo, C, C).camino.size() == 1);
    assert(!buscarCaminoDijkstra(grafo, C, Z).encontrado);
    assert(!buscarCaminoDijkstra(grafo, inexistente, C).encontrado);

    // Un camino de dos saltos es mas probable que la arista directa.
    Grafo alternativo({
        {1, {}, {}, {{"s", {"X", "Y"}}}},
        {2, {}, {}, {{"s", {"X", "M", "Y"}}}},
        {3, {}, {}, {{"s", {"X", "M", "Y"}}}},
        {4, {}, {}, {{"s", {"X", "M", "Y"}}}}
    });
    IdAcorde x = *alternativo.buscarAcorde("X");
    IdAcorde m = *alternativo.buscarAcorde("M");
    IdAcorde y = *alternativo.buscarAcorde("Y");
    auto mejor = buscarCaminoDijkstra(alternativo, x, y);
    assert((mejor.camino == std::vector<IdAcorde>{x, m, y}));
    assert(std::abs(*mejor.costeTotal + std::log(0.75)) < 1e-10);
    std::cout << "Dijkstra: OK\n";
}
