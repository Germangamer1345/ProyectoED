#ifndef PUZZLE8_TABLERO_H
#define PUZZLE8_TABLERO_H

#include <array>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <utility>

namespace puzzle8 {

enum class Nivel { Basico, Avanzado };

/// Representa un tablero válido. La ficha cero ocupa el espacio libre.
class Tablero {
public:
    static constexpr int lado = 3;
    static constexpr int cantidadCasillas = lado * lado;
    using Casillas = std::array<int, cantidadCasillas>;

    /// Construye la meta clásica.
    Tablero();

    /// Guarda una permutación de 0 a 8. Una captura inválida conserva el tablero.
    bool configurar(const Casillas& casillas);
    /// Lee la ficha de una casilla numerada por filas desde cero.
    int fichaEn(int posicion) const;
    /// Intercambia una ficha adyacente con el hueco.
    bool mover(int posicion);
    /// Escribe las posiciones de las fichas que se pueden mover y devuelve su cantidad.
    int vecinos(int (&posiciones)[4]) const;
    /// Genera una partida alcanzable desde la meta y ajustada al nivel.
    void barajar(const Tablero& meta, Nivel nivel);
    /// Indica si los tableros tienen la misma configuración.
    bool operator==(const Tablero& otro) const;
    /// Compara la paridad de inversiones de dos tableros de ancho impar.
    bool compatibleCon(const Tablero& meta) const;
    /// Obtiene la posición objetivo de cada ficha, indexada por su número.
    Casillas posicionesPorFicha() const;
    /// Suma la distancia a la meta de cada ficha numerada.
    int manhattan(const Casillas& posicionesMeta) const;
    /// Codifica las nueve fichas como los dígitos de un número en base nueve.
    std::uint32_t clave() const;

private:
    /// Comprueba si la casilla comparte un lado con el hueco.
    bool esVecinaDelHueco(int posicion) const;
    /// Cuenta las parejas de fichas numeradas que están en orden inverso.
    int inversiones() const;

    Casillas fichas_;
    int hueco_;
};

inline Tablero::Tablero() : fichas_{{1, 2, 3, 4, 5, 6, 7, 8, 0}}, hueco_(8) {}

inline bool Tablero::configurar(const Casillas& casillas) {
    std::array<bool, cantidadCasillas> vistas{};
    int hueco = 0;
    for (int posicion = 0; posicion < cantidadCasillas; ++posicion) {
        const int ficha = casillas[posicion];
        if (ficha < 0 || ficha >= cantidadCasillas || vistas[ficha]) {
            return false;
        }
        vistas[ficha] = true;
        if (ficha == 0) {
            hueco = posicion;
        }
    }
    fichas_ = casillas;
    hueco_ = hueco;
    return true;
}

inline int Tablero::fichaEn(int posicion) const {
    return fichas_.at(posicion);
}

inline bool Tablero::esVecinaDelHueco(int posicion) const {
    if (posicion < 0 || posicion >= cantidadCasillas) {
        return false;
    }
    const int filas = std::abs(posicion / lado - hueco_ / lado);
    const int columnas = std::abs(posicion % lado - hueco_ % lado);
    return filas + columnas == 1;
}

inline bool Tablero::mover(int posicion) {
    if (!esVecinaDelHueco(posicion)) {
        return false;
    }
    std::swap(fichas_[posicion], fichas_[hueco_]);
    hueco_ = posicion;
    return true;
}

inline int Tablero::vecinos(int (&posiciones)[4]) const {
    int cantidad = 0;
    for (int posicion : {hueco_ - lado, hueco_ - 1, hueco_ + 1, hueco_ + lado}) {
        if (esVecinaDelHueco(posicion)) {
            posiciones[cantidad++] = posicion;
        }
    }
    return cantidad;
}

inline void Tablero::barajar(const Tablero& meta, Nivel nivel) {
    const Tablero objetivo = meta;
    const bool avanzado = nivel == Nivel::Avanzado;
    const int pasos = avanzado ? 18 : 8;
    const Casillas posicionesMeta = objetivo.posicionesPorFicha();

    // Cada desplazamiento es reversible. Evitar el retroceso inmediato mejora la mezcla.
    do {
        *this = objetivo;
        int huecoAnterior = -1;
        for (int paso = 0; paso < pasos; ++paso) {
            int opciones[4];
            int cantidad = vecinos(opciones);
            for (int i = 0; i < cantidad; ++i) {
                if (opciones[i] == huecoAnterior) {
                    opciones[i] = opciones[--cantidad];
                    break;
                }
            }
            huecoAnterior = hueco_;
            mover(opciones[std::rand() % cantidad]);
        }
    } while (*this == objetivo || (avanzado && manhattan(posicionesMeta) < 10));
}

inline bool Tablero::operator==(const Tablero& otro) const {
    return fichas_ == otro.fichas_;
}

inline int Tablero::inversiones() const {
    int total = 0;
    for (int i = 0; i < cantidadCasillas; ++i) {
        for (int j = i + 1; j < cantidadCasillas; ++j) {
            if (fichas_[j] != 0 && fichas_[i] > fichas_[j]) {
                ++total;
            }
        }
    }
    return total;
}

inline bool Tablero::compatibleCon(const Tablero& meta) const {
    return inversiones() % 2 == meta.inversiones() % 2;
}

inline Tablero::Casillas Tablero::posicionesPorFicha() const {
    Casillas posiciones{};
    for (int posicion = 0; posicion < cantidadCasillas; ++posicion) {
        posiciones[fichas_[posicion]] = posicion;
    }
    return posiciones;
}

inline int Tablero::manhattan(const Casillas& posicionesMeta) const {
    int distancia = 0;
    for (int posicion = 0; posicion < cantidadCasillas; ++posicion) {
        const int ficha = fichas_[posicion];
        if (ficha != 0) {
            const int destino = posicionesMeta[ficha];
            distancia += std::abs(posicion / lado - destino / lado);
            distancia += std::abs(posicion % lado - destino % lado);
        }
    }
    return distancia;
}

inline std::uint32_t Tablero::clave() const {
    std::uint32_t codigo = 0;
    for (int ficha : fichas_) {
        codigo = codigo * cantidadCasillas + ficha;
    }
    return codigo;
}

} // namespace puzzle8

#endif
