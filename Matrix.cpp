#include "Matrix.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <limits>
#include <vector>
using namespace std;

//Habiba's part
Complex::Complex() {
    re = 0;
    im = 0;
}
Complex::Complex(float r) {
    re = r;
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

bool runOperation(const Matrix& a, char op) {
    Matrix b, result;
    string line;

    // operators that need a second matrix
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        getline(cin, line);
        if (!b.parse(line)) return false;

        bool ok;
        if (op == '+') ok = a.add(b, result);
        else if (op == '-') ok = a.subtract(b, result);
        else if (op == '*') ok = a.multiply(b, result);
        else ok = a.divide(b, result);
        if (!ok) return false;
    }
    else if (op == '^') {
        int x;
        getline(cin, line);
        if (!parsePower(line, x)) return false;
        if (!a.power(x, result)) return false;
    }
    else if (op == 'T') {
        a.transpose(result);
    }
    else if (op == 'I') {
        if (!a.inverse(result)) return false;
    }
    else if (op == 'D') {
        Complex det;
        if (!a.determinant(det)) return false;
        cout << det.toString() << endl;   // a number, not a matrix
        return true;
    }
    else {
        return false;
    }

    result.printMatrix();
    return true;
}
//End of Habiba's part

// malak part starts multiplication and power
bool Matrix::multiply(const Matrix& b, Matrix& result) const {
    if (!canMultiply(b)) return false;

    // Use a temporary so that result can safely be *this or b
    Matrix temp;
    temp.setSize(rows, b.cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            Complex sum(0, 0);
            for (int k = 0; k < cols; k++) {
                sum = sum + get(i, k) * b.get(k, j);
            }
            temp.set(i, j, sum);
        }
    }

    result = temp;
    return true;
}

bool Matrix::power(int x, Matrix& result) const {
    if (!isSquare() || x <= 0) return false;

    // Start with the identity matrix
    Matrix answer;
    answer.setSize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            answer.set(i, j, Complex(i == j ? 1 : 0, 0));
        }
    }

    // Exponentiation by squaring
    Matrix base = *this;
    while (x > 0) {
        if (x % 2 == 1) {
            if (!answer.multiply(base, answer)) return false;
        }
        x /= 2;
        if (x > 0) {
            if (!base.multiply(base, base)) return false;
        }
    }

    result = answer;
    return true;
}

bool parsePower(const string& s, int& x) {
    if (s.empty() || s.size() > 9 ||
        s.find_first_not_of("0123456789") != string::npos)
        return false;
    x = atoi(s.c_str());
    return x > 0;
}

// malak part ends

//Shahd's part
bool Matrix::parse(const string& s) {
    if (s.size() < 2 || s[0] != '[' || s[s.size() - 1] != ']')
        return false;

    string item = "";
    int r = 0, c = 0, width = 0;

    for (int i = 1; i < (int)s.size(); i++) {
        bool last = (i == (int)s.size() - 1);

        if (!last && s[i] != ' ' && s[i] != ';') {
            item += s[i];
            continue;
        }

        if (item == "" || r >= MAX_SIZE || c >= MAX_SIZE)
            return false;

        Complex value(0, 0);
        if (!value.parse(item))
            return false;

        real[r][c] = value.real();
        imag[r][c] = value.imag();
        c++;
        item = "";

        if (last || s[i] == ';') {
            if (r == 0) width = c;
            else if (c != width) return false;
            r++;
            c = 0;
        }
    }

    rows = r;
    cols = width;
    return true;
}

static bool readNumber(const string& t, float& v) {
    char* end;
    v = strtod(t.c_str(), &end);
    return !t.empty() && end != t.c_str() && *end == '\0';
}

bool Complex::parse(const string& s) {
    if (s.empty() || s.find_first_not_of("0123456789.+-i") != string::npos)
        return false;

    if (s[s.size() - 1] != 'i') {
        im = 0;
        return readNumber(s, re);
    }

    string body = s.substr(0, s.size() - 1);
    string a = "0", b = body;
    size_t k = body.find_last_of("+-");
    if (k != string::npos && k > 0) {
        a = body.substr(0, k);
        b = body.substr(k);
    }
    if (b == "" || b == "+" || b == "-")
        b += "1";

    return readNumber(a, re) && readNumber(b, im);
}

