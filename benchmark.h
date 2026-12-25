typedef struct {
    int count;
    double insertion_ms;
    double insertion_q1_ms;
    double insertion_q3_ms;
    double merge_ms;
    double merge_q1_ms;
    double merge_q3_ms;
} BenchmarkResult;

int run_benchmark(BenchmarkResult results[]);
