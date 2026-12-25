#define main benchmark_main
#include "../unrolling.cpp"
#undef main
#include <cassert>
int main() {
    const Kernel functions[] = {unrolled_4, unrolled_8, unrolled_16, unrolled_64};
    for (std::size_t n : {0, 1, 3, 4, 7, 8, 15, 16, 63, 64, 65, 129, 1024}) {
        std::vector<Data> input(n);
        for (std::size_t i = 0; i < n; ++i) input[i] = float(i) / 8;
        auto expected = input;
        normal(expected.data(), n);
        for (auto kernel : functions) {
            auto actual = input;
            kernel(actual.data(), n);
            assert(actual == expected);
        }
    }
    std::cout << "All boundary and remainder tests passed\n";
}
