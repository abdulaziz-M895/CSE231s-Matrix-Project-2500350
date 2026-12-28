#include <iostream>
#include <string>
#include <sstream>
#include <complex>
#include <cstdlib>

using namespace std;

typedef complex<double> cd;
const int MAX = 100;

struct Matrix {
    int rows, cols;
    cd v[MAX][MAX];
};

Matrix A, B, R, W;


void error() { throw 1; }

string readLine() {
    string s;
    if (!getline(cin, s)) error();
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}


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

long long readPower() {
    string s = readLine();
    if (s.empty() || s.size() > 18 || s.find_first_not_of("0123456789") != string::npos) error();
    long long n = atoll(s.c_str());
    if (n <= 0) error();
    return n;
}


void setM(Matrix& m, int r, int c, const double re[], const double im[] = NULL) {
    m.rows = r; m.cols = c;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m.v[i][j] = cd(re[i * c + j], im ? im[i * c + j] : 0);
}

void printM(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        if (i) cout << ";";
        for (int j = 0; j < m.cols; j++) {
            if (j) cout << " ";
            double r = m.v[i][j].real(), im = m.v[i][j].imag();
            if (im == 0) cout << r;
            else cout << r << (im > 0 ? "+" : "") << im << "i";
        }
    }
    cout << "]";
}

void testReadPower(const char* name, const string& input, const char* exp) {
    istringstream in(input + "\n");
    streambuf* old = cin.rdbuf(in.rdbuf());
    cout << name << " | Expected: " << exp << " | Actual: ";
    try { cout << readPower(); } catch (...) { cout << "ERROR"; }
    cin.rdbuf(old);
    cout << "\n";
}

int main() {
    double a1[] = {1,2,3, 4,5,6}, b1[] = {7,8, 9,10, 11,12};
    setM(A, 2, 3, a1); setM(B, 3, 2, b1);
    cout << "T1 multiply (real)     | Expected: [58 64;139 154] | Actual: ";
    try { multiply(A, B, R); printM(R); } catch (...) { cout << "ERROR"; }
    cout << "\n";

    double a2r[] = {1,3}, a2i[] = {2,-1}, b2r[] = {2,0}, b2i[] = {-1,4};
    setM(A, 1, 2, a2r, a2i); setM(B, 2, 1, b2r, b2i);
    cout << "T2 multiply (complex)  | Expected: [8+15i] | Actual: ";
    try { multiply(A, B, R); printM(R); } catch (...) { cout << "ERROR"; }
    cout << "\n";

    A.rows = 2; A.cols = 2; B.rows = 3; B.cols = 2;
    cout << "T3 multiply (mismatch) | Expected: ERROR | Actual: ";
    try { multiply(A, B, R); printM(R); } catch (...) { cout << "ERROR"; }
    cout << "\n";

    double a4[] = {1,-2.5, 4,5.2};
    setM(A, 2, 2, a4);
    cout << "T4 power (A^2)         | Expected: [-9 -15.5;24.8 17.04] | Actual: ";
    try { power(A, 2, R); printM(R); } catch (...) { cout << "ERROR"; }
    cout << "\n";

    A.rows = 2; A.cols = 3;
    cout << "T5 power (non-square)  | Expected: ERROR | Actual: ";
    try { power(A, 2, R); printM(R); } catch (...) { cout << "ERROR"; }
    cout << "\n";

    testReadPower("T6 readPower (spaces) ", " 5 ", "5");
    testReadPower("T7 readPower (neg)    ", "-2", "ERROR");

    return 0;
}