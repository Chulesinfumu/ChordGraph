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

"$BIN" "$DATOS" resumen > "$TMP_DIR/resumen.txt"
grep -Fq "Canciones: 3" "$TMP_DIR/resumen.txt"
grep -Fq "Secciones: 4" "$TMP_DIR/resumen.txt"
grep -Fq "Acordes distintos: 4" "$TMP_DIR/resumen.txt"
grep -Fq "Transiciones dirigidas distintas: 5" "$TMP_DIR/resumen.txt"
grep -Fq "Apariciones de transiciones: 6" "$TMP_DIR/resumen.txt"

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

python3 "$ROOT_DIR/scripts/ejecutar_consulta.py" \
    --salida "$TMP_DIR/consulta.json" "$DATOS" sucesores C \
    > "$TMP_DIR/runner.txt"
grep -Fq "G | frecuencia: 2 | cobertura: 2" "$TMP_DIR/runner.txt"
python3 - "$TMP_DIR/consulta.json" <<'PY'
import json
import sys

with open(sys.argv[1], encoding="utf-8") as fichero:
    resultado = json.load(fichero)

assert resultado["consulta"] == "sucesores"
assert resultado["argumentos"] == ["C"]
assert resultado["codigo_salida"] == 0
assert len(resultado["sha256_datos"]) == 64
assert "G | frecuencia: 2 | cobertura: 2" in resultado["salida_estandar"]
PY

mkdir -p "$TMP_DIR/data/processed"
cp "$DATOS" "$TMP_DIR/data/processed/muestra.tsv"
(
    cd "$TMP_DIR"
    python3 "$ROOT_DIR/scripts/visualizar_muestra.py" > "$TMP_DIR/visualizador.txt"
)
grep -Fq "Canciones analizadas: 3" "$TMP_DIR/visualizador.txt"
grep -Fq "Canciones con género: 2" "$TMP_DIR/visualizador.txt"
grep -Fq "Canciones sin género: 1" "$TMP_DIR/visualizador.txt"
grep -Fq "Canciones con década: 2" "$TMP_DIR/visualizador.txt"
grep -Fq "Canciones sin década: 1" "$TMP_DIR/visualizador.txt"

echo "Pruebas de integración CLI superadas."
