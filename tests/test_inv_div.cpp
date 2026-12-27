// test_print.cpp - written by Salma
// Tests inverse and division of matrices
#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix a, b, result;
    bool ok;

    cout << "Test 1: inverse (example)" << endl;
    a.parse("[1 -2.5;4 5.2]");
    ok = a.inverse(result);
    cout << "Expected: [0.3421 0.1645;-0.2632 0.0658]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "0.3421" &&
        result.get(0, 1).toString() == "0.1645" &&
        result.get(1, 0).toString() == "-0.2632" &&
        result.get(1, 1).toString() == "0.0658")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 2: inverse of complex matrix" << endl;
    a.parse("[1+i 0;0 2i]");
    ok = a.inverse(result);
    cout << "Expected: [0.5-0.5i 0;0 -0.5i]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "0.5-0.5i" &&
        result.get(0, 1).toString() == "0" &&
        result.get(1, 0).toString() == "0" &&
        result.get(1, 1).toString() == "-0.5i")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 3: divide" << endl;
    a.parse("[1 2;3 4]");
    b.parse("[2 0;0 4]");
    ok = a.divide(b, result);
    cout << "Expected: [0.5 0.5;1.5 1]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "0.5" &&
        result.get(0, 1).toString() == "0.5" &&
        result.get(1, 0).toString() == "1.5" &&
        result.get(1, 1).toString() == "1")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 4: divide complex matrices" << endl;
    a.parse("[2i 4;6 8i]");
    b.parse("[2 0;0 2]");
    ok = a.divide(b, result);
    cout << "Expected: [1i 2;3 4i]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "1i" &&
        result.get(0, 1).toString() == "2" &&
        result.get(1, 0).toString() == "3" &&
        result.get(1, 1).toString() == "4i")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 5: inverse when determinant = 0" << endl;
    a.parse("[1 2;2 4]");
    ok = a.inverse(result);
    cout << "Expected: ERROR" << endl;
    if (!ok)
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 6: inverse of non-square matrix" << endl;
    a.parse("[1 2 3;4 5 6]");
    ok = a.inverse(result);
    cout << "Expected: ERROR" << endl;
    if (!ok)
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 7: divide with wrong sizes" << endl;
    a.parse("[1 2 3]");
    b.parse("[1 0;0 1]");
    ok = a.divide(b, result);
    cout << "Expected: ERROR" << endl;
    if (!ok)
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 8: divide when B has no inverse" << endl;
    a.parse("[1 2;3 4]");
    b.parse("[1 1;1 1]");
    ok = a.divide(b, result);
    cout << "Expected: ERROR" << endl;
    if (!ok)
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 9: inverse requiring row swapping" << endl;
    a.parse("[0 1;1 0]");
    ok = a.inverse(result);
    cout << "Expected: [0 1;1 0]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "0" &&
        result.get(0, 1).toString() == "1" &&
        result.get(1, 0).toString() == "1" &&
        result.get(1, 1).toString() == "0")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << "Test 10: inverse of 1x1 matrix" << endl;
    a.parse("[4]");
    ok = a.inverse(result);
    cout << "Expected: [0.25]" << endl;
    cout << "Actual:   ";
    result.printMatrix();
    if (ok && result.get(0, 0).toString() == "0.25")
        cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
