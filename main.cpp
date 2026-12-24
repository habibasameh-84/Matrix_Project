#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

// Reads one line and removes spaces or '\r' at its end
bool readLine(string& s) {
    if (!getline(cin, s)) return false;
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == ' '))
        s.erase(s.size() - 1);
    return true;
}

int main() {
    Matrix a;
    string line, op;
    string operators = "+-*/^TDI";

    if (!readLine(line) || !a.parse(line) ||
        !readLine(op) || op.size() != 1 ||
        operators.find(op[0]) == string::npos ||
        !runOperation(a, op[0])) {
        printError();
    }
    return 0;
}
