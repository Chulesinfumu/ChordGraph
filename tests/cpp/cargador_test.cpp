#include "chordgraph/cargador.hpp"
#include "chordgraph/grafo.hpp"

#include <cassert>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

using namespace chordgraph;

namespace {

const std::string CABECERA =
    "song_id\tmain_genre\tdecade\tsection_index\tsection_label\tchords\n";

std::string rutaArchivo(const std::string& directorio, const std::string& nombre) {
    return directorio + "/" + nombre;
}

void escribirArchivo(const std::string& ruta, const std::string& contenido) {
    std::ofstream fichero(ruta, std::ios::binary);
    assert(fichero.is_open());
    fichero << contenido;
    assert(fichero.good());
}

void comprobarErrorSinModificar(
    const std::string& directorio,
    const std::string& nombre,
    const std::string& contenido
) {
    const std::string ruta = rutaArchivo(directorio, nombre);
    escribirArchivo(ruta, contenido);

    std::vector<Cancion> canciones{
        {999, std::string("conservada"), 1980, {{"original", {"X", "Y"}}}}
    };
    std::string error;

    assert(!cargarCancionesTSV(ruta, canciones, error));
    assert(!error.empty());
    assert(canciones.size() == 1);
    assert(canciones[0].id == 999);
    assert(canciones[0].generoPrincipal.has_value());
    assert(*canciones[0].generoPrincipal == "conservada");
    assert(canciones[0].decada == 1980);
    assert(canciones[0].secciones.size() == 1);
    assert(canciones[0].secciones[0].etiqueta == "original");
    assert(canciones[0].secciones[0].acordes.size() == 2);
}

} // namespace

int main(int argc, char* argv[]) {
    assert(argc == 3);
    const std::string rutaMuestra = argv[1];
    const std::string directorioTemporal = argv[2];

    std::vector<Cancion> canciones{
        {999, std::string("anterior"), 1980, {}}
    };
    std::string error = "mensaje anterior";
    assert(cargarCancionesTSV(rutaMuestra, canciones, error));
    assert(error.empty());
    assert(canciones.size() == 3);

    assert(canciones[0].id == 101);
    assert(canciones[0].generoPrincipal == std::optional<std::string>("pop"));
    assert(canciones[0].decada == 2000);
    assert(canciones[0].secciones.size() == 2);
    assert(canciones[0].secciones[0].etiqueta == "intro_1");
    assert(canciones[0].secciones[0].acordes.size() == 2);
    assert(canciones[0].secciones[0].acordes[0] == "C");
    assert(canciones[0].secciones[0].acordes[1] == "G");
    assert(canciones[0].secciones[1].acordes[0] == "Am");

    assert(canciones[2].id == 103);
    assert(!canciones[2].generoPrincipal.has_value());
    assert(!canciones[2].decada.has_value());
    assert(canciones[2].secciones.size() == 1);
    assert(canciones[2].secciones[0].acordes.size() == 4);

    const Grafo grafo(canciones);
    const auto idC = grafo.buscarAcorde("C");
    const auto idG = grafo.buscarAcorde("G");
    assert(idC.has_value());
    assert(idG.has_value());
    const Arista* transicionCG = grafo.obtenerArista(*idC, *idG);
    assert(transicionCG != nullptr);
    assert(transicionCG->frecuencia == 2);
    assert(transicionCG->cobertura == 2);
    const auto idAm = grafo.buscarAcorde("Am");
    assert(idAm.has_value());
    const Arista* transicionGAm = grafo.obtenerArista(*idG, *idAm);
    assert(transicionGAm != nullptr);
    assert(transicionGAm->frecuencia == 1);
    assert(transicionGAm->cobertura == 1);

    const std::string rutaSeccionVacia = rutaArchivo(directorioTemporal, "seccion_vacia.tsv");
    escribirArchivo(
        rutaSeccionVacia,
        CABECERA + "7\tpop\t\t0\tintro\t\n7\tpop\t\t1\tverse\tC G\n"
    );
    assert(cargarCancionesTSV(rutaSeccionVacia, canciones, error));
    assert(canciones.size() == 1);
    assert(!canciones[0].decada.has_value());
    assert(canciones[0].secciones.size() == 2);
    assert(canciones[0].secciones[0].acordes.empty());
    assert(canciones[0].secciones[1].acordes.size() == 2);

    const std::string rutaCRLF = rutaArchivo(directorioTemporal, "crlf.tsv");
    escribirArchivo(
        rutaCRLF,
        "song_id\tmain_genre\tdecade\tsection_index\tsection_label\tchords\r\n"
        "8\trock\t1990\t0\tverse_1\tD A\r\n"
    );
    assert(cargarCancionesTSV(rutaCRLF, canciones, error));
    assert(canciones.size() == 1);
    assert(canciones[0].id == 8);

    const std::string rutaVacia = rutaArchivo(directorioTemporal, "solo_cabecera.tsv");
    escribirArchivo(rutaVacia, CABECERA);
    assert(cargarCancionesTSV(rutaVacia, canciones, error));
    assert(canciones.empty());

    comprobarErrorSinModificar(
        directorioTemporal,
        "cabecera_invalida.tsv",
        "id\tgenre\tdecade\tsection\tlabel\tchords\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "columnas_incorrectas.tsv",
        CABECERA + "1\tpop\t2000\t0\tverse_1\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "id_invalido.tsv",
        CABECERA + "abc\tpop\t2000\t0\tverse_1\tC G\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "decada_invalida.tsv",
        CABECERA + "1\tpop\tdosmil\t0\tverse_1\tC G\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "indice_negativo.tsv",
        CABECERA + "1\tpop\t2000\t-1\tverse_1\tC G\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "indice_no_inicial.tsv",
        CABECERA + "1\tpop\t2000\t1\tverse_1\tC G\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "indices_no_consecutivos.tsv",
        CABECERA + "1\tpop\t2000\t0\tintro\tC G\n"
        "1\tpop\t2000\t2\tverse\tAm F\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "metadatos_distintos.tsv",
        CABECERA + "1\tpop\t2000\t0\tintro\tC G\n"
        "1\trock\t2000\t1\tverse\tAm F\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "cancion_no_contigua.tsv",
        CABECERA + "1\tpop\t2000\t0\tintro\tC G\n"
        "2\trock\t1990\t0\tintro\tD A\n"
        "1\tpop\t2000\t1\tverse\tAm F\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "etiqueta_con_angulo.tsv",
        CABECERA + "1\tpop\t2000\t0\t<verse_1>\tC G\n"
    );
    comprobarErrorSinModificar(
        directorioTemporal,
        "etiqueta_vacia.tsv",
        CABECERA + "1\tpop\t2000\t0\t\tC G\n"
    );

    return 0;
}
