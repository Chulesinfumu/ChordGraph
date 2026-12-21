#include "chordgraph/consultas.hpp"

namespace chordgraph {

ResultadoBusquedaProgresion buscarProgresion(
    const Grafo& grafo, const std::vector<std::string>& progresion) {

    ResultadoBusquedaProgresion resultado{{}, 0, 0};

    // El contrato exige al menos dos acordes.
    if (progresion.size() < 2) {
        return resultado;
    }

    for (const Cancion& cancion : grafo.obtenerCanciones()) {
        bool encontradaEnCancion = false;

        // Buscamos dentro de cada seccion, nunca entre dos secciones.
        for (const Seccion& seccion : cancion.secciones) {
            const std::vector<std::string>& acordes = seccion.acordes;
            if (acordes.size() < progresion.size()) {
                continue;
            }

            // Probamos todas las posiciones, incluso si hay solapamientos.
            for (std::size_t i = 0;
                 i <= acordes.size() - progresion.size(); ++i) {
                bool coincide = true;

                for (std::size_t j = 0; j < progresion.size(); ++j) {
                    if (acordes[i + j] != progresion[j]) {
                        coincide = false;
                        break;
                    }
                }

                if (coincide) {
                    resultado.coincidencias.push_back(
                        {cancion.id, seccion.etiqueta, i});
                    ++resultado.numeroApariciones;
                    encontradaEnCancion = true;
                }
            }
        }

        // Una cancion cuenta una sola vez, aunque tenga varias apariciones.
        if (encontradaEnCancion) {
            ++resultado.cancionesDistintas;
        }
    }

    return resultado;
}

}
