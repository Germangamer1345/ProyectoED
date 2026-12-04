#ifndef PUZZLE8_PUNTUACIONES_H
#define PUZZLE8_PUNTUACIONES_H

#include "tablero.h"

#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <limits>
#include <map>
#include <utility>

// Usa solo la API de archivos de Windows para evitar conflictos con raylib.
#include <windef.h>
#include <winbase.h>
#include <winerror.h>

namespace puzzle8 {

struct Jugador {
    std::string alias;
    std::uint64_t puntos;
};

/// Mantiene el historial de partidas en un archivo de texto separado por tabulaciones.
class Puntuaciones {
public:
    /// Usa la ruta indicada o el historial del directorio de ejecución.
    explicit Puntuaciones(std::string archivo = "puntuaciones.tsv");
    /// Devuelve los puntos que se ganan al completar una partida del nivel.
    static int puntosPorNivel(Nivel nivel);
    /// Recorta espacios exteriores y comprueba el formato del alias.
    static bool normalizarAlias(std::string& alias);
    /// Anexa una partida completada y confirma si se guardó.
    bool guardar(std::string alias, Nivel nivel) const;
    /// Agrupa los registros por alias y ordena los totales de mayor a menor.
    bool reporte(std::vector<Jugador>& jugadores) const;

private:
    std::string archivo_;
};

namespace puntuaciones_detalle {

/// Reconoce las letras y dígitos que admite el alias, incluidos acentos latinos.
inline bool caracterAlias(const std::string& alias, std::size_t& i) {
    const auto byte = static_cast<unsigned char>(alias[i]);
    if ((byte >= 'A' && byte <= 'Z') || (byte >= 'a' && byte <= 'z') ||
        (byte >= '0' && byte <= '9') || byte == ' ' || byte == '-' || byte == '_') {
        return true;
    }
    if (byte == 0xc3 && i + 1 < alias.size()) {
        const auto segundo = static_cast<unsigned char>(alias[i + 1]);
        if (segundo >= 0x80 && segundo <= 0xbf && segundo != 0x97 && segundo != 0xb7) {
            ++i;
            return true;
        }
    }
    return false;
}

/// Valida el formato ISO de fecha que escribe el historial.
inline bool fechaValida(const std::string& fecha) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < fecha.size(); ++i) {
        if (i != 4 && i != 7 && (fecha[i] < '0' || fecha[i] > '9')) {
            return false;
        }
    }
    const int mes = 10 * (fecha[5] - '0') + fecha[6] - '0';
    const int dia = 10 * (fecha[8] - '0') + fecha[9] - '0';
    return mes >= 1 && mes <= 12 && dia >= 1 && dia <= 31;
}

/// Anexa un registro con acceso exclusivo y revierte una escritura incompleta.
inline bool anexar(const std::string& archivo, const std::string& registro) {
    const HANDLE salida = CreateFileA(archivo.c_str(), GENERIC_READ | GENERIC_WRITE,
                                      0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (salida == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER cero{};
    LARGE_INTEGER original{};
    bool correcto = SetFilePointerEx(salida, cero, &original, FILE_END) != 0;
    std::string linea = registro;
    if (correcto && original.QuadPart > 0) {
        LARGE_INTEGER anterior = original;
        --anterior.QuadPart;
        char ultimo = '\n';
        DWORD leidos = 0;
        correcto = SetFilePointerEx(salida, anterior, nullptr, FILE_BEGIN) &&
                   ReadFile(salida, &ultimo, 1, &leidos, nullptr) && leidos == 1;
        if (correcto && ultimo != '\n') {
            linea.insert(linea.begin(), '\n');
        }
    }
    if (correcto) {
        const auto longitud = static_cast<DWORD>(linea.size());
        DWORD escritos = 0;
        correcto = WriteFile(salida, linea.data(), longitud, &escritos, nullptr) &&
                   escritos == longitud && FlushFileBuffers(salida);
        if (!correcto && SetFilePointerEx(salida, original, nullptr, FILE_BEGIN)) {
            SetEndOfFile(salida);
        }
    }
    CloseHandle(salida);
    return correcto;
}

} // namespace puntuaciones_detalle

inline Puntuaciones::Puntuaciones(std::string archivo) : archivo_(std::move(archivo)) {}

inline int Puntuaciones::puntosPorNivel(Nivel nivel) {
    return nivel == Nivel::Avanzado ? 20 : 10;
}

inline bool Puntuaciones::normalizarAlias(std::string& alias) {
    const std::size_t inicio = alias.find_first_not_of(' ');
    if (inicio == std::string::npos) {
        return false;
    }
    alias = alias.substr(inicio, alias.find_last_not_of(' ') - inicio + 1);
    int caracteres = 0;
    for (std::size_t i = 0; i < alias.size(); ++i) {
        if (++caracteres > 20 || !puntuaciones_detalle::caracterAlias(alias, i)) {
            return false;
        }
    }
    return true;
}

inline bool Puntuaciones::guardar(std::string alias, Nivel nivel) const {
    if (!normalizarAlias(alias)) {
        return false;
    }
    const std::time_t ahora = std::time(nullptr);
    const std::tm* local = std::localtime(&ahora);
    char fecha[11];
    if (!local || std::strftime(fecha, sizeof(fecha), "%Y-%m-%d", local) == 0) {
        return false;
    }
    return puntuaciones_detalle::anexar(archivo_, alias + '\t' + std::to_string(puntosPorNivel(nivel)) +
                            '\t' + fecha + '\n');
}

inline bool Puntuaciones::reporte(std::vector<Jugador>& jugadores) const {
    jugadores.clear();
    std::ifstream entrada(archivo_);
    if (!entrada) {
        if (GetFileAttributesA(archivo_.c_str()) != INVALID_FILE_ATTRIBUTES) {
            return false;
        }
        return GetLastError() == ERROR_FILE_NOT_FOUND;
    }

    std::map<std::string, std::uint64_t> totales;
    std::string linea;
    while (std::getline(entrada, linea)) {
        const std::size_t primero = linea.find('\t');
        const std::size_t segundo = primero == std::string::npos
            ? std::string::npos : linea.find('\t', primero + 1);
        if (segundo == std::string::npos || !puntuaciones_detalle::fechaValida(linea.substr(segundo + 1))) {
            continue;
        }
        std::string alias = linea.substr(0, primero);
        const std::string puntos = linea.substr(primero + 1, segundo - primero - 1);
        if (normalizarAlias(alias) && (puntos == "10" || puntos == "20")) {
            const unsigned int suma = puntos == "20" ? 20 : 10;
            auto& total = totales[alias];
            if (total <= std::numeric_limits<std::uint64_t>::max() - suma) {
                total += suma;
            }
        }
    }
    if (!entrada.eof() || entrada.bad()) {
        return false;
    }
    for (const auto& total : totales) {
        jugadores.push_back({total.first, total.second});
    }
    std::sort(jugadores.begin(), jugadores.end(), [](const Jugador& a, const Jugador& b) {
        return a.puntos != b.puntos ? a.puntos > b.puntos : a.alias < b.alias;
    });
    return true;
}

} // namespace puzzle8

#endif
