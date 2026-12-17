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

figure, axes = plt.subplots(1, 2, figsize=(13, 5))
figure.suptitle("Сравнение времени сортировок")

axes[0].plot(counts, insertion_ms, marker="o", label="Прямое включение")
axes[0].plot(counts, merge_ms, marker="o", label="Слияние")
axes[0].set_title("Все размеры")
axes[0].set_xlabel("Количество чисел")
axes[0].set_ylabel("Время, мс")
axes[0].grid(True)
axes[0].legend()

small_counts = [count for count in counts if count <= 100]
small_insertion_ms = insertion_ms[:len(small_counts)]
small_merge_ms = merge_ms[:len(small_counts)]
axes[1].plot(small_counts, small_insertion_ms, marker="o",
             label="Прямое включение")
axes[1].plot(small_counts, small_merge_ms, marker="o", label="Слияние")
axes[1].set_title("Увеличенный вид: от 2 до 100 чисел")
axes[1].set_xlabel("Количество чисел")
axes[1].set_ylabel("Время, мс")
axes[1].grid(True)
axes[1].legend()

figure.tight_layout()
figure.savefig("benchmark_graph.png", dpi=180)
