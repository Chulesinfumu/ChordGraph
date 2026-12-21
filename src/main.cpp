#include "chordgraph/algoritmos.hpp"
#include "chordgraph/cargador.hpp"
#include "chordgraph/consultas.hpp"
#include "chordgraph/grafo.hpp"

#include <charconv>
#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace {

void mostrarUso(const char* programa) {
    std::cerr
        << "Uso:\n"
        << "  " << programa << " <datos.tsv> resumen\n"
        << "  " << programa << " <datos.tsv> sucesores <acorde>\n"
        << "  " << programa << " <datos.tsv> bfs <origen> <destino>\n"
        << "  " << programa << " <datos.tsv> dijkstra <origen> <destino>\n"
        << "  " << programa << " <datos.tsv> progresion <acorde1> <acorde2> [acorde3 ...]\n"
        << "  " << programa << " <datos.tsv> comparar <idCancion1> <idCancion2>\n"
        << "\n"
        << "Los nombres de acordes deben escribirse como aparecen en el TSV.\n"
        << "También se puede ejecutar: " << programa << " --help\n";
}

bool convertirIdCancion(const char* texto, chordgraph::IdCancion& id) {
    const std::string_view valor(texto);
    if (valor.empty()) {
        return false;
    }

    const char* inicio = valor.data();
    const char* final = valor.data() + valor.size();
    const auto conversion = std::from_chars(inicio, final, id);

    return conversion.ec == std::errc{} && conversion.ptr == final;
}

const std::string& etiquetaAcorde(
    const chordgraph::Grafo& grafo,
    chordgraph::IdAcorde id
) {
    return grafo.obtenerVertices()[id].acorde;
}

void imprimirCamino(
    const chordgraph::Grafo& grafo,
    const std::vector<chordgraph::IdAcorde>& camino
) {
    std::cout << "Camino: ";
    for (std::size_t i = 0; i < camino.size(); ++i) {
        if (i != 0) {
            std::cout << " -> ";
        }
        std::cout << etiquetaAcorde(grafo, camino[i]);
    }
    std::cout << '\n';
}

void imprimirTransiciones(
    const chordgraph::Grafo& grafo,
    const std::vector<chordgraph::Transicion>& transiciones
) {
    if (transiciones.empty()) {
        std::cout << "  (ninguna)\n";
        return;
    }

    for (const chordgraph::Transicion& transicion : transiciones) {
        std::cout << "  " << etiquetaAcorde(grafo, transicion.origen)
                  << " -> " << etiquetaAcorde(grafo, transicion.destino)
                  << '\n';
    }
}

int ejecutarResumen(
    const chordgraph::Grafo& grafo,
    double tiempoConstruccionMs
) {
    std::size_t numeroSecciones = 0;
    for (const chordgraph::Cancion& cancion : grafo.obtenerCanciones()) {
        numeroSecciones += cancion.secciones.size();
    }

    std::size_t numeroAristas = 0;
    std::size_t apariciones = 0;
    for (const chordgraph::Vertice& vertice : grafo.obtenerVertices()) {
        numeroAristas += vertice.salientes.size();
        for (const chordgraph::Arista& arista : vertice.salientes) {
            apariciones += arista.frecuencia;
        }
    }

    std::cout << "Canciones: " << grafo.obtenerCanciones().size() << '\\n'
              << "Secciones: " << numeroSecciones << '\\n'
              << "Acordes distintos: " << grafo.obtenerVertices().size() << '\\n'
              << "Transiciones dirigidas distintas: " << numeroAristas << '\\n'
              << "Apariciones de transiciones: " << apariciones << '\\n'
              << "Tiempo de construcción del grafo (ms): "
              << std::fixed << std::setprecision(3)
              << tiempoConstruccionMs << '\\n';
    return 0;
}

int ejecutarSucesores(const chordgraph::Grafo& grafo, const char* nombre) {
    const auto origen = grafo.buscarAcorde(nombre);
    if (!origen.has_value()) {
        std::cerr << "Error: el acorde '" << nombre << "' no existe en el grafo.\n";
        return 2;
    }

    const auto sucesores = chordgraph::consultarSucesores(grafo, *origen);
    std::cout << "Sucesores de " << nombre << ":\n";

    if (sucesores.empty()) {
        std::cout << "No hay sucesores.\n";
        return 0;
    }

    for (const chordgraph::SucesorFrecuente& sucesor : sucesores) {
        std::cout << "  " << etiquetaAcorde(grafo, sucesor.destino)
                  << " | frecuencia: " << sucesor.frecuencia
                  << " | cobertura: " << sucesor.cobertura << '\n';
    }
    return 0;
}

int ejecutarBFS(
    const chordgraph::Grafo& grafo,
    const char* nombreOrigen,
    const char* nombreDestino
) {
    const auto origen = grafo.buscarAcorde(nombreOrigen);
    const auto destino = grafo.buscarAcorde(nombreDestino);

    if (!origen.has_value() || !destino.has_value()) {
        std::cerr << "Error: el acorde de origen o destino no existe en el grafo.\n";
        return 2;
    }

    const auto resultado = chordgraph::buscarCaminoBFS(
        grafo, *origen, *destino
    );

    if (!resultado.encontrado) {
        std::cout << "No existe un camino entre " << nombreOrigen
                  << " y " << nombreDestino << ".\n";
        return 0;
    }

    std::cout << "Camino BFS de " << nombreOrigen << " a "
              << nombreDestino << ":\n";
    imprimirCamino(grafo, resultado.camino);
    std::cout << "Número de transiciones: "
              << resultado.numeroTransiciones << '\n';
    return 0;
}

