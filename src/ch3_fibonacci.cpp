// Challenge 3 - Recursive vs. Iterative Fibonacci: Exponential vs. Linear
#include <chrono>
#include <iostream>
using namespace std;
using namespace std::chrono;

long long fibRecursive(int n) {
    if (n <= 1) return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);   // exponential calls
}

// unsigned arithmetic so that very large n wraps around instead of
// causing signed-overflow undefined behaviour (only the timing matters here)
unsigned long long fibIterative(int n) {
    unsigned long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return a;
}

int main() {
    const int recSizes[] = {20, 25, 30, 35, 40};
    cout << "n,recursive_ms,iterative_us,fib_value" << endl;
    for (int n : recSizes) {
        auto s1 = high_resolution_clock::now();
        volatile long long r = fibRecursive(n);
        auto e1 = high_resolution_clock::now();
        auto s2 = high_resolution_clock::now();
        volatile unsigned long long it = fibIterative(n);
        auto e2 = high_resolution_clock::now();
        cout << n << "," << duration_cast<microseconds>(e1 - s1).count() / 1000.0 << ","
             << duration_cast<nanoseconds>(e2 - s2).count() / 1000.0 << "," << r << endl;
        (void)it;
    }
    const int itSizes[] = {1000, 1000000, 100000000};
    cout << "iterative only:" << endl << "n,iterative_us" << endl;
    for (int n : itSizes) {
        auto s = high_resolution_clock::now();
        volatile unsigned long long it = fibIterative(n);
        auto e = high_resolution_clock::now();
        (void)it;
        cout << n << "," << duration_cast<nanoseconds>(e - s).count() / 1000.0 << endl;
    }
    return 0;
}
