#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix a;
    string line, op;
    string operators = "+-*/^TDI";

    getline(cin, line);          // read the first matrix
    if (!a.parse(line)) {        // invalid matrix format
        printError();
        return 0;
    }

    getline(cin, op);            // read the operator
    
    // must be exactly one character from the list
    if (op.size() != 1 || operators.find(op) == string::npos) {
        printError();
        return 0;
    }

    // reads any second input and does the operation
    if (!runOperation(a, op[0])) {
        printError();
    }
    return 0;
}
