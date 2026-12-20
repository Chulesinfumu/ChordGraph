#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace chordgraph {

using IdAcorde = std::size_t;
using IdCancion = std::int64_t;

struct Seccion {
    std::string etiqueta;
    std::vector<std::string> acordes;
};

struct Cancion {
    IdCancion id;
    std::optional<std::string> generoPrincipal;
    std::optional<int> decada;
    std::vector<Seccion> secciones;
};

struct Arista {
    IdAcorde destino;
    std::size_t frecuencia;
    std::size_t cobertura;
};

struct Vertice {
    IdAcorde id;
    std::string acorde;
    std::vector<Arista> salientes;
};

class Grafo {
public:
    explicit Grafo(const std::vector<Cancion>& canciones);

    const std::vector<Vertice>& obtenerVertices() const;
    const std::vector<Cancion>& obtenerCanciones() const;

    std::optional<IdAcorde> buscarAcorde(const std::string& etiqueta) const;

    const Vertice* obtenerVertice(IdAcorde id) const;
    const Arista* obtenerArista(IdAcorde origen, IdAcorde destino) const;
    const Cancion* obtenerCancion(IdCancion id) const;

    std::size_t frecuenciaSalienteTotal(IdAcorde origen) const;

private:
    std::vector<Vertice> vertices_;
    std::vector<Cancion> canciones_;
    std::unordered_map<std::string, IdAcorde> indiceAcordes_;
    std::unordered_map<IdCancion, std::size_t> indiceCanciones_;
};

} // namespace chordgraph
