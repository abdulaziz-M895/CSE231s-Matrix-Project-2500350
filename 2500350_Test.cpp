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

/* The following functions (error, trim, parseValue) aren't my functions.
They were written by my teammates and are included only so that my functions can be tested.
*/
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


// My Functions 

string readLine() {
    string line;
    if (!getline(cin, line)) error();
    return trim(line);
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


int main()
{
    Matrix A;
    cout << "Enter line: " << "\n";
    string s = readLine();
    cout<<"The line: " << "\n" << s << "\n";
    
  // input   [4 1 3+i;9 6-i 7]
   
    // Expected output [4 1 3+i;9 6-i 7]

    cout <<"\n" << "Enter Matrix: " << "\n";

    readMatrix(A);

    cout << "rows = " << A.rows << ", cols = " << A.cols << "\n";
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.cols; j++)
            cout << A.v[i][j] << " ";
        cout << "\n";
    }
        /* input:  [4 1 3+i;9 6-i 7]

      Expected output
  
    rows = 2, cols = 3
        (4, 0) (1, 0) (3, 1)
        (9, 0) (6, -1) (7, 0)


         input:  []

      Expected output

      ERROR

         input:  4 1 3 ]

      Expected output

      ERROR

        */
        

  

}

