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
    if(r < 0 || r >= N) {
    std::cerr << "Niepoprawna wartosc r: " << r << "\n";
    return;
    }
    
    if(c < 0 || c >= N) {
    std::cerr << "Niepoprawna wartosc c: " << c << "\n";
    return;
    }

    if(value < 0 || value >= N) {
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

//              BIT MASK                //


void Grid::init_masks() {
    for(int i = 0; i < 9; ++i){
        row_mask_[i] = 0;
        col_mask_[i] = 0;
        box_mask_[i] = 0;
    }
    for(int r = 0; r < N; ++r) {
        for(int c = 0; c < N; ++c){
            int v = board_[r][c];
            if(v == 0) continue;
            
            int b = box_id(r, c);
            Mask bit = bit_of(v);

            row_mask_[r] |= bit;
            col_mask_[r] |= bit;
            box_mask_[r] |= bit;
        }

    }
}

Grid::Mask Grid::allowed_mask(int r, int c) const {
    if(board_[r][c] != 0) return 0; 

    // cyfry juz zajete w wierszu/kolumnie/ bloku
    int used = row_mask_[r] | col_mask_[r] | box_mask_[box_id(r, c)]; 
    
    // wszystkie 1..9 minus zajete
    return ALL & ~used;
}

int Grid::count_candidates(int r, int c) const {
    Mask m = allowed_mask(r, c);
    int count;
    for(int i = 0; i < N; ++i) {
        if(m & (1u << i)) ++count;
    }
    return count;
}

bool Grid::find_mrv_cell(int& out_r, int& out_c) const {
    int bestCount = 10;
    int bestR = -1, bestC = -1;
    bool found = false;

    for(int r = 0; r < N; ++r) {
        for(int c = 0; c < N; ++c){
            if(board_[r][c] != 0) continue;
            int count = count_candidates(r, c);   // ile kandydatow (bitow) ma to pole

            if(count == 0) {
                out_r = r;
                out_c = c;
                return true;
            }

            if(count < bestCount) {     // kazda liczba spelnia pierwszy warunek
                bestCount = count;      // od tego momentu tak naprawde sprawdza sie warunek if 
                bestR = r;              
                bestC = c;
                found = true;
                if(bestCount == 1) {    // return true
                    out_r = bestR;
                    out_c = bestC;
                    return true;
                }
            }
        }
    }
    if(!found) return false;
    out_r = bestR;
    out_c = bestC;
}
