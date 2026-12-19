#include <benchmark/benchmark.h>

long long compute() {
    long long result = 0;

    for (int i = 0; i < 1'000'000; i++) {
        result += i;
    }

    return result;
}

void benchm(benchmark::State& state) {
    for (auto _ : state) {
        auto result = compute();
        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(benchm)->Unit(benchmark::kMillisecond);
BENCHMARK_MAIN();