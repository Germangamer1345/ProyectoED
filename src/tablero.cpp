#include "tablero.h"

#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace puzzle8 {

// Los índices empiezan en 0. La última casilla, de índice 8, guarda el hueco.
Tablero::Tablero() : fichas_{1, 2, 3, 4, 5, 6, 7, 8, 0}, hueco_(8) {}

int Tablero::fichaEn(int posicion) const {
    // Verifica el índice antes de acceder al arreglo de fichas.
    if (posicion < 0 || posicion >= cantidadCasillas) {
        throw std::out_of_range("La casilla esta fuera del tablero.");
    }
    return fichas_[posicion];
}

bool Tablero::esVecinaDelHueco(int posicion) const {
    if (posicion < 0 || posicion >= cantidadCasillas) {
        return false;
    }

    // La división entera da la fila y el residuo da la columna.
    // La suma vale 1 cuando la ficha está a un solo paso vertical u horizontal.
    const int filas = std::abs(posicion / lado - hueco_ / lado);
    const int columnas = std::abs(posicion % lado - hueco_ % lado);
    return filas + columnas == 1;
}

bool Tablero::mover(int posicion) {
    if (!esVecinaDelHueco(posicion)) {
        return false;
    }

    // Después del intercambio, el hueco queda en la posición que ocupaba la ficha.
    std::swap(fichas_[posicion], fichas_[hueco_]);
    hueco_ = posicion;
    return true;
}

void Tablero::barajar() {
    constexpr int pasosMezcla = 12;

    // Parte de la meta y hace jugadas legales. Invertir esas jugadas permite resolverlo.
    do {
        *this = Tablero();
        int huecoAnterior = -1;

        for (int paso = 0; paso < pasosMezcla; ++paso) {
            // Guarda hasta cuatro vecinas y omite la que desharía el último movimiento.
            int vecinas[4];
            int cantidadVecinas = 0;
            for (int posicion = 0; posicion < cantidadCasillas; ++posicion) {
                if (posicion != huecoAnterior && esVecinaDelHueco(posicion)) {
                    vecinas[cantidadVecinas++] = posicion;
                }
            }

            // Siempre queda una opción. El residuo da un índice válido en vecinas.
            const int indice = std::rand() % cantidadVecinas;
            huecoAnterior = hueco_;
            mover(vecinas[indice]);
        }
    } while (resuelto()); // Repite la mezcla si volvió a la meta.
}

bool Tablero::resuelto() const {
    // La meta coloca las fichas 1 a 8 en orden y deja el hueco al final.
    for (int posicion = 0; posicion < cantidadCasillas - 1; ++posicion) {
        if (fichas_[posicion] != posicion + 1) {
            return false;
        }
    }

    return hueco_ == cantidadCasillas - 1;
}

} // namespace puzzle8
