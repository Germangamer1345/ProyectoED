#ifndef PUZZLE8_VENTANA_H
#define PUZZLE8_VENTANA_H

#include "modos.h"
#include "puntuaciones.h"
#include "raylib.h"

#include <cstddef>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <utility>

namespace puzzle8 {

/// Presenta el juego, traduce los controles y enlaza los modos con el historial.
class Ventana {
public:
    /// Abre la ventana, procesa las entradas y libera los recursos al salir.
    int ejecutar();

private:
    enum : int {
        ancho = 800, alto = 650,
        tableroX = 55, tableroY = 180, tamanoFicha = 96, separacionFichas = 8,
        filasPorPagina = 6
    };

    enum class Pantalla { Menu, Manual, Captura, Solucion, Reporte };
    enum class Accion {
        Ninguna, Menu, Manual, Inteligente, Basico, Avanzado, Reporte, Salir, Sonido,
        Nueva, Pista, Alias, Guardar, Aleatorio, Capturado, Inicio, Meta, Resolver,
        Configurar, Anterior, Siguiente, PaginaAnterior, PaginaSiguiente, Ficha = 100
    };

    struct Control {
        Accion accion;
        Rectangle area;
        std::string texto;
        bool habilitado = true;
        bool seleccionado = false;
        bool campo = false;

        /// Describe un botón, campo editable o ficha que puede recibir el foco.
        Control(Accion id, Rectangle rect, std::string etiqueta, bool activo = true,
                bool marcado = false, bool editable = false);
    };

    static const char* nombreNivel(Nivel nivel);
    static void caja(Rectangle area, Color color);
    static void centrado(const char* texto, Rectangle area, int tamano, Color color);
    static Rectangle areaFicha(int posicion, float x, float y, float tamano, float separacion);
    static bool tableroCapturado(const std::string& texto, Tablero& tablero);
    static std::string formatearCaptura(const std::string& texto);
    static Sound crearEfecto(float frecuencia, float armonia, float duracion);

    /// Crea los controles visibles y decide cuáles pueden activarse.
    std::vector<Control> controles() const;
    /// Enruta clics, navegación por teclado y escritura de campos.
    void procesarEntrada(const std::vector<Control>& controles);
    /// Ejecuta una acción del menú, de un modo o del reporte.
    void activar(Accion accion);
    /// Lee los caracteres y aplica edición según el campo enfocado.
    void editarCampo(std::string& valor, bool esAlias);
    /// Cambia la pantalla y restablece el foco y el mensaje.
    void mostrar(Pantalla pantalla);
    /// Inicia una partida manual con el nivel seleccionado.
    void nuevaPartida();
    /// Prepara los campos del modo inteligente.
    void abrirCaptura();
    /// Valida los campos, obtiene el inicio y solicita la solución.
    void resolverCaptura();
    /// Guarda la puntuación de la partida una sola vez.
    void guardarPuntuacion();

    /// Carga el PNG opcional desde la carpeta del ejecutable.
    void cargarImagenDeFondo();
    /// Dibuja el fondo de la pantalla y oscurece la imagen si está disponible.
    void dibujarFondo() const;
    /// Dibuja la pantalla activa y sus controles.
    void dibujar(const std::vector<Control>& controles) const;
    /// Dibuja el tablero principal o una vista reducida de la meta.
    void dibujarTablero(const Tablero& tablero, float x, float y, float ficha,
                        float separacion, int pista) const;
    /// Dibuja el estado de la partida manual y de su puntuación.
    void dibujarManual() const;
    /// Dibuja la meta y el estado de la reproducción.
    void dibujarSolucion() const;
    /// Dibuja la página de jugadores del reporte.
    void dibujarReporte() const;
    /// Crea los efectos de audio y permite jugar si el dispositivo no está disponible.
    void iniciarAudio();
    /// Libera el dispositivo y los sonidos cargados.
    void cerrarAudio();
    /// Reproduce un efecto si el sonido está habilitado.
    void sonar(Sound efecto) const;

    const Color fondo{21, 27, 39, 255};
    const Color panel{30, 40, 55, 255};
    const Color hueco{15, 21, 32, 255};
    const Color boton{55, 72, 96, 255};
    const Color resaltado{74, 99, 132, 255};
    const Color claro{244, 247, 250, 255};
    const Color secundario{181, 197, 215, 255};
    const Color acento{113, 228, 203, 255};

