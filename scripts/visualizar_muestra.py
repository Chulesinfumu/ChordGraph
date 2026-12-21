import csv
from collections import Counter
from pathlib import Path

generos = Counter()
decadas = Counter()
canciones = set()

# Contamos cada cancion una sola vez
with open("data/processed/muestra.tsv",
          encoding="utf-8") as fichero:

    lector = csv.DictReader(fichero, delimiter="\t")

    for fila in lector:
        identificador = fila["song_id"]

        if identificador not in canciones:
            canciones.add(identificador)

            genero = fila["main_genre"] or "Sin género"
            decada = fila["decade"] or "Sin década"

            generos[genero] += 1
            decadas[decada] += 1

print(f"Canciones analizadas: {len(canciones)}")
print(f"Canciones con género: {sum(generos.values()) - generos.get('Sin género', 0)}")
print(f"Canciones sin género: {generos.get('Sin género', 0)}")
print("\nDistribución por género:")
for genero, cantidad in generos.most_common():
    print(f"  {genero}: {cantidad}")

print(f"\nCanciones con década: {sum(decadas.values()) - decadas.get('Sin década', 0)}")
print(f"Canciones sin década: {decadas.get('Sin década', 0)}")
print("Distribución por década:")
for decada, cantidad in sorted(decadas.items()):
    print(f"  {decada}: {cantidad}")

try:
    import matplotlib.pyplot as plt
except ImportError:
    print("Matplotlib no está instalado; se muestran los recuentos, pero no se generan gráficas.")
    raise SystemExit(0)

# Creamos el directorio donde guardaremos las graficas
Path("results/figures").mkdir(
    parents=True, exist_ok=True
)

# GRAFICA DE GENEROS

datos = generos.most_common()

plt.figure(figsize=(9, 6))

plt.barh(
    [g for g, n in datos],
    [n for g, n in datos],
    color="#A51930"
)

plt.gca().invert_yaxis()
plt.xlabel("Número de canciones")
plt.title("Distribución por género musical")
plt.tight_layout()

plt.savefig("results/figures/generos.pdf")
plt.close()

# GRAFICA DE DECADAS

etiquetas = sorted(
    d for d in decadas if d != "Sin década"
)

if "Sin década" in decadas:
    etiquetas.append("Sin década")

plt.figure(figsize=(9, 5))

plt.bar(
    etiquetas,
    [decadas[d] for d in etiquetas],
    color="#A51930"
)

plt.ylabel("Número de canciones")
plt.title("Distribución por década")
plt.xticks(rotation=45)
plt.tight_layout()

plt.savefig("results/figures/decadas.pdf")
plt.close()

print("Graficas generadas correctamente")
