#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <complex>
#include <cstdlib>
#include <cmath>
#include <algorithm>

using namespace std;

typedef complex<double> cd;
const int MAX = 100;

struct Matrix {
    int rows, cols;
    cd v[MAX][MAX];
};


Matrix A, B, R, P, W;

void error() {
    cout << "ERROR";
    exit(0);
}

string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

string readLine() {
    string line;
    if (!getline(cin, line)) error();
    return trim(line);
}

// Accepts: 5  -2.5  3i  -i  4+2i  4-i
cd parseValue(const string& s) {
    if (s.find_first_not_of("0123456789.+-ei") != string::npos) error();
    if (s == "i" || s == "+i") return cd(0, 1);
    if (s == "-i") return cd(0, -1);

    const char* start = s.c_str();
    char* end;
    double first = strtod(start, &end);
    if (end == start) error();

    string rest = end;
    if (rest.empty()) return cd(first, 0);
    if (rest == "i") return cd(0, first);
    if (rest == "+i") return cd(first, 1);
    if (rest == "-i") return cd(first, -1);
    if (rest[0] != '+' && rest[0] != '-') error();

    const char* start2 = rest.c_str();
    char* end2;
    double second = strtod(start2, &end2);
    if (end2 == start2 || string(end2) != "i") error();
    return cd(first, second);
}

void readMatrix(Matrix& m) {
    string s = readLine();
    if (s.size() < 3 || s[0] != '[' || s[s.size() - 1] != ']') error();
    s = s.substr(1, s.size() - 2);

    m.rows = 0;
    m.cols = 0;
    size_t pos = 0;
    while (true) {
        size_t semi = s.find(';', pos);
        string row = s.substr(pos, semi == string::npos ? string::npos : semi - pos);

        if (m.rows == MAX) error();
        istringstream in(row);
        string token;
        int c = 0;
        while (in >> token) {
            if (c == MAX) error();
            m.v[m.rows][c++] = parseValue(token);
        }
        if (c == 0) error();
        if (m.rows == 0) m.cols = c;
        else if (c != m.cols) error();
        m.rows++;

        if (semi == string::npos) break;
        pos = semi + 1;
    }
}

// Rounds to 4 decimals and removes "-0"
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

void printMatrix(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        if (i) cout << ";";
        for (int j = 0; j < m.cols; j++) {
            if (j) cout << " ";
            cout << valueToString(m.v[i][j]);
        }
    }
    cout << "]";
}

// sign = 1 for add, -1 for subtract
void addSub(const Matrix& x, const Matrix& y, Matrix& out, double sign) {
    if (x.rows != y.rows || x.cols != y.cols) error();
    out.rows = x.rows;
    out.cols = x.cols;
    for (int i = 0; i < x.rows; i++)
        for (int j = 0; j < x.cols; j++)
            out.v[i][j] = x.v[i][j] + sign * y.v[i][j];
}

// out must not be the same object as x or y
void multiply(const Matrix& x, const Matrix& y, Matrix& out) {
    if (x.cols != y.rows) error();
    out.rows = x.rows;
    out.cols = y.cols;
    for (int i = 0; i < x.rows; i++)
        for (int j = 0; j < y.cols; j++) {
            cd sum = 0;
            for (int k = 0; k < x.cols; k++)
                sum += x.v[i][k] * y.v[k][j];
            out.v[i][j] = sum;
        }
}

// Binary exponentiation 
void power(Matrix& base, long long n, Matrix& out) {
    if (base.rows != base.cols) error();
    out.rows = out.cols = base.rows;
    for (int i = 0; i < out.rows; i++)
        for (int j = 0; j < out.cols; j++)
            out.v[i][j] = (i == j) ? 1 : 0;

    while (n > 0) {
        if (n % 2 == 1) {
            multiply(out, base, W);
            out = W;
        }
        n /= 2;
        if (n > 0) {
            multiply(base, base, W);
            base = W;
        }
    }
}

int pivotRow(const Matrix& m, int col) {
    int best = col;
    for (int i = col + 1; i < m.rows; i++)
        if (abs(m.v[i][col]) > abs(m.v[best][col])) best = i;
    return best;
}

void swapRows(Matrix& m, int a, int b) {
    for (int j = 0; j < m.cols; j++) swap(m.v[a][j], m.v[b][j]);
}