//End of Shahd's part
//Haneen's part (add, subtract, transpose)
bool Matrix::add(const Matrix& b, Matrix& result) const {
    if (!sameSize(b)) return false;

    result.setSize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(i, j, get(i, j) + b.get(i, j));
        }
    }
    return true;
}

bool Matrix::subtract(const Matrix& b, Matrix& result) const {
    if (!sameSize(b)) return false;

    result.setSize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(i, j, get(i, j) - b.get(i, j));
        }
    }
    return true;
}

void Matrix::transpose(Matrix& result) const {
    // Use a temporary so that result can safely be *this
    Matrix temp;
    temp.setSize(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp.set(j, i, get(i, j));
        }
    }
    result = temp;
}

//End of Haneen's part

// Reem's part (determinant)
namespace {

    // Complex number made of two doubles (more accurate than float),
    // used inside determinant and inverse calculations.
    class DetComplex {
    public:
        double re, im;

        DetComplex(double r = 0.0, double i = 0.0) : re(r), im(i) {}

        double magnitude() const {
            return hypot(re, im);
        }

        DetComplex operator-(const DetComplex& b) const {
            return DetComplex(re - b.re, im - b.im);
        }

        DetComplex operator*(const DetComplex& b) const {
            return DetComplex(re * b.re - im * b.im,
                re * b.im + im * b.re);
        }

        DetComplex operator/(const DetComplex& b) const {
            // Scaling prevents overflow/underflow when squaring the divisor.
            double s = max(fabs(b.re), fabs(b.im));
            double r = b.re / s, i = b.im / s;
            double a = re / s, c = im / s;
            double d = r * r + i * i;

            return DetComplex((a * r + c * i) / d,
                (c * r - a * i) / d);
        }

        DetComplex scaled(int e) const {
            return DetComplex(ldexp(re, e), ldexp(im, e));
        }
    };
}

bool Matrix::determinant(Complex& result) const {

    if (rows < 1 || rows > MAX_SIZE || rows != cols)
        return false;

    int n = rows;

    // Work on a copy, using double to reduce numerical error.
    vector<vector<DetComplex>> a(n, vector<DetComplex>(n));
    vector<vector<double>> scale(n, vector<double>(n));

    bool hermitian = true;

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            Complex value = get(r, c);

            if (!isfinite(value.real()) || !isfinite(value.imag()))
                return false;

            a[r][c] = DetComplex(value.real(), value.imag());
            scale[r][c] = a[r][c].magnitude();

            if (real[r][c] != real[c][r] ||
                imag[r][c] != -imag[c][r])
                hermitian = false;
        }
    }

    DetComplex det(1.0);

    int exponent = 0;

    double tolerance =
        8.0 * n * numeric_limits<double>::epsilon();

    for (int c = 0; c < n; ++c) {

        // 1. Choose the largest pivot in the current column.
        int p = c;

        for (int r = c + 1; r < n; ++r)
            if (a[r][c].magnitude() > a[p][c].magnitude())
                p = r;

        double m = a[p][c].magnitude();

        // A relative zero check avoids rejecting an ordinary small pivot.
        if (m == 0.0 ||
            (scale[p][c] > 0.0 &&
                m / scale[p][c] <= tolerance)) {

            result = Complex(0);
            return true;
        }

        // 2. Swap rows if needed and reverse the determinant sign.
        if (p != c) {
            swap(a[p], a[c]);
            swap(scale[p], scale[c]);
            det = DetComplex(-det.re, -det.im);
        }

        // 3. Multiply the determinant by the pivot.
        // Track powers of two separately to keep the product in range.
        int e;

        frexp(max(fabs(a[c][c].re), fabs(a[c][c].im)), &e);

        det = det * a[c][c].scaled(-e);
        exponent += e;

        frexp(max(fabs(det.re), fabs(det.im)), &e);

        det = det.scaled(-e);
        exponent += e;

        // 4. Eliminate the entries below the pivot.
        for (int r = c + 1; r < n; ++r) {

            if (a[r][c].magnitude() == 0.0)
                continue;

            DetComplex factor = a[r][c] / a[c][c];

            for (int j = c + 1; j < n; ++j) {

                a[r][j] = a[r][j] - factor * a[c][j];

                // Track cancellation scale for the relative zero check.
                scale[r][j] += factor.magnitude() * scale[c][j];
            }

            a[r][c] = DetComplex();
        }
    }

    // 5. Restore the determinant's exponent and convert back to float.
    double r = ldexp(det.re, exponent);
    double i = hermitian ? 0.0 : ldexp(det.im, exponent);

    double limit = numeric_limits<float>::max();

    if (!isfinite(r) || !isfinite(i) ||
        fabs(r) > limit || fabs(i) > limit)
        return false;

    result = Complex(static_cast<float>(r), static_cast<float>(i));

    if (result.real() == 0.0f && result.imag() == 0.0f &&
        (r != 0.0 || i != 0.0 || det.magnitude() != 0.0))
        return false;

    return true;
}

