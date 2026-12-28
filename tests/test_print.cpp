// tests/test_print.cpp
// written by Habiba
// Tests: size checks, Complex operators, printing and runOperation
#include <iostream>
#include <sstream>
#include <string>
#include "Matrix.h"
using namespace std;

// prints PASS if the condition is true, otherwise FAIL
void check(string name, bool ok) {
    if (ok) cout << name << ": PASS" << endl;
    else cout << name << ": FAIL" << endl;
}

// runs one operation; "typed" is used instead of the keyboard
void testOperation(const Matrix& a, char op, string typed) {
    istringstream input(typed);
    streambuf* keyboard = cin.rdbuf(input.rdbuf()); // read from the string
    if (!runOperation(a, op)) printError();
    cin.rdbuf(keyboard);                            // back to the keyboard
}

int main() {
    Matrix a, b;
    a.setSize(2, 2);
    b.setSize(2, 3);

    cout << "--- Size checks ---" << endl;
    check("isSquare", a.isSquare() && !b.isSquare());
    check("sameSize", a.sameSize(a) && !a.sameSize(b));
    check("canMultiply", a.canMultiply(b) && !b.canMultiply(a));

    cout << "--- Complex numbers ---" << endl;
    Complex x(1, 2), y(3, 4);
    check("add", (x + y).toString() == "4+6i");
    check("subtract", (x - y).toString() == "-2-2i");
    check("multiply", (x * y).toString() == "-5+10i");
    check("divide", ((x * y) / y).toString() == "1+2i");
    check("isZero", Complex().isZero() && !x.isZero());

    cout << "--- Printing ---" << endl;
    a.set(0, 0, Complex(1));
    a.set(0, 1, Complex(-2.5));
    a.set(1, 0, Complex(4));
    a.set(1, 1, Complex(5.2));
    cout << "Expected: [1 -2.5;4 5.2]" << endl;
    cout << "Actual:   ";
    a.printMatrix();

    cout << "--- runOperation ---" << endl;
    cout << "Expected: [2 -5;8 10.4]" << endl;
    cout << "Actual:   ";
    testOperation(a, '+', "[1 -2.5;4 5.2]\n");

    cout << "Expected: [-9 -15.5;24.8 17.04]" << endl;
    cout << "Actual:   ";
    testOperation(a, '^', "2\n");

    cout << "Expected: 15.2" << endl;
    cout << "Actual:   ";
    testOperation(a, 'D', "");

    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    testOperation(a, '^', "2.5\n");   // power is not an integer
    return 0;
}
