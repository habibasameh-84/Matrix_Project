
// tests/test_add_sub_transpose.cpp
// Written by Haneen Waleed
// Tests Matrix::add, Matrix::subtract, and Matrix::transpose
#include "../Matrix.h"
#include <iostream>
#include <cmath>
using namespace std;

bool isClose(float a, float b) {
    return fabs(a - b) < 1e-4f;
}

bool areEqual(const Matrix& x, const Matrix& y, int r, int c) {
    if (!x.sameSize(y)) return false;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            Complex a = x.get(i, j);
            Complex b = y.get(i, j);
            if (!isClose(a.real(), b.real()) || !isClose(a.imag(), b.imag())) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    static Matrix res, a, b, expected;
    int passed = 0;
    const int total = 8;

    // Test 1: Example 1 (Add 3x3 real)
    // [1 -2.5 3;4 5.25 6;7 8 9.12] + [3 4.2 10.2;12 -1 0;67 2 13]
    a.setSize(3, 3);
    a.set(0, 0, Complex(1, 0));     a.set(0, 1, Complex(-2.5f, 0)); a.set(0, 2, Complex(3, 0));
    a.set(1, 0, Complex(4, 0));     a.set(1, 1, Complex(5.25f, 0)); a.set(1, 2, Complex(6, 0));
    a.set(2, 0, Complex(7, 0));     a.set(2, 1, Complex(8, 0));     a.set(2, 2, Complex(9.12f, 0));

    b.setSize(3, 3);
    b.set(0, 0, Complex(3, 0));     b.set(0, 1, Complex(4.2f, 0));  b.set(0, 2, Complex(10.2f, 0));
    b.set(1, 0, Complex(12, 0));    b.set(1, 1, Complex(-1, 0));    b.set(1, 2, Complex(0, 0));
    b.set(2, 0, Complex(67, 0));    b.set(2, 1, Complex(2, 0));     b.set(2, 2, Complex(13, 0));

    expected.setSize(3, 3);
    expected.set(0, 0, Complex(4, 0));  expected.set(0, 1, Complex(1.7f, 0));  expected.set(0, 2, Complex(13.2f, 0));
    expected.set(1, 0, Complex(16, 0)); expected.set(1, 1, Complex(4.25f, 0)); expected.set(1, 2, Complex(6, 0));
    expected.set(2, 0, Complex(74, 0)); expected.set(2, 1, Complex(10, 0));    expected.set(2, 2, Complex(22.12f, 0));

    bool ok1 = a.add(b, res) && areEqual(res, expected, 3, 3);
    if (ok1) passed++;
    cout << "Test 1 (Add Example 1): " << (ok1 ? "PASS" : "FAIL") << endl;

    // Test 2: Subtract 2x2 real
    a.setSize(2, 2);
    a.set(0, 0, Complex(5, 0)); a.set(0, 1, Complex(3, 0));
    a.set(1, 0, Complex(2, 0)); a.set(1, 1, Complex(-1, 0));

    b.setSize(2, 2);
    b.set(0, 0, Complex(2, 0));  b.set(0, 1, Complex(4, 0));
    b.set(1, 0, Complex(-1, 0)); b.set(1, 1, Complex(3, 0));

    expected.setSize(2, 2);
    expected.set(0, 0, Complex(3, 0)); expected.set(0, 1, Complex(-1, 0));
    expected.set(1, 0, Complex(3, 0)); expected.set(1, 1, Complex(-4, 0));

    bool ok2 = a.subtract(b, res) && areEqual(res, expected, 2, 2);
    if (ok2) passed++;
    cout << "Test 2 (Sub 2x2 real): " << (ok2 ? "PASS" : "FAIL") << endl;

    // Test 3 & 4: Complex Add & Subtract (1x2)
    // [1+2i 3-1i] and [2-5i 4+1i]
    a.setSize(1, 2);
    a.set(0, 0, Complex(1, 2)); a.set(0, 1, Complex(3, -1));

    b.setSize(1, 2);
    b.set(0, 0, Complex(2, -5)); b.set(0, 1, Complex(4, 1));

    expected.setSize(1, 2);
    expected.set(0, 0, Complex(3, -3)); expected.set(0, 1, Complex(7, 0));
    bool ok3 = a.add(b, res) && areEqual(res, expected, 1, 2);
    if (ok3) passed++;
    cout << "Test 3 (Complex Add): " << (ok3 ? "PASS" : "FAIL") << endl;

    expected.setSize(1, 2);
    expected.set(0, 0, Complex(-1, 7)); expected.set(0, 1, Complex(-1, -2));
    bool ok4 = a.subtract(b, res) && areEqual(res, expected, 1, 2);
    if (ok4) passed++;
    cout << "Test 4 (Complex Sub): " << (ok4 ? "PASS" : "FAIL") << endl;

    // Test 5: Example 3 (Transpose 2x2 real)
    // [1 -2.5;4 5.2] -> [1 4;-2.5 5.2]
    a.setSize(2, 2);
    a.set(0, 0, Complex(1, 0)); a.set(0, 1, Complex(-2.5f, 0));
    a.set(1, 0, Complex(4, 0)); a.set(1, 1, Complex(5.2f, 0));

    expected.setSize(2, 2);
    expected.set(0, 0, Complex(1, 0));     expected.set(0, 1, Complex(4, 0));
    expected.set(1, 0, Complex(-2.5f, 0)); expected.set(1, 1, Complex(5.2f, 0));

    a.transpose(res);
    bool ok5 = areEqual(res, expected, 2, 2);
    if (ok5) passed++;
    cout << "Test 5 (Transpose Example 3): " << (ok5 ? "PASS" : "FAIL") << endl;

    // Test 6: Transpose non-square + complex (2x3 -> 3x2)
    a.setSize(2, 3);
    a.set(0, 0, Complex(1, 10)); a.set(0, 1, Complex(2, 0)); a.set(0, 2, Complex(3, -2));
    a.set(1, 0, Complex(4, 0));  a.set(1, 1, Complex(5, 7)); a.set(1, 2, Complex(6, 1));

    expected.setSize(3, 2);
    expected.set(0, 0, Complex(1, 10)); expected.set(0, 1, Complex(4, 0));
    expected.set(1, 0, Complex(2, 0));  expected.set(1, 1, Complex(5, 7));
    expected.set(2, 0, Complex(3, -2)); expected.set(2, 1, Complex(6, 1));

    a.transpose(res);
    bool ok6 = areEqual(res, expected, 3, 2);
    if (ok6) passed++;
    cout << "Test 6 (Transpose 2x3 Complex): " << (ok6 ? "PASS" : "FAIL") << endl;

    // Test 7: Add ERROR (different cols: 2x2 vs 2x3)
    a.setSize(2, 2);
    b.setSize(2, 3);
    bool ok7 = !a.add(b, res);
    if (ok7) passed++;
    cout << "Test 7 (Add Size ERROR): " << (ok7 ? "PASS" : "FAIL") << endl;

    // Test 8: Sub ERROR (different rows: 2x2 vs 3x2)
    a.setSize(2, 2);
    b.setSize(3, 2);
    bool ok8 = !a.subtract(b, res);
    if (ok8) passed++;
    cout << "Test 8 (Sub Size ERROR): " << (ok8 ? "PASS" : "FAIL") << endl;

    cout << "Summary: " << passed << " / " << total << " passed" << endl;
    return 0;
}
