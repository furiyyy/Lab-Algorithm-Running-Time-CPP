// Exercise 1 - Timing an Array Sum (Linear Time, O(n))
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

int arraySum(int A[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += A[i];
    }
    return sum;
}

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const int RUNS = 5;
    cout << "n,avg_time_us" << endl;
    for (int n : sizes) {
        int* A = new int[n];
        for (int i = 0; i < n; i++) A[i] = rand() % 1000;   // untimed fill
        double total = 0;
        volatile int sink = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            sink = arraySum(A, n);                            // timed region
            auto stop = high_resolution_clock::now();
            total += duration_cast<nanoseconds>(stop - start).count() / 1000.0;
        }
        (void)sink;
        cout << n << "," << total / RUNS << endl;
        delete[] A;
    }
    return 0;
}
