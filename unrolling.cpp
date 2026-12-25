#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstddef>

using Data = float;
using Clock = std::chrono::steady_clock;

using Kernel = void (*)(Data*, std::size_t);

// Normal loop
void normal(Data* a, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        a[i] += 5.0f;
    }
}

// Unrolling degree 4
void unrolled_4(Data* a, std::size_t size) {
    std::size_t i = 0;

    for (; i + 4 <= size; i += 4) {
        a[i] += 5.0f;
        a[i + 1] += 5.0f;
        a[i + 2] += 5.0f;
        a[i + 3] += 5.0f;
    }

    for (; i < size; ++i) {
        a[i] += 5.0f;
    }
}

// Unrolling degree 8
void unrolled_8(Data* a, std::size_t size) {
    std::size_t i = 0;

    for (; i + 8 <= size; i += 8) {
        a[i] += 5.0f;
        a[i + 1] += 5.0f;
        a[i + 2] += 5.0f;
        a[i + 3] += 5.0f;
        a[i + 4] += 5.0f;
        a[i + 5] += 5.0f;
        a[i + 6] += 5.0f;
        a[i + 7] += 5.0f;
    }

    for (; i < size; ++i) {
        a[i] += 5.0f;
    }
}

// Unrolling degree 16
void unrolled_16(Data* a, std::size_t size) {
    std::size_t i = 0;

    for (; i + 16 <= size; i += 16) {
        a[i] += 5.0f;
        a[i + 1] += 5.0f;
        a[i + 2] += 5.0f;
        a[i + 3] += 5.0f;
        a[i + 4] += 5.0f;
        a[i + 5] += 5.0f;
        a[i + 6] += 5.0f;
        a[i + 7] += 5.0f;
        a[i + 8] += 5.0f;
        a[i + 9] += 5.0f;
        a[i + 10] += 5.0f;
        a[i + 11] += 5.0f;
        a[i + 12] += 5.0f;
        a[i + 13] += 5.0f;
        a[i + 14] += 5.0f;
        a[i + 15] += 5.0f;
    }

    for (; i < size; ++i) {
        a[i] += 5.0f;
    }
}

// Unrolling degree 64
void unrolled_64(Data* a, std::size_t size) {
    std::size_t i = 0;

    for (; i + 64 <= size; i += 64) {
        a[i] += 5.0f;
        a[i + 1] += 5.0f;
        a[i + 2] += 5.0f;
        a[i + 3] += 5.0f;
        a[i + 4] += 5.0f;
        a[i + 5] += 5.0f;
        a[i + 6] += 5.0f;
        a[i + 7] += 5.0f;
        a[i + 8] += 5.0f;
        a[i + 9] += 5.0f;
        a[i + 10] += 5.0f;
        a[i + 11] += 5.0f;
        a[i + 12] += 5.0f;
        a[i + 13] += 5.0f;
        a[i + 14] += 5.0f;
        a[i + 15] += 5.0f;
        a[i + 16] += 5.0f;
        a[i + 17] += 5.0f;
        a[i + 18] += 5.0f;
        a[i + 19] += 5.0f;
        a[i + 20] += 5.0f;
        a[i + 21] += 5.0f;
        a[i + 22] += 5.0f;
        a[i + 23] += 5.0f;
        a[i + 24] += 5.0f;
        a[i + 25] += 5.0f;
        a[i + 26] += 5.0f;
        a[i + 27] += 5.0f;
        a[i + 28] += 5.0f;
        a[i + 29] += 5.0f;
        a[i + 30] += 5.0f;
        a[i + 31] += 5.0f;
        a[i + 32] += 5.0f;
        a[i + 33] += 5.0f;
        a[i + 34] += 5.0f;
        a[i + 35] += 5.0f;
        a[i + 36] += 5.0f;
        a[i + 37] += 5.0f;
        a[i + 38] += 5.0f;
        a[i + 39] += 5.0f;
        a[i + 40] += 5.0f;
        a[i + 41] += 5.0f;
        a[i + 42] += 5.0f;
        a[i + 43] += 5.0f;
        a[i + 44] += 5.0f;
        a[i + 45] += 5.0f;
        a[i + 46] += 5.0f;
        a[i + 47] += 5.0f;
        a[i + 48] += 5.0f;
        a[i + 49] += 5.0f;
        a[i + 50] += 5.0f;
        a[i + 51] += 5.0f;
        a[i + 52] += 5.0f;
        a[i + 53] += 5.0f;
        a[i + 54] += 5.0f;
        a[i + 55] += 5.0f;
        a[i + 56] += 5.0f;
        a[i + 57] += 5.0f;
        a[i + 58] += 5.0f;
        a[i + 59] += 5.0f;
        a[i + 60] += 5.0f;
        a[i + 61] += 5.0f;
        a[i + 62] += 5.0f;
        a[i + 63] += 5.0f;
    }

    for (; i < size; ++i) {
        a[i] += 5.0f;
    }
}

// Measure average time per pass
double measure_seconds(
    Kernel function,
    const std::vector<Data>& initial,
    int repetitions,
    double& checksum
) {
    std::vector<Data> data = initial;

    const auto start = Clock::now();

    for (int r = 0; r < repetitions; ++r) {
        function(data.data(), data.size());
    }

    const auto end = Clock::now();

    checksum = 0.0;

    for (Data value : data) {
        checksum += value;
    }

    std::chrono::duration<double> elapsed = end - start;

    return elapsed.count() / repetitions;
}

int main() {
    const std::size_t sizes[] = {
        1024,
        1024ULL * 1024ULL,
        16ULL * 1024ULL * 1024ULL
    };

    const int repetitions[] = {
        10000,
        20,
        2
    };

    const Kernel functions[] = {
        normal,
        unrolled_4,
        unrolled_8,
        unrolled_16,
        unrolled_64
    };

    const char* names[] = {
        "Normal",
        "Unroll 4",
        "Unroll 8",
        "Unroll 16",
        "Unroll 64"
    };

    std::cout << "LOOP UNROLLING BENCHMARK\n";
    std::cout << "Compiler optimization: -O0\n";
    std::cout << "Times are average seconds per pass.\n\n";

    std::cout << std::fixed << std::setprecision(8);

    for (int s = 0; s < 3; ++s) {
        const std::size_t size = sizes[s];

        std::vector<Data> initial(size);

        for (std::size_t i = 0; i < size; ++i) {
            initial[i] = static_cast<Data>((i % 100) * 0.01f);
        }

        double times[5];
        double checksums[5];

        for (int f = 0; f < 5; ++f) {
            times[f] = measure_seconds(
                functions[f],
                initial,
                repetitions[s],
                checksums[f]
            );
        }

        std::cout << "Array size: " << size << "\n";

        std::cout << std::left << std::setw(14) << "Method"
            << std::right << std::setw(18) << "Time (seconds)"
            << std::setw(14) << "Speedup" << "\n";

        for (int f = 0; f < 5; ++f) {
            double speedup = times[0] / times[f];

            std::cout << std::left << std::setw(14) << names[f]
                << std::right << std::setw(18) << times[f]
                << std::setw(13) << speedup << "x\n";
        }

        for (int f = 1; f < 5; ++f) {
            if (checksums[f] != checksums[0]) {
                std::cerr << "Correctness: FAILED for " << names[f] << "\n";
                return 1;
            }
        }
        std::cout << "Correctness: PASSED\n";
        std::cout << "Checksum: " << checksums[0] << "\n\n";
    }

    std::cout << "Benchmark completed successfully.\n";

    return 0;
}
