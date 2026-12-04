#ifndef PUZZLE8_BUSQUEDA_H
#define PUZZLE8_BUSQUEDA_H

#include "tablero.h"

#include <vector>
#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>

namespace puzzle8 {

struct Ruta {
    bool encontrada;
    std::vector<int> jugadas;
};

/// Busca rutas en el grafo de tableros mediante A* y distancia Manhattan.
class Busqueda {
public:
    /// Devuelve una secuencia óptima, incluso si la meta difiere de la clásica.
    static Ruta resolver(const Tablero& inicio, const Tablero& meta);
    /// Da la primera casilla de una ruta con profundidad limitada, o -1 en la meta.
    static int sugerir(const Tablero& inicio, const Tablero& meta);

private:
    /// Comparte la expansión de estados entre la solución y la pista.
    static Ruta buscar(const Tablero& inicio, const Tablero& meta, int profundidadMaxima);
};

namespace busqueda_detalle {

struct Nodo {
    Tablero tablero;
    int padre;
    int jugada;
    int g;
    int h;
};

struct Entrada {
    int indice;
    int f;
    int h;

    /// Prioriza el menor f y, en empate, la menor distancia a la meta.
    bool operator<(const Entrada& otra) const {
        if (f != otra.f) {
            return f < otra.f;
        }
        if (h != otra.h) {
            return h < otra.h;
        }
        return indice < otra.indice;
    }
};

/// Montículo mínimo propio. Cada padre tiene prioridad sobre sus hijos.
class ColaPrioridad {
public:
    /// Indica si faltan estados por explorar.
    bool vacia() const { return datos_.empty(); }

    /// Inserta una entrada y la sube hasta restaurar el orden del montículo.
    void insertar(Entrada entrada) {
        datos_.push_back(entrada);
        std::size_t hijo = datos_.size() - 1;
        while (hijo > 0) {
            const std::size_t padre = (hijo - 1) / 2;
            if (!(datos_[hijo] < datos_[padre])) {
                break;
            }
            std::swap(datos_[hijo], datos_[padre]);
            hijo = padre;
        }
    }

    /// Extrae la raíz y baja su reemplazo hasta restaurar el orden.
    Entrada extraer() {
        const Entrada minimo = datos_.front();
        datos_.front() = datos_.back();
        datos_.pop_back();
        std::size_t padre = 0;
        while (2 * padre + 1 < datos_.size()) {
            std::size_t hijo = 2 * padre + 1;
            if (hijo + 1 < datos_.size() && datos_[hijo + 1] < datos_[hijo]) {
                ++hijo;
            }
            if (!(datos_[hijo] < datos_[padre])) {
                break;
            }
            std::swap(datos_[hijo], datos_[padre]);
            padre = hijo;
        }
        return minimo;
    }

private:
    std::vector<Entrada> datos_;
};

/// Tabla hash de direccionamiento abierto con sondeo lineal y claves completas.
class TablaCostos {
public:
    /// Reserva una capacidad inicial que es potencia de dos.
    TablaCostos() : datos_(1024) {}

    /// Devuelve el costo conocido, o infinito si falta la clave.
    int costo(std::uint32_t clave) const {
        return datos_[ubicar(clave)].g;
    }

    /// Conserva el menor costo encontrado y avisa si la ruta merece explorarse.
    bool ofrecer(std::uint32_t clave, int g) {
        std::size_t indice = ubicar(clave);
        if (g >= datos_[indice].g) {
            return false;
        }
        if (datos_[indice].clave == vacia) {
            if ((ocupadas_ + 1) * 10 > datos_.size() * 7) {
                crecer();
                indice = ubicar(clave);
            }
            ++ocupadas_;
        }
        datos_[indice] = {clave, g};
        return true;
    }

private:
    enum : std::uint32_t { vacia = std::numeric_limits<std::uint32_t>::max() };
    struct Casilla {
        std::uint32_t clave;
        int g;

        /// Una casilla libre tiene una clave fuera del dominio de los tableros.
        Casilla() : clave(vacia), g(std::numeric_limits<int>::max()) {}
        /// Guarda el costo asociado a una clave ocupada.
        Casilla(std::uint32_t codigo, int costo) : clave(codigo), g(costo) {}
    };

