/** @file Matrixes.cpp
 * @brief Implementacja metod i operatorów klasy MATRIX.
 */
#include "Matrixes.h"
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <random>

using namespace std;

MATRIX::MATRIX(int size) : n(0), cap(0), data(nullptr) {
    Allocate(size);
}

MATRIX::MATRIX(int size, const int* t) : n(0), cap(0), data(nullptr) {
    Allocate(size);
    if (t && n > 0) for (int i = 0; i < n * n; ++i) data[i] = t[i];
}

MATRIX::MATRIX(MATRIX& m) : n(0), cap(0), data(nullptr) {
    if (m.n > 0 && m.data) {
        Allocate(m.n);
        for (int i = 0; i < n * n; ++i) data[i] = m.data[i];
    }
}

MATRIX::MATRIX(const MATRIX& m) : n(0), cap(0), data(nullptr) {
    if (m.n > 0 && m.data) {
        Allocate(m.n);
        for (int i = 0; i < n * n; ++i) data[i] = m.data[i];
    }
}

MATRIX& MATRIX::Allocate(int size) {
    if (size < 0) size = 0;
    // Obliczenie wymaganej pojemności tablicy.
    int need = size * size;
    if (!data) {
        n = size;
        cap = need;
        if (need > 0) data = make_unique<int[]>(need);
        for (int i = 0; i < need; ++i) data[i] = 0;
    } else if (need > cap) {
        n = size;
        cap = need;
        data = make_unique<int[]>(need);
        for (int i = 0; i < need; ++i) data[i] = 0;
    } else {
        n = size;
        for (int i = 0; i < need; ++i) data[i] = 0;
    }
    return *this;
}

MATRIX& MATRIX::Insert(int x, int y, int val) {
    if (data && x >= 0 && x < n && y >= 0 && y < n) data[idx(x, y)] = val;
    return *this;
}

int MATRIX::Show(int x, int y) {
    if (!data || x < 0 || x >= n || y < 0 || y >= n) return 0;
    return data[idx(x, y)];
}

MATRIX& MATRIX::Reverse() {
    if (!data || n <= 1) return *this;
    for (int r = 0; r < n; ++r)
        for (int c = r + 1; c < n; ++c) swap(data[idx(r, c)], data[idx(c, r)]);
    return *this;
}

MATRIX& MATRIX::Randomize() {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] = rand() % 10;
    return *this;
}

MATRIX& MATRIX::Randomize(int x) {
    if (!data || n <= 0) return *this;
    int total = n * n;
    for (int i = 0; i < total; ++i) data[i] = 0;
    if (x <= 0) return *this;
    if (x > total) x = total;

    // Losowanie różnych pozycji przez przetasowanie indeksów.
    vector<int> pos(total);
    for (int i = 0; i < total; ++i) pos[i] = i;
    for (int i = total - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        swap(pos[i], pos[j]);
    }
    for (int i = 0; i < x; ++i) data[pos[i]] = rand() % 10;
    return *this;
}

MATRIX& MATRIX::Diagonal(int* t) {
    if (!data || !t || n <= 0) return *this;
    for (int i = 0; i < n * n; ++i) data[i] = 0;
    for (int i = 0; i < n; ++i) data[idx(i, i)] = t[i];
    return *this;
}

MATRIX& MATRIX::DiagonalK(int k, int* t) {
    if (!data || !t || n <= 0) return *this;
    for (int i = 0; i < n * n; ++i) data[i] = 0;
    int p = 0;
    for (int r = 0; r < n; ++r) {
        int c = r + k;
        if (c >= 0 && c < n) data[idx(r, c)] = t[p++];
    }
    return *this;
}

MATRIX& MATRIX::Columns(int x, int* t) {
    if (!data || !t || x < 0 || x >= n) return *this;
    for (int r = 0; r < n; ++r) data[idx(r, x)] = t[r];
    return *this;
}

MATRIX& MATRIX::Row(int y, int* t) {
    if (!data || !t || y < 0 || y >= n) return *this;
    for (int c = 0; c < n; ++c) data[idx(y, c)] = t[c];
    return *this;
}

