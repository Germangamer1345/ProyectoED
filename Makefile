.DEFAULT_GOAL := all

# Usa el compilador de MinGW, el estándar C++11 y advertencias de compilación.
CC = gcc
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic
FUENTE = src/main.cpp
CABECERAS = src/tablero.h src/busqueda.h src/modos.h src/puntuaciones.h src/ventana.h
RAYLIB_DIR = raylib-master/src
RAYLIB = $(RAYLIB_DIR)/libraylib.a
FUENTES_RAYLIB = $(wildcard $(RAYLIB_DIR)/*.c $(RAYLIB_DIR)/*.h $(RAYLIB_DIR)/platforms/*.c)
LDLIBS = -lopengl32 -lgdi32 -lwinmm

.DELETE_ON_ERROR:
.PHONY: all
all: 8puzzle.exe

# Usa el Makefile de raylib para generar la biblioteca estática local.
$(RAYLIB): $(FUENTES_RAYLIB) $(RAYLIB_DIR)/Makefile
	$(MAKE) -C "$(RAYLIB_DIR)" PLATFORM=PLATFORM_DESKTOP_GLFW RAYLIB_LIBTYPE=STATIC CC="$(CC)" AR="$(AR)"

8puzzle.exe: $(FUENTE) $(CABECERAS) $(RAYLIB) Makefile
	$(CXX) $(CXXFLAGS) -I"$(RAYLIB_DIR)" $(FUENTE) "$(RAYLIB)" -o $@ -mwindows -static $(LDLIBS)
