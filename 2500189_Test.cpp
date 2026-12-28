#include <iostream>
#include <complex>
#include <algorithm>
#include <cstdlib>
using namespace std;

typedef complex<double> cd;
const int MAX = 100;
cd A[MAX][MAX], B[MAX][MAX], R[MAX][MAX];

// ---- helpers taken from teammates (not your part) ----
// From Abdul Aziz
void error() { cout << "ERROR"; exit(0); }

// From Mazen Elsharkasy
void swapRows(cd m[MAX][MAX], int n, int a, int b) {
    for (int j = 0; j < n; j++) swap(m[a][j], m[b][j]);
}

// From Mazen Elsharkasy
int pivotRow(cd m[MAX][MAX], int n, int col) {
    int best = col;
    for (int i = col + 1; i < n; i++)
        if (abs(m[i][col]) > abs(m[best][col])) best = i;
    return best;
}

// ---- My Part (Kareem Hatem) ----
cd determinant(cd m[MAX][MAX], int n) {
    cd det = 1;
    for (int c = 0; c < n; c++) {
        int p = pivotRow(m, n, c);
        if (abs(m[p][c]) == 0) return 0;
        if (p != c) {
            swapRows(m, n, p, c);
            det = -det;
        }
        det *= m[c][c];
        for (int i = c + 1; i < n; i++) {
            cd f = m[i][c] / m[c][c];
            for (int j = c; j < n; j++) m[i][j] -= f * m[c][j];
        }
    }
    return det;
}

void inverse(cd m[MAX][MAX], int n, cd inv[MAX][MAX]) {
    double largest = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            inv[i][j] = (i == j) ? 1 : 0;
            largest = max(largest, abs(m[i][j]));
        }

    for (int c = 0; c < n; c++) {
        int p = pivotRow(m, n, c);
        if (abs(m[p][c]) <= largest * 1e-12) error();
        swapRows(m, n, p, c);
        swapRows(inv, n, p, c);

        cd d = m[c][c];
        for (int j = 0; j < n; j++) {
            m[c][j] /= d;
            inv[c][j] /= d;
        }

        for (int i = 0; i < n; i++) {
            if (i == c) continue;
            cd f = m[i][c];
            for (int j = 0; j < n; j++) {
                m[i][j] -= f * m[c][j];
                inv[i][j] -= f * inv[c][j];
            }
        }
    }
}

// ---- test only (the real main() is Person Mohamed Waleed's part) ----
int main() {
    int n = 2;
    double test[2][2] = {{4, 3}, {2, 1}};

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = B[i][j] = test[i][j];   // two copies

    cout << "det = " << determinant(A, n).real() << endl;

    inverse(B, n, R);
    cout << "inverse:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << R[i][j].real() << " ";
        cout << endl;
    }
}
