#ifndef PUZZLE8_TABLERO_H
#define PUZZLE8_TABLERO_H

namespace puzzle8 {

/// Guarda las fichas y aplica las reglas del 8-puzzle. El cero indica el espacio libre.
class Tablero {
public:
    // El tablero y la ventana usan estas constantes para recorrer la misma cuadrícula.
    static constexpr int lado = 3;
    static constexpr int cantidadCasillas = lado * lado;

    /// Construye la meta clásica con el espacio libre al final.
    Tablero();

    /// Lee una casilla por índice, de izquierda a derecha y de arriba abajo.
    /// Si el índice está fuera del tablero, lanza std::out_of_range.
    int fichaEn(int posicion) const;

    /// Intercambia una ficha vecina con el hueco. Devuelve si hubo movimiento.
    bool mover(int posicion);

    /// Genera una partida resoluble recorriendo movimientos legales desde la meta.
    void barajar();

    /// Comprueba si el tablero coincide con la meta clásica.
    bool resuelto() const;

private:
    /// Verifica que la casilla esté a un paso horizontal o vertical del hueco.
    bool esVecinaDelHueco(int posicion) const;

    int fichas_[cantidadCasillas]; // Contenido de las casillas en orden por filas.
    int hueco_;                     // Índice del cero, actualizado con cada movimiento.
};

} // namespace puzzle8

#endif
