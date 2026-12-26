#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

void test(const string& input, bool expected) {
    Matrix m;
    bool actual = m.parse(input);
    cout << input << " -> " << (actual == expected ? "PASS" : "FAIL") << endl;
}

int main() {
    test("[1 -2.5;4 5.2]", true);        // normal
    test("[3+2i -1;0 4-3i]", true);      // complex
    test("[1 -2.5 10;4 5.2]", false);    // unequal rows
    test("[1 2;3 4", false);             // missing bracket
    test("[1  2;3 4]", false);           // extra space
    test("[1 a;3 4]", false);            // bad character
    return 0;
}
