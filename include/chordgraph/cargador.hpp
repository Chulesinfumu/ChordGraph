#pragma once

#include "grafo.hpp"

#include <string>
#include <vector>

namespace chordgraph {

// Lee el TSV definido en docs/contrato_datos.md.
// Ante un error devuelve false, informa en error y no modifica canciones.
bool cargarCancionesTSV(
    const std::string& ruta,
    std::vector<Cancion>& canciones,
    std::string& error
);

} // namespace chordgraph
