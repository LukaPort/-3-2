typedef struct {
    int count;
    double insertion_ms;
    double merge_ms;
} BenchmarkResult;

int run_benchmark(BenchmarkResult results[]);
