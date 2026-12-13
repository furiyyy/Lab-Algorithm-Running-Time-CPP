// Exercise 3 - Bubble Sort: Watching O(n^2) Grow (compared with array sum)
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

int arraySum(int A[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += A[i];
    return sum;
}

void bubbleSort(int A[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const int RUNS = 3;
    cout << "n,sum_us,bubble_us" << endl;
    for (int n : sizes) {
        int* original = new int[n];
        for (int i = 0; i < n; i++) original[i] = rand() % 1000000;
        int* A = new int[n];

        // array sum (Exercise 1) on the same data
        double sumTotal = 0;
        volatile int sink = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            sink = arraySum(original, n);
            auto stop = high_resolution_clock::now();
            sumTotal += duration_cast<nanoseconds>(stop - start).count() / 1000.0;
        }
        (void)sink;

        // bubble sort: a FRESH copy of the same random data for every run
        int runs = (n >= 100000) ? 1 : RUNS;   // n = 100,000 takes ~30 s per run
        double bubTotal = 0;
        for (int r = 0; r < runs; r++) {
            for (int i = 0; i < n; i++) A[i] = original[i];   // untimed copy
            auto start = high_resolution_clock::now();
            bubbleSort(A, n);
            auto stop = high_resolution_clock::now();
            bubTotal += duration_cast<microseconds>(stop - start).count();
        }
        cout << n << "," << sumTotal / RUNS << "," << bubTotal / runs << endl;
        delete[] A;
        delete[] original;
    }
    return 0;
}