// Gaussian elimination 
cd determinant(Matrix& m) {
    if (m.rows != m.cols) error();
    int n = m.rows;
    cd det = 1;
    for (int c = 0; c < n; c++) {
        int p = pivotRow(m, c);
        if (abs(m.v[p][c]) == 0) return 0;
        if (p != c) {
            swapRows(m, p, c);
            det = -det;
        }
        det *= m.v[c][c];
        for (int i = c + 1; i < n; i++) {
            cd f = m.v[i][c] / m.v[c][c];
            for (int j = c; j < n; j++) m.v[i][j] -= f * m.v[c][j];
        }
    }
    return det;
}

// Gauss-Jordan elimination , singular matrix -> ERROR
void inverse(Matrix& m, Matrix& inv) {
    if (m.rows != m.cols) error();
    int n = m.rows;
    inv.rows = inv.cols = n;

    double largest = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            inv.v[i][j] = (i == j) ? 1 : 0;
            largest = max(largest, abs(m.v[i][j]));
        }

    for (int c = 0; c < n; c++) {
        int p = pivotRow(m, c);
        if (abs(m.v[p][c]) <= largest * 1e-12) error();
        swapRows(m, p, c);
        swapRows(inv, p, c);

        cd d = m.v[c][c];
        for (int j = 0; j < n; j++) {
            m.v[c][j] /= d;
            inv.v[c][j] /= d;
        }
        for (int i = 0; i < n; i++) {
            if (i == c) continue;
            cd f = m.v[i][c];
            for (int j = 0; j < n; j++) {
                m.v[i][j] -= f * m.v[c][j];
                inv.v[i][j] -= f * inv.v[c][j];
            }
        }
    }
}

long long readPower() {
    string s = readLine();
    if (s.empty() || s.size() > 18 || s.find_first_not_of("0123456789") != string::npos) error();
    long long n = atoll(s.c_str());
    if (n <= 0) error();
    return n;
}

int main() {
    readMatrix(A);
    string op = readLine();

    if (op == "+" || op == "-") {
        readMatrix(B);
        addSub(A, B, R, op == "+" ? 1 : -1);
        printMatrix(R);
    }
    else if (op == "*") {
        readMatrix(B);
        multiply(A, B, R);
        printMatrix(R);
    }
    else if (op == "/") {
        readMatrix(B);
        inverse(B, P);
        multiply(A, P, R);
        printMatrix(R);
    }
    else if (op == "^") {
        if (A.rows != A.cols) error();
        power(A, readPower(), R);
        printMatrix(R);
    }
    else if (op == "T") {
        R.rows = A.cols;
        R.cols = A.rows;
        for (int i = 0; i < A.rows; i++)
            for (int j = 0; j < A.cols; j++)
                R.v[j][i] = A.v[i][j];
        printMatrix(R);
    }
    else if (op == "D") {
        cout << valueToString(determinant(A));
    }
    else if (op == "I") {
        inverse(A, R);
        printMatrix(R);
    }
    else {
        error();
    }
    
    //Examples
    /*
      Example 0
         (Add Operator using complex numbers)
         [1+2i 3-i;-2i 4]
         +
         [2-3i 1+i;5+2i -1+i]
         Output:
         [3-i 4;5 3+i]

    Example 1 
        (Add Operator)
        [1 -2.5 3;4 5.25 6;7 8 9.12]
        +
        [3 4.2 10.2;12 -1 0;67 2 13]
        
         Output:

        [4 1.7 13.2;16 4.25 6;74 10 22.12]

        Example 2
        (Power Operator)
        [1 -2.5;4 5.2]
        ^
        2

         Output:

        [-9 -15.5;24.8 17.04]

        Example 3 (Transpose Operator)
        [1 -2.5;4 5.2]
        T

         Output:

        [1 4;-2.5 5.2]

        Example 4 (Determinant Operator)
        [1 -2.5;4 5.2]
        D

         Output:

        15.2

        Example 5 (Inverse Operator)
        [1 -2.5;4 5.2]
        I

         Output:

        [0.3421 0.1645;-0.2632 0.0658]

        Example 6 (error in the input matrix format)
        [1 -2.5 10;4 5.2]

         Output:

        ERROR

        Example 7 (error in the operator requirement)
        [1 -2.5 10;4 5.2 12]
        D

         Output:

        ERROR

        Example 8 (error in the operator requirement)
        [1 -2.5 3;4 5.25 6;7 8 9.12]
        *
        [3 4.2 10.2;12 -1 0] 

         Output:

        ERROR

        */

    return 0;
}
