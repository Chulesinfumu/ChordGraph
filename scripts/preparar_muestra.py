"""Convierte una muestra reproducible de Chordonomicon al TSV de ChordGraph."""
import argparse
import csv
import random
import re
from collections import Counter
from decimal import Decimal, InvalidOperation
from pathlib import Path

CABECERA = (
    "song_id", "main_genre", "decade", "section_index",
    "section_label", "chords"
)
MARCADOR = re.compile(r"<([^<>\s]+)>")
AUSENTES = {"", "nan", "null", "none", "n/a", "unknown"}


def metadato(valor):
    valor = valor.strip()
    return "" if valor.lower() in AUSENTES else valor


def normalizar_decada(valor):
    valor = metadato(valor)
    if not valor:
        return ""
    try:
        numero = Decimal(valor)
        if numero.is_finite() and numero == numero.to_integral_value():
            entero = int(numero)
            if -(2**31) <= entero < 2**31:
                return str(entero)
    except InvalidOperation:
        pass
    return ""


def separar_secciones(secuencia):
    secciones = []
    etiqueta = "sin_etiqueta"
    acordes = []
    hay_marcador = False

    for token in secuencia.split():
        marcador = MARCADOR.fullmatch(token)
        if marcador:
            # Conservamos las secciones vacias y los acordes previos al marcador.
            if hay_marcador or acordes:
                secciones.append((etiqueta, acordes))
            etiqueta = marcador.group(1)
            acordes = []
            hay_marcador = True
        else:
            if "<" in token or ">" in token:
                raise ValueError(f"Marcador no reconocido: {token}")
            acordes.append(token)

    secciones.append((etiqueta, acordes))
    return secciones


def seleccionar(csv_original, cantidad, semilla):
    # Muestreo de reservorio: todas las filas tienen la misma oportunidad,
    # sin elegir automaticamente las primeras ni cargar el CSV entero.
    rng = random.Random(semilla)
    muestra = []
    with open(csv_original, encoding="utf-8-sig", newline="") as fichero:
        lector = csv.DictReader(fichero)
        necesarias = {"id", "chords", "main_genre", "decade"}
        if not lector.fieldnames or not necesarias.issubset(lector.fieldnames):
            raise ValueError("El CSV no contiene las columnas del contrato")

        for i, fila in enumerate(lector):
            registro = (i, {campo: fila[campo] or "" for campo in necesarias})
            if len(muestra) < cantidad:
                muestra.append(registro)
            else:
                j = rng.randrange(i + 1)
                if j < cantidad:
                    muestra[j] = registro

    # Conservamos el orden de las canciones en el CSV original.
    muestra.sort(key=lambda registro: registro[0])
    return [registro[1] for registro in muestra]


def escribir_tsv(muestra, salida):
    generos = Counter()
    decadas = Counter()
    ids = set()
    numero_secciones = 0

    # Validamos y preparamos antes de escribir para no dejar un TSV incompleto.
    filas = []
    for cancion in muestra:
        id_cancion = int(cancion["id"])
        if not -(2**63) <= id_cancion < 2**63 or id_cancion in ids:
            raise ValueError(f"Identificador invalido o duplicado: {id_cancion}")
        ids.add(id_cancion)
        genero = metadato(cancion["main_genre"])
        decada = normalizar_decada(cancion["decade"])
        generos[genero or "(sin genero)"] += 1
        decadas[decada or "(sin decada)"] += 1

        for indice, (etiqueta, acordes) in enumerate(
                separar_secciones(cancion["chords"])):
            campos = (str(id_cancion), genero, decada, str(indice),
                      etiqueta, " ".join(acordes))
            if any("\t" in campo or "\n" in campo or "\r" in campo
                   for campo in campos):
                raise ValueError("Campo con tabulador o salto de linea")
            filas.append("\t".join(campos))
            numero_secciones += 1

    salida = Path(salida)
    salida.parent.mkdir(parents=True, exist_ok=True)
    with salida.open("w", encoding="utf-8", newline="\n") as fichero:
        fichero.write("\t".join(CABECERA) + "\n")
        for fila in filas:
            fichero.write(fila + "\n")

    print(f"Canciones: {len(ids)} | Secciones: {numero_secciones}")
    print("Generos:", dict(generos))
    print("Decadas:", dict(decadas))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv")
    parser.add_argument("tsv")
    parser.add_argument("--cantidad", type=int, default=3000)
    parser.add_argument("--semilla", type=int, default=42)
    args = parser.parse_args()
    if args.cantidad <= 0:
        parser.error("--cantidad debe ser positiva")
    muestra = seleccionar(args.csv, args.cantidad, args.semilla)
    escribir_tsv(muestra, args.tsv)


if __name__ == "__main__":
    main()
