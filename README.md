# Matrix Operations Project (CSE231s)

A C++ console program that performs operations on real and complex matrices up to 100 x 100.

## Files

| File | Content |
|---|---|
| `Matrix.h` | Classes and function prototypes |
| `Matrix.cpp` | Implementation |
| `main.cpp` | Main program |
| `test_*.cpp` | One test program per member |

## Build and run (Visual Studio Community)

1. **File > New > Project > Empty Project (C++)**.
2. Add `Matrix.h` under **Header Files**.
3. Add `Matrix.cpp` and `main.cpp` under **Source Files**.
4. Press **Ctrl+F5** to build and run.

To run a test, add its file, then right-click `main.cpp` > **Properties** > **Excluded From Build: Yes**. Only one `main()` can be built at a time.

## Input

The program prints no prompts. Enter, each on its own line:

1. The first matrix, e.g. `[1 -2.5;4 5.2]` (spaces between columns, `;` between rows).
2. The operator.
3. A second matrix (for `+ - * /`) or a positive integer (for `^`).

Complex elements are written without spaces: `3+4i`, `3-4i`, `4i`, `-i`.

| Operator | Meaning |
|---|---|
| `+` `-` `*` | Add, subtract, multiply |
| `/` | A times the inverse of B |
| `^` | Power |
| `T` | Transpose |
| `D` | Determinant |
| `I` | Inverse |

## Examples

```
[1 -2.5;4 5.2]
D
15.2
```

```
[1 -2.5;4 5.2]
I
[0.3421 0.1645;-0.2632 0.0658]
```

## Errors

The program prints `ERROR` and exits for a badly written matrix, an unknown operator, incompatible sizes, a non-square matrix in `^`, `D` or `I`, a power that is not a positive integer, or a matrix with no inverse.

## Work distribution

| Student name | Student ID | Class(es) / function(s) written | Test main file |
|---|---|---|---|
| Habiba Sameh | 2500333 | `Complex` (`Complex()`, `real`, `imag`, `+ - * /`, `magnitude`, `isZero`, `toString`), `Matrix` (`Matrix()`, `setSize`, `get`, `set`, `isSquare`, `sameSize`, `canMultiply`, `printMatrix`), `formatFloat`, `printError`, `runOperation`, `main` | `test_print.cpp` |
| Shahd Mahmoud | 2500303 | `Matrix::parse`, `Complex::parse`, `readNumber` | `test_parse.cpp` |
| Haneen Waleed | 2500390 | `add`, `subtract`, `transpose` | `test_add_sub_transpose.cpp` |
| Malak Magdy | 2500903 | `multiply`, `power`, `parsePower` | `test_mul_pow.cpp` |
| Reem Ibrahim | 2501565 | `DetComplex` (`constructor`, `magnitude`, `operator-`, `operator*`, `operator/`, `scaled`), `Matrix::determinant` | `test_det.cpp` |
| Salma Ibrahim | 2500261 | `inverse`, `divide`, `exchange`, `divideRow`, `subtractRow` | `test_inv_div.cpp` |