    Pantalla pantalla_ = Pantalla::Menu;
    Accion foco_ = Accion::Ninguna;
    Nivel nivel_ = Nivel::Basico;
    ModoManual manual_;
    ModoInteligente inteligente_;
    ModoJuego* modo_ = nullptr;
    Puntuaciones puntuaciones_;
    std::vector<Jugador> jugadores_;
    std::size_t pagina_ = 0;
    std::string estado_;
    std::string alias_;
    std::string inicio_;
    std::string meta_;
    int pista_ = -1;
    bool guardado_ = false;
    bool aleatorio_ = true;
    bool salir_ = false;
    bool audio_ = false;
    bool silenciado_ = false;
    Texture2D imagenDeFondo_{};
    Sound mover_{};
    Sound completar_{};
};

/// Devuelve el rótulo visible del nivel elegido.
inline const char* Ventana::nombreNivel(Nivel nivel) {
    return nivel == Nivel::Avanzado ? "Avanzado" : u8"Básico";
}

/// Dibuja un rectángulo con esquinas suaves.
inline void Ventana::caja(Rectangle area, Color color) {
    DrawRectangleRounded(area, 0.16f, 8, color);
}

/// Centra un rótulo dentro de su control.
inline void Ventana::centrado(const char* texto, Rectangle area, int tamano, Color color) {
    const int x = static_cast<int>(area.x + (area.width - MeasureText(texto, tamano)) / 2);
    const int y = static_cast<int>(area.y + (area.height - tamano) / 2);
    DrawText(texto, x, y, tamano, color);
}

/// Obtiene el área de una casilla de cualquier tamaño en un tablero 3 × 3.
inline Rectangle Ventana::areaFicha(int posicion, float x, float y, float tamano, float separacion) {
    const float paso = tamano + separacion;
    return {x + (posicion % Tablero::lado) * paso, y + (posicion / Tablero::lado) * paso,
            tamano, tamano};
}

/// Lee nueve dígitos de una captura y delega la validación de fichas al tablero.
inline bool Ventana::tableroCapturado(const std::string& texto, Tablero& tablero) {
    if (texto.size() != Tablero::cantidadCasillas) {
        return false;
    }
    Tablero::Casillas casillas{};
    for (int i = 0; i < Tablero::cantidadCasillas; ++i) {
        casillas[i] = texto[i] - '0';
    }
    return tablero.configurar(casillas);
}

/// Espacia la secuencia capturada para que sean visibles las nueve posiciones.
inline std::string Ventana::formatearCaptura(const std::string& texto) {
    std::string formato;
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (i > 0) {
            formato += i % Tablero::lado == 0 ? "   /   " : " ";
        }
        formato += texto[i];
    }
    return formato;
}

/// Genera una nota o un acorde breve con ataque y caída suaves.
inline Sound Ventana::crearEfecto(float frecuencia, float armonia, float duracion) {
    constexpr int frecuenciaMuestreo = 22050;
    constexpr float circulo = 6.283185307f;
    std::vector<short> muestras(static_cast<std::size_t>(frecuenciaMuestreo * duracion));
    for (std::size_t i = 0; i < muestras.size(); ++i) {
        const float t = static_cast<float>(i) / frecuenciaMuestreo;
        const float ataque = std::min(t / 0.008f, 1.0f);
        const float caida = 1.0f - t / duracion;
        const float onda = std::sin(circulo * frecuencia * t) +
                           armonia * std::sin(circulo * frecuencia * 1.5f * t);
        muestras[i] = static_cast<short>(6000.0f * ataque * caida * caida * onda);
    }
    const Wave onda{static_cast<unsigned int>(muestras.size()), frecuenciaMuestreo,
                    16, 1, muestras.data()};
    return LoadSoundFromWave(onda);
}

inline Ventana::Control::Control(Accion id, Rectangle rect, std::string etiqueta, bool activo,
                          bool marcado, bool editable)
    : accion(id), area(rect), texto(std::move(etiqueta)), habilitado(activo),
      seleccionado(marcado), campo(editable) {}

