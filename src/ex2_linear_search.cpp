// Exercise 2 - Linear Search: Best, Average and Worst Case
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

int linearSearch(int A[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (A[i] == key) return i;
    }
    return -1;
}

double timeSearch(int A[], int n, int key, int runs) {
    double total = 0;
    volatile int sink = 0;
    for (int r = 0; r < runs; r++) {
        auto start = high_resolution_clock::now();
        sink = linearSearch(A, n, key);
        auto stop = high_resolution_clock::now();
        total += duration_cast<nanoseconds>(stop - start).count() / 1000.0;
    }
    (void)sink;
    return total / runs;
}

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const int RUNS = 5;
    cout << "n,best_us,avg_us,worst_us" << endl;
    for (int n : sizes) {
        int* A = new int[n];
        for (int i = 0; i < n; i++) A[i] = rand() % 1000000;  // values >= 0
        double best  = timeSearch(A, n, A[0], RUNS);        // key is first element
        double avg   = timeSearch(A, n, A[n / 2], RUNS);    // key near the middle
        double worst = timeSearch(A, n, -999999, RUNS);     // key not present
        cout << n << "," << best << "," << avg << "," << worst << endl;
        delete[] A;
    }
    return 0;
}
