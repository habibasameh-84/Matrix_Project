#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

// prints PASS if the condition is true, otherwise FAIL
void check(string name, bool ok) {
    if (ok) cout << name << ": PASS" << endl;
    else cout << name << ": FAIL" << endl;
}

int main() {
    Matrix a, b;
    a.setSize(2, 2);
    b.setSize(2, 3);

    // matrix size checks: isSquare, sameSize, canMultiply
    check("isSquare", a.isSquare() && !b.isSquare());
    check("sameSize", a.sameSize(a) && !a.sameSize(b));
    check("canMultiply", a.canMultiply(b) && !b.canMultiply(a));

    // multiply and divide of twoo complex numbers
    Complex x(1, 2), y(3, 4);
    Complex product = x * y;
    check("multiply", product.toString() == "-5+10i");
    check("divide", (product / y).toString() == "1+2i");

    // printing a matrix: decimal, negative, complex and rounding
    a.set(0, 0, Complex(1));
    a.set(0, 1, Complex(-2.5));
    a.set(1, 0, Complex(3, -4));
    a.set(1, 1, Complex(0.065789));
    cout << "Expected: [1 -2.5;3-4i 0.0658]" << endl;
    cout << "Actual:   ";
    a.printMatrix();

    // printing ERROR for invalid case
    if (!b.isSquare()) printError();
    return 0;
}
