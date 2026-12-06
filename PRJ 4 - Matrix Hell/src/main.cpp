#include "Matrixes.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "=== default ctor + Allocate ===" << endl;
    MATRIX m0;
    cout << "empty matrix:\n" << m0;
    m0.Allocate(3);
    cout << "after Allocate(3) (should be zeros):\n" << m0;

    // shrink and re-grow to test the cap logic in Allocate()
    m0.Allocate(2);
    cout << "after Allocate(2) (reuses cap):\n" << m0;
    m0.Allocate(4);
    cout << "after Allocate(4) (grows past cap):\n" << m0;
    // negative size should clamp to 0 safely
    m0.Allocate(-2);
    cout << "after Allocate(-2):\n" << m0;

    cout << "\n=== size ctor + Insert / Show ===" << endl;
    MATRIX m1(3);
    m1.Insert(0, 0, 5).Insert(1, 2, 9).Insert(2, 1, -3);
    // out-of-bounds Insert/Show should safely do nothing / return 0
    m1.Insert(-1, 0, 99).Insert(0, 99, 99);
    cout << "m1 after Insert:\n" << m1;
    cout << "Show(1, 2) = " << m1.Show(1, 2) << ", out of bounds Show(5, 5) = " << m1.Show(5, 5) << endl;

    cout << "\n=== array ctor + copy ctors ===" << endl;
    int raw3[9] = {
        1, 2, 3,
        4, 5, 6,
        7, 8, 9
    };
    MATRIX m2(3, raw3);
    cout << "m2 from array:\n" << m2;

    // non-const and const copy constructors both exist in the class
    MATRIX copyNonConst(m2);
    const MATRIX constRefSource(m2);
    MATRIX copyConst(constRefSource);
    cout << "copyNonConst:\n" << copyNonConst;
    cout << "copyConst:\n" << copyConst;

    cout << "\n=== Reverse (transpose) ===" << endl;
    m2.Reverse();
    cout << "m2 after Reverse():\n" << m2;
    // reversing twice should put it back
    m2.Reverse();
    cout << "m2 reversed again:\n" << m2;

    cout << "\n=== Randomize() and Randomize(x) ===" << endl;
    MATRIX r1(3);
    r1.Randomize();
    cout << "Randomize() full 3x3:\n" << r1;

    MATRIX r2(4);
    r2.Randomize(5); // only 5 non-zero cells out of 16
    cout << "Randomize(5) on 4x4:\n" << r2;

    cout << "\n=== Diagonal, DiagonalK, Columns, Row ===" << endl;
    int diagVals[3] = {10, 20, 30};
    MATRIX d1(3);
    d1.Diagonal(diagVals);
    cout << "Diagonal(int*):\n" << d1;

    int kVals[2] = {77, 88}; // for k=1 on a 3x3 there are 2 entries above main diag
    d1.DiagonalK(1, kVals);
    cout << "DiagonalK(1, kVals):\n" << d1;

    int colVals[3] = {11, 22, 33};
    d1.Columns(1, colVals);
    cout << "Columns(1, colVals):\n" << d1;

    int rowVals[3] = {4, 4, 4};
    d1.Row(2, rowVals);
    cout << "Row(2, rowVals):\n" << d1;

    cout << "\n=== pattern fill methods ===" << endl;
    MATRIX pat(4);
    pat.Diagonal();
    cout << "Diagonal() (identity):\n" << pat;

    pat.UnDiagonal();
    cout << "UnDiagonal() (strictly above main diag):\n" << pat;

    pat.SubDiagonal();
    cout << "SubDiagonal() (strictly below main diag):\n" << pat;

    pat.Checkerboard();
    cout << "Checkerboard():\n" << pat;

    cout << "\n=== matrix + matrix and matrix * matrix ===" << endl;
    int aArr[4] = {1, 2, 3, 4};
    int bArr[4] = {2, 0, 1, 2};
    MATRIX a(2, aArr);
    MATRIX b(2, bArr);
    cout << "a:\n" << a << "b:\n" << b;

    // note: operator+ and operator* mutate *this in your implementation
    MATRIX sumTest(a);
    sumTest + b;
    cout << "a + b (mutates left operand):\n" << sumTest;

    MATRIX mulTest(a);
    mulTest * b;
    cout << "a * b (mutates left operand):\n" << mulTest;

    cout << "\n=== scalar +, -, * (both orders) ===" << endl;
    MATRIX sc(2, aArr);
    sc + 10;
    cout << "sc + 10:\n" << sc;
    sc - 3;
    cout << "sc - 3:\n" << sc;
    sc * 2;
    cout << "sc * 2:\n" << sc;

    // non-member friends: int op MATRIX
    MATRIX leftAdd = 5 + a;
    cout << "5 + a:\n" << leftAdd;
    MATRIX leftMul = 3 * a;
    cout << "3 * a:\n" << leftMul;
    MATRIX leftSub = 10 - a;
    cout << "10 - a:\n" << leftSub;

    cout << "\n=== postfix ++ / -- and += / -= / *= ===" << endl;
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

    cout << "\n=== operator()(double) ===" << endl;
    // adds (int)d to every element
    opMat(4.9);
    cout << "after opMat(4.9) (adds 4):\n" << opMat;

    cout << "\n=== comparison operators ==, >, < ===" << endl;
    MATRIX c1(2, aArr);
    MATRIX c2(2, aArr);
    MATRIX c3(2, bArr);

    cout << "c1 == c2 (expect 1): " << (c1 == c2) << endl;
    cout << "c1 == c3 (expect 0): " << (c1 == c3) << endl;

    int bigArr[4] = {10, 10, 10, 10};
    int smallArr[4] = {1, 1, 1, 1};
    MATRIX big(2, bigArr);
    MATRIX small(2, smallArr);

    // > and < require every element to satisfy the inequality
    cout << "big > small (expect 1): " << (big > small) << endl;
    cout << "small < big (expect 1): " << (small < big) << endl;
    cout << "c1 > c3 (mixed elements, expect 0): " << (c1 > c3) << endl;

    return 0;
}