#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT_DIR/build/chordgraph"
DATOS="$ROOT_DIR/tests/fixtures/contrato_minimo.tsv"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

if [ ! -x "$BIN" ]; then
    echo "No se encuentra el ejecutable. Compila primero con make."
    exit 1
fi

"$BIN" "$DATOS" sucesores C > "$TMP_DIR/sucesores.txt"
grep -Fq "G | frecuencia: 2 | cobertura: 2" "$TMP_DIR/sucesores.txt"

"$BIN" "$DATOS" bfs C F > "$TMP_DIR/bfs.txt"
grep -Fq "Camino: C -> G -> F" "$TMP_DIR/bfs.txt"
grep -Fq "Número de transiciones: 2" "$TMP_DIR/bfs.txt"

"$BIN" "$DATOS" dijkstra C F > "$TMP_DIR/dijkstra.txt"
grep -Fq "Camino: C -> G -> F" "$TMP_DIR/dijkstra.txt"
grep -Fq "Coste total: 0.693147" "$TMP_DIR/dijkstra.txt"

"$BIN" "$DATOS" progresion G Am > "$TMP_DIR/progresion.txt"
grep -Fq "canción: 103 | sección: sin_etiqueta | posición: 0" "$TMP_DIR/progresion.txt"
grep -Fq "Número de apariciones: 1" "$TMP_DIR/progresion.txt"

"$BIN" "$DATOS" comparar 101 102 > "$TMP_DIR/comparacion.txt"
grep -Fq "Índice de Jaccard: 0.5000" "$TMP_DIR/comparacion.txt"

echo "Pruebas de integración CLI superadas."
