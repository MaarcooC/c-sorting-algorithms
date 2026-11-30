# Sorting Algorithms in C: Performance and Comparisons

A modular, clean-room C library implementing classic comparison-based and non-comparison sorting algorithms. Built with a unified function-pointer interface to support automated unit testing and high-resolution empirical benchmarking across different input distributions.

> **Status:** Core library, automated tests, and benchmarking suite are complete. The LaTeX technical report with empirical plots is currently in progress.

---

## Implemented Algorithms

| Category | Algorithm | Function | Best | Average | Worst | Space |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Quadratic** | Bubble Sort | `bubble_sort` | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ |
| **Quadratic** | Selection Sort | `sel_sort` | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ |
| **Quadratic** | Insertion Sort | `ins_sort` | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ |
| **Divide & Conquer** | Merge Sort | `call_merge_sort` | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ |
| **Divide & Conquer** | Quick Sort | `call_quick_sort` | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ |
| **Data-Structure** | Heap Sort | `heap_sort` | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(1)$ |
| **Non-Comparison** | Integer (Counting) Sort | `integer_sort` | $O(n + k)$ | $O(n + k)$ | $O(n + k)$ | $O(k)$ |
| **Non-Comparison** | Radix Sort (LSD) | `radix_sort` | $O(d(n + b))$ | $O(d(n + b))$ | $O(d(n + b))$ | $O(n + b)$ |

*Note: Non-comparison algorithms (`integer_sort`, `radix_sort`) operate on non-negative integers ($a_i \ge 0$).*

---

## Project Structure

```text
.
├── include/
│   └── sorting.h            # Public API declarations and Doxygen documentation
├── src/
│   ├── utils.c              # Helper utilities (e.g., swap)
│   ├── quadratic.c          # Bubble, Selection, and Insertion Sort
│   ├── Divide&Conquer.c     # Merge Sort and Quick Sort
│   ├── data_structure.c     # Heap Sort
│   └── non_comparison.c     # Integer (Counting) Sort and Radix Sort
├── tests/
│   └── tests.c              # Automated assertion-based test suite
├── bench.c                  # POSIX CLOCK_MONOTONIC benchmarking suite
├── Makefile                 # Build automation for tests and benchmarks
└── README.md
```

---

## Build & Run

### Using `make` (Recommended)

* **Compile and run the unit test suite:**
  ```bash
  make test
  ```

* **Compile and run benchmarks (outputs to `results.csv`):**
  ```bash
  make run-bench
  ```

* **Clean compiled binaries and generated files:**
  ```bash
  make clean
  ```

### Manual Compilation (GCC)

* **Run Unit Tests:**
  ```bash
  gcc -Wall -Wextra -Iinclude src/quadratic.c src/utils.c "src/Divide&Conquer.c" src/data_structure.c src/non_comparison.c tests/tests.c -o run_tests && ./run_tests
  ```

* **Run Benchmarks:**
  ```bash
  gcc -O2 -Iinclude src/quadratic.c src/utils.c "src/Divide&Conquer.c" src/data_structure.c src/non_comparison.c bench.c -o bench
  ./bench > results.csv
  ```

---

## Benchmarking Methodology

* **Timing:** High-resolution monotonic wall-clock time via `clock_gettime(CLOCK_MONOTONIC, ...)` on Linux, compiled with `-O2` optimization.
* **Dead-Code Elimination Prevention:** Uses a `volatile` checksum sink on sorted outputs so the compiler cannot optimize away sorting calls.
* **Test Cases:** Evaluates `random`, `sorted`, and `reversed` integer arrays across multiple input sizes ($n \in \{1000, 2500, 5000, 10000, 20000\}$), averaging execution time over multiple runs per configuration.