    /// Mezcla los bits de la clave y sondea hasta encontrarla o hallar un hueco.
    std::size_t ubicar(std::uint32_t clave) const {
        const std::size_t mascara = datos_.size() - 1;
        std::uint32_t hash = clave * 0x9e3779b1u;
        hash ^= hash >> 16;
        std::size_t indice = hash & mascara;
        while (datos_[indice].clave != vacia && datos_[indice].clave != clave) {
            indice = (indice + 1) & mascara;
        }
        return indice;
    }

    /// Duplica la capacidad y recalcula la posición de cada clave ocupada.
    void crecer() {
        const std::vector<Casilla> anteriores = std::move(datos_);
        datos_ = std::vector<Casilla>(anteriores.size() * 2);
        for (const Casilla& casilla : anteriores) {
            if (casilla.clave != vacia) {
                datos_[ubicar(casilla.clave)] = casilla;
            }
        }
    }

    std::vector<Casilla> datos_;
    std::size_t ocupadas_ = 0;
};

/// Recorre los padres desde el destino y devuelve las jugadas en orden.
inline std::vector<int> reconstruir(const std::vector<Nodo>& nodos, int destino) {
    std::vector<int> jugadas;
    for (int i = destino; i >= 0 && nodos[i].padre >= 0; i = nodos[i].padre) {
        jugadas.push_back(nodos[i].jugada);
    }
    std::reverse(jugadas.begin(), jugadas.end());
    return jugadas;
}

} // namespace busqueda_detalle

inline Ruta Busqueda::resolver(const Tablero& inicio, const Tablero& meta) {
    return buscar(inicio, meta, std::numeric_limits<int>::max());
}

inline int Busqueda::sugerir(const Tablero& inicio, const Tablero& meta) {
    constexpr int profundidadPista = 10;
    const Ruta ruta = buscar(inicio, meta, profundidadPista);
    return ruta.jugadas.empty() ? -1 : ruta.jugadas.front();
}

inline Ruta Busqueda::buscar(const Tablero& inicio, const Tablero& meta, int profundidadMaxima) {
    if (!inicio.compatibleCon(meta)) {
        return {false, {}};
    }

    const auto posicionesMeta = meta.posicionesPorFicha();
    std::vector<busqueda_detalle::Nodo> nodos{{inicio, -1, -1, 0, inicio.manhattan(posicionesMeta)}};
    busqueda_detalle::ColaPrioridad pendientes;
    busqueda_detalle::TablaCostos costos;
    pendientes.insertar({0, nodos.front().h, nodos.front().h});
    costos.ofrecer(inicio.clave(), 0);
    int mejorAlternativa = -1;

    while (!pendientes.vacia()) {
        const int indice = pendientes.extraer().indice;
        // La copia permanece válida si el vector crece al agregar hijos.
        const busqueda_detalle::Nodo actual = nodos[indice];
        if (actual.g != costos.costo(actual.tablero.clave())) {
            continue;
        }
        if (actual.h == 0) {
            return {true, busqueda_detalle::reconstruir(nodos, indice)};
        }
        if (indice != 0 && (mejorAlternativa == -1 ||
                            actual.h < nodos[mejorAlternativa].h ||
                            (actual.h == nodos[mejorAlternativa].h &&
                             actual.g < nodos[mejorAlternativa].g))) {
            mejorAlternativa = indice;
        }
        if (actual.g >= profundidadMaxima) {
            continue;
        }

        int posiciones[4];
        const int cantidad = actual.tablero.vecinos(posiciones);
        for (int i = 0; i < cantidad; ++i) {
            Tablero sucesor = actual.tablero;
            sucesor.mover(posiciones[i]);
            const int g = actual.g + 1;
            if (costos.ofrecer(sucesor.clave(), g)) {
                const int h = sucesor.manhattan(posicionesMeta);
                pendientes.insertar({static_cast<int>(nodos.size()), g + h, h});
                nodos.push_back({sucesor, indice, posiciones[i], g, h});
            }
        }
    }
    return {false, busqueda_detalle::reconstruir(nodos, mejorAlternativa)};
}

} // namespace puzzle8

#endif
