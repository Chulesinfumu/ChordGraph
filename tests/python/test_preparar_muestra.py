import csv
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from preparar_muestra import separar_secciones, normalizar_decada, seleccionar, escribir_tsv


class TestPreparacion(unittest.TestCase):
    def test_secciones(self):
        self.assertEqual(separar_secciones("<intro_1> C G/B <verse_1> Csmin"),
                         [("intro_1", ["C", "G/B"]), ("verse_1", ["Csmin"])])
        self.assertEqual(separar_secciones("C C G"), [("sin_etiqueta", ["C", "C", "G"])])
        self.assertEqual(separar_secciones("<a> <b> F"), [("a", []), ("b", ["F"])])
        self.assertEqual(separar_secciones(""), [("sin_etiqueta", [])])
        self.assertEqual(separar_secciones("C <b> F"), [("sin_etiqueta", ["C"]), ("b", ["F"])])

    def test_decadas(self):
        self.assertEqual(normalizar_decada("2000.0"), "2000")
        self.assertEqual(normalizar_decada(""), "")
        self.assertEqual(normalizar_decada("nan"), "")
        self.assertEqual(normalizar_decada("2000.5"), "")

    def test_tsv_y_reproducibilidad(self):
        with tempfile.TemporaryDirectory() as carpeta:
            origen = Path(carpeta) / "entrada.csv"
            destino = Path(carpeta) / "salida.tsv"
            with origen.open("w", newline="", encoding="utf-8") as f:
                w = csv.writer(f)
                w.writerow(["id", "chords", "main_genre", "decade"])
                w.writerow([1, "<intro> C G/B <verse> Cmin", "pop", "2000.0"])
                w.writerow([2, "F F", "", ""])
                w.writerow([3, "<a> <b> Am", "rock", 1990])
            self.assertEqual(seleccionar(origen, 2, 42), seleccionar(origen, 2, 42))
            escribir_tsv(seleccionar(origen, 3, 42), destino)
            self.assertEqual(destino.read_text(encoding="utf-8").splitlines(), [
                "song_id\tmain_genre\tdecade\tsection_index\tsection_label\tchords",
                "1\tpop\t2000\t0\tintro\tC G/B",
                "1\tpop\t2000\t1\tverse\tCmin",
                "2\t\t\t0\tsin_etiqueta\tF F",
                "3\trock\t1990\t0\ta\t",
                "3\trock\t1990\t1\tb\tAm"
            ])


if __name__ == "__main__":
    unittest.main()
