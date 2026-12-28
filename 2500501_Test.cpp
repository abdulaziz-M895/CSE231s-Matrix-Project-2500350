#include <iostream>
#include <string>
#include <cstdlib>
#include <complex>

using namespace std;
typedef complex<double> cd;

void error() {
    cout << "ERROR";
    exit(0);
}

string trim(const string &s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

// Accepts: -i  5  -2.5  3i  4-i  4+2i  
cd parseValue(const string &s) {
    // if there is an index of a character that is not allowed, an error will be thrown
    if (s.find_first_not_of("0123456789.+-ei") != string::npos) error();
    if (s == "i" || s == "+i") return cd(0, 1);
    if (s == "-i") return cd(0, -1);

    // Read first number (real)
    const char *start = s.c_str();
    char *end;
    double first = strtod(start, &end); // 3.14159 kg
    if (end == start) error(); // ++2

    // Check what's left
    string rest = end;
    if (rest.empty()) return cd(first, 0); // 5
    if (rest == "i") return cd(0, first); //  3i
    if (rest == "+i") return cd(first, 1); // 4+i
    if (rest == "-i") return cd(first, -1); // 4-i

    // Read Second Number (imag)         4+2i
    if (rest[0] != '+' && rest[0] != '-') error(); // What's left must begin with + or -
    const char *start2 = rest.c_str();
    char *end2;
    double second = strtod(start2, &end2);
    if (end2 == start2 || string(end2) != "i") error(); // 2+    2+3
    return cd(first, second);
}

int main() {
    string line;
    cout << "Type a test case (q to quit)\n";

    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) break;

        string s = trim(line);
        if (s == "q") break;
        cout << "trim       -> [" << s << "]\n";

        // a whole matrix is only trimmed; parseValue takes one number
        if (!s.empty() && s[0] == '[') continue;

        cout << "parseValue -> ";
        cd z = parseValue(s);   // invalid input prints ERROR and exits
        cout << "real = " << z.real() << ", imag = " << z.imag() << "\n";
    }
    return 0;
}
/*
    Test cases for error(), trim() and parseValue()
    #  Input                      trim() output        parseValue() result
    1) "     lwfadjf   adfa   "   [lwfadjf   adfa]     ERROR (invalid characters)
    2) "     342  "               [342]                real = 342, imag = 0
    3) "4+i  "                    [4+i]                real = 4, imag = 1
 */