inline int Ventana::ejecutar() {
    InitWindow(ancho, alto, "8-puzzle");
    if (!IsWindowReady()) {
        return 1;
    }
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    cargarImagenDeFondo();
    iniciarAudio();
    while (!salir_ && !WindowShouldClose()) {
        procesarEntrada(controles());
        dibujar(controles());
    }
    cerrarAudio();
    if (IsTextureValid(imagenDeFondo_)) {
        UnloadTexture(imagenDeFondo_);
        imagenDeFondo_ = {};
    }
    CloseWindow();
    return 0;
}

inline void Ventana::cargarImagenDeFondo() {
    const std::string ruta = std::string(GetApplicationDirectory()) + "fondo.png";
    if (FileExists(ruta.c_str())) {
        imagenDeFondo_ = LoadTexture(ruta.c_str());
        if (IsTextureValid(imagenDeFondo_)) {
            SetTextureFilter(imagenDeFondo_, TEXTURE_FILTER_BILINEAR);
        }
    }
}

inline void Ventana::dibujarFondo() const {
    ClearBackground(fondo);
    if (!IsTextureValid(imagenDeFondo_)) {
        return;
    }

    // Cubre toda la ventana con un recorte centrado para conservar la proporción.
    const float escala = std::max(static_cast<float>(ancho) / imagenDeFondo_.width,
                                  static_cast<float>(alto) / imagenDeFondo_.height);
    const float anchoRecorte = ancho / escala;
    const float altoRecorte = alto / escala;
    const Rectangle recorte{(imagenDeFondo_.width - anchoRecorte) / 2,
                            (imagenDeFondo_.height - altoRecorte) / 2,
                            anchoRecorte, altoRecorte};
    DrawTexturePro(imagenDeFondo_, recorte, {0, 0, ancho, alto}, {0, 0}, 0, WHITE);
    DrawRectangle(0, 0, ancho, alto, ColorAlpha(fondo, 0.78f));
}

inline std::vector<Ventana::Control> Ventana::controles() const {
    std::vector<Control> lista;
    if (pantalla_ != Pantalla::Menu) {
        lista.emplace_back(Accion::Menu, Rectangle{55, 30, 107, 39}, u8"Menú");
    }
    lista.emplace_back(Accion::Sonido, Rectangle{590, 30, 155, 39},
                       audio_ ? (silenciado_ ? "Sonido apagado" : "Sonido activo") : "Sin audio",
                       audio_);
    switch (pantalla_) {
    case Pantalla::Menu:
        lista.emplace_back(Accion::Basico, Rectangle{198, 230, 191, 44}, u8"Básico",
                           true, nivel_ == Nivel::Basico);
        lista.emplace_back(Accion::Avanzado, Rectangle{411, 230, 191, 44}, "Avanzado",
                           true, nivel_ == Nivel::Avanzado);
        lista.emplace_back(Accion::Manual, Rectangle{198, 316, 404, 50}, "Jugar en modo manual");
        lista.emplace_back(Accion::Inteligente, Rectangle{198, 378, 404, 50}, "Resolver en modo inteligente");
        lista.emplace_back(Accion::Reporte, Rectangle{198, 458, 404, 44}, "Ver puntuaciones");
        lista.emplace_back(Accion::Salir, Rectangle{345, 520, 110, 37}, "Salir");
        break;

    case Pantalla::Manual:
        for (int i = 0; i < Tablero::cantidadCasillas; ++i) {
            if (!manual_.resuelto() && manual_.tablero().fichaEn(i) != 0) {
                lista.emplace_back(static_cast<Accion>(static_cast<int>(Accion::Ficha) + i),
                                   areaFicha(i, tableroX, tableroY, tamanoFicha, separacionFichas), "");
            }
        }
        lista.emplace_back(Accion::Pista, Rectangle{55, 518, 128, 44}, "Pedir pista", !manual_.resuelto());
        lista.emplace_back(Accion::Nueva, Rectangle{195, 518, 164, 44}, "Nuevo juego");
        if (manual_.resuelto() && !guardado_) {
            lista.emplace_back(Accion::Alias, Rectangle{425, 346, 297, 44}, alias_,
                               true, false, true);
            lista.emplace_back(Accion::Guardar, Rectangle{425, 410, 214, 40}, "Guardar puntos");
        }
        break;

    case Pantalla::Captura:
        lista.emplace_back(Accion::Aleatorio, Rectangle{55, 208, 192, 42}, "Inicio aleatorio",
                           true, aleatorio_);
        lista.emplace_back(Accion::Capturado, Rectangle{261, 208, 192, 42}, "Capturar inicio",
                           true, !aleatorio_);
        if (!aleatorio_) {
            lista.emplace_back(Accion::Inicio, Rectangle{55, 304, 477, 49}, formatearCaptura(inicio_),
                               true, false, true);
        }
        lista.emplace_back(Accion::Meta, Rectangle{55, 413, 477, 49}, formatearCaptura(meta_),
                           true, false, true);
        lista.emplace_back(Accion::Resolver, Rectangle{55, 518, 176, 44}, "Buscar solución");
        break;

    case Pantalla::Solucion:
        lista.emplace_back(Accion::Anterior, Rectangle{55, 518, 139, 44}, "Anterior",
                           inteligente_.paso() > 0);
        lista.emplace_back(Accion::Siguiente, Rectangle{207, 518, 152, 44}, "Siguiente",
                           inteligente_.paso() < inteligente_.totalPasos());
        lista.emplace_back(Accion::Configurar, Rectangle{415, 518, 182, 44}, "Cambiar tableros");
        break;

    case Pantalla::Reporte:
        lista.emplace_back(Accion::PaginaAnterior, Rectangle{55, 544, 154, 42}, "Anterior",
                           pagina_ > 0);
        lista.emplace_back(Accion::PaginaSiguiente, Rectangle{591, 544, 154, 42}, "Siguiente",
                           (pagina_ + 1) * filasPorPagina < jugadores_.size());
        break;
    }
    return lista;
}

