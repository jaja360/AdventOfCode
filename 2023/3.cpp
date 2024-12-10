#include <iostream>

#include "matrix.h"

using namespace std;

pair<int, int> symbolAround(const Matrix<char>& grid, size_t i, size_t j) {
  const auto isSymbol = [](char c) { return !isdigit(c) && c != '.'; };
  const size_t m = grid.getNbLines();
  const size_t n = grid.getNbCols();

  if (i != 1) {  // check line above
    if (isSymbol(grid(i - 1, j))) return {i - 1, j};
    if (j != 1 && isSymbol(grid(i - 1, j - 1))) return {i - 1, j - 1};
    if (j != n && isSymbol(grid(i - 1, j + 1))) return {i - 1, j + 1};
  }

  if (i != m) {  // check line below
    if (isSymbol(grid(i + 1, j))) return {i + 1, j};
    if (j != 1 && isSymbol(grid(i + 1, j - 1))) return {i + 1, j - 1};
    if (j != n && isSymbol(grid(i + 1, j + 1))) return {i + 1, j + 1};
  }

  // check current line
  if (j != 1 && isSymbol(grid(i, j - 1))) return {i, j - 1};
  if (j != n && isSymbol(grid(i, j + 1))) return {i, j + 1};

  return {0, 0};
}

int treatPart(const Matrix<char>& grid,
              unordered_map<int, pair<int, int>>& symbs, size_t i, size_t& j,
              int& gearsSum) {
  bool isPart = false;
  int number = 0;

  pair<int, int> symbolLoc = {0, 0};
  do {
    number = 10 * number + (grid(i, j) - '0');
    if (!isPart) {
      symbolLoc = symbolAround(grid, i, j);
      isPart = symbolLoc.first != 0;
    }
  } while (++j <= grid.getNbCols() && isdigit(grid(i, j)));

  if (isPart) {
    auto& [n, v] = symbs[symbolLoc.first * grid.getNbCols() + symbolLoc.second];
    if(n == 0) v = 1;
    v *= number;
    if(++n == 2) gearsSum += v;
    return number;
  }

  return 0;
}

int main() {
  Matrix<char> grid;
  cin >> grid;
  unordered_map<int, pair<int, int>> symbs;  // Part 2
  int gearsSum = 0;

  int sum = 0;
  for (size_t i = 1; i <= grid.getNbLines(); ++i) {
    for (size_t j = 1; j <= grid.getNbCols(); ++j) {
      if (isdigit(grid(i, j))) sum += treatPart(grid, symbs, i, j, gearsSum);
    }
  }

  cout << "Part 1: " << sum << "\n";
  cout << "Part 2: " << gearsSum << endl;
}
