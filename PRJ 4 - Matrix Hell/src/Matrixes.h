/** @file Matrixes.h
 * @brief Deklaracja klasy MATRIX.
 */
#ifndef SRC_MATRIXES_H
#define SRC_MATRIXES_H

#include <iostream>
#include <memory>

/** @brief Klasa reprezentująca kwadratową macierz liczb całkowitych. */
class MATRIX {
    int n; ///< Aktualny wymiar macierzy.
    int cap; ///< Liczba zaalokowanych elementów.
    std::unique_ptr<int[]> data; ///< Tablica elementów macierzy.

    /**
     * @brief Oblicza indeks elementu w tablicy jednowymiarowej.
     * @param r Numer wiersza.
     * @param c Numer kolumny.
     * @return Indeks elementu.
     */
    int idx(int r, int c) const { return r * n + c; }

public:
    /**
     * @brief Tworzy pustą macierz.
     */
    MATRIX() : n(0), cap(0), data(nullptr) {}
    /**
     * @brief Tworzy macierz zerową.
     * @param size Wymiar macierzy.
     */
    explicit MATRIX(int size);
    /**
     * @brief Tworzy macierz z podanej tablicy.
     * @param size Wymiar macierzy.
     * @param t Tablica co najmniej size * size elementów lub nullptr.
     */
    explicit MATRIX(int size, const int* t);
    /**
     * @brief Tworzy niezależną kopię macierzy.
     * @param m Macierz źródłowa.
     */
    MATRIX(MATRIX& m);
    /**
     * @brief Tworzy niezależną kopię macierzy.
     * @param m Macierz źródłowa.
     */
    MATRIX(const MATRIX& m);
    /**
     * @brief Niszczy obiekt i zwalnia jego pamięć.
     */
    ~MATRIX() = default;

    /**
     * @brief Ustawia wymiar macierzy i zeruje aktywne elementy. Wykorzystuje istniejącą pamięć, jeśli wystarcza.
     * @param size Wymiar macierzy; wartości ujemne traktowane są jako zero.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Allocate(int size);
    /**
     * @brief Zapisuje element; nieprawidłowe indeksy są ignorowane.
     * @param x Numer wiersza.
     * @param y Numer kolumny.
     * @param val Wartość elementu.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Insert(int x, int y, int val);
    /**
     * @brief Odczytuje element macierzy.
     * @param x Numer wiersza.
     * @param y Numer kolumny.
     * @return Wartość elementu lub zero przy nieprawidłowym indeksie.
     */
    int Show(int x, int y);
    /**
     * @brief Wykonuje transpozycję macierzy.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Reverse();
    /**
     * @brief Wypełnia macierz losowymi wartościami od 0 do 9.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Randomize();
    /**
     * @brief Zeruje macierz i losuje wartości od 0 do 9 na różnych pozycjach.
     * @param x Liczba pozycji, ograniczona do liczby elementów macierzy.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Randomize(int x);
    /**
     * @brief Zeruje macierz i wypełnia główną przekątną.
     * @param t Tablica co najmniej n wartości.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Diagonal(int* t);
    /**
     * @brief Zeruje macierz i wypełnia przesuniętą przekątną.
     * @param k Przesunięcie przekątnej (dodatnie powyżej, ujemne poniżej).
     * @param t Tablica wartości o długości co najmniej długości przekątnej.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& DiagonalK(int k, int* t);
    /**
     * @brief Wypełnia wybraną kolumnę.
     * @param x Numer kolumny.
     * @param t Tablica co najmniej n wartości.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Columns(int x, int* t);
    /**
     * @brief Wypełnia wybrany wiersz.
     * @param y Numer wiersza.
     * @param t Tablica co najmniej n wartości.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Row(int y, int* t);
    /**
     * @brief Tworzy macierz jednostkową.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Diagonal();
    /**
     * @brief Wstawia jedynki powyżej głównej przekątnej, a poza nimi zera.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& UnDiagonal();
    /**
     * @brief Wstawia jedynki poniżej głównej przekątnej, a poza nimi zera.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& SubDiagonal();
    /**
     * @brief Wypełnia macierz naprzemiennie zerami i jedynkami.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& Checkerboard();

    /**
     * @brief Dodaje drugą macierz do bieżącej. Przy różnych wymiarach nie zmienia danych.
     * @param m Druga macierz.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator+(MATRIX& m);
    /**
     * @brief Mnoży bieżącą macierz przez drugą. Przy różnych wymiarach nie zmienia danych.
     * @param m Druga macierz.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator*(MATRIX& m);
    /**
     * @brief Dodaje wartość do każdego elementu.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator+(int a);
    /**
     * @brief Mnoży każdy element przez podaną wartość.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator*(int a);
    /**
     * @brief Odejmuje wartość od każdego elementu.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator-(int a);

    /**
     * @brief Dodaje wartość do kopii macierzy.
     * @param a Wartość całkowita.
     * @param m Macierz źródłowa.
     * @return Nowa macierz z wynikiem operacji.
     */
    friend MATRIX operator+(int a, MATRIX& m);
    /**
     * @brief Mnoży wartość przez każdy element kopii macierzy.
     * @param a Wartość całkowita.
     * @param m Macierz źródłowa.
     * @return Nowa macierz z wynikiem operacji.
     */
    friend MATRIX operator*(int a, MATRIX& m);
    /**
     * @brief Odejmuje każdy element macierzy od podanej wartości.
     * @param a Wartość całkowita.
     * @param m Macierz źródłowa.
     * @return Nowa macierz z wynikiem operacji.
     */
    friend MATRIX operator-(int a, MATRIX& m);

