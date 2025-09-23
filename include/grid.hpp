#pragma once // ten plik nagłówkowy ma być włączony (include) tylko raz podczas kompilacji
#include <array>
#include <iostream>
#include <cstdint>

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

    using Mask = uint16_t;                      //  alias Mask -> 16 bitow 
    static constexpr Mask ALL = (1u << 9) - 1;  //  0b111111111 = 511    (512 - 1)

    std::array<Mask, 9> row_mask_{};    // jakie cyfry już są w wierszach
    std::array<Mask, 9> col_mask_{};    // jakie cyfry juz sa w kolumnach
    std::array<Mask, 9> box_mask_{};    // jakie cyfry juz sa w 3x3

    static constexpr int box_id(int r, int c) {
        //numer bloku 3x3 w ukladzie:
        // 0 1 2
        // 3 4 5
        // 6 7 8
        return ((r/3) *3 + (c/3));
    }
    static constexpr Mask bit_of(int value) {      // musi byc typ Mask bo zwraca typ Mask
        // zmienia cyfre 1..9 na pojedynczy bit 1u << (v-1)
        return (1u << (value - 1));
    }

    void init_masks();
    Mask allowed_mask(int r, int c) const;  // zwraca 9-bit maske "jakie cyfry 1..9 sa dozwolone w komurce"
    int count_candidates(int r, int c) const;   // ile bitow(kandydatow) jest ustawionych na allowed_mask(r, c)
    bool find_mrv_cell(int& out_r, int& out_c) const;   //wybiera puste pole z najmniejsza liczba kandydatow

    void place(int r, int c, int v);
    void unplace(int r, int c, int v);

    static int bit_to_value(Mask bit);
};