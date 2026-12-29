#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <limits>
#include <vector>
#include <cstdlib>
using namespace std;

const int MAX_SIZE = 100;

// Read a decimal float and reject invalid or out-of-range input.
bool parseFloat(const string& s, float& v) {
    if (s.empty() || s.find_first_not_of("0123456789.+-eE") != string::npos)
        return false;
    char* end;
    v = strtof(s.c_str(), &end);
    string mantissa = s.substr(0, s.find_first_of("eE"));
    return end == s.c_str() + s.size() && isfinite(v) &&
        (v != 0.0f || mantissa.find_first_of("123456789") == string::npos);
}

string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    return s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}

// Four decimals for ordinary results; retain very small/large results.
string formatFloat(float v) {
    if (v == 0.0f) return "0";
    ostringstream out;
    if (fabs(v) >= 0.0001f && fabs(v) < 10000000.0f) {
        out << fixed << setprecision(4) << v;
    }
    else {
        // Find the shortest decimal that represents the same float.
        for (int p = 1; p <= numeric_limits<float>::max_digits10; ++p) {
            out.str("");
            out << scientific << setprecision(p - 1) << v;
            if (strtof(out.str().c_str(), nullptr) == v) break;
        }
        string s = out.str();
        size_t e = s.find('e');
        int point = 1 + stoi(s.substr(e + 1));
        bool negative = s.front() == '-';
        s = s.substr(negative ? 1 : 0, e - (negative ? 1 : 0));
        s.erase(remove(s.begin(), s.end(), '.'), s.end());
        if (point <= 0) s = "0." + string(-point, '0') + s;
        else if (point >= int(s.size())) s += string(point - s.size(), '0');
        else s.insert(point, ".");
        out.str("");
        out << (negative ? "-" : "") << s;
    }
    string s = out.str();
    if (s.find('.') != string::npos) {
        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
    }
    return s == "-0" ? "0" : s;
}

// Team-style complex class with separate float components.
class Complex {
    float re, im;
public:
    Complex(float r = 0.0f, float i = 0.0f) : re(r), im(i) {}
    float real() const { return re; }
    float imag() const { return im; }
    float magnitude() const { return hypot(re, im); }
    bool isZero() const { return magnitude() < 1e-6f; }

    Complex operator+(const Complex& b) const { return Complex(re + b.re, im + b.im); }
    Complex operator-(const Complex& b) const { return Complex(re - b.re, im - b.im); }
    Complex operator*(const Complex& b) const {
        return Complex(re * b.re - im * b.im, re * b.im + im * b.re);
    }
    Complex operator/(const Complex& b) const {
        float s = max(fabs(b.re), fabs(b.im));
        float r = b.re / s, i = b.im / s, a = re / s, c = im / s;
        float d = r * r + i * i;
        return Complex((a * r + c * i) / d, (c * r - a * i) / d);
    }

    // Accept real, a+bi, a-bi, bi, i and -i.
    bool parse(const string& input) {
        string s = input;
        re = im = 0.0f;
        if (s.empty()) return false;
        if (s.back() != 'i') return parseFloat(s, re);
        s.pop_back();
        for (size_t j = 1; j < s.size(); ++j) {
            if ((s[j] == '+' || s[j] == '-') && s[j - 1] != 'e' && s[j - 1] != 'E') {
                if (!parseFloat(s.substr(0, j), re)) return false;
                s = s.substr(j);
                break;
            }
        }
        if (s.empty() || s == "+") { im = 1.0f; return true; }
        if (s == "-") { im = -1.0f; return true; }
        return parseFloat(s, im);
    }
    string toString() const {
        string r = formatFloat(re), i = formatFloat(im);
        if (i == "0") return r;
        if (r == "0") return i + "i";
        return r + (i.front() == '-' ? "" : "+") + i + "i";
    }
};

// Two floats preserve the main value and its rounding correction.
struct FloatPair {
    float hi, lo;
    FloatPair(float x = 0.0f, float y = 0.0f) : hi(x), lo(y) {}

