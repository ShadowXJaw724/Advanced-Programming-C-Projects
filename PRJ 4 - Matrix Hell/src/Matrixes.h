#ifndef SRC_MATRIXES_H
#define SRC_MATRIXES_H

#include <iostream>
#include <memory>

class MATRIX {
    int n;
    int cap;
    std::unique_ptr<int[]> data;

    int idx(int r, int c) const { return r * n + c; }

public:
    MATRIX() : n(0), cap(0), data(nullptr) {}
    explicit MATRIX(int size);
    explicit MATRIX(int size, const int* t);
    MATRIX(MATRIX& m);
    MATRIX(const MATRIX& m);
    ~MATRIX() = default;

    MATRIX& Allocate(int size);
    MATRIX& Insert(int x, int y, int val);
    int Show(int x, int y);
    MATRIX& Reverse();
    MATRIX& Randomize();
    MATRIX& Randomize(int x);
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
    friend std::ostream& operator<<(std::ostream& o, MATRIX& m);

    bool operator==(const MATRIX& m) const;
    bool operator>(const MATRIX& m) const;
    bool operator<(const MATRIX& m) const;
};

#endif