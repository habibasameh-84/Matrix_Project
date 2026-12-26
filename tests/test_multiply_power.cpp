#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

void check(string name, bool ok) {
    if (ok) cout << name << ": PASS" << endl;
    else cout << name << ": FAIL" << endl;
}

int main() {
    Matrix a;
    a.setSize(2, 2);
    a.set(0, 0, Complex(1));
    a.set(0, 1, Complex(2));
    a.set(1, 0, Complex(3));
    a.set(1, 1, Complex(4));

    Matrix b;
    b.setSize(2, 2);
    b.set(0, 0, Complex(5));
    b.set(0, 1, Complex(6));
    b.set(1, 0, Complex(7));
    b.set(1, 1, Complex(8));

    Matrix product;
    bool multiplied = a.multiply(b, product);
    check("multiply valid dimensions",
          multiplied &&
          product.get(0, 0).toString() == "19" &&
          product.get(0, 1).toString() == "22" &&
          product.get(1, 0).toString() == "43" &&
          product.get(1, 1).toString() == "50");

    Matrix incompatible;
    incompatible.setSize(3, 2);
    check("multiply incompatible dimensions",
          !a.multiply(incompatible, product));

    Matrix complexA;
    complexA.setSize(1, 2);
    complexA.set(0, 0, Complex(1, 2));
    complexA.set(0, 1, Complex(3, 4));

    Matrix complexB;
    complexB.setSize(2, 1);
    complexB.set(0, 0, Complex(5, 6));
    complexB.set(1, 0, Complex(7, 8));

    Matrix complexProduct;
    bool complexMultiplied = complexA.multiply(complexB, complexProduct);
    check("multiply complex matrices",
          complexMultiplied &&
          complexProduct.get(0, 0).toString() == "-19+52i");

    Matrix square;
    square.setSize(2, 2);
    square.set(0, 0, Complex(1));
    square.set(0, 1, Complex(1));
    square.set(1, 0, Complex(0));
    square.set(1, 1, Complex(1));

    Matrix powerResult;
    bool squared = square.power(2, powerResult);
    check("power exponent 2",
          squared &&
          powerResult.get(0, 0).toString() == "1" &&
          powerResult.get(0, 1).toString() == "2" &&
          powerResult.get(1, 0).toString() == "0" &&
          powerResult.get(1, 1).toString() == "1");

    bool cubed = square.power(3, powerResult);
    check("power exponent 3",
          cubed &&
          powerResult.get(0, 0).toString() == "1" &&
          powerResult.get(0, 1).toString() == "3" &&
          powerResult.get(1, 0).toString() == "0" &&
          powerResult.get(1, 1).toString() == "1");

    bool toZero = square.power(0, powerResult);
    check("power exponent 0 identity",
          toZero &&
          powerResult.get(0, 0).toString() == "1" &&
          powerResult.get(0, 1).toString() == "0" &&
          powerResult.get(1, 0).toString() == "0" &&
          powerResult.get(1, 1).toString() == "1");

    Matrix rectangular;
    rectangular.setSize(2, 3);
    check("power rejects non-square matrix",
          !rectangular.power(2, powerResult));

    check("power rejects negative exponent",
          !square.power(-1, powerResult));

    return 0;
}