// End of Reem's part

// Salma's part (inverse and divide)
// Number is a complex number made of two doubles (DetComplex from above)
typedef DetComplex Number;

// swap row a and row b
static void exchange(Number M[MAX_SIZE][MAX_SIZE], int a, int b, int n) {
    for (int j = 0; j < n; j++) {
        Number temp = M[a][j];
        M[a][j] = M[b][j];
        M[b][j] = temp;
    }
}

// divide every number in one row by x
static void divideRow(Number M[MAX_SIZE][MAX_SIZE], int row, Number x, int n) {
    for (int j = 0; j < n; j++)
        M[row][j] = M[row][j] / x;
}

// row i = row i - x * row k
static void subtractRow(Number M[MAX_SIZE][MAX_SIZE], int i, int k, Number x, int n) {
    for (int j = 0; j < n; j++)
        M[i][j] = M[i][j] - x * M[k][j];
}

bool Matrix::inverse(Matrix& result) const {
    if (!isSquare() || rows < 1 || rows > MAX_SIZE)
        return false;
    int n = rows;

    // static: big arrays are kept outside the stack
    static Number work[MAX_SIZE][MAX_SIZE];  // copy of A
    static Number res[MAX_SIZE][MAX_SIZE];   // starts as identity matrix

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            work[i][j] = Number(real[i][j], imag[i][j]);
            if (i == j)
                res[i][j] = 1;
            else
                res[i][j] = 0;
        }
    }

    for (int k = 0; k < n; k++) {
        // find the row with the largest pivot
        int best = k;
        for (int i = k + 1; i < n; i++) {
            if (work[i][k].magnitude() > work[best][k].magnitude())
                best = i;
        }

        // biggest number that was in column k of A
        double biggest = 0;
        for (int i = 0; i < n; i++) {
            if (get(i, k).magnitude() > biggest)
                biggest = get(i, k).magnitude();
        }
        if (work[best][k].magnitude() <= 1e-12 * biggest)
            return false;   // it is zero, no inverse

        // swap it with row k
        exchange(work, k, best, n);
        exchange(res, k, best, n);

        // make the pivot = 1
        Number pivot = work[k][k];
        divideRow(work, k, pivot, n);
        divideRow(res, k, pivot, n);

        // make the rest of the column = 0
        for (int i = 0; i < n; i++) {
            if (i != k) {
                Number x = work[i][k];
                subtractRow(work, i, k, x, n);
                subtractRow(res, i, k, x, n);
            }
        }
    }

    // copy the answer to result as float
    result.setSize(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double re = res[i][j].re;
            double im = res[i][j].im;

            // too big to be stored in a float
            if (!isfinite(re) || !isfinite(im) ||
                fabs(re) > numeric_limits<float>::max() ||
                fabs(im) > numeric_limits<float>::max())
                return false;

            result.set(i, j, Complex((float)re, (float)im));
        }
    }
    return true;
}

// A / B = A * inverse(B)
bool Matrix::divide(const Matrix& b, Matrix& result) const {
    if (!canMultiply(b))
        return false;       // wrong sizes

    Matrix inv;
    if (!b.inverse(inv))
        return false;
    return multiply(inv, result);
}
