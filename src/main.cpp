#include "ventana.h"

#include <cstdlib>
#include <ctime>

/// Inicializa el generador de números aleatorios y arranca la ventana del juego.
int main() {
    // Se usa la hora como semilla una sola vez, al iniciar el programa.
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    puzzle8::Ventana ventana;
    return ventana.ejecutar();
}