inline void Ventana::mostrar(Pantalla pantalla) {
    pantalla_ = pantalla;
    foco_ = Accion::Ninguna;
    estado_.clear();
}

inline void Ventana::nuevaPartida() {
    modo_ = &manual_;
    modo_->reiniciar(nivel_);
    pista_ = -1;
    guardado_ = false;
    mostrar(Pantalla::Manual);
}

inline void Ventana::abrirCaptura() {
    modo_ = &inteligente_;
    modo_->reiniciar(nivel_);
    aleatorio_ = true;
    inicio_ = "123456708";
    meta_ = "123456780";
    mostrar(Pantalla::Captura);
}

inline void Ventana::resolverCaptura() {
    Tablero meta;
    if (!tableroCapturado(meta_, meta)) {
        foco_ = Accion::Meta;
        estado_ = u8"La meta debe contener las fichas del 0 al 8, sin repetir.";
        return;
    }
    Tablero inicio;
    if (aleatorio_) {
        inicio = inteligente_.inicioAleatorio(meta);
    } else if (!tableroCapturado(inicio_, inicio)) {
        foco_ = Accion::Inicio;
        estado_ = u8"El inicio debe contener las fichas del 0 al 8, sin repetir.";
        return;
    }
    if (!inteligente_.preparar(inicio, meta)) {
        estado_ = u8"Sin solución. El tablero inicial no puede alcanzar esa meta.";
        return;
    }
    mostrar(Pantalla::Solucion);
}

inline void Ventana::guardarPuntuacion() {
    if (!manual_.resuelto() || guardado_) {
        return;
    }
    if (!Puntuaciones::normalizarAlias(alias_)) {
        foco_ = Accion::Alias;
        estado_ = u8"Escribe de 1 a 20 caracteres: letras, números, espacios, guion o guion bajo.";
    } else if (!puntuaciones_.guardar(alias_, nivel_)) {
        estado_ = u8"No se pudo guardar la puntuación. Puedes volver a intentarlo.";
    } else {
        guardado_ = true;
        foco_ = Accion::Nueva;
        estado_ = u8"Puntuación guardada.";
    }
}

