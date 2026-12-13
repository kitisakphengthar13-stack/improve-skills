#include "for_loop.hpp"
#include <algorithm>
#include <thread>

namespace for_loop {
    vector<dtype> cpu(size n) {
        vector<dtype> output(n);
        if (n == 0) {
            return output;
        }

        unsigned int num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) {
            num_threads = 1;
        }
        num_threads = static_cast<unsigned int>(std::min<size>(n, num_threads));

        vector<std::thread> workers;
        workers.reserve(num_threads);

        const size chunk_size = n / num_threads;
        const size remainder = n % num_threads;

        for (unsigned int t = 0; t < num_threads; ++t) {
            const size start = t * chunk_size + std::min<size>(t, remainder);
            const size end = start + chunk_size + (t < remainder ? 1 : 0);

            workers.emplace_back([&output, start, end]() {
                for (size i = start; i < end; ++i) {
                    dtype x = static_cast<dtype>(i);
                    for (int iter = 0; iter < 500; ++iter) {
                        x ^= x >> 12;
                        x ^= x << 25;
                        x ^= x >> 27;
                        x = x * 2685821657736338717ULL + static_cast<dtype>(iter);
                    }
                    output[i] = x;
                }
            });
        }

        for (auto& worker : workers) {
            worker.join();
        }

        return output;
    }
}
