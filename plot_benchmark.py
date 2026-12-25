import csv
from math import log2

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

fit_indices = [i for i, count in enumerate(counts) if count >= 500]
insertion_coefficient = sorted(
    insertion_ms[i] / (counts[i] ** 2) for i in fit_indices
)[len(fit_indices) // 2]
merge_coefficient = sorted(
    merge_ms[i] / (counts[i] * log2(counts[i])) for i in fit_indices
)[len(fit_indices) // 2]

theory_insertion = [insertion_coefficient * count ** 2 for count in counts]
theory_merge = [merge_coefficient * count * log2(count) for count in counts]

small_indices = [i for i, count in enumerate(counts)
                 if count == 1 or (count <= 100 and count % 5 == 0)]
small_counts = [counts[i] for i in small_indices]
small_insertion_ms = [insertion_ms[i] for i in small_indices]
small_merge_ms = [merge_ms[i] for i in small_indices]

figure, axes = plt.subplots(1, 2, figsize=(13, 5))
figure.suptitle("Сортировки: замеры и теоретическая сложность")

for axis, end_index, title, x_ticks in [
    (axes[0], len(counts), "Все размеры до 2000 чисел",
     [1, 100, 250, 500, 1000, 1500, 2000]),
    (axes[1], len(small_counts), "Участок пересечения: шаг 5, до 100 чисел",
     [1, 25, 50, 75, 100]),
]:
    if axis is axes[1]:
        plot_counts = small_counts
        plot_insertion = small_insertion_ms
        plot_merge = small_merge_ms
        plot_theory_insertion = [theory_insertion[i] for i in small_indices]
        plot_theory_merge = [theory_merge[i] for i in small_indices]
    else:
        plot_counts = counts
        plot_insertion = insertion_ms
        plot_merge = merge_ms
        plot_theory_insertion = theory_insertion
        plot_theory_merge = theory_merge
    axis.plot(plot_counts, plot_insertion, marker="o", linestyle="none",
              markersize=3, label="Прямое включение: замеры")
    axis.plot(plot_counts, plot_merge, marker="o", linestyle="none",
              markersize=3, label="Слияние: замеры")
    axis.plot(plot_counts, plot_theory_insertion, "--",
              label="Теория вставок: c·n²")
    axis.plot(plot_counts, plot_theory_merge, "--",
              label="Теория слияния: c·n·log₂(n)")
    axis.set_title(title)
    axis.set_xlabel("Количество чисел")
    axis.set_ylabel("Время, мс")
    axis.set_xticks(x_ticks)
    axis.grid(True)
    axis.legend(fontsize=8)

figure.tight_layout()
figure.savefig("benchmark_graph.png", dpi=180)
