#include "for_loop.hpp"
#include <chrono>
#include <intrin.h>
#include <locale>
#include <print>
#include <string>
#include <thread>
#include <vector>
#include <windows.h>

// Custom thousands separator
struct CommaSep : std::numpunct<char> {
    char do_thousands_sep() const override { return ','; }
    std::string do_grouping() const override { return "\3"; }
};

// Query CPU brand string
std::string get_cpu_name() {
    int cpu_info[4] = {0};
    char brand[49] = {0};
    __cpuid(cpu_info, 0x80000000);
    if (static_cast<unsigned int>(cpu_info[0]) >= 0x80000004) {
        __cpuid(reinterpret_cast<int*>(brand), 0x80000002);
        __cpuid(reinterpret_cast<int*>(brand + 16), 0x80000003);
        __cpuid(reinterpret_cast<int*>(brand + 32), 0x80000004);
    }
    std::string name(brand);
    const auto first = name.find_first_not_of(' ');
    return (first == std::string::npos) ? "Unknown CPU" : name.substr(first);
}

// Query physical CPU core count
unsigned int get_physical_cores() {
    DWORD len = 0;
    GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &len);
    std::vector<BYTE> buffer(len);
    if (!GetLogicalProcessorInformationEx(
            RelationProcessorCore,
            reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data()),
            &len)) {
        return std::thread::hardware_concurrency();
    }

    unsigned int cores = 0;
    DWORD offset = 0;
    while (offset < len) {
        auto* info = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data() + offset);
        if (info->Relationship == RelationProcessorCore) {
            ++cores;
        }
        offset += info->Size;
    }
    return cores;
}

int main() {
    // Benchmark configuration
    constexpr std::size_t self = 10'000'000;
    constexpr std::size_t warmup = 100;
    constexpr auto mode = for_loop::Mode::Optimized;

    using clock = std::chrono::steady_clock;
    using ms = std::chrono::duration<double, std::milli>;

    // Warmup execution
    for_loop::cpu(warmup);
    for_loop::cuda(warmup, mode);

    // CPU execution
    const auto cpu_start = clock::now();
    const auto cpu_result = for_loop::cpu(self);
    const auto cpu_end = clock::now();

    // CUDA execution
    const auto gpu_start = clock::now();
    const auto gpu_result = for_loop::cuda(self, mode);
    const auto gpu_end = clock::now();

    // Calculate execution time
    const double cpu_ms = ms(cpu_end - cpu_start).count();
    const double gpu_ms = ms(gpu_end - gpu_start).count();

    // Calculate throughput
    const double total_mb = (self * sizeof(for_loop::dtype)) / 1e6;
    const double cpu_m_elems_sec = (self / 1e6) / (cpu_ms / 1000.0);
    const double gpu_kernel_m_elems_sec = (self / 1e6) / (gpu_result.kernel_ms / 1000.0);
    const double download_gb_sec = (total_mb / 1000.0) / (gpu_result.download_ms / 1000.0);

    // Verify results
    const bool correct = (cpu_result == gpu_result.data);

    // Configure locale
    std::locale::global(std::locale(std::locale::classic(), new CommaSep));

    // Print benchmark summary
    std::println(
        "CPU: {} ({} Cores / {} Threads)\n"
        "GPU: {} ({} SMs)\n"
        "Mode: {}\n"
        "Iterations: {:L} ({:.2Lf} MB)\n"
        "CPU time: {:.2Lf} ms ({:.2Lf} M elems/s)\n"
        "GPU total time: {:.2Lf} ms\n"
        "  - Allocate: {:.2Lf} ms\n"
        "  - Kernel + sync: {:.2Lf} ms ({:.2Lf} M elems/s)\n"
        "  - Download D2H:  {:.2Lf} ms ({:.2Lf} GB/s)\n"
        "Speedup Total: {:.2Lf}x\n"
        "Speedup (CPU total / GPU kernel): {:.2Lf}x\n"
        "Verification: {}",
        get_cpu_name(),
        get_physical_cores(),
        std::thread::hardware_concurrency(),
        gpu_result.device_name,
        gpu_result.sm_count,
        (mode == for_loop::Mode::Optimized ? "Optimized" : "Standard"),
        gpu_result.data.size(),
        total_mb,
        cpu_ms,
        cpu_m_elems_sec,
        gpu_ms,
        gpu_result.alloc_ms,
        gpu_result.kernel_ms,
        gpu_kernel_m_elems_sec,
        gpu_result.download_ms,
        download_gb_sec,
        cpu_ms / gpu_ms,
        cpu_ms / gpu_result.kernel_ms,
        (correct ? "Passed" : "Failed")
    );

    // Print sample CPU results
    if (!cpu_result.empty()) {
        std::println(
            "CPU First result: {:L}\n"
            "CPU Last result: {:L}",
            cpu_result.front(),
            cpu_result.back()
        );
    }

    // Print sample GPU results
    if (!gpu_result.data.empty()) {
        std::println(
            "GPU First result: {:L}\n"
            "GPU Last result: {:L}",
            gpu_result.data.front(),
            gpu_result.data.back()
        );
    }

    return correct ? 0 : 1;
}
