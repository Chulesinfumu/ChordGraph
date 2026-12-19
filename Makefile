CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPP_SOURCES := $(shell find src -type f -name '*.cpp' -print 2>/dev/null)
TARGET := build/chordgraph

.PHONY: all clean test help

all:
	@if [ -z "$(CPP_SOURCES)" ]; then \
		echo "ChordGraph: todavía no hay fuentes C++ para compilar."; \
		echo "La implementación se incorporará en los issues del proyecto."; \
	else \
		mkdir -p build && $(CXX) $(CXXFLAGS) -Iinclude $(CPP_SOURCES) -o $(TARGET); \
	fi

test:
	@if [ -x tests/run_tests.sh ]; then \
		tests/run_tests.sh; \
	else \
		echo "Pruebas pendientes: todavía no se ha incorporado la suite automatizada."; \
	fi

clean:
	rm -rf build

help:
	@echo "Objetivos disponibles:"
	@echo "  make       Compilar cuando existan fuentes C++"
	@echo "  make test  Ejecutar la suite cuando esté disponible"
	@echo "  make clean Eliminar artefactos de compilación"
