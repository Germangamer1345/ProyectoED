# 8-puzzle · Estructuras de Datos II

Juego de escritorio para Windows hecho en C++11 con raylib. Permite jugar en dos niveles, pedir pistas, resolver tableros con una meta elegida y consultar las puntuaciones acumuladas.

## Compilar y ejecutar en Windows

Se requiere MinGW-w64 con `gcc`, `g++`, `ar` y `mingw32-make` en el PATH, un controlador de gráficos compatible con OpenGL y acceso de escritura a la carpeta de ejecución para guardar puntuaciones. El dispositivo de audio es opcional.

En PowerShell, desde esta carpeta, ejecuta lo siguiente.

```powershell
mingw32-make
.\8puzzle.exe
```

El Makefile compila y enlaza raylib a partir del código incluido en `raylib-master`.

## Documentación

- [Manual de usuario](docs/manual.md)
- [Alcance y reglas](docs/alcance.md)
- [Informe del proyecto](docs/informe.pdf)

## Código fuente

El Makefile compila `src/main.cpp`. La implementación de cada módulo está en su cabecera.

| Archivo | Contenido |
| --- | --- |
| `src/main.cpp` | Inicializa la aplicación. |
| `src/tablero.h` | Valida el tablero, aplica las reglas, baraja y calcula la heurística. |
| `src/busqueda.h` | Implementa A* con un montículo mínimo, una tabla hash y los padres de cada nodo. |
| `src/modos.h` | Implementa las clases de juego manual e inteligente. |
| `src/puntuaciones.h` | Guarda, acumula y ordena puntuaciones. |
| `src/ventana.h` | Presenta los menús, administra la entrada y reproduce audio. |

El historial se guarda localmente como `puntuaciones.tsv`. Cada línea almacena el alias, los puntos y la fecha en formato `AAAA-MM-DD`.
