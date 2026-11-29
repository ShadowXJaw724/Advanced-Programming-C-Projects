#ifndef SRC_MATRIXES_H
#define SRC_MATRIXES_H
#include <iostream>
#include <vector>
using namespace std;

class MATRIX {
    int CSize;
    int RSize;
    std::vector<int> data;

public:
    MATRIX() : CSize(0), RSize(0) {}
    explicit MATRIX(int n) { Allocate(n);}
    explicit MATRIX(int n, const int* t) {
        Allocate(n); if (t != nullptr) for (int i = 0; i < n * n; ++i) data[i] = t[i];
    }

    explicit MATRIX(MATRIX& m) : CSize(m.CSize), RSize(m.RSize), data(m.data) {}
    MATRIX(const MATRIX& m) : CSize(m.CSize), RSize(m.RSize), data(m.data) {}
    ~MATRIX() = default;


    MATRIX& Allocate(int n);
    MATRIX& Insert(int x, int y, int val);
    int Show(int x, int y);
    MATRIX& Reverse();
    MATRIX& Randomize();
    MATRIX& Diagonal(int* t);
    MATRIX& DiagonalK(int k, int* t);
    MATRIX& Columns(int x, int* t);
    MATRIX& Row(int y, int* t);
    MATRIX& Diagonal();
    MATRIX& UnDiagonal();
    MATRIX& SubDiagonal();
    MATRIX& Checkerboard();

    MATRIX& operator+(MATRIX& m);
    MATRIX& operator*(MATRIX& m);
    MATRIX& operator+(int a);
    MATRIX& operator*(int a);
    MATRIX& operator-(int a);

    friend MATRIX operator+(int a, MATRIX& m);
    friend MATRIX operator*(int a, MATRIX& m);
    friend MATRIX operator-(int a, MATRIX& m);

    MATRIX& operator++(int);
    MATRIX& operator--(int);
    MATRIX& operator+=(int a);
    MATRIX& operator-=(int a);
    MATRIX& operator*=(int a);

    MATRIX& operator()(double d);
    friend std::ostream& operator<<(std::ostream& o, MATRIX& m); // Print matrix

    bool operator==(const MATRIX& m) const;
    bool operator>(const MATRIX& m) const;
    bool operator<(const MATRIX& m) const;
};

#endif