MATRIX& MATRIX::Diagonal() {
    if (!data) return *this;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) data[idx(r, c)] = (r == c) ? 1 : 0;
    return *this;
}

MATRIX& MATRIX::UnDiagonal() {
    if (!data) return *this;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) data[idx(r, c)] = (c > r) ? 1 : 0;
    return *this;
}

MATRIX& MATRIX::SubDiagonal() {
    if (!data) return *this;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) data[idx(r, c)] = (r > c) ? 1 : 0;
    return *this;
}

MATRIX& MATRIX::Checkerboard() {
    if (!data) return *this;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) data[idx(r, c)] = ((r + c) % 2 == 1) ? 1 : 0;
    return *this;
}

MATRIX& MATRIX::operator+(MATRIX& m) {
    if (!data || !m.data || n != m.n) return *this;
    for (int i = 0; i < n * n; ++i) data[i] += m.data[i];
    return *this;
}

MATRIX& MATRIX::operator*(MATRIX& m) {
    if (!data || !m.data || n != m.n || n <= 0) return *this;
    // Bufor wynikowy zapobiega nadpisaniu danych podczas mnożenia.
    unique_ptr<int[]> res = make_unique<int[]>(n * n);
    for (int i = 0; i < n * n; ++i) res[i] = 0;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            for (int k = 0; k < n; ++k) res[idx(r, c)] += data[idx(r, k)] * m.data[m.idx(k, c)];
    data = move(res);
    cap = n * n;
    return *this;
}

MATRIX& MATRIX::operator+(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] += a;
    return *this;
}

MATRIX& MATRIX::operator*(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] *= a;
    return *this;
}

MATRIX& MATRIX::operator-(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] -= a;
    return *this;
}

MATRIX operator+(int a, MATRIX& m) {
    MATRIX r(m);
    if (!r.data) return r;
    for (int i = 0; i < r.n * r.n; ++i) r.data[i] += a;
    return r;
}

MATRIX operator*(int a, MATRIX& m) {
    MATRIX r(m);
    if (!r.data) return r;
    for (int i = 0; i < r.n * r.n; ++i) r.data[i] *= a;
    return r;
}

MATRIX operator-(int a, MATRIX& m) {
    MATRIX r(m);
    if (!r.data) return r;
    for (int i = 0; i < r.n * r.n; ++i) r.data[i] = a - r.data[i];
    return r;
}

MATRIX& MATRIX::operator++(int) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) ++data[i];
    return *this;
}

MATRIX& MATRIX::operator--(int) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) --data[i];
    return *this;
}

MATRIX& MATRIX::operator+=(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] += a;
    return *this;
}

MATRIX& MATRIX::operator-=(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] -= a;
    return *this;
}

MATRIX& MATRIX::operator*=(int a) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) data[i] *= a;
    return *this;
}

MATRIX& MATRIX::operator()(double d) {
    if (!data) return *this;
    // Konwersja wartości na liczbę całkowitą.
    int p = (int)d;
    for (int i = 0; i < n * n; ++i) data[i] += p;
    return *this;
}

ostream& operator<<(ostream& o, MATRIX& m) {
    if (!m.data || m.n <= 0) return o << "| |\n";
    for (int r = 0; r < m.n; ++r) {
        o << "| ";
        for (int c = 0; c < m.n; ++c) o << m.data[m.idx(r, c)] << " ";
        o << "|\n";
    }
    return o;
}

bool MATRIX::operator==(const MATRIX& m) const {
    if (!data || !m.data || n != m.n) return false;
    for (int i = 0; i < n * n; ++i) if (data[i] != m.data[i]) return false;
    return true;
}

bool MATRIX::operator>(const MATRIX& m) const {
    if (!data || !m.data || n != m.n) return false;
    for (int i = 0; i < n * n; ++i) if (!(data[i] > m.data[i])) return false;
    return true;
}

bool MATRIX::operator<(const MATRIX& m) const {
    if (!data || !m.data || n != m.n) return false;
    for (int i = 0; i < n * n; ++i) if (!(data[i] < m.data[i])) return false;
    return true;
}