inline void Ventana::activar(Accion accion) {
    const int posicion = static_cast<int>(accion) - static_cast<int>(Accion::Ficha);
    if (posicion >= 0) {
        if (!manual_.jugar(posicion)) {
            estado_ = "Elige una ficha que comparta un lado con el hueco.";
            return;
        }
        pista_ = -1;
        estado_.clear();
        if (manual_.resuelto()) {
            foco_ = Accion::Alias;
            sonar(completar_);
        } else {
            sonar(mover_);
        }
        return;
    }

    switch (accion) {
    case Accion::Menu: mostrar(Pantalla::Menu); break;
    case Accion::Manual:
    case Accion::Nueva: nuevaPartida(); break;
    case Accion::Inteligente: abrirCaptura(); break;
    case Accion::Configurar: mostrar(Pantalla::Captura); break;
    case Accion::Basico: nivel_ = Nivel::Basico; break;
    case Accion::Avanzado: nivel_ = Nivel::Avanzado; break;
    case Accion::Salir: salir_ = true; break;
    case Accion::Sonido: silenciado_ = !silenciado_; break;
    case Accion::Reporte:
        mostrar(Pantalla::Reporte);
        pagina_ = 0;
        if (!puntuaciones_.reporte(jugadores_)) {
            estado_ = u8"No se pudo leer el historial de puntuaciones.";
        }
        break;
    case Accion::Pista:
        pista_ = manual_.sugerir();
        if (pista_ >= 0) {
            estado_ = "Mueve la ficha " + std::to_string(manual_.tablero().fichaEn(pista_)) + ".";
        }
        break;
    case Accion::Guardar: guardarPuntuacion(); break;
    case Accion::Aleatorio:
    case Accion::Capturado:
        aleatorio_ = accion == Accion::Aleatorio;
        estado_.clear();
        break;
    case Accion::Resolver: resolverCaptura(); break;
    case Accion::Anterior:
    case Accion::Siguiente:
        if (inteligente_.desplazar(accion == Accion::Siguiente ? 1 : -1)) {
            sonar(inteligente_.paso() == inteligente_.totalPasos() ? completar_ : mover_);
        }
        break;
    case Accion::PaginaAnterior: --pagina_; break;
    case Accion::PaginaSiguiente: ++pagina_; break;
    default: break;
    }
}

inline void Ventana::editarCampo(std::string& valor, bool esAlias) {
    if (IsKeyPressed(KEY_DELETE) ||
        (IsKeyPressed(KEY_A) && (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)))) {
        valor.clear();
        estado_.clear();
    }
    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !valor.empty()) {
        std::size_t i = valor.size() - 1;
        while (i > 0 && (static_cast<unsigned char>(valor[i]) & 0xc0) == 0x80) {
            --i;
        }
        valor.erase(i);
        estado_.clear();
    }
    for (int codigo = GetCharPressed(); codigo != 0; codigo = GetCharPressed()) {
        if (!esAlias && codigo >= '0' && codigo <= '9' &&
            valor.size() < Tablero::cantidadCasillas) {
            valor += static_cast<char>(codigo);
            estado_.clear();
        } else if (esAlias && GetCodepointCount(valor.c_str()) < 20 && codigo >= ' ') {
            int longitud = 0;
            const char* bytes = CodepointToUTF8(codigo, &longitud);
            valor.append(bytes, longitud);
            estado_.clear();
        }
    }
}

inline void Ventana::procesarEntrada(const std::vector<Control>& lista) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (pantalla_ == Pantalla::Menu) {
            salir_ = true;
        } else {
            mostrar(Pantalla::Menu);
        }
        return;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        foco_ = Accion::Ninguna;
        for (const Control& control : lista) {
            if (control.habilitado && CheckCollisionPointRec(GetMousePosition(), control.area)) {
                foco_ = control.accion;
                if (!control.campo) {
                    activar(foco_);
                }
                return;
            }
        }
    }

    if (IsKeyPressed(KEY_TAB)) {
        const bool atras = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
        std::vector<Accion> disponibles;
        for (const auto& control : lista) {
            if (control.habilitado) {
                disponibles.push_back(control.accion);
            }
        }
        if (!disponibles.empty()) {
            const auto actual = std::find(disponibles.begin(), disponibles.end(), foco_);
            const auto cantidad = static_cast<int>(disponibles.size());
            const auto indice = actual == disponibles.end() ? (atras ? 0 : -1)
                : static_cast<int>(actual - disponibles.begin());
            foco_ = disponibles[(indice + (atras ? -1 : 1) + cantidad) % cantidad];
        }
    }

    const bool enter = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
    for (const Control& control : lista) {
        if (!control.habilitado || control.accion != foco_) {
            continue;
        }
        if (control.campo) {
            if (foco_ == Accion::Alias) {
                editarCampo(alias_, true);
                if (enter) {
                    guardarPuntuacion();
                }
            } else {
                editarCampo(foco_ == Accion::Inicio ? inicio_ : meta_, false);
                if (enter) {
                    resolverCaptura();
                }
            }
        } else if (enter || IsKeyPressed(KEY_SPACE)) {
            activar(foco_);
        }
        return;
    }
}

