#include "chordgraph/cargador.hpp"

#include <charconv>
#include <cctype>
#include <fstream>
#include <limits>
#include <string_view>
#include <system_error>
#include <unordered_set>
#include <utility>

namespace chordgraph {
namespace {

constexpr std::string_view CABECERA_ESPERADA =
    "song_id\tmain_genre\tdecade\tsection_index\tsection_label\tchords";

std::vector<std::string_view> separarCampos(const std::string& linea) {
    std::vector<std::string_view> campos;
    std::size_t inicio = 0;

    while (true) {
        const std::size_t separador = linea.find('\t', inicio);
        if (separador == std::string::npos) {
            campos.emplace_back(linea.data() + inicio, linea.size() - inicio);
            break;
        }

        campos.emplace_back(linea.data() + inicio, separador - inicio);
        inicio = separador + 1;
    }

    return campos;
}

template <typename Entero>
bool convertirEntero(std::string_view texto, Entero& valor) {
    if (texto.empty()) {
        return false;
    }

    const char* inicio = texto.data();
    const char* final = texto.data() + texto.size();
    const auto resultado = std::from_chars(inicio, final, valor);

    return resultado.ec == std::errc{} && resultado.ptr == final;
}

std::vector<std::string> separarAcordes(std::string_view texto) {
    std::vector<std::string> acordes;
    std::size_t posicion = 0;

    while (posicion < texto.size()) {
        while (posicion < texto.size()
               && std::isspace(static_cast<unsigned char>(texto[posicion])) != 0) {
            ++posicion;
        }

        const std::size_t inicio = posicion;
        while (posicion < texto.size()
               && std::isspace(static_cast<unsigned char>(texto[posicion])) == 0) {
            ++posicion;
        }

        if (inicio < posicion) {
            acordes.emplace_back(texto.substr(inicio, posicion - inicio));
        }
    }

    return acordes;
}

void establecerError(
    std::string& error,
    std::size_t numeroLinea,
    const std::string& mensaje
) {
    error = "Línea " + std::to_string(numeroLinea) + ": " + mensaje;
}

} // namespace

bool cargarCancionesTSV(
    const std::string& ruta,
    std::vector<Cancion>& canciones,
    std::string& error
) {
    error.clear();

    std::ifstream fichero(ruta);
    if (!fichero.is_open()) {
        error = "No se pudo abrir el fichero: " + ruta;
        return false;
    }

    std::string linea;
    if (!std::getline(fichero, linea)) {
        error = "El fichero está vacío; falta la cabecera.";
        return false;
    }

    if (!linea.empty() && linea.back() == '\r') {
        linea.pop_back();
    }

    if (linea != CABECERA_ESPERADA) {
        establecerError(error, 1, "la cabecera no coincide con el formato TSV esperado");
        return false;
    }

    std::vector<Cancion> cancionesLeidas;
    std::unordered_set<IdCancion> cancionesFinalizadas;
    Cancion cancionActual{};
    bool hayCancionActual = false;
    std::size_t siguienteIndiceSeccion = 0;
    std::size_t numeroLinea = 1;

    const auto finalizarCancion = [&]() {
        if (hayCancionActual) {
            cancionesFinalizadas.insert(cancionActual.id);
            cancionesLeidas.push_back(std::move(cancionActual));
            hayCancionActual = false;
        }
    };

    while (std::getline(fichero, linea)) {
        ++numeroLinea;

        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }

        if (linea.find('\r') != std::string::npos) {
            establecerError(error, numeroLinea, "se encontró un retorno de carro dentro de una fila");
            return false;
        }

        const std::vector<std::string_view> campos = separarCampos(linea);
        if (campos.size() != 6) {
            establecerError(error, numeroLinea, "la fila debe contener exactamente seis columnas");
            return false;
        }

        IdCancion idCancion = 0;
        if (!convertirEntero(campos[0], idCancion)) {
            establecerError(error, numeroLinea, "el identificador de canción no es un entero de 64 bits válido");
            return false;
        }

        std::optional<std::string> genero;
        if (!campos[1].empty()) {
            genero = std::string(campos[1]);
        }

        std::optional<int> decada;
        if (!campos[2].empty()) {
            int valorDecada = 0;
            if (!convertirEntero(campos[2], valorDecada)) {
                establecerError(error, numeroLinea, "la década no es un entero válido");
                return false;
            }
            decada = valorDecada;
        }

        std::size_t indiceSeccion = 0;
        if (!convertirEntero(campos[3], indiceSeccion)) {
            establecerError(error, numeroLinea, "el índice de sección debe ser un entero no negativo");
            return false;
        }

        if (campos[4].empty()) {
            establecerError(error, numeroLinea, "la etiqueta de sección no puede estar vacía");
            return false;
        }
        if (campos[4].find('<') != std::string_view::npos
            || campos[4].find('>') != std::string_view::npos) {
            establecerError(error, numeroLinea, "la etiqueta de sección no debe incluir los signos < o >");
            return false;
        }

        if (!hayCancionActual || idCancion != cancionActual.id) {
            finalizarCancion();

            if (cancionesFinalizadas.find(idCancion) != cancionesFinalizadas.end()) {
                establecerError(error, numeroLinea, "las filas de una misma canción deben aparecer juntas");
                return false;
            }

            cancionActual = Cancion{idCancion, genero, decada, {}};
            hayCancionActual = true;
            siguienteIndiceSeccion = 0;
        } else if (genero != cancionActual.generoPrincipal
                   || decada != cancionActual.decada) {
            establecerError(error, numeroLinea, "los metadatos de una canción deben ser iguales en todas sus filas");
            return false;
        }

        if (indiceSeccion != siguienteIndiceSeccion) {
            establecerError(error, numeroLinea, "los índices de sección deben ser consecutivos y empezar en 0");
            return false;
        }

        cancionActual.secciones.push_back(Seccion{
            std::string(campos[4]),
            separarAcordes(campos[5])
        });

        if (siguienteIndiceSeccion == std::numeric_limits<std::size_t>::max()) {
            establecerError(error, numeroLinea, "se ha excedido el número máximo de secciones");
            return false;
        }
        ++siguienteIndiceSeccion;
    }

    if (fichero.bad()) {
        error = "Se produjo un error al leer el fichero: " + ruta;
        return false;
    }

    finalizarCancion();
    canciones.swap(cancionesLeidas);
    return true;
}

} // namespace chordgraph
