// Mohamed Waleed 2500510 =======  Test for: clean(), numberToString(), valueToString()
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <complex> 

using namespace std;
typedef complex<double> cd;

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

int main() {
    double re, im;
    cout << "Enter real and imaginary parts (example: 4.12345  -1 ). Ctrl+C to exit.\n";
    while (cin >> re >> im)
        cout << "Result: " << valueToString(cd(re, im)) << endl;// output : 4.1235-i 
    return 0;
}