inline void Ventana::dibujarTablero(const Tablero& tablero, float x, float y, float ficha,
                            float separacion, int sugerencia) const {
    const float lado = Tablero::lado * ficha + (Tablero::lado - 1) * separacion;
    caja({x - 7, y - 7, lado + 14, lado + 14}, panel);
    for (int i = 0; i < Tablero::cantidadCasillas; ++i) {
        const Rectangle area = areaFicha(i, x, y, ficha, separacion);
        const int numero = tablero.fichaEn(i);
        const Color color = i == sugerencia ? acento : (numero == 0 ? hueco : boton);
        caja(area, color);
        if (numero != 0) {
            centrado(TextFormat("%d", numero), area, static_cast<int>(ficha * 0.49f),
                     i == sugerencia ? fondo : claro);
        }
    }
}

inline void Ventana::dibujarManual() const {
    caja({400, tableroY - 7, 345, 318}, panel);
    DrawText("Movimientos", 425, 202, 18, secundario);
    DrawText(TextFormat("%u", manual_.movimientos()), 425, 229, 48, claro);
    if (manual_.resuelto()) {
        if (guardado_) {
            DrawText(u8"¡Partida completada!", 425, 307, 23, acento);
            DrawText("Tus puntos ya están en el reporte.", 425, 350, 16, secundario);
        } else {
            DrawText(TextFormat(u8"¡Ganaste %d puntos!", Puntuaciones::puntosPorNivel(nivel_)),
                     425, 292, 23, acento);
            DrawText("Alias", 425, 323, 16, secundario);
        }
    } else {
        DrawText("Mueve una ficha junto al hueco.", 425, 308, 18, secundario);
        DrawText("Meta", 428, 351, 16, secundario);
        dibujarTablero(Tablero(), 432, 379, 29, 4, -1);
    }
}

inline void Ventana::dibujarSolucion() const {
    caja({400, tableroY - 7, 345, 318}, panel);
    DrawText(TextFormat("Paso %d de %d", static_cast<int>(inteligente_.paso()),
                        static_cast<int>(inteligente_.totalPasos())), 425, 207, 29, claro);
    const int siguiente = inteligente_.siguienteFicha();
    const char* mensaje = inteligente_.totalPasos() == 0 ? "El inicio ya coincide con la meta."
        : siguiente == 0 ? "Llegaste a la meta." : TextFormat(u8"Próxima ficha: %d", siguiente);
    DrawText(mensaje, 425, 255, 18, secundario);
    DrawText("Meta", 427, 303, 17, secundario);
    dibujarTablero(inteligente_.meta(), 430, 338, 42, 5, -1);
}

inline void Ventana::dibujarReporte() const {
    DrawText("Alias", 74, 172, 17, secundario);
    DrawText("Puntos acumulados", 569, 172, 17, secundario);
    if (jugadores_.empty() && estado_.empty()) {
        DrawText(u8"Todavía no hay partidas registradas.", 74, 235, 22, claro);
    }
    const std::size_t inicio = pagina_ * filasPorPagina;
    const std::size_t fin = std::min(inicio + filasPorPagina, jugadores_.size());
    for (std::size_t i = inicio; i < fin; ++i) {
        const int y = 207 + static_cast<int>(i - inicio) * 51;
        caja({55, static_cast<float>(y), 690, 43}, panel);
        DrawText(jugadores_[i].alias.c_str(), 74, y + 12, 20, claro);
        const std::string puntos = std::to_string(jugadores_[i].puntos);
        DrawText(puntos.c_str(), 725 - MeasureText(puntos.c_str(), 20), y + 12, 20, acento);
    }
    if (!jugadores_.empty()) {
        const std::size_t paginas = (jugadores_.size() - 1) / filasPorPagina + 1;
        centrado(TextFormat(u8"Página %d de %d", static_cast<int>(pagina_ + 1),
                            static_cast<int>(paginas)), {220, 544, 360, 42}, 17, secundario);
    }
}

