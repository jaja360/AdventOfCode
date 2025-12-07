#include <iostream>
#include <cstdint>
#include <vector>

#include "matrix.h"

using namespace std;

int main() {
  Matrix<char> m;
  cin >> m;

  const size_t start_j = [&]() {
    for (size_t j = 1; j <= m.getNbCols(); ++j)
      if (m(1, j) == 'S') return j;
    return size_t(0);
  }();

  // m(1, start_j) = '|';  // Part 1

  // Part 2
  vector<uint64_t> prev(m.getNbCols() + 1, 0);
  vector<uint64_t> curr(m.getNbCols() + 1);
  prev[start_j] = 1;

  size_t splits = 0;
  for (size_t i = 2; i <= m.getNbLines(); ++i) {
    fill(begin(curr), end(curr), 0);
    for (size_t j = 1; j <= m.getNbCols(); ++j) {
      // Part 1
      // if (m(i - 1, j) == '|') {
      //   if (m(i, j) == '.') m(i, j) = '|';
      //   else if (m(i, j) == '^') {
      //     m(i, j) = '-';
      //     m(i, j - 1) = '|';
      //     m(i, j + 1) = '|';
      //     ++splits;
      //   }
      // }

      // Part 2
      const uint64_t from_above = prev[j];
      if (m(i, j) == '.')
        curr[j] += from_above;
      else if (m(i, j) == '^') {
        curr[j - 1] += from_above;
        curr[j + 1] += from_above;
      }
    }
    prev.swap(curr);
  }

  // Part 2
  for (size_t j = 1; j <= m.getNbCols(); ++j)
    splits += prev[j];

  cout << splits << endl;
}
