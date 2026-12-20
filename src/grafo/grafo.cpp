#include "chordgraph/grafo.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <unordered_set>

namespace chordgraph {
namespace {

struct Transicion {
    IdAcorde origen;
    IdAcorde destino;

    bool operator==(const Transicion& otra) const noexcept {
        return origen == otra.origen && destino == otra.destino;
    }
};

struct HashTransicion {
    std::size_t operator()(const Transicion& transicion) const noexcept {
        const std::size_t h1 = std::hash<IdAcorde>{}(transicion.origen);
        const std::size_t h2 = std::hash<IdAcorde>{}(transicion.destino);

        return h1 ^ (h2 + static_cast<std::size_t>(0x9e3779b9)
                     + (h1 << 6) + (h1 >> 2));
    }
};

bool etiquetaAcordeValida(const std::string& acorde) {
    if (acorde.empty()) {
        return false;
    }

    return std::none_of(acorde.begin(), acorde.end(), [](unsigned char caracter) {
        return std::isspace(caracter) != 0;
    });
}

} // namespace

Grafo::Grafo(const std::vector<Cancion>& canciones)
    : canciones_(canciones) {
    indiceCanciones_.reserve(canciones_.size());

    for (std::size_t i = 0; i < canciones_.size(); ++i) {
        const IdCancion id = canciones_[i].id;

        if (!indiceCanciones_.emplace(id, i).second) {
            throw std::invalid_argument("El identificador de una cancion esta duplicado");
        }
    }

    std::vector<std::unordered_map<IdAcorde, std::size_t>> indiceAristas;

    const auto obtenerOCrearAcorde = [this, &indiceAristas](
        const std::string& etiqueta
    ) -> IdAcorde {
        if (!etiquetaAcordeValida(etiqueta)) {
            throw std::invalid_argument("Una etiqueta de acorde esta vacia o contiene espacios");
        }

        const auto encontrado = indiceAcordes_.find(etiqueta);
        if (encontrado != indiceAcordes_.end()) {
            return encontrado->second;
        }

        const IdAcorde nuevoId = vertices_.size();
        indiceAcordes_.emplace(etiqueta, nuevoId);
        vertices_.push_back(Vertice{nuevoId, etiqueta, {}});
        indiceAristas.emplace_back();

        return nuevoId;
    };

    for (const Cancion& cancion : canciones_) {
        std::unordered_set<Transicion, HashTransicion> transicionesDeLaCancion;

        for (const Seccion& seccion : cancion.secciones) {
            std::vector<IdAcorde> acordesDeLaSeccion;
            acordesDeLaSeccion.reserve(seccion.acordes.size());

            for (const std::string& etiqueta : seccion.acordes) {
                acordesDeLaSeccion.push_back(obtenerOCrearAcorde(etiqueta));
            }

            for (std::size_t i = 1; i < acordesDeLaSeccion.size(); ++i) {
                const IdAcorde origen = acordesDeLaSeccion[i - 1];
                const IdAcorde destino = acordesDeLaSeccion[i];

                auto& indiceDestinos = indiceAristas[origen];
                auto posicion = indiceDestinos.find(destino);

                if (posicion == indiceDestinos.end()) {
                    auto& aristas = vertices_[origen].salientes;
                    const std::size_t indice = aristas.size();

                    aristas.push_back(Arista{destino, 0, 0});
                    posicion = indiceDestinos.emplace(destino, indice).first;
                }

                Arista& arista = vertices_[origen].salientes[posicion->second];
                ++arista.frecuencia;

                if (transicionesDeLaCancion.insert(Transicion{origen, destino}).second) {
                    ++arista.cobertura;
                }
            }
        }
    }

    for (Vertice& vertice : vertices_) {
        std::sort(
            vertice.salientes.begin(),
            vertice.salientes.end(),
            [this](const Arista& primera, const Arista& segunda) {
                return vertices_[primera.destino].acorde
                     < vertices_[segunda.destino].acorde;
            }
        );
    }
}

const std::vector<Vertice>& Grafo::obtenerVertices() const {
    return vertices_;
}

const std::vector<Cancion>& Grafo::obtenerCanciones() const {
    return canciones_;
}

std::optional<IdAcorde> Grafo::buscarAcorde(const std::string& etiqueta) const {
    const auto encontrado = indiceAcordes_.find(etiqueta);

    if (encontrado == indiceAcordes_.end()) {
        return std::nullopt;
    }

    return encontrado->second;
}

const Vertice* Grafo::obtenerVertice(IdAcorde id) const {
    if (id >= vertices_.size()) {
        return nullptr;
    }

    return &vertices_[id];
}

const Arista* Grafo::obtenerArista(
    IdAcorde origen,
    IdAcorde destino
) const {
    if (origen >= vertices_.size() || destino >= vertices_.size()) {
        return nullptr;
    }

    const Vertice& vertice = vertices_[origen];
    const std::string& etiquetaDestino = vertices_[destino].acorde;

    const auto encontrada = std::lower_bound(
        vertice.salientes.begin(),
        vertice.salientes.end(),
        etiquetaDestino,
        [this](const Arista& arista, const std::string& etiqueta) {
            return vertices_[arista.destino].acorde < etiqueta;
        }
    );

    if (encontrada == vertice.salientes.end()
        || encontrada->destino != destino) {
        return nullptr;
    }

    return &(*encontrada);
}

const Cancion* Grafo::obtenerCancion(IdCancion id) const {
    const auto encontrada = indiceCanciones_.find(id);

    if (encontrada == indiceCanciones_.end()) {
        return nullptr;
    }

    return &canciones_[encontrada->second];
}

std::size_t Grafo::frecuenciaSalienteTotal(IdAcorde origen) const {
    const Vertice* vertice = obtenerVertice(origen);

    if (vertice == nullptr) {
        return 0;
    }

    std::size_t total = 0;
    for (const Arista& arista : vertice->salientes) {
        total += arista.frecuencia;
    }

    return total;
}

} // namespace chordgraph
