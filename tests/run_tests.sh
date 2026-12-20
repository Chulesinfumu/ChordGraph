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
