.DEFAULT_GOAL := all

# Usa el compilador de MinGW, el estándar C++11 y advertencias de compilación.
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic
FUENTES = src/main.cpp src/tablero.cpp src/ventana.cpp
CABECERAS = src/tablero.h src/ventana.h

.PHONY: all
all: 8puzzle.exe

# Make recompila si cambia un .cpp o un .h. $@ representa el nombre del ejecutable.
# -mwindows indica que el ejecutable es una aplicación gráfica.
8puzzle.exe: $(FUENTES) $(CABECERAS)
	$(CXX) $(CXXFLAGS) $(FUENTES) -o $@ -mwindows
