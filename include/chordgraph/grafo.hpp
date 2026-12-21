#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace chordgraph {

using IdAcorde = std::size_t; //Identificadores, utilizamos un número en vez de cadenas para identificar los vértices(acordes)
using IdCancion = std::int64_t; //Con using creamos un alias de los tipos.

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
    std::size_t cobertura; //Número de cancionses diferentes donde aparece
};

struct Vertice {
    IdAcorde id;
    std::string acorde;
    std::vector<Arista> salientes;
};

class Grafo {
public:
    explicit Grafo(const std::vector<Cancion>& canciones); //Recibe una referencia constante a un vector de canciones

    const std::vector<Vertice>& obtenerVertices() const;
    const std::vector<Cancion>& obtenerCanciones() const;

    std::optional<IdAcorde> buscarAcorde(const std::string& etiqueta) const;

    const Vertice* obtenerVertice(IdAcorde id) const;
    const Arista* obtenerArista(IdAcorde origen, IdAcorde destino) const;
    const Cancion* obtenerCancion(IdCancion id) const;

    std::size_t frecuenciaSalienteTotal(IdAcorde origen) const;//Suma las frecuencias de todas las aristas que salen de un vértice

private: //2 vectores que guardan los elementos y dos diccionarios para encontrarlos
    std::vector<Vertice> vertices_;
    std::vector<Cancion> canciones_;
    std::unordered_map<std::string, IdAcorde> indiceAcordes_; //Clave: nombre del acorde Valor:ID del acorde
    std::unordered_map<IdCancion, std::size_t> indiceCanciones_; //Clave: identificador original de la canción Valor: posición de esa canción en el vector
};

} // namespace chordgraph
