#include <iostream>
#include "grid.hpp"

int main()
{
    
    Grid g;
    
    int start[9][9] = {
    {5,3,0, 0,7,0, 0,0,0},
    {6,0,0, 1,9,5, 0,0,0},
    {0,9,8, 0,0,0, 0,6,0},

    {8,0,0, 0,6,0, 0,0,3},
    {4,0,0, 8,0,3, 0,0,1},
    {7,0,0, 0,2,0, 0,0,6},

    {0,6,0, 0,0,0, 2,8,0},
    {0,0,0, 4,1,9, 0,0,5},
    {0,0,0, 0,8,0, 0,7,9}
    };
    for(int r = 0; r < 9; ++r) {
        for(int c = 0; c < 9; ++c) {
            if(start[9][9] != 0) {
                g.set(r, c, start[r][c]);
            }
        }
    }
    std::cout << "Plansza poczatkowa:\n";
    g.print();

    // sprawdzamy solver
    if(g.solve_backtrack()) {
        std::cout << "Znaleziono rozwiazanie:\n";
        g.print();
    } else {
        std::cerr << "Brak rozwiazania.";
    }

}