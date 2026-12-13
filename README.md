# Lab: Measuring and Analyzing the Running Time of Algorithms in C++

Companion lab — Analysis of Algorithms (Experimental Studies, Primitive Operations, Big-O).

## Contents
| Folder / file | What it is |
|---|---|
| `src/ex1_array_sum.cpp` … `src/ex5_vector_reserve.cpp` | Set 1 — Exercises 1–5 |
| `src/ch1_bubble_vs_stdsort.cpp` … `src/ch4_array_vector_list.cpp` | Set 2 — Challenges 1–4 |
| [`REPORT.md`](REPORT.md) | **Report**: timing tables, charts, reflection answers, discussion |

## Build and run
```bash
g++ -O0 -Wall -Wextra -std=c++17 src/ex1_array_sum.cpp -o ex1 && ./ex1
```
Every program compiles cleanly with g++ (no warnings) and frees all memory it allocates
(`delete` / `delete[]`). Compile with `-O0` so the compiler does not remove the measured loops.

## Key results
| Algorithm | Growth observed | Big-O |
|---|---|---|
| Array sum, linear search (worst) | ×2 time per ×2 n | O(n) |
| Linear search (best) | constant ≈ 0.04 µs | O(1) |
| std::sort | slightly over ×2 per ×2 n | O(n log n) |
| Bubble sort | ≈ ×4 per ×2 n (20 s at n = 100,000) | O(n²) |
| Matrix multiplication | ≈ ×8 per ×2 n | O(n³) time, O(n²) space |
| Recursive Fibonacci | ≈ ×11 per +5 n | exponential |
