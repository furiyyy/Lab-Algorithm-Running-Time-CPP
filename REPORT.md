# Measuring and Analyzing the Running Time of Algorithms in C++

Lab report — Analysis of Algorithms (Experimental Studies, Primitive Operations, Big-O)

# Method

- All nine programs are in the src/ folder and compile cleanly with g++ -O0 -Wall -Wextra -std=c++17 (no warnings).

- Test machine: Intel Xeon @ 2.30 GHz, Linux (Ubuntu 24.04), g++ 13.3.0, optimisations off (-O0) as the lab requires.

- Only the code under study is inside the timed region; array filling, copying and output are outside it.

- Fast measurements are averaged over 3–5 runs. Very slow runs (bubble sort at n = 100,000, 800×800 matrix) were run once, as the lab allows.

# Set 1 — Foundational Exercises

## Exercise 1 — Timing an Array Sum (Linear Time)

| **Input size (n)** | **Time (µs)** | **Notes** |
|---|---|---|
| 1,000 | 1.95 | baseline |
| 5,000 | 9.45 | ~5x n → ~4.9x time |
| 10,000 | 18.98 | 2x n → 2.0x time |
| 50,000 | 94.61 | 5x n → 5.0x time |
| 100,000 | 201.54 | 2x n → 2.1x time |

**Reflection.** Yes. Each time n grows, the time grows by almost the same factor: 10,000 → 50,000 (×5) gives ×5.0 in time, and 50,000 → 100,000 (×2) gives ×2.1. Time is directly proportional to n, which is linear time, O(n): the loop does a constant amount of work per element.

## Exercise 2 — Linear Search: Best, Average and Worst Case

| **n** | **Best (µs)** | **Avg (µs)** | **Worst (µs)** |
|---|---|---|---|
| 1,000 | 0.039 | 0.46 | 0.8 |
| 5,000 | 0.044 | 1.94 | 3.67 |
| 10,000 | 0.044 | 3.78 | 7.38 |
| 50,000 | 0.043 | 18.35 | 36.6 |
| 100,000 | 0.062 | 95.11 | 179.81 |

**Reflection.** The worst case (key not present) matches the O(n) bound: it grows from 0.8 µs to about 180 µs as n grows 100 times, because every element must be checked. The average case (key in the middle) is about half of the worst case, still O(n). The best case stays at roughly 0.04–0.06 µs for every n, because the key is found on the first comparison and the loop stops immediately — O(1), independent of n.

## Exercise 3 — Bubble Sort: Watching O(n²) Grow

| **n** | **Sum time, Ex. 1 (µs)** | **Bubble sort time (µs)** | **Notes** |
|---|---|---|---|
| 1,000 | 1.7 | 1,454 | about 1.5 ms |
| 5,000 | 9.54 | 28,762 | ~20x from n=1,000 |
| 10,000 | 20.47 | 110,415 | ~3.8x for 2x n |
| 50,000 | 103.49 | 4,766,490 | ~43x for 5x n |
| 100,000 | 201.43 | 20,163,800 | ~4.2x for 2x n; ≈ 20 s |

```mermaid
xychart-beta
    title "Chart 1. Array sum O(n) vs Bubble sort O(n^2) - time in ms"
    x-axis "n" [1000, 5000, 10000, 50000, 100000]
    y-axis "Time (ms)"
    line [1.45, 28.76, 110.42, 4766.49, 20163.80]
    line [0.002, 0.010, 0.020, 0.103, 0.201]
```
*Chart 1. Upper line: bubble sort (O(n²)); lower line, almost flat at 0: array sum (O(n)). Linear scale.*

**Reflection.** From n = 10,000 to n = 100,000 (×10) bubble sort went from 0.11 s to 20.2 s, about ×180; from 1,000 to 10,000 it grew about ×76. The O(n²) prediction is ×100 for a 10× increase in n, so the measurements are in the right range. The deviations come from cache effects: small arrays fit in the CPU cache (faster than predicted) while 400 KB arrays partly spill out of the fastest cache levels (slower than predicted). On a log–log plot the bubble-sort line has slope ≈ 2 and the sum line slope ≈ 1, exactly as O(n²) vs O(n) predicts.

## Exercise 4 — Static Array vs Dynamic Array (new[])

sizeof(A) for the static array is always 400,000 bytes (100,000 ints), no matter how many elements are actually used.

| **n** | **Static fill (µs)** | **Dynamic fill (µs)** | **Bytes (dynamic)** |
|---|---|---|---|
| 1,000 | 0.66 | 0.8 | 4,000 |
| 5,000 | 9.06 | 4.72 | 20,000 |
| 10,000 | 5.74 | 8.36 | 40,000 |
| 50,000 | 28.69 | 48.33 | 200,000 |
| 100,000 | 61.82 | 86.28 | 400,000 |

