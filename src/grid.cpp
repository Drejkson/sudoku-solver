#include "grid.hpp"
#include <iostream>

Grid::Grid() {
    for(int r = 0; r < N; ++r)
        for(int c = 0; c < N; ++c)
            board_[r][c] = 0;
}

int Grid::get(int r, int c) const {
    return board_[r][c];
}

void Grid::set(int r, int c, int value) {
    if(r < 0 || r > N) {
    std::cerr << "Niepoprawna wartosc r: " << r << "\n";
    return;
    }
    
    if(c < 0 || c > N) {
    std::cerr << "Niepoprawna wartosc c: " << c << "\n";
    return;
    }

    if(value < 0 || value > N) {
    std::cerr << "Niepoprawna wartosc value: " << value << "\n";
    return;
    }
    board_[r][c] = value;
}

void Grid::print() const {
    for(int r = 0; r < N; ++r) {
        for(int c = 0; c < N; ++c) {
            std::cout << board_[r][c] << " ";
        }
        std::cout << std::endl;
    }
}

bool Grid::row_ok(int r, int value) const {
    for(int c = 0; c < N; ++c)  {
        if(board_[r][c] == value) {
            return false;
            }
        }
    return true;
}

bool Grid::col_ok(int c, int value) const {
    for(int r = 0; r < N; ++r) {
        if(board_[r][c] == value) {
            return false;
        }
    }
    return true;
}

bool Grid::box_ok(int r, int c, int value) const {
    int br = (r / 3) * 3;        // dzielnie obcina reszte z dzielenia
    int bc = (c / 3) * 3;
    for(int rr = br; rr < (br + 3); ++rr) {
        for(int cc = bc; cc < (bc + 3); ++cc) {
            if(board_[rr][cc] == value)
                return false;
        }
    }
    return true;
}

bool Grid::can_place(int r, int c, int value) const {
    if(r < 0 || r >= N || c < 0 || c >= N)    return false; //zle argumenty
    if(value < 1 || value > N)  return false;               //zle argumenty
    
    if(board_[r][c] != 0)   return false;                   //nie stoi zero na danym miejscu planszy
    
    if(!row_ok(r, value))   return false;                   //jest ta sama cyfra w tym rzedzie
    if(!col_ok(c, value))   return false;                   //jest ta sama cyfra w tej kolumnie
    if(!box_ok(r, c, value))    return false;               // nie ma tej samej cyfry w tym boxie

    return true;                                            // wszystko OK
}

bool Grid::find_empty(int& r, int& c) const {
    for(int rr = 0; rr < N; ++rr) {
        for(int cc = 0; cc < N; ++cc) {
            if(board_[rr][cc] == 0) {
                r = rr;
                c = cc;
                return true;
            }
        }
    }
    return false;
}

bool Grid::solve_backtrack() {
    int r = 0;
    int c = 0;
    if(!find_empty(r, c)) {
        return true;
    }
    for(int value = 1; value <= 9; ++value) {
        if(can_place(r, c, value)) {
            set(r, c, value);
            if(solve_backtrack()) 
                return true;
            set(r, c, 0);   //backtrack cofka TYLKO jeśli wcześniej wstawiliśmy val
        }
    }
    return false;
}