int ejecutarDijkstra(
    const chordgraph::Grafo& grafo,
    const char* nombreOrigen,
    const char* nombreDestino
) {
    const auto origen = grafo.buscarAcorde(nombreOrigen);
    const auto destino = grafo.buscarAcorde(nombreDestino);

    if (!origen.has_value() || !destino.has_value()) {
        std::cerr << "Error: el acorde de origen o destino no existe en el grafo.\n";
        return 2;
    }

    const auto resultado = chordgraph::buscarCaminoDijkstra(
        grafo, *origen, *destino
    );

    if (!resultado.encontrado) {
        std::cout << "No existe un camino entre " << nombreOrigen
                  << " y " << nombreDestino << ".\n";
        return 0;
    }

    std::cout << "Camino Dijkstra de " << nombreOrigen << " a "
              << nombreDestino << ":\n";
    imprimirCamino(grafo, resultado.camino);
    std::cout << "Coste total: " << std::fixed << std::setprecision(6)
              << *resultado.costeTotal << '\n';
    return 0;
}

int ejecutarProgresion(
    const chordgraph::Grafo& grafo,
    const std::vector<std::string>& progresion
) {
    const auto resultado = chordgraph::buscarProgresion(grafo, progresion);

    std::cout << "Búsqueda de progresión: ";
    for (std::size_t i = 0; i < progresion.size(); ++i) {
        if (i != 0) {
            std::cout << " -> ";
        }
        std::cout << progresion[i];
    }
    std::cout << '\n';

    if (resultado.coincidencias.empty()) {
        std::cout << "No se han encontrado apariciones.\n";
    } else {
        for (const chordgraph::CoincidenciaProgresion& coincidencia
             : resultado.coincidencias) {
            std::cout << "  canción: " << coincidencia.cancionId
                      << " | sección: " << coincidencia.etiquetaSeccion
                      << " | posición: " << coincidencia.posicion << '\n';
        }
    }

    std::cout << "Número de apariciones: " << resultado.numeroApariciones << '\n';
    std::cout << "Canciones distintas: " << resultado.cancionesDistintas << '\n';
    return 0;
}

int ejecutarComparacion(
    const chordgraph::Grafo& grafo,
    const char* textoPrimera,
    const char* textoSegunda
) {
    chordgraph::IdCancion primera = 0;
    chordgraph::IdCancion segunda = 0;

    if (!convertirIdCancion(textoPrimera, primera)
        || !convertirIdCancion(textoSegunda, segunda)) {
        std::cerr << "Error: los identificadores de canción deben ser enteros de 64 bits.\n";
        return 2;
    }

    const auto resultado = chordgraph::compararCanciones(
        grafo, primera, segunda
    );

    if (!resultado.has_value()) {
        std::cerr << "Error: no se ha encontrado alguna de las canciones indicadas.\n";
        return 2;
    }

    std::cout << "Comparación de las canciones " << primera
              << " y " << segunda << ":\n";

    std::cout << "Transiciones comunes:\n";
    imprimirTransiciones(grafo, resultado->comunes);

    std::cout << "Exclusivas de la primera canción:\n";
    imprimirTransiciones(grafo, resultado->exclusivasPrimera);

    std::cout << "Exclusivas de la segunda canción:\n";
    imprimirTransiciones(grafo, resultado->exclusivasSegunda);

    std::cout << "Índice de Jaccard: " << std::fixed << std::setprecision(4)
              << resultado->jaccard << '\n';
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        mostrarUso(argv[0]);
        return 0;
    }

    if (argc < 3) {
        mostrarUso(argv[0]);
        return 1;
    }

    std::vector<chordgraph::Cancion> canciones;
    std::string error;

    if (!chordgraph::cargarCancionesTSV(argv[1], canciones, error)) {
        std::cerr << "Error al cargar los datos: " << error << '\n';
        return 1;
    }

    try {
        const auto inicioConstruccion = std::chrono::steady_clock::now();
        const chordgraph::Grafo grafo(canciones);
        const auto finConstruccion = std::chrono::steady_clock::now();
        const double tiempoConstruccionMs =
            std::chrono::duration<double, std::milli>(
                finConstruccion - inicioConstruccion
            ).count();

        const std::string_view comando(argv[2]);

        if (comando == "resumen" && argc == 3) {
            return ejecutarResumen(grafo, tiempoConstruccionMs);
        }
        if (comando == "sucesores" && argc == 4) {
            return ejecutarSucesores(grafo, argv[3]);
        }
        if (comando == "bfs" && argc == 5) {
            return ejecutarBFS(grafo, argv[3], argv[4]);
        }
        if (comando == "dijkstra" && argc == 5) {
            return ejecutarDijkstra(grafo, argv[3], argv[4]);
        }
        if (comando == "progresion" && argc >= 5) {
            std::vector<std::string> progresion;
            for (int i = 3; i < argc; ++i) {
                progresion.emplace_back(argv[i]);
            }
            return ejecutarProgresion(grafo, progresion);
        }
        if (comando == "comparar" && argc == 5) {
            return ejecutarComparacion(grafo, argv[3], argv[4]);
        }

        std::cerr << "Error: comando desconocido o número incorrecto de argumentos.\n";
        mostrarUso(argv[0]);
        return 1;
    } catch (const std::exception& excepcion) {
        std::cerr << "Error al construir el grafo: " << excepcion.what() << '\n';
        return 1;
    }
}
