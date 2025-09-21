#pragma once // ten plik nagłówkowy ma być włączony (include) tylko raz podczas kompilacji
#include <array>
#include <iostream>

class Grid {
public:
    bool row_ok(int r, int value) const;
    bool col_ok(int c, int value) const;
    bool box_ok(int r, int c, int value) const; // 3x3
    bool can_place(int r, int c, int value) const;
    bool find_empty(int& r, int& c) const;

    bool solve_backtrack(); // glowna funkcja solvera

    static constexpr int N = 9;
    using Board = std::array<std::array<int, N>, N>;

    Grid();

    int get(int r, int c) const;
    void set(int r, int c, int value);
    void print() const;

private:
    Board board_;
    
};