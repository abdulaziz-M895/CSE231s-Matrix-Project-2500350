// Matrix Utilities
// printMatrix, copyMatrix, swapRows, pivotRow

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <complex>
#include <algorithm>

using namespace std;

typedef complex<double> cd;
const int MAX = 100;

cd A[MAX][MAX], B[MAX][MAX];

// ===== Not my functions
double clean(double x) {
    double r = floor(fabs(x) * 10000 + 0.5) / 10000;
    if (r == 0) return 0;
    return x < 0 ? -r : r;
}

string numberToString(double x) {
    ostringstream ss;
    ss << setprecision(12) << x;
    return ss.str();
}

string valueToString(cd z) {
    double re = clean(z.real());
    double im = clean(z.imag());
    if (im == 0) return numberToString(re);

    string imag;
    if (im == 1) imag = "i";
    else if (im == -1) imag = "-i";
    else imag = numberToString(im) + "i";

    if (re == 0) return imag;
    return numberToString(re) + (im > 0 ? "+" : "") + imag;
}

cd parseValue(const string &s) {
    if (s.find_first_not_of("0123456789.+-ei") != string::npos) { cout << "ERROR"; exit(0); }
    if (s == "i" || s == "+i") return cd(0, 1);
    if (s == "-i") return cd(0, -1);
    char *end;
    double first = strtod(s.c_str(), &end);
    if (end == s.c_str()) { cout << "ERROR"; exit(0); }
    string rest = end;
    if (rest.empty()) return cd(first, 0);
    if (rest == "i") return cd(0, first);
    if (rest == "+i") return cd(first, 1);
    if (rest == "-i") return cd(first, -1);
    char *end2;
    double second = strtod(rest.c_str(), &end2);
    if ((rest[0] != '+' && rest[0] != '-') || end2 == rest.c_str() || string(end2) != "i") { cout << "ERROR"; exit(0); }
    return cd(first, second);
}


void inputMatrix(cd m[MAX][MAX], int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            string s;
            if (!(cin >> s)) { cout << "ERROR"; exit(0); }
            m[i][j] = parseValue(s);
        }
}

// ===== My functions =====

// 1) printMatrix
void printMatrix(cd m[MAX][MAX], int rows, int cols) {
    cout << "[";
    for (int i = 0; i < rows; i++) {
        if (i) cout << ";";
        for (int j = 0; j < cols; j++) {
            if (j) cout << " ";
            cout << valueToString(m[i][j]);
        }
    }
    cout << "]";
}

// 2) copyMatrix
void copyMatrix(cd from[MAX][MAX], cd to[MAX][MAX], int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            to[i][j] = from[i][j];
}

// 3) swapRows
void swapRows(cd m[MAX][MAX], int n, int a, int b) {
    for (int j = 0; j < n; j++) swap(m[a][j], m[b][j]);
}

// 4) pivotRow
int pivotRow(cd m[MAX][MAX], int n, int col) {
    int best = col;
    for (int i = col + 1; i < n; i++)
        if (abs(m[i][col]) > abs(m[best][col])) best = i;
    return best;
}

int main() {
    int n, a, b, col;

    cout << "Enter size n: ";
    if (!(cin >> n) || n < 1 || n > MAX) { cout << "ERROR"; return 0; }

    cout << "Enter matrix elements:" << endl;
    inputMatrix(A, n);

    // Test 1: printMatrix
    cout << "printMatrix: ";
    printMatrix(A, n, n);
    cout << endl;

    // Test 2: copyMatrix 
    cout << "Enter second matrix elements:" << endl;
    inputMatrix(B, n);
    cout << "B before copy: ";
    printMatrix(B, n, n);
    cout << endl;

    copyMatrix(A, B, n);
    cout << "B after copy: ";
    printMatrix(B, n, n);
    cout << endl;

    // Test 3: pivotRow
    cout << "Enter column number (starts from 0): ";
    if (!(cin >> col) || col < 0 || col >= n) { cout << "ERROR"; return 0; }
    cout << "pivotRow: " << pivotRow(A, n, col) << endl;

    // Test 4: swapRows
    cout << "Enter two row numbers (start from 0): ";
    if (!(cin >> a >> b) || a < 0 || a >= n || b < 0 || b >= n) { cout << "ERROR"; return 0; }
    swapRows(A, n, a, b);
    cout << "swapRows: ";
    printMatrix(A, n, n);
    cout << endl;

    return 0;
}

/*
Test example:
Input:
3
2 1 0 1 5 2 -7 3 1
9 9 9 9 9 9 9 9 9 
0
0 2

Output:
printMatrix: [2 1 0;1 5 2;-7 3 1]
before copy: [9 9 9;9 9 9;9 9 9]
after copy: [2 1 0;1 5 2;-7 3 1]
pivotRow: 2
swapRows: [-7 3 1;1 5 2;2 1 0]
*/
