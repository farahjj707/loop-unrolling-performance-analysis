# Loop Unrolling Performance Analysis

## Overview

A C++ benchmarking project investigating the effect of manual loop unrolling on execution time and computational performance for different array sizes.

## Implemented Methods

- Normal loop (baseline).
- Loop unrolling with degree 4.
- Loop unrolling with degree 8.
- Loop unrolling with degree 16.
- Loop unrolling with degree 64.

## Experimental Environment

- Processor: Intel Core i5-11500H
- CPU: 6 cores / 12 logical processors
- RAM: 16 GB
- Operating System: Windows 11
- Compiler: GCC 16.2.0
- Environment: MSYS2 UCRT64
- Compiler optimization: `-O0`

## Experimental Results

| Input Size | Normal | Degree 4 | Degree 8 | Degree 16 | Degree 64 |
|---|---|---|---|---|---|
| 1,024 | 1.00x | 2.23x | 2.23x | 2.52x | 2.94x |
| 1,048,576 | 1.00x | 2.12x | 2.46x | 2.75x | 2.72x |
| 16,777,216 | 1.00x | 2.15x | 2.34x | 2.34x | 2.53x |

## Key Findings

- Manual loop unrolling reduced execution time compared with the baseline in all measured experiments.
- The maximum observed speedup was 2.94x.
- Increasing the unrolling degree does not always guarantee better performance.
- Processor architecture, loop overhead, cache behavior, and memory access can influence performance.

## Benchmark Methodology

- Average execution time measurement using `std::chrono`.
- Multiple repetitions for each input size.
- Speedup calculation relative to the normal loop.
- Checksum computation.
- Handling remaining elements after unrolling.

## Compilation and Execution

Compile using:

`g++ -O0 -std=c++17 -Wall -Wextra unrolling.cpp -o unrolling.exe`

Run the generated executable:

`./unrolling.exe`

## Technologies and Concepts

- C++
- Computer Architecture
- Loop Unrolling
- Performance Optimization
- Benchmarking
- Cache and Memory Performance

## Academic Project

Developed as part of the Computer Architecture II course. The reported performance measurements are specific to the experimental hardware and compiler configuration.

## Benchmark visualization

![Recorded loop unrolling speedup](docs/performance.svg)

## Automated verification

Run the boundary and remainder tests (including sizes smaller than the unroll factor):
```sh
g++ -O0 -std=c++17 -Wall -Wextra tests/test_unrolling.cpp -o test_unrolling
./test_unrolling
```
The benchmark now checks all checksums against the baseline. The CI workflow builds, tests, runs the benchmark, and publishes the measured output as a downloadable workflow artifact. CI timings vary by runner.
