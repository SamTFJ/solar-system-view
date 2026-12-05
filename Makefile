# Makefile do Tour pelo Sistema Solar
# Uso: make (compila), make run (compila e executa), make clean (apaga o build)

CXX      ?= g++
# -Isrc: os includes usam o caminho a partir de src/ (ex.: "objects/astro.h").
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc

# Detecta o sistema operacional para escolher as bibliotecas certas.
UNAME := $(shell uname -s)
ifeq ($(OS),Windows_NT)
    # Windows (MSYS2/MinGW): freeglut + OpenGL do sistema; winmm toca a música.
    # _USE_MATH_DEFINES traz o M_PI; NOMINMAX evita as macros min/max do windows.h.
    CXXFLAGS += -D_USE_MATH_DEFINES -DNOMINMAX
    LDLIBS   := -lfreeglut -lglu32 -lopengl32 -lwinmm
    EXE      := .exe
else ifeq ($(UNAME),Darwin)
    # macOS: OpenGL e GLUT da Apple (frameworks do sistema).
    # GL_SILENCE_DEPRECATION esconde os avisos de "OpenGL obsoleto" da Apple.
    CXXFLAGS += -DGL_SILENCE_DEPRECATION
    LDLIBS   := -framework OpenGL -framework GLUT
else
    # Linux: freeglut + Mesa (pacotes freeglut3-dev / mesa-common-dev).
    LDLIBS   := -lGL -lGLU -lglut -lm
endif

# main.cpp, interface.cpp e as pastas objects/ (com objects/planets/) e logic/
SRC    := $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)
BUILD  := build
TARGET := sistema-solar$(EXE)

OBJ    := $(SRC:src/%.cpp=$(BUILD)/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDLIBS)

$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

-include $(OBJ:.o=.d)

.PHONY: all run clean