inline void Ventana::dibujar(const std::vector<Control>& lista) const {
    BeginDrawing();
    dibujarFondo();
    switch (pantalla_) {
    case Pantalla::Menu:
        centrado("8-puzzle", {0, 89, ancho, 75}, 60, claro);
        DrawText("Nivel", 198, 197, 19, secundario);
        break;
    case Pantalla::Manual:
    case Pantalla::Solucion:
        DrawText(modo_->nombre(), 55, 95, 34, claro);
        DrawText(nombreNivel(nivel_), 55, 140, 18, secundario);
        dibujarTablero(modo_->tablero(), tableroX, tableroY, tamanoFicha, separacionFichas,
                       pantalla_ == Pantalla::Manual ? pista_ : -1);
        if (pantalla_ == Pantalla::Manual) {
            dibujarManual();
        } else {
            dibujarSolucion();
        }
        break;
    case Pantalla::Captura:
        DrawText(modo_->nombre(), 55, 95, 34, claro);
        DrawText(u8"Escribe las fichas por filas. Usa 0 para el hueco.", 55, 145, 20, secundario);
        DrawText("Tablero inicial", 55, 274, 18, secundario);
        if (aleatorio_) {
            const std::string texto = std::string("Se generará a partir de la meta. Nivel ") +
                                      nombreNivel(nivel_) + ".";
            DrawText(texto.c_str(), 55, 320, 18, claro);
        }
        DrawText("Tablero meta", 55, 383, 18, secundario);
        break;
    case Pantalla::Reporte:
        DrawText("Reporte de jugadores", 55, 95, 34, claro);
        dibujarReporte();
        break;
    }

    for (const Control& control : lista) {
        const bool enfocado = control.habilitado && control.accion == foco_;
        const bool sobre = control.habilitado && CheckCollisionPointRec(GetMousePosition(), control.area);
        if (static_cast<int>(control.accion) < static_cast<int>(Accion::Ficha)) {
            const Color relleno = control.campo ? hueco :
                (control.seleccionado ? acento : (!control.habilitado ? panel : (sobre ? resaltado : boton)));
            caja(control.area, relleno);
            const Color texto = control.seleccionado ? fondo : (control.habilitado ? claro : secundario);
            if (control.campo) {
                const char* valor = control.texto.empty() ? (control.accion == Accion::Alias
                    ? "Escribe tu alias" : u8"Ej. 1 2 3 / 4 5 6 / 7 8 0") : control.texto.c_str();
                int tamano = 20;
                while (tamano > 12 && MeasureText(valor, tamano) > control.area.width - 22) {
                    --tamano;
                }
                DrawText(valor, static_cast<int>(control.area.x) + 11,
                         static_cast<int>(control.area.y + (control.area.height - tamano) / 2),
                         tamano, control.texto.empty() ? secundario : texto);
            } else {
                centrado(control.texto.c_str(), control.area, 17, texto);
            }
        }
        if (enfocado || sobre) {
            DrawRectangleRoundedLinesEx(control.area, 0.16f, 8, enfocado ? 2 : 1, claro);
        }
    }
    if (!estado_.empty()) {
        DrawText(estado_.c_str(), 55, 606, 17, acento);
    }
    EndDrawing();
}

inline void Ventana::iniciarAudio() {
    InitAudioDevice();
    audio_ = IsAudioDeviceReady();
    if (audio_) {
        mover_ = crearEfecto(540.0f, 0.0f, 0.09f);
        completar_ = crearEfecto(660.0f, 0.6f, 0.28f);
    }
}

inline void Ventana::cerrarAudio() {
    if (audio_) {
        if (IsSoundValid(mover_)) {
            UnloadSound(mover_);
        }
        if (IsSoundValid(completar_)) {
            UnloadSound(completar_);
        }
        CloseAudioDevice();
    }
}

inline void Ventana::sonar(Sound efecto) const {
    if (audio_ && !silenciado_ && IsSoundValid(efecto)) {
        PlaySound(efecto);
    }
}

} // namespace puzzle8

#endif
