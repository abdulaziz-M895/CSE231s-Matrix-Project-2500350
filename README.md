# Matrix Calculator (C++)
 
A console program that performs matrix operations on real and complex matrices of up to 100 × 100. Built for the CSE231s Computer Programming course project (Fall 2026).
 
## Operations
 
| Operator | Operation | Extra input | Condition |
|:---:|---|---|---|
| `+` | Addition | Second matrix | Same dimensions |
| `-` | Subtraction | Second matrix | Same dimensions |
| `*` | Multiplication | Second matrix | Columns of A = rows of B |
| `/` | Division (A × B⁻¹) | Second matrix | B is square and invertible, columns of A = rows of B |
| `^` | Power | Positive integer | A is square |
| `T` | Transpose | None | Any size |
| `D` | Determinant | None | A is square |
| `I` | Inverse | None | A is square and invertible |
 
## Build and run
 
```bash
g++ -std=c++11 matrix_project.cpp -o matrix
./matrix
```
 
On Windows, run `matrix.exe`. With Visual Studio (MSVC), compile with `cl /EHsc matrix_project.cpp`.
 
## Input and output
 
The program shows no prompts. Enter the first matrix, then the operator, then the second matrix or the exponent if the operator needs one, each on its own line.
 
A matrix is written inside square brackets, with `;` between rows and spaces between values:
 
```
[10 2.13 3;-5 0 4;16.5 1 8]
```
 
Complex values are written without spaces, for example `3i`, `-i`, `4+2i` or `4-i`.
 
Results are rounded to 4 decimal places.
 
## Examples
 
Power:
 
```
[1 -2.5;4 5.2]
^
2
```
```
[-9 -15.5;24.8 17.04]
```
 
Inverse:
 
```
[1 -2.5;4 5.2]
I
```
```
[0.3421 0.1645;-0.2632 0.0658]
```
 
Complex multiplication:
 
```
[1+2i 3;0 -i]
*
[1 0;0 i]
```
```
[1+2i 3i;0 1]
```
 
## Error handling
 
The program prints `ERROR` and exits on invalid input, including:
 
- a badly formatted matrix, an invalid value or rows of different lengths
- a matrix larger than 100 × 100
- an unknown operator
- incompatible dimensions, or a non-square matrix where a square one is required
- an exponent that is not a positive integer
- inverting, or dividing by, a singular (or nearly singular) matrix
 
## How it works
 
- Values are stored as `std::complex<double>`.
- **Power** uses binary exponentiation.
- **Determinant** uses Gaussian elimination with partial pivoting.
- **Inverse** uses Gauss-Jordan elimination with partial pivoting.
 
## Team and work distribution
 
| Name | ID | Functions | Test file |
|---|---|---|---|
| Amr Khaled Saleh Mohamed | 2500350 | `readLine`, `readMatrix` | `2500350_Test.cpp` |
| Mohamed Waleed Ibrahim Bayoumi | 2500510 | `clean`, `numberToString`, `valueToString`, `main` | `2500510_Test.cpp` |
| Kareem Hatem Talaat Sadek | 2500189 | `determinant`, `inverse` | `2500189_Test.cpp` |
| Mazen Mohamed Saber Elsharkasy | 2500563 | `printMatrix`, `copyMatrix`, `swapRows`, `pivotRow` | `2500563_Test.cpp` |
| Abdulaziz Mahmoud Abdulaziz Omran | 2500501 | `error`, `trim`, `parseValue` | `2500501_Test.cpp` |
| Ahmed Salama Nagy Ali Hassan | 2500168 | `multiply`, `power`, `readPower` | `2500168_Test.cpp` |
 
## Video
 
[Watch the project walkthrough on YouTube](https://youtu.be/Fi_pvfo_2DQ)
 
