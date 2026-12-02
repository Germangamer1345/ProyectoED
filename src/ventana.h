#ifndef PUZZLE8_VENTANA_H
#define PUZZLE8_VENTANA_H

#include "tablero.h"

#include <windows.h>

namespace puzzle8 {

/// Recibe los clics de Windows y consulta el tablero para actualizar la pantalla.
class Ventana {
public:
    /// Obtiene de Windows el identificador del programa para crear la ventana.
    Ventana();

    /// Procesa eventos hasta el cierre. Devuelve 0 al cerrar normalmente.
    int ejecutar();

private:
    /// Enlaza los mensajes de Windows con la instancia dueña de la ventana.
    static LRESULT CALLBACK procedimiento(HWND ventana, UINT mensaje,
                                         WPARAM wParam, LPARAM lParam);

    /// Atiende la creación, los clics de botones y el cierre.
    LRESULT manejarMensaje(HWND ventana, UINT mensaje, WPARAM wParam, LPARAM lParam);

    /// Construye los botones, el tablero y los textos del modo manual.
    bool crearControles(HWND ventana);

    /// Crea un botón o una etiqueta en el área interior y le asigna la fuente de Windows.
    HWND crearControl(HWND ventana, const wchar_t* tipo, const wchar_t* texto, DWORD estilo,
                      int x, int y, int ancho, int alto, int identificador);

    /// Mezcla el tablero y reinicia el contador de movimientos.
    void nuevaPartida();

    /// Aplica el clic sobre una posición y actualiza el resultado de la jugada.
    void jugar(int posicion);

    /// Muestra las fichas, el contador y el estado de la partida actual.
    void actualizar(const wchar_t* mensaje);

    // Los botones del tablero tienen identificadores consecutivos, del 100 al 108.
    enum { primeraFicha = 100, botonNuevaPartida = 110 };

    HINSTANCE instancia_;
    Tablero tablero_;
    unsigned int movimientos_ = 0;

    // Los HWND son identificadores que Windows usa para localizar cada control.
    HWND casillas_[Tablero::cantidadCasillas] = {};
    HWND contador_ = nullptr;
    HWND estado_ = nullptr;
};

} // namespace puzzle8

#endif
