#include "Matrixes.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    // Constructors and memory allocation.
    cout << "Constructors and memory allocation" << endl;
    MATRIX m0;
    cout << "empty matrix:\n" << m0;
    m0.Allocate(3);
    cout << "after Allocate(3) (should be zeros):\n" << m0;

    // Check whether allocated memory can be reused.
    m0.Allocate(2);
    cout << "after Allocate(2) (reuses cap):\n" << m0;
    m0.Allocate(4);
    cout << "after Allocate(4) (grows past cap):\n" << m0;
    // Test a negative size.
    m0.Allocate(-2);
    cout << "after Allocate(-2):\n" << m0;

    // Writing and reading elements.
    cout << "\nWriting and reading elements" << endl;
    MATRIX m1(3);
    m1.Insert(0, 0, 5).Insert(1, 2, 9).Insert(2, 1, -3);
    // Test invalid indices.
    m1.Insert(-1, 0, 99).Insert(0, 99, 99);
    cout << "m1 after Insert:\n" << m1;
    cout << "Show(1, 2) = " << m1.Show(1, 2) << ", out of bounds Show(5, 5) = " << m1.Show(5, 5) << endl;

    // Construction from an array and copying.
    cout << "\nConstruction from an array and copying" << endl;
    int raw3[9] = {
        1, 2, 3,
        4, 5, 6,
        7, 8, 9
    };
    MATRIX m2(3, raw3);
    cout << "m2 from array:\n" << m2;

    // Test both copy constructors.
    MATRIX copyNonConst(m2);
    const MATRIX constRefSource(m2);
    MATRIX copyConst(constRefSource);
    cout << "copyNonConst:\n" << copyNonConst;
    cout << "copyConst:\n" << copyConst;

    // Matrix transposition.
    cout << "\nMatrix transposition" << endl;
    m2.Reverse();
    cout << "m2 after Reverse():\n" << m2;
    // A second transpose restores the original matrix.
    m2.Reverse();
    cout << "m2 reversed again:\n" << m2;

    // Random values.
    cout << "\nRandom values" << endl;
    MATRIX r1(3);
    r1.Randomize();
    cout << "Randomize() full 3x3:\n" << r1;

    MATRIX r2(4);
    r2.Randomize(5); // Randomizes 5 distinct positions.
    cout << "Randomize(5) on 4x4:\n" << r2;

    // Filling selected parts of a matrix.
    cout << "\nFilling selected parts of a matrix" << endl;
    int diagVals[3] = {10, 20, 30};
    MATRIX d1(3);
    d1.Diagonal(diagVals);
    cout << "Diagonal(int*):\n" << d1;

    int kVals[2] = {77, 88}; // Two elements on the upper diagonal.
    d1.DiagonalK(1, kVals);
    cout << "DiagonalK(1, kVals):\n" << d1;

    int colVals[3] = {11, 22, 33};
    d1.Columns(1, colVals);
    cout << "Columns(1, colVals):\n" << d1;

    int rowVals[3] = {4, 4, 4};
    d1.Row(2, rowVals);
    cout << "Row(2, rowVals):\n" << d1;

    // Matrix patterns.
    cout << "\nMatrix patterns" << endl;
    MATRIX pat(4);
    pat.Diagonal();
    cout << "Diagonal() (identity):\n" << pat;

    pat.UnDiagonal();
    cout << "UnDiagonal() (strictly above main diag):\n" << pat;

    pat.SubDiagonal();
    cout << "SubDiagonal() (strictly below main diag):\n" << pat;

    pat.Checkerboard();
    cout << "Checkerboard():\n" << pat;

    // Matrix arithmetic.
    cout << "\nMatrix arithmetic" << endl;
    int aArr[4] = {1, 2, 3, 4};
    int bArr[4] = {2, 0, 1, 2};
    MATRIX a(2, aArr);
    MATRIX b(2, bArr);
    cout << "a:\n" << a << "b:\n" << b;

    // Use copies because these operators modify the left operand.
    MATRIX sumTest(a);
    sumTest + b;
    cout << "a + b (mutates left operand):\n" << sumTest;

    MATRIX mulTest(a);
    mulTest * b;
    cout << "a * b (mutates left operand):\n" << mulTest;

    // Scalar arithmetic.
    cout << "\nScalar arithmetic" << endl;
    MATRIX sc(2, aArr);
    sc + 10;
    cout << "sc + 10:\n" << sc;
    sc - 3;
    cout << "sc - 3:\n" << sc;
    sc * 2;
    cout << "sc * 2:\n" << sc;

    // Scalar on the left side.
    MATRIX leftAdd = 5 + a;
    cout << "5 + a:\n" << leftAdd;
    MATRIX leftMul = 3 * a;
    cout << "3 * a:\n" << leftMul;
    MATRIX leftSub = 10 - a;
    cout << "10 - a:\n" << leftSub;

    // Increment, decrement and compound operators.
    cout << "\nIncrement, decrement and compound operators" << endl;
    MATRIX opMat(2, aArr);
    opMat++;
    cout << "after opMat++:\n" << opMat;
    opMat--;
    cout << "after opMat--:\n" << opMat;

    opMat += 5;
    cout << "after += 5:\n" << opMat;
    opMat -= 2;
    cout << "after -= 2:\n" << opMat;
    opMat *= 3;
    cout << "after *= 3:\n" << opMat;

    // Function call operator.
    cout << "\nFunction call operator" << endl;
    // Only the integer part is added.
    opMat(4.9);
    cout << "after opMat(4.9) (adds 4):\n" << opMat;

    // Matrix comparisons.
    cout << "\nMatrix comparisons" << endl;
    MATRIX c1(2, aArr);
    MATRIX c2(2, aArr);
    MATRIX c3(2, bArr);

    cout << "c1 == c2 (expect 1): " << (c1 == c2) << endl;
    cout << "c1 == c3 (expect 0): " << (c1 == c3) << endl;

    int bigArr[4] = {10, 10, 10, 10};
    int smallArr[4] = {1, 1, 1, 1};
    MATRIX big(2, bigArr);
    MATRIX small(2, smallArr);

    // Compare all corresponding elements.
    cout << "big > small (expect 1): " << (big > small) << endl;
    cout << "small < big (expect 1): " << (small < big) << endl;
    cout << "c1 > c3 (mixed elements, expect 0): " << (c1 > c3) << endl;

    // Automatic checks.
    cout << "\nAutomatic checks" << endl;
    int failures = 0;
    auto check = [&](bool passed, const char* name) {
        cout << name << ": " << (passed ? "PASS" : "FAIL") << endl;
        if (!passed) ++failures;
    };

    // Check that changing a copy does not affect the original.
    MATRIX original(2, aArr);
    MATRIX copied(original);
    copied.Insert(0, 0, 99);
    check(original.Show(0, 0) == 1 && copied.Show(0, 0) == 99,
          "Independent copy");

    // Operations with different dimensions must leave the matrix unchanged.
    MATRIX incompatible(3);
    MATRIX unchanged(original);
    unchanged + incompatible;
    check(unchanged == original, "Addition with incompatible dimensions");
    unchanged * incompatible;
    check(unchanged == original, "Multiplication with incompatible dimensions");

    // Test arithmetic and transposition on a 30x30 matrix.
    MATRIX large(30);
    large.Randomize();
    MATRIX expected(large);
    MATRIX identity(30);
    identity.Diagonal();
    large * identity;
    check(large == expected, "30x30 multiplication by identity");
    large.Reverse().Reverse();
    check(large == expected, "30x30 double transpose");
    MATRIX doubled(expected);
    doubled *= 2;
    large + expected;
    check(large == doubled, "30x30 addition");

    cout << "Additional test failures: " << failures << endl;
    return failures == 0 ? 0 : 1;
}