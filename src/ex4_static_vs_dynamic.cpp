// Exercise 4 - Static Array vs. Dynamic Array (new[])
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

int main() {
    srand(42);
    const int CAP = 100000;
    int A[CAP];                       // static array, size fixed at compile time
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const int RUNS = 5;

    cout << "sizeof(A) = " << sizeof(A) << " bytes (always, regardless of n)" << endl;
    cout << "n,static_fill_us,dynamic_fill_us,dynamic_bytes" << endl;
    for (int n : sizes) {
        int* B = new int[n];          // dynamic array, sized exactly to n at runtime
        double tStatic = 0, tDynamic = 0;
        for (int r = 0; r < RUNS; r++) {
            auto s1 = high_resolution_clock::now();
            for (int i = 0; i < n; i++) A[i] = i;
            auto e1 = high_resolution_clock::now();
            tStatic += duration_cast<nanoseconds>(e1 - s1).count() / 1000.0;

            auto s2 = high_resolution_clock::now();
            for (int i = 0; i < n; i++) B[i] = i;
            auto e2 = high_resolution_clock::now();
            tDynamic += duration_cast<nanoseconds>(e2 - s2).count() / 1000.0;
        }
        cout << n << "," << tStatic / RUNS << "," << tDynamic / RUNS << ","
             << n * sizeof(int) << endl;
        delete[] B;                   // always release dynamic memory
    }
    return 0;
}
