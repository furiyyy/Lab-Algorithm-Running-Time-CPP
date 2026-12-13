// Challenge 2 - Matrix Multiplication: Cubic Time and Quadratic Space
#include <chrono>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

typedef vector<vector<int>> Matrix;

Matrix randomMatrix(int n) {
    Matrix M(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i][j] = rand() % 10;
    return M;
}

void multiply(const Matrix& X, const Matrix& Y, Matrix& Z, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int s = 0;
            for (int k = 0; k < n; k++) s += X[i][k] * Y[k][j];
            Z[i][j] = s;
        }
}

int main() {
    srand(42);
    const int sizes[] = {50, 100, 200, 400, 800};
    cout << "n,multiply_ms,approx_bytes" << endl;
    for (int n : sizes) {
        Matrix X = randomMatrix(n), Y = randomMatrix(n);
        Matrix Z(n, vector<int>(n, 0));
        int runs = (n >= 800) ? 1 : 3;
        double total = 0;
        for (int r = 0; r < runs; r++) {
            auto start = high_resolution_clock::now();
            multiply(X, Y, Z, n);
            auto stop = high_resolution_clock::now();
            total += duration_cast<microseconds>(stop - start).count() / 1000.0;
        }
        cout << n << "," << total / runs << "," << 3LL * n * n * sizeof(int) << endl;
    }
    return 0;
}
