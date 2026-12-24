#include "Matrix.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;

Complex::Complex() {
    re = 0;
    im = 0;
}
Complex::Complex(float r, float i) {
    re = r;
    im = i;
}
float Complex::real() const { return re; }
float Complex::imag() const { return im; }

Complex Complex::operator+(const Complex& o) const {
    return Complex(re + o.re, im + o.im);
}
Complex Complex::operator-(const Complex& o) const {
    return Complex(re - o.re, im - o.im);
}
Complex Complex::operator*(const Complex& o) const {
    return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
}
// The caller must check o.isZero() before dividing
Complex Complex::operator/(const Complex& o) const {
    float d = o.re * o.re + o.im * o.im;
    return Complex((re * o.re + im * o.im) / d,
                   (im * o.re - re * o.im) / d);
}
float Complex::magnitude() const { return sqrt(re * re + im * im); }
bool Complex::isZero() const { return magnitude() < 1e-6f; }

// Up to 4 decimals, no trailing zeros, no "-0"
string formatFloat(float v) {
    ostringstream ss;
    ss << fixed << setprecision(4) << v;
    string s = ss.str();
    if (s.find('.') != string::npos) {
        while (s[s.size() - 1] == '0') s.erase(s.size() - 1);
        if (s[s.size() - 1] == '.') s.erase(s.size() - 1);
    }
    if (s == "-0") s = "0";
    return s;
}

string Complex::toString() const {
    string r = formatFloat(re);
    string i = formatFloat(im);
    if (i == "0") return r;
    if (r == "0") return i + "i";
    if (i[0] == '-') return r + i + "i";
    return r + "+" + i + "i";
}

Matrix::Matrix() {
    rows = 0;
    cols = 0;
}
void Matrix::setSize(int r, int c) { rows = r; cols = c; }
Complex Matrix::get(int r, int c) const {
    return Complex(real[r][c], imag[r][c]);
}
void Matrix::set(int r, int c, const Complex& value) {
    real[r][c] = value.real();
    imag[r][c] = value.imag();
}

bool Matrix::isSquare() const { return rows == cols; }
bool Matrix::sameSize(const Matrix& b) const {
    return rows == b.rows && cols == b.cols;
}
bool Matrix::canMultiply(const Matrix& b) const { return cols == b.rows; }

void Matrix::printMatrix() const {
    cout << '[';
    for (int r = 0; r < rows; r++) {
        if (r > 0) cout << ';';
        for (int c = 0; c < cols; c++) {
            if (c > 0) cout << ' ';
            cout << get(r, c).toString();
        }
    }
    cout << ']' << endl;
}

void printError() { cout << "ERROR" << endl; }
