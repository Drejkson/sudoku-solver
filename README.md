# Sudoku Solver (C++ / CMake)

Prosty solver Sudoku.

**Techniki:**
- algorytm backtracking (rekurencyjne poszukiwanie).
- MRV-light (Minimum Remaining Values)
- Bitmaski dla kandydatow i szybkich testow konfliktow

## Kompilacja (Linux)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
