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

figure, axes = plt.subplots(1, 2, figsize=(12, 5))
figure.suptitle("Сравнение времени сортировок")

axes[0].plot(counts, insertion_ms, marker="o", label="Прямое включение")
axes[0].plot(counts, merge_ms, marker="o", label="Слияние")
axes[0].set_title("Линейная шкала")
axes[0].set_xlabel("Количество чисел")
axes[0].set_ylabel("Среднее время, мс")
axes[0].grid(True)
axes[0].legend()

axes[1].plot(counts, insertion_ms, marker="o", label="Прямое включение")
axes[1].plot(counts, merge_ms, marker="o", label="Слияние")
axes[1].set_yscale("log")
axes[1].set_title("Логарифмическая шкала времени")
axes[1].set_xlabel("Количество чисел")
axes[1].set_ylabel("Среднее время, мс (log)")
axes[1].grid(True, which="both")
axes[1].legend()

figure.tight_layout()
figure.savefig("benchmark_graph.png", dpi=180)
