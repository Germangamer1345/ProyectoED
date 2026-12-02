# 8-puzzle · Estructuras de Datos II

Base del proyecto en C++11. La ventana del modo manual inicia una partida resoluble, permite mover fichas con clic, cuenta los movimientos válidos y avisa cuando se completa el tablero. **Nuevo juego** mezcla las fichas y reinicia el contador.

## Compilar y ejecutar en Windows

Se requiere MinGW con `g++` y `mingw32-make` disponibles en la terminal. En PowerShell, desde esta carpeta, ejecuta:

```powershell
mingw32-make
.\8puzzle.exe
```

También puedes compilar directamente con `g++`:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp src/tablero.cpp src/ventana.cpp -o 8puzzle.exe -mwindows
```

El tablero es independiente de la interfaz. La ventana usa los controles de Windows (Win32).

## Archivos del proyecto

| Archivo | Contenido |
| --- | --- |
| `src/main.cpp` | Inicia la aplicación. |
| `src/tablero.h` y `src/tablero.cpp` | Guarda las nueve casillas en un arreglo y aplica las reglas de movimiento. |
| `src/ventana.h` y `src/ventana.cpp` | Crea los botones y actualiza la partida con cada clic. |
| `Makefile` | Compila el ejecutable en una sola orden. |
| [`docs/alcance.md`](docs/alcance.md) | Borrador de las reglas de los modos y niveles. |

## Aplicación de los apuntes

| Unidad | Uso previsto en el proyecto |
| --- | --- |
| Grafos | Cada configuración es un vértice. Un deslizamiento legal es una arista. Genera vecinos al explorar cada tablero. |
| Montículos | Implementa una cola de prioridad con un montículo mínimo propio para extraer el estado con menor `g + h`. |
| Tablas hash | Usa la configuración completa como clave. Guarda el menor `g` encontrado para cada estado y resuelve las colisiones comparando claves. |
| Árboles | Guarda el índice del nodo padre al crear cada nodo de búsqueda. Sigue los padres desde la meta para reconstruir la secuencia de movimientos. |

## Pendientes de la entrega final

- Implementar A* con distancia Manhattan y las estructuras propias. Usarlo para sugerir una jugada en el modo manual y mostrar la solución paso a paso en el modo inteligente.
- Agregar selección de modo y nivel, captura y validación de tableros, y un aviso cuando el inicio no pueda alcanzar la meta.
- Agregar registro de alias, puntuación y fecha, acumulación por alias, reporte ordenado y efectos de sonido.
- Documentar el uso de las clases, la herencia y el polimorfismo, y las estructuras de datos. Completar el manual de usuario y el informe con portada, resumen, investigación, bitácora, conclusiones y referencias.