**Reflection.** There is no meaningful timing difference: both fills are O(n) and the small differences go both ways (at n = 5,000 dynamic was faster, at n = 50,000 static was faster) — this is measurement noise and first-touch page faults, not a real speed advantage. Accessing `A[i]` or `B[i]` is the same machine operation. The real practical difference is flexibility and memory: the static array has a fixed size chosen at compile time (it always takes 400,000 bytes, and cannot hold more than 100,000 elements), lives on the stack (limited size), while the dynamic array is sized exactly to n at runtime (4,000 bytes for n = 1,000), lives on the heap, and must be released with `delete[]`.

## Exercise 5 — std::vector: push_back Growth vs reserve()

Capacity values observed while pushing 100,000 elements without reserve(): 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072. Final capacity 131,072 → 524,288 bytes for 100,000 ints (400,000 bytes needed).

| **n** | **push_back only (µs)** | **reserve + push_back (µs)** | **Capacity jumps observed** |
|---|---|---|---|
| 1,000 | 32.16 | 34.73 | 11 (final cap. 1,024) |
| 5,000 | 152.82 | 146.62 | 14 (final cap. 8,192) |
| 10,000 | 310.8 | 301.9 | 15 (final cap. 16,384) |
| 50,000 | 1,569.05 | 1,534.41 | 17 (final cap. 65,536) |
| 100,000 | 3,278.27 | 3,253.07 | 18 (final cap. 131,072) |

**Reflection.** Version (b) is at least as fast because reserve(n) allocates the whole block once, so no reallocation or copying ever happens. Version (a) must reallocate 18 times for n = 100,000 and copy the old elements each time. In our runs the gain is small (about 1–4%) because each iteration also calls rand(), which dominates the loop cost at -O0. The capacity doubles each time (1, 2, 4, … 131,072), so the total number of element copies over all reallocations is 1 + 2 + 4 + … < 2n. Spreading that O(n) total cost across n push_back calls gives a constant cost per call on average — amortised O(1) — even though the single call that triggers a reallocation is O(n).

# Set 2 — Challenge Exercises

## Challenge 1 — Bubble Sort vs std::sort

| **n** | **Bubble sort (ms)** | **std::sort (ms)** | **Ratio (bubble / std::sort)** |
|---|---|---|---|
| 1,000 | 1.46 | 0.068 | 21x |
| 2,500 | 10.37 | 0.234 | 44x |
| 5,000 | 34.84 | 0.57 | 61x |
| 10,000 | 173.27 | 1.071 | 162x |
| 25,000 | 1,377.29 | 3.203 | 430x |
| 50,000 | 4,967.52 | 5.033 | 987x |
| 100,000 | 19,678.6 | 10.762 | 1,829x |

```mermaid
xychart-beta
    title "Chart 2. Bubble sort vs std::sort - time in ms"
    x-axis "n" [1000, 2500, 5000, 10000, 25000, 50000, 100000]
    y-axis "Time (ms)"
    line [1.5, 10.4, 34.8, 173.3, 1377.3, 4967.5, 19678.6]
    line [0.07, 0.23, 0.57, 1.07, 3.20, 5.03, 10.76]
```
*Chart 2. Upper line: bubble sort (O(n²)); lower line: std::sort (O(n log n)), on identical random data. Linear scale.*

**Reflection.** The gap becomes dramatic from about n = 10,000 (bubble sort 173 ms vs 1 ms, ratio ≈ 160×) and explodes at n = 25,000–100,000 (1.4 s, 5 s and 19.7 s vs 3–11 ms; ratio ≈ 430×, 990× and 1,830×). The ratio itself roughly doubles each time n doubles, which is exactly what n² / (n log n) = n / log n predicts. Extrapolating to n = 1,000,000: bubble sort would take ≈ 100 × 19.7 s ≈ 33 minutes, std::sort ≈ 0.12 s, a ratio of roughly 15,000×. The lecture's 40 s vs 70 h is a ratio of about 6,300× — the same order of magnitude, so our measurements confirm the lecture's message: for large n the choice of algorithm matters far more than the speed of the computer.

**Discussion.** Both sorts were run on copies of the same random array, and the program checks that both produce identical sorted output. Bubble sort performs about n²/2 comparisons, so its time grows ~4× per doubling of n (we measured ×3.6 to ×4.1 from 25,000 upward). std::sort (introsort) does about n log₂ n comparisons and its time grows only slightly more than 2× per doubling (×2.1 from 50,000 to 100,000). At small n (1,000) both are fast and the ratio is only ~21×, which is why simple quadratic algorithms are acceptable for tiny inputs but unusable for large ones.

## Challenge 2 — Matrix Multiplication: Cubic Time and Quadratic Space

| **n** | **Multiply time (ms)** | **Approx. bytes used (3n²·4)** | **Notes** |
|---|---|---|---|
| 50 | 0.72 | 30,000 | baseline |
| 100 | 5.41 | 120,000 | ×7.5 time for 2x n |
| 200 | 44.99 | 480,000 | ×8.3 |
| 400 | 452.01 | 1,920,000 | ×10.0 |
| 800 | 3,889.57 | 7,680,000 | ×8.6 (single run) |

