#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
mkdir -p build/tests

g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude \
    src/grafo/grafo.cpp \
    src/consultas/sucesores.cpp \
    src/consultas/progresiones.cpp \
    src/algoritmos/dijkstra.cpp \
    tests/cpp/noemi_test.cpp -o build/tests/noemi_test

build/tests/noemi_test
python3 -m unittest discover -s tests/python -p test_preparar_muestra.py -v
\npython3 -m py_compile \
    scripts/preparar_muestra.py \
    scripts/ejecutar_consulta.py \
    scripts/visualizar_muestra.py