    /**
     * @brief Zwiększa każdy element o 1 (operator przyrostkowy).
     * @return Referencja do bieżącej macierzy. Zwraca stan po zmianie.
     */
    MATRIX& operator++(int);
    /**
     * @brief Zmniejsza każdy element o 1 (operator przyrostkowy).
     * @return Referencja do bieżącej macierzy. Zwraca stan po zmianie.
     */
    MATRIX& operator--(int);
    /**
     * @brief Dodaje wartość do każdego elementu.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator+=(int a);
    /**
     * @brief Odejmuje wartość od każdego elementu.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator-=(int a);
    /**
     * @brief Mnoży każdy element przez podaną wartość.
     * @param a Wartość całkowita.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator*=(int a);

    /**
     * @brief Dodaje do każdego elementu wartość po konwersji na int.
     * @param d Wartość typu double.
     * @return Referencja do bieżącej macierzy.
     */
    MATRIX& operator()(double d);
    /**
     * @brief Wypisuje macierz do strumienia, wiersz po wierszu.
     * @param o Strumień wyjściowy.
     * @param m Macierz do wypisania.
     * @return Referencja do strumienia wyjściowego.
     */
    friend std::ostream& operator<<(std::ostream& o, MATRIX& m);

    /**
     * @brief Sprawdza równość odpowiadających sobie elementów.
     * @param m Macierz do porównania.
     * @return true, jeśli warunek jest spełniony; false przy różnych wymiarach lub braku bufora.
     */
    bool operator==(const MATRIX& m) const;
    /**
     * @brief Sprawdza, czy wszystkie elementy są większe od odpowiadających im elementów drugiej macierzy.
     * @param m Macierz do porównania.
     * @return true, jeśli warunek jest spełniony; false przy różnych wymiarach lub braku bufora.
     */
    bool operator>(const MATRIX& m) const;
    /**
     * @brief Sprawdza, czy wszystkie elementy są mniejsze od odpowiadających im elementów drugiej macierzy.
     * @param m Macierz do porównania.
     * @return true, jeśli warunek jest spełniony; false przy różnych wymiarach lub braku bufora.
     */
    bool operator<(const MATRIX& m) const;
};

#endif
