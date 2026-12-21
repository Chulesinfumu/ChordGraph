#!/usr/bin/env python3
"""Ejecuta una consulta de ChordGraph y guarda sus parámetros y salida en JSON."""

import argparse
import hashlib
from datetime import datetime, timezone
import json
from pathlib import Path
import subprocess
import sys


def construir_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--ejecutable",
        default="build/chordgraph",
        help="Ruta del ejecutable C++ (por defecto: build/chordgraph).",
    )
    parser.add_argument(
        "--salida",
        help="Fichero JSON de salida. Si se omite, se crea uno con fecha y hora.",
    )
    parser.add_argument("datos", help="Fichero TSV de entrada.")
    parser.add_argument(
        "consulta",
        choices=("resumen", "sucesores", "bfs", "dijkstra", "progresion", "comparar"),
    )
    parser.add_argument(
        "argumentos",
        nargs=argparse.REMAINDER,
        help="Argumentos propios de la consulta.",
    )
    return parser


def calcular_sha256(ruta):
    huella = hashlib.sha256()
    with ruta.open("rb") as fichero:
        for bloque in iter(lambda: fichero.read(1024 * 1024), b""):
            huella.update(bloque)
    return huella.hexdigest()


def main():
    parser = construir_parser()
    args = parser.parse_args()

    ejecutable = Path(args.ejecutable).expanduser().resolve()
    datos = Path(args.datos).expanduser().resolve()

    if not ejecutable.is_file():
        parser.error(f"no se encuentra el ejecutable: {ejecutable}")
    if not datos.is_file():
        parser.error(f"no se encuentra el fichero de datos: {datos}")

    comando = [
        str(ejecutable),
        str(datos),
        args.consulta,
        *args.argumentos,
    ]

    try:
        proceso = subprocess.run(
            comando,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            check=False,
        )
    except OSError as error:
        parser.error(f"no se pudo ejecutar ChordGraph: {error}")

    marca_temporal = datetime.now(timezone.utc).isoformat()
    if args.salida:
        salida = Path(args.salida).expanduser()
    else:
        nombre = datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ")
        salida = Path("results/ejecuciones") / f"{nombre}.json"

    registro = {
        "fecha_utc": marca_temporal,
        "ejecutable": str(ejecutable),
        "datos": str(datos),
        "sha256_datos": calcular_sha256(datos),
        "consulta": args.consulta,
        "argumentos": args.argumentos,
        "comando": comando,
        "codigo_salida": proceso.returncode,
        "salida_estandar": proceso.stdout,
        "salida_error": proceso.stderr,
    }

    salida = salida.resolve()
    salida.parent.mkdir(parents=True, exist_ok=True)
    salida.write_text(
        json.dumps(registro, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
    )

    if proceso.stdout:
        print(proceso.stdout, end="")
    if proceso.stderr:
        print(proceso.stderr, end="", file=sys.stderr)

    print(f"Resultado guardado en: {salida}")
    return proceso.returncode


if __name__ == "__main__":
    raise SystemExit(main())
