// Challenge 1 - Bubble Sort vs. std::sort: Empirical vs. Theoretical
#include <chrono>
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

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
    srand(7);
    const int sizes[] = {1000, 2500, 5000, 10000, 25000, 50000, 100000};
    cout << "n,bubble_ms,stdsort_ms,ratio" << endl;
    for (int n : sizes) {
        int* data  = new int[n];
        for (int i = 0; i < n; i++) data[i] = rand();
        int* copy1 = new int[n];
        int* copy2 = new int[n];
        for (int i = 0; i < n; i++) { copy1[i] = data[i]; copy2[i] = data[i]; }

        auto s1 = high_resolution_clock::now();
        bubbleSort(copy1, n);
        auto e1 = high_resolution_clock::now();
        double bubbleMs = duration_cast<microseconds>(e1 - s1).count() / 1000.0;

        // std::sort is fast, so average it over several fresh copies
        const int RUNS = 5;
        double sortMs = 0;
        for (int r = 0; r < RUNS; r++) {
            for (int i = 0; i < n; i++) copy2[i] = data[i];
            auto s2 = high_resolution_clock::now();
            sort(copy2, copy2 + n);
            auto e2 = high_resolution_clock::now();
            sortMs += duration_cast<nanoseconds>(e2 - s2).count() / 1e6;
        }
        sortMs /= RUNS;

        bool same = equal(copy1, copy1 + n, copy2);   // sanity check
        cout << n << "," << bubbleMs << "," << sortMs << "," << bubbleMs / sortMs
             << (same ? "" : ",MISMATCH") << endl;
        delete[] data;
        delete[] copy1;
        delete[] copy2;
    }
    return 0;
}
