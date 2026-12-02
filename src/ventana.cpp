#include "ventana.h"

#include <string>

namespace puzzle8 {

Ventana::Ventana() : instancia_(GetModuleHandleW(nullptr)) {}

int Ventana::ejecutar() {
    // Registra la configuración de la ventana y la función que recibe sus eventos.
    WNDCLASSW clase = {};
    clase.lpfnWndProc = procedimiento;
    clase.hInstance = instancia_;
    clase.hCursor = LoadCursor(nullptr, IDC_ARROW);
    clase.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    clase.lpszClassName = L"Puzzle8Ventana";

    HWND ventana = nullptr;
    if (RegisterClassW(&clase)) {
        // Suma el espacio del borde y la barra de título a las medidas del área interior.
        const DWORD estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
        RECT medidas = {0, 0, 336, 404};
        AdjustWindowRect(&medidas, estilo, FALSE);
        ventana = CreateWindowExW(WS_EX_CONTROLPARENT, clase.lpszClassName,
                                  L"8-puzzle", estilo, CW_USEDEFAULT, CW_USEDEFAULT,
                                  medidas.right - medidas.left, medidas.bottom - medidas.top,
                                  nullptr, nullptr, instancia_, this);
    }
    if (!ventana) {
        MessageBoxW(nullptr, L"No se pudo abrir el juego.", L"8-puzzle", MB_OK | MB_ICONERROR);
        return 1;
    }

    // GetMessageW espera eventos como clics, pulsaciones de teclas o el cierre.
    ShowWindow(ventana, SW_SHOWDEFAULT);
    MSG mensaje = {};
    BOOL resultado;
    while ((resultado = GetMessageW(&mensaje, nullptr, 0, 0)) > 0) {
        // Permite recorrer los botones con Tab. Los demás mensajes siguen su ruta normal.
        if (!IsDialogMessageW(ventana, &mensaje)) {
            TranslateMessage(&mensaje);
            DispatchMessageW(&mensaje);
        }
    }
    if (resultado == -1) {
        MessageBoxW(nullptr, L"Ocurri\u00f3 un error en la ventana.", L"8-puzzle", MB_OK | MB_ICONERROR);
        return 1;
    }
    return static_cast<int>(mensaje.wParam);
}

LRESULT CALLBACK Ventana::procedimiento(HWND ventana, UINT mensaje,
                                         WPARAM wParam, LPARAM lParam) {
    // Al crear la ventana, guarda el puntero que se pasó como último argumento
    // a CreateWindowExW. Los eventos siguientes pueden recuperar el objeto Ventana.
    if (mensaje == WM_NCCREATE) {
        const CREATESTRUCTW* creacion = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(ventana, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(creacion->lpCreateParams));
    }

    Ventana* interfaz = reinterpret_cast<Ventana*>(GetWindowLongPtrW(ventana, GWLP_USERDATA));
    if (interfaz) {
        return interfaz->manejarMensaje(ventana, mensaje, wParam, lParam);
    }
    return DefWindowProcW(ventana, mensaje, wParam, lParam);
}

LRESULT Ventana::manejarMensaje(HWND ventana, UINT mensaje, WPARAM wParam, LPARAM lParam) {
    switch (mensaje) {
    case WM_CREATE:
        if (!crearControles(ventana)) {
            return -1;
        }
        nuevaPartida();
        return 0;
    case WM_COMMAND:
        // En un clic, lParam identifica el control y LOWORD extrae su número de wParam.
        if (lParam && HIWORD(wParam) == BN_CLICKED) {
            const int identificador = LOWORD(wParam);
            if (identificador == botonNuevaPartida) {
                nuevaPartida();
                return 0;
            }
            if (identificador >= primeraFicha &&
                identificador < primeraFicha + Tablero::cantidadCasillas) {
                // Restar el identificador inicial convierte el número del botón en índice.
                jugar(identificador - primeraFicha);
                return 0;
            }
        }
        break;
    case WM_DESTROY:
        // El mensaje de salida hace que termine el bucle de GetMessageW.
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(ventana, mensaje, wParam, lParam);
}

HWND Ventana::crearControl(HWND ventana, const wchar_t* tipo, const wchar_t* texto, DWORD estilo,
                          int x, int y, int ancho, int alto, int identificador) {
    HWND control = CreateWindowExW(0, tipo, texto, WS_CHILD | WS_VISIBLE | estilo,
                                   x, y, ancho, alto, ventana,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(identificador)),
                                   instancia_, nullptr);
    if (control) {
        const HFONT fuente = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(fuente), FALSE);
    }
    return control;
}

