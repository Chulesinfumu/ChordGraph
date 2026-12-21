#pragma once

#include "grafo.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace chordgraph {

struct SucesorFrecuente {
    IdAcorde destino;
    std::size_t frecuencia;
    std::size_t cobertura;
};

std::vector<SucesorFrecuente> consultarSucesores(
    const Grafo& grafo,
    IdAcorde origen
);

struct CoincidenciaProgresion {
    IdCancion cancionId;
    std::string etiquetaSeccion;
    std::size_t posicion;
};

struct ResultadoBusquedaProgresion {
    std::vector<CoincidenciaProgresion> coincidencias;
    std::size_t numeroApariciones;
    std::size_t cancionesDistintas;
};

ResultadoBusquedaProgresion buscarProgresion(
    const Grafo& grafo,
    const std::vector<std::string>& progresion
);

struct Transicion {
    IdAcorde origen;
    IdAcorde destino;
};

struct ResultadoComparacionCanciones {
    std::vector<Transicion> comunes;
    std::vector<Transicion> exclusivasPrimera;
    std::vector<Transicion> exclusivasSegunda;
    double jaccard;
};

// Compara conjuntos de transiciones dirigidas distintas, sin unir secciones.
// Las repeticiones dentro de una canción cuentan una sola vez.
// Jaccard vale 1.0 si ambas canciones no tienen transiciones.
// La medida no conserva el orden de progresiones completas.
std::optional<ResultadoComparacionCanciones> compararCanciones(
    const Grafo& grafo,
    IdCancion primera,
    IdCancion segunda
);

} // namespace chordgraph
