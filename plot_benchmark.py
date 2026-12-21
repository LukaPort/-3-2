import csv
from statistics import median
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

figure, axes = plt.subplots(1, 2, figsize=(13, 5))
figure.suptitle("Сравнение времени сортировок")

small_counts = [count for count in counts if count <= 100]
small_insertion_ms = insertion_ms[:len(small_counts)]
small_merge_ms = merge_ms[:len(small_counts)]

def smooth_with_median(values):
    smoothed = []
    for i in range(len(values)):
        first = max(0, i - 5)
        last = min(len(values), i + 6)
        smoothed.append(median(values[first:last]))
    return smoothed

smooth_insertion_ms = smooth_with_median(small_insertion_ms)
smooth_merge_ms = smooth_with_median(small_merge_ms)
all_plot_counts = small_counts + counts[len(small_counts):]
all_plot_insertion_ms = smooth_insertion_ms + insertion_ms[len(small_counts):]
all_plot_merge_ms = smooth_merge_ms + merge_ms[len(small_counts):]

marked_counts = {1, 25, 50, 75, 100, 250, 500, 1000, 1500, 2000}
marked_indices = [i for i, count in enumerate(all_plot_counts)
                  if count in marked_counts]

axes[0].plot(all_plot_counts, all_plot_insertion_ms,
             marker="o", markevery=marked_indices,
             label="Прямое включение")
axes[0].plot(all_plot_counts, all_plot_merge_ms,
             marker="o", markevery=marked_indices,
             label="Слияние")
axes[0].set_title("Все размеры до 2000 чисел")
axes[0].set_xlabel("Количество чисел")
axes[0].set_ylabel("Время, мс")
axes[0].set_xlim(1, 2000)
axes[0].set_xticks([1, 100, 250, 500, 1000, 1500, 2000])
axes[0].grid(True)
axes[0].legend()

axes[1].plot(small_counts, smooth_insertion_ms, marker="o",
             label="Прямое включение")
axes[1].plot(small_counts, smooth_merge_ms, marker="o", label="Слияние")
axes[1].set_title("Увеличенный вид: от 1 до 100 чисел")
axes[1].set_xlabel("Количество чисел")
axes[1].set_ylabel("Время, мс")
axes[1].set_xlim(1, 100)
axes[1].set_xticks([1, 25, 50, 75, 100])
axes[1].grid(True)
axes[1].legend()

figure.tight_layout()
figure.savefig("benchmark_graph.png", dpi=180)
