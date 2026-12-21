#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build/tests"
CXX="${CXX:-g++}"
CXXFLAGS="${CXXFLAGS:--std=c++17 -Wall -Wextra -Wpedantic -O2}"

mkdir -p "$BUILD_DIR"

"$CXX" $CXXFLAGS -I"$ROOT_DIR/include" \
    "$ROOT_DIR/src/grafo/grafo.cpp" \
    "$ROOT_DIR/tests/cpp/grafo_test.cpp" \
    -o "$BUILD_DIR/grafo_test"

"$BUILD_DIR/grafo_test"
echo "Pruebas del grafo superadas."

"$CXX" $CXXFLAGS -I"$ROOT_DIR/include" \
    "$ROOT_DIR/src/grafo/grafo.cpp" \
    "$ROOT_DIR/src/grafo/cargador.cpp" \
    "$ROOT_DIR/tests/cpp/cargador_test.cpp" \
    -o "$BUILD_DIR/cargador_test"

"$BUILD_DIR/cargador_test" \
    "$ROOT_DIR/tests/fixtures/contrato_minimo.tsv" \
    "$BUILD_DIR"
echo "Pruebas del cargador superadas."

"$CXX" $CXXFLAGS -I"$ROOT_DIR/include" \
    "$ROOT_DIR/src/grafo/grafo.cpp" \
    "$ROOT_DIR/src/algoritmos/bfs.cpp" \
    "$ROOT_DIR/tests/cpp/bfs_test.cpp" \
    -o "$BUILD_DIR/bfs_test"

"$BUILD_DIR/bfs_test"
echo "Pruebas de BFS superadas."

"$CXX" $CXXFLAGS -I"$ROOT_DIR/include" \
    "$ROOT_DIR/src/grafo/grafo.cpp" \
    "$ROOT_DIR/src/consultas/comparacion.cpp" \
    "$ROOT_DIR/tests/cpp/comparacion_test.cpp" \
    -o "$BUILD_DIR/comparacion_test"

"$BUILD_DIR/comparacion_test"
echo "Pruebas de comparación Jaccard superadas."

"$ROOT_DIR/tests/run_noemi_tests.sh"
make -C "$ROOT_DIR" all
bash "$ROOT_DIR/tests/integracion_cli.sh"