bool Ventana::crearControles(HWND ventana) {
    HWND titulo = crearControl(ventana, L"STATIC", L"Modo manual", SS_CENTER, 24, 20, 288, 20, 0);
    contador_ = crearControl(ventana, L"STATIC", L"", SS_CENTER, 24, 44, 288, 20, 0);

    // Convierte cada índice en coordenadas en píxeles dentro de la cuadrícula.
    constexpr int tamanoFicha = 72;
    constexpr int separacion = 8;
    for (int posicion = 0; posicion < Tablero::cantidadCasillas; ++posicion) {
        const int x = 52 + (posicion % Tablero::lado) * (tamanoFicha + separacion);
        const int y = 72 + (posicion / Tablero::lado) * (tamanoFicha + separacion);
        casillas_[posicion] = crearControl(ventana, L"BUTTON", L"", WS_TABSTOP, x, y,
                                           tamanoFicha, tamanoFicha, primeraFicha + posicion);
        if (!casillas_[posicion]) {
            return false;
        }
    }

    estado_ = crearControl(ventana, L"STATIC", L"", SS_CENTER, 24, 318, 288, 20, 0);
    HWND nuevo = crearControl(ventana, L"BUTTON", L"Nuevo juego", WS_TABSTOP, 101, 350, 134, 28,
                              botonNuevaPartida);
    return titulo && contador_ && estado_ && nuevo;
}

void Ventana::nuevaPartida() {
    // La mezcla prepara el tablero. El contador empieza cuando el jugador mueve una ficha.
    tablero_.barajar();
    movimientos_ = 0;
    actualizar(L"Mueve una ficha junto al espacio libre.");
}

void Ventana::jugar(int posicion) {
    // El tablero valida el movimiento. Si se rechaza, solo cambia el mensaje en pantalla.
    if (!tablero_.mover(posicion)) {
        actualizar(L"Elige una ficha al lado del espacio libre.");
        return;
    }

    ++movimientos_;
    if (tablero_.resuelto()) {
        actualizar(L"\u00a1Completaste el tablero!");
    } else {
        actualizar(L"Mueve una ficha junto al espacio libre.");
    }
}

void Ventana::actualizar(const wchar_t* mensaje) {
    const bool terminado = tablero_.resuelto();
    for (int posicion = 0; posicion < Tablero::cantidadCasillas; ++posicion) {
        const int ficha = tablero_.fichaEn(posicion);
        // Convierte la ficha en un carácter. El hueco recibe un texto vacío.
        const wchar_t texto[] = {ficha == 0 ? L'\0' : static_cast<wchar_t>(L'0' + ficha), L'\0'};
        SetWindowTextW(casillas_[posicion], texto);

        // El hueco se desactiva. Al ganar, se desactivan todas las fichas.
        EnableWindow(casillas_[posicion], ficha != 0 && !terminado);
    }

    // El contador usa texto ASCII. c_str() entrega la cadena que recibe Windows.
    const std::string contador = "Movimientos: " + std::to_string(movimientos_);
    SetWindowTextA(contador_, contador.c_str());
    SetWindowTextW(estado_, mensaje);
}

} // namespace puzzle8
