// Exercise 5 - std::vector: push_back growth vs. reserve()
#include <chrono>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const int RUNS = 5;

    // Show how capacity grows (untimed demonstration for n = 100,000)
    {
        vector<int> v;
        size_t lastCap = v.capacity();
        cout << "Capacity jumps (n = 100000):";
        for (int i = 0; i < 100000; i++) {
            v.push_back(rand());
            if (v.capacity() != lastCap) {
                lastCap = v.capacity();
                cout << " " << lastCap;
            }
        }
        cout << endl;
        cout << "final size: " << v.size() << ", capacity: " << v.capacity()
             << ", bytes (by capacity): " << v.capacity() * sizeof(int) << endl;
    }

    cout << "n,pushback_us,reserve_us,capacity_jumps,final_capacity" << endl;
    for (int n : sizes) {
        double tA = 0, tB = 0;
        int jumps = 0;
        size_t finalCap = 0;
        for (int r = 0; r < RUNS; r++) {
            // (a) no reservation
            auto s1 = high_resolution_clock::now();
            vector<int> v;
            for (int i = 0; i < n; i++) v.push_back(rand());
            auto e1 = high_resolution_clock::now();
            tA += duration_cast<nanoseconds>(e1 - s1).count() / 1000.0;
            finalCap = v.capacity();

            // (b) reserved ahead of time
            auto s2 = high_resolution_clock::now();
            vector<int> w;
            w.reserve(n);
            for (int i = 0; i < n; i++) w.push_back(rand());
            auto e2 = high_resolution_clock::now();
            tB += duration_cast<nanoseconds>(e2 - s2).count() / 1000.0;
        }
        // count capacity jumps (untimed)
        vector<int> c;
        size_t last = c.capacity();
        for (int i = 0; i < n; i++) {
            c.push_back(i);
            if (c.capacity() != last) { jumps++; last = c.capacity(); }
        }
        cout << n << "," << tA / RUNS << "," << tB / RUNS << "," << jumps << ","
             << finalCap << endl;
    }
    return 0;
}
