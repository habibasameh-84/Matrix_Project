#pragma once
#include <string>

const int MAX_SIZE = 100;

class Complex {
private:
    float re, im;

public:
    Complex();
    Complex(float r);
    Complex(float r, float i);
    float real() const;
    float imag() const;
    Complex operator+(const Complex& o) const;
    Complex operator-(const Complex& o) const;
    Complex operator*(const Complex& o) const;
    Complex operator/(const Complex& o) const;
    float magnitude() const;
    bool isZero() const;
    bool parse(const std::string& s);
    std::string toString() const;
};

// Reem's helper class: DetComplex
// Defined in Matrix.cpp 
// determinant and inverse calculations.

class Matrix {
private:
    float real[MAX_SIZE][MAX_SIZE];
    float imag[MAX_SIZE][MAX_SIZE];
    int rows, cols;

public:
    Matrix();
    void setSize(int r, int c);
    Complex get(int r, int c) const;
    void set(int r, int c, const Complex& value);
    bool parse(const std::string& s);
    void printMatrix() const;
    bool isSquare() const;
    bool sameSize(const Matrix& b) const;
    bool canMultiply(const Matrix& b) const;

    // false means the caller prints ERROR
    bool add(const Matrix& b, Matrix& result) const;
    bool subtract(const Matrix& b, Matrix& result) const;
    bool multiply(const Matrix& b, Matrix& result) const;
    bool divide(const Matrix& b, Matrix& result) const;
    bool power(int x, Matrix& result) const;
    void transpose(Matrix& result) const;

    // Reem's part - uses DetComplex
    bool determinant(Complex& result) const;

    bool inverse(Matrix& result) const;
};

std::string formatFloat(float v);
bool parsePower(const std::string& s, int& x);
bool runOperation(const Matrix& a, char op);
void printError();
