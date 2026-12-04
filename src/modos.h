#ifndef PUZZLE8_MODOS_H
#define PUZZLE8_MODOS_H

#include "busqueda.h"
#include "tablero.h"

#include <cstddef>
#include <vector>
#include <utility>

namespace puzzle8 {

/// Interfaz común para presentar y reiniciar los dos modos.
class ModoJuego {
public:
    virtual ~ModoJuego() = default;
    /// Identifica el modo en la ventana.
    virtual const char* nombre() const = 0;
    /// Proporciona el estado visible en el modo actual.
    virtual const Tablero& tablero() const = 0;
    /// Prepara el modo con el nivel seleccionado.
    virtual void reiniciar(Nivel nivel) = 0;
};

class ModoManual final : public ModoJuego {
public:
    /// Devuelve el título de la partida que se juega a mano.
    const char* nombre() const override;
    /// Expone el tablero actual para dibujarlo.
    const Tablero& tablero() const override;
    /// Baraja el inicio y restablece el contador.
    void reiniciar(Nivel nivel) override;
    /// Mueve una ficha legal y cuenta el desplazamiento.
    bool jugar(int posicion);
    /// Calcula una sugerencia sin modificar la partida.
    int sugerir() const;
    /// Indica si se alcanzó la meta clásica.
    bool resuelto() const;
    /// Devuelve el número de desplazamientos válidos.
    unsigned int movimientos() const;

private:
    const Tablero meta_;
    Tablero actual_;
    unsigned int movimientos_ = 0;
};

class ModoInteligente final : public ModoJuego {
public:
    /// Devuelve el título de la reproducción de la solución.
    const char* nombre() const override;
    /// Expone el estado correspondiente al paso seleccionado.
    const Tablero& tablero() const override;
    /// Vacía la solución anterior y conserva el nivel de generación.
    void reiniciar(Nivel nivel) override;
    /// Genera un inicio del nivel actual respecto de la meta elegida.
    Tablero inicioAleatorio(const Tablero& meta) const;
    /// Resuelve la pareja inicio-meta y arma los estados para reproducirla.
    bool preparar(const Tablero& inicio, const Tablero& meta);
    /// Cambia un paso hacia adelante o atrás si la ruta lo permite.
    bool desplazar(int direccion);
    /// Devuelve el número del paso actual, con el inicio en cero.
    std::size_t paso() const;
    /// Devuelve el número total de desplazamientos de la solución.
    std::size_t totalPasos() const;
    /// Identifica la ficha que se movería al avanzar un paso, o devuelve cero al final.
    int siguienteFicha() const;
    /// Devuelve el tablero que el usuario eligió como meta.
    const Tablero& meta() const;

private:
    Nivel nivel_ = Nivel::Basico;
    Tablero meta_;
    std::vector<Tablero> estados_{Tablero()};
    std::vector<int> jugadas_;
    std::size_t paso_ = 0;
};

inline const char* ModoManual::nombre() const { return "Modo manual"; }
inline const Tablero& ModoManual::tablero() const { return actual_; }

inline void ModoManual::reiniciar(Nivel nivel) {
    actual_.barajar(meta_, nivel);
    movimientos_ = 0;
}

inline bool ModoManual::jugar(int posicion) {
    if (resuelto() || !actual_.mover(posicion)) {
        return false;
    }
    ++movimientos_;
    return true;
}

inline int ModoManual::sugerir() const { return Busqueda::sugerir(actual_, meta_); }
inline bool ModoManual::resuelto() const { return actual_ == meta_; }
inline unsigned int ModoManual::movimientos() const { return movimientos_; }

inline const char* ModoInteligente::nombre() const { return "Modo inteligente"; }
inline const Tablero& ModoInteligente::tablero() const { return estados_[paso_]; }

inline void ModoInteligente::reiniciar(Nivel nivel) {
    nivel_ = nivel;
    meta_ = Tablero();
    estados_.assign(1, meta_);
    jugadas_.clear();
    paso_ = 0;
}

inline Tablero ModoInteligente::inicioAleatorio(const Tablero& meta) const {
    Tablero inicio;
    inicio.barajar(meta, nivel_);
    return inicio;
}

inline bool ModoInteligente::preparar(const Tablero& inicio, const Tablero& meta) {
    Ruta ruta = Busqueda::resolver(inicio, meta);
    if (!ruta.encontrada) {
        return false;
    }

    std::vector<Tablero> estados{inicio};
    Tablero actual = inicio;
    for (int posicion : ruta.jugadas) {
        actual.mover(posicion);
        estados.push_back(actual);
    }
    meta_ = meta;
    estados_ = std::move(estados);
    jugadas_ = std::move(ruta.jugadas);
    paso_ = 0;
    return true;
}

inline bool ModoInteligente::desplazar(int direccion) {
    if (direccion == 1 && paso_ < totalPasos()) {
        ++paso_;
        return true;
    }
    if (direccion == -1 && paso_ > 0) {
        --paso_;
        return true;
    }
    return false;
}

inline std::size_t ModoInteligente::paso() const { return paso_; }
inline std::size_t ModoInteligente::totalPasos() const { return jugadas_.size(); }

inline int ModoInteligente::siguienteFicha() const {
    return paso_ < totalPasos() ? tablero().fichaEn(jugadas_[paso_]) : 0;
}

inline const Tablero& ModoInteligente::meta() const { return meta_; }

} // namespace puzzle8

#endif
