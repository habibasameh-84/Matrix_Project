// tests/test_det.cpp
// Written by Reem
// Tests Matrix::determinant
#include "../Matrix.h"   // our Matrix and Complex classes (one folder up)
#include <iostream>      // for cout
#include <cmath>         // for fabs (absolute value)
using namespace std;     // so we write cout instead of std::cout

int passed = 0;          // number of tests that passed
int total = 0;           // number of tests that ran
static Matrix m;         // the matrix we test (static because it is big)

// true if two floats are almost equal (floats have small rounding errors)
bool isClose(float a, float b) {
    return fabs(a - b) < 1e-4f;                    // difference is tiny
}

// counts one test and prints PASS or FAIL
void report(const char* name, bool ok) {
    total++;                                       // one more test ran
    if (ok) passed++;                              // one more test passed
    cout << "Test " << total << " (" << name << "): "   // number and name
        << (ok ? "PASS" : "FAIL") << endl;        // the result
}

// finds det of m and compares it with the expected value
void check(const char* name, Complex expected) {
    Complex det;                                   // the answer goes here
    bool ok = m.determinant(det)                   // it must succeed
        && isClose(det.real(), expected.real())    // real parts match
        && isClose(det.imag(), expected.imag());   // imaginary parts match
    report(name, ok);                              // print the result
}

int main() {
    m.parse("[1 -2.5;4 5.2]");                     // read the string into m
    check("Project Example 4", Complex(15.2f));    // 1*5.2 - (-2.5*4)

    m.parse("[0 1 2;1 0 3;4 -3 8]");               // starts with 0, rows must swap
    check("3x3 with row swap", Complex(-2));

    m.parse("[1+2i 3-i;2 4+i]");                   // complex elements
    check("Complex 2x2", Complex(-4, 11));         // means -4+11i

    m.parse("[3-4i]");                             // smallest size
    check("1x1 complex", Complex(3, -4));          // det is the element itself

    m.parse("[1 2;2 4]");                          // row 2 = 2 * row 1
    check("Singular matrix", Complex(0));

    m.parse("[2 1 3;0 4 5;0 0 6]");                // zeros below the diagonal
    check("Triangular 3x3", Complex(48));          // 2*4*6

    m.parse("[1i 0;0 1i]");                        // only imaginary numbers
    check("Imaginary only", Complex(-1));          // i*i = -1

    m.parse("[1+i 2;1+i 2]");                      // two equal rows
    check("Complex singular", Complex(0));

    m.setSize(100, 100);                           // largest size allowed
    for (int i = 0; i < 100; i++)                  // every row
        for (int j = 0; j < 100; j++)              // every column
            m.set(i, j, Complex(i == j ? 1 : 0));  // 1 on diagonal, else 0
    m.set(0, 0, Complex(2));                       // change first diagonal value
    m.set(99, 99, Complex(3));                     // change last diagonal value
    check("100x100", Complex(6));                  // 2*3

    m.setSize(100, 100);                           // 100x100 with no zeros
    for (int i = 0; i < 100; i++)                  // every row
        for (int j = 0; j < 100; j++)              // every column
            m.set(i, j, Complex(i == j ? 1 : 0, 1));    // 1+i on diagonal, else i
    check("Full complex 100x100", Complex(1, 100));     // means 1+100i

    m.parse("[1 -2.5 10;4 5.2 12]");               // 2x3 is not square
    Complex det;                                   // will not be filled
    report("Non-square ERROR", !m.determinant(det));    // pass if it returns false

    cout << "Summary: " << passed << " / " << total << " passed" << endl;
    return 0;                                      // program ended normally
}