    static FloatPair sum(float a, float b) {
        float s = a + b, z = s - a;
        return FloatPair(s, (a - (s - z)) + (b - z));
    }
    FloatPair operator-() const { return FloatPair(-hi, -lo); }
    FloatPair operator+(const FloatPair& b) const {
        FloatPair s = sum(hi, b.hi);
        return sum(s.hi, (s.lo + lo) + b.lo);
    }
    FloatPair operator-(const FloatPair& b) const { return *this + (-b); }
    FloatPair operator*(const FloatPair& b) const {
        float p = hi * b.hi;
        return sum(p, fma(hi, b.hi, -p) + (hi * b.lo + lo * b.hi));
    }
    FloatPair operator/(const FloatPair& b) const {
        float q = hi / b.hi;
        return sum(q, (*this - b * FloatPair(q)).hi / b.hi);
    }
    FloatPair scaled(int e) const { return sum(ldexp(hi, e), ldexp(lo, e)); }
    float value() const { return hi + lo; }
    bool finite() const { return isfinite(hi) && isfinite(lo); }
};

// Higher-precision complex arithmetic for the determinant working copy.
struct WorkComplex {
    FloatPair re, im;
    WorkComplex(float r = 0.0f, float i = 0.0f) : re(r), im(i) {}
    WorkComplex(FloatPair r, FloatPair i) : re(r), im(i) {}
    explicit WorkComplex(const Complex& z) : re(z.real()), im(z.imag()) {}

    float magnitude() const { return hypot(re.hi, im.hi); }
    float largest() const { return max(fabs(re.hi), fabs(im.hi)); }
    bool finite() const { return re.finite() && im.finite(); }
    WorkComplex operator-() const { return WorkComplex(-re, -im); }
    WorkComplex operator-(const WorkComplex& b) const {
        return WorkComplex(re - b.re, im - b.im);
    }
    WorkComplex operator*(const WorkComplex& b) const {
        return WorkComplex(re * b.re - im * b.im, re * b.im + im * b.re);
    }
    WorkComplex scaled(int e) const {
        return WorkComplex(re.scaled(e), im.scaled(e));
    }
    WorkComplex operator/(const WorkComplex& b) const {
        int e;
        frexp(b.largest(), &e);
        WorkComplex x = scaled(-e), y = b.scaled(-e);
        FloatPair d = y.re * y.re + y.im * y.im;
        return WorkComplex((x.re * y.re + x.im * y.im) / d,
            (x.im * y.re - x.re * y.im) / d);
    }
};

class Matrix {
    float real[MAX_SIZE][MAX_SIZE]{}, imag[MAX_SIZE][MAX_SIZE]{};
    int rows = 0, cols = 0;

    // Select the largest pivot in the current column.
    static int findPivot(const vector<WorkComplex>& a, int n, int c) {
        int p = c;
        for (int r = c + 1; r < n; ++r)
            if (a[r * n + c].magnitude() > a[p * n + c].magnitude()) p = r;
        return p;
    }

    // Exchange two rows.
    static void swapRows(vector<WorkComplex>& a, vector<float>& scale,
        int n, int x, int y) {
        for (int c = 0; c < n; ++c) {
            swap(a[x * n + c], a[y * n + c]);
            swap(scale[x * n + c], scale[y * n + c]);
        }
    }

    // Gaussian elimination below the pivot.
    static bool eliminateBelow(vector<WorkComplex>& a,
        vector<float>& scale, int n, int c) {
        for (int r = c + 1; r < n; ++r) {
            if (a[r * n + c].largest() == 0.0f) continue;
            WorkComplex factor = a[r * n + c] / a[c * n + c];
            for (int j = c + 1; j < n; ++j) {
                scale[r * n + j] += factor.magnitude() * scale[c * n + j];
                a[r * n + j] = a[r * n + j] - factor * a[c * n + j];
                if (!a[r * n + j].finite() || !isfinite(scale[r * n + j]))
                    return false;
            }
            a[r * n + c] = WorkComplex();
        }
        return true;
    }

public:
    void setSize(int r, int c) { rows = r; cols = c; }
    Complex get(int r, int c) const { return Complex(real[r][c], imag[r][c]); }
    void set(int r, int c, const Complex& z) {
        real[r][c] = z.real();
        imag[r][c] = z.imag();
    }
    bool isSquare() const { return rows > 0 && rows <= MAX_SIZE && rows == cols; }