**Reflection.** Each doubling of n multiplied the time by roughly 7.5–10, i.e. close to 8 = 2³, which matches O(n³): the triple loop performs n·n·n multiply-add operations. The jump to ×10 at n = 400 is a cache effect (the column access `Y[k][j]` stops fitting in cache). Memory grows exactly 4× per doubling (30 KB → 120 KB → 480 KB → 1.92 MB → 7.68 MB), which matches the O(n²) space prediction for three n×n matrices. (`vector<vector<int>>` adds a small per-row overhead of 24 bytes, negligible here.)

## Challenge 3 — Recursive vs Iterative Fibonacci

| **n** | **Recursive time (ms)** | **Iterative time (µs)** | **Notes** |
|---|---|---|---|
| 20 | 0.048 | 0.11 | F(20) = 6,765 |
| 25 | 0.549 | 0.122 | recursive ×11.4 vs n−5 |
| 30 | 6.095 | 0.134 | recursive ×11.1 vs n−5 |
| 35 | 75.239 | 0.175 | recursive ×12.3 vs n−5 |
| 40 | 780.15 | 0.178 | recursive ×10.4 vs n−5 |
| 1,000 | not feasible | 2.17 | iterative only |
| 1,000,000 | not feasible | 2,181.92 | iterative only |
| 100,000,000 | not feasible | 219,574 | iterative only |

**Reflection.** Every +5 in n multiplied the recursive time by about 10–12 (×11.4, ×11.1, ×12.3, ×10.4), close to φ⁵ ≈ 11.1, where φ ≈ 1.618 is the golden ratio: the naive recursion recomputes the same subproblems again and again, so the number of calls grows like φⁿ (exponential, O(2ⁿ) family). The iterative version computes each Fibonacci number exactly once in a single loop of n steps, so its time is O(n): it needs 0.18 µs for n = 40 (versus 780 ms recursively — over 4 million times faster), 2.2 ms for n = 1,000,000 and 0.22 s for n = 100,000,000, growing exactly ×100 when n grows ×100. (For large n the value overflows 64 bits; unsigned arithmetic is used so only the timing is meaningful there.)

## Challenge 4 — Space vs Speed: Array, Vector and Linked List

sizeof(Node) = 16 bytes: 4 bytes int + 8 bytes pointer + 4 bytes alignment padding. Search key = the last inserted value (near the end).

| **Structure (n)** | **Insert time (µs)** | **Search time (µs)** | **Bytes / element** | **Total bytes** |
|---|---|---|---|---|
| vector (10,000) | 111.93 | 27.22 | 6.55 | 65,536 |
| array (10,000) | 9.68 | 7.66 | 4 | 40,000 |
| linked list (10,000) | 256.95 | 19.06 | 16 | 160,000 |
| vector (100,000) | 922.1 | 247.49 | 5.24 | 524,288 |
| array (100,000) | 131.5 | 76.62 | 4 | 400,000 |
| linked list (100,000) | 2,341.59 | 495.52 | 16 | 1,600,000 |
| vector (1,000,000) | 9,671.29 | 3,260.03 | 4.19 | 4,194,304 |
| array (1,000,000) | 2,471.67 | 2,274.78 | 4 | 4,000,000 |
| linked list (1,000,000) | 25,213.9 | 5,200.52 | 16 | 16,000,000 |

**Reflection.** The raw array is fastest to insert into (one allocation, then direct writes) — at n = 1,000,000 it took 2.5 ms vs 9.7 ms for vector (push_back function calls at -O0 plus 20 reallocations) and 25 ms for the linked list (one new per node). The array is also fastest to search (contiguous memory, cache-friendly), with vector close behind; the linked list is the slowest to search (5.2 ms vs 2.3 ms at 1,000,000) because following next pointers jumps around memory. The linked list uses the most memory: 16 bytes per element (4× the 4 bytes of the array), plus allocator overhead per node that is not even counted here. Vector uses 4–6.5 bytes per element because capacity() is rounded up to a power of two. Storing a pointer in every node therefore costs both space (the pointer is twice as large as the data) and time (poor cache locality), and all three structures are still O(n) to build and O(n) to search.

# Set 2 results and the growth-rate chart from lecture

Our Set 2 measurements place real programs on the lecture's growth-rate chart. std::sort behaved like n log n (time a little more than doubles when n doubles), bubble sort like n² (×4 per doubling), matrix multiplication like n³ (×8 per doubling), and naive recursive Fibonacci like an exponential function (×11 for every +5 in n) — the steepest curve, which made n = 40 already take almost a second. The iterative Fibonacci and the data-structure operations in Challenge 4 sat on the linear n curve, and the best case of linear search in Set 1 was effectively constant. The gaps between these curves grow without limit: at n = 100,000 bubble sort was already ~1,800× slower than std::sort, while a faster CPU would only change all times by a constant factor. Constant factors and cache effects shifted our curves up or down, but the shape of every curve matched its Big-O class.
