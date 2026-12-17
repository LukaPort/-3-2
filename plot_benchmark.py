import csv
import matplotlib.pyplot as plt

counts = []
insertion_ms = []
merge_ms = []

with open("benchmark_results.csv", newline="", encoding="ascii") as data_file:
    rows = csv.DictReader(data_file)
    for row in rows:
        counts.append(int(row["count"]))
        insertion_ms.append(float(row["insertion_ms"]))
        merge_ms.append(float(row["merge_ms"]))

figure, axis = plt.subplots(figsize=(8, 5))
figure.suptitle("Сравнение времени сортировок")

axis.plot(counts, insertion_ms, marker="o", label="Прямое включение")
axis.plot(counts, merge_ms, marker="o", label="Слияние")
axis.set_xlabel("Количество чисел")
axis.set_ylabel("Время, мс")
axis.grid(True)
axis.legend()

figure.tight_layout()
figure.savefig("benchmark_graph.png", dpi=180)