    // Validate brackets, dimensions, row lengths and complex values.
    bool parse(const string& input) {
        rows = cols = 0;
        string s = trim(input);
        if (s.size() < 3 || s.front() != '[' || s.back() != ']') return false;
        string body = trim(s.substr(1, s.size() - 2));
        if (body.empty() || body.back() == ';') return false;
        istringstream in(body);
        string row, token;

        while (getline(in, row, ';')) {
            if (rows == MAX_SIZE) return false;
            istringstream values(row);
            int c = 0;
            Complex z;
            while (values >> token) {
                if (c == MAX_SIZE || !z.parse(token)) return false;
                set(rows, c++, z);
            }
            if (c == 0 || (rows > 0 && c != cols)) return false;
            cols = c;
            ++rows;
        }
        return rows > 0;
    }

    // Calculate determinant while preserving the original matrix.
    bool determinant(Complex& result) const {
        if (!isSquare()) return false;
        const int n = rows;
        vector<WorkComplex> a(n * n);
        vector<float> scale(n * n);
        int totalExponent = 0;

        // Scale rows by powers of two to reduce overflow and underflow.
        for (int r = 0; r < n; ++r) {
            float largest = 0.0f, smallest = numeric_limits<float>::max();
            for (int c = 0; c < n; ++c) {
                a[r * n + c] = WorkComplex(get(r, c));
                if (!a[r * n + c].finite()) return false;
                largest = max(largest, a[r * n + c].largest());
                if (real[r][c] != 0.0f) smallest = min(smallest, fabs(real[r][c]));
                if (imag[r][c] != 0.0f) smallest = min(smallest, fabs(imag[r][c]));
            }
            if (largest == 0.0f) { result = Complex(); return true; }

            int e, smallE;
            frexp(largest, &e);
            frexp(smallest, &smallE);
            if (e > 0)
                e = min(e, max(0, smallE - numeric_limits<float>::min_exponent));

            for (int c = 0; c < n; ++c) {
                WorkComplex z = a[r * n + c];
                a[r * n + c] = z.scaled(-e);
                if ((z.re.hi != 0.0f && a[r * n + c].re.hi == 0.0f) ||
                    (z.im.hi != 0.0f && a[r * n + c].im.hi == 0.0f)) return false;
                scale[r * n + c] = a[r * n + c].magnitude();
                if (!isfinite(scale[r * n + c])) return false;
            }
            totalExponent += e;
        }

        WorkComplex product(1.0f);
        float eps = numeric_limits<float>::epsilon();
        float tolerance = 8.0f * n * eps * eps;

        for (int c = 0; c < n; ++c) {
            int p = findPivot(a, n, c);
            float m = a[p * n + c].magnitude(), s = scale[p * n + c];

            // Relative singularity check instead of a fixed cutoff.
            if (m == 0.0f || (s > 0.0f && m / s <= tolerance)) {
                result = Complex();
                return true;
            }

            // Row swapping reverses the determinant sign.
            if (p != c) {
                swapRows(a, scale, n, p, c);
                product = -product;
            }

            // Multiply pivots while tracking their powers of two.
            int e;
            frexp(a[c * n + c].largest(), &e);
            product = product * a[c * n + c].scaled(-e);
            totalExponent += e;
            frexp(product.largest(), &e);
            product = product.scaled(-e);
            totalExponent += e;

            if (!product.finite() || !eliminateBelow(a, scale, n, c))
                return false;
        }

        // Reverse scaling and convert the result back to float.
        float r = product.re.scaled(totalExponent).value();
        float i = product.im.scaled(totalExponent).value();
        if (!isfinite(r) || !isfinite(i)) return false;
        if (r == 0.0f && i == 0.0f && product.largest() != 0.0f) return false;

        // Hermitian matrices have mathematically real determinants.
        bool hermitian = true;
        for (int x = 0; x < n && hermitian; ++x)
            for (int y = 0; y <= x; ++y)
                if (real[x][y] != real[y][x] || imag[x][y] != -imag[y][x]) {
                    hermitian = false;
                    break;
                }

        result = Complex(r, hermitian ? 0.0f : i);
        return true;
    }
};

// Standalone test main: output only the determinant or ERROR.
int main() {
    Matrix a;
    Complex result;
    string input, line, op;

    // Read the entire matrix and operator before validation.
    while (getline(cin, line)) {
        string t = trim(line);
        if (t.size() == 1 && string("+-*/^TDI").find(t[0]) != string::npos) {
            op = t;
            break;
        }
        input += line + "\n";
        if (line.find(']') != string::npos) {
            getline(cin, op);
            break;
        }
    }

    if (trim(op) != "D" || !a.parse(input) || !a.determinant(result))
        cout << "ERROR\n";
    else
        cout << result.toString() << '\n';

    return 0;
}