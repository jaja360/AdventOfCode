#include <cstdint>
#include <iostream>
#include <stack>

#include "matrix.h"

using namespace std;

int main() {
  Matrix<char> grid;
  cin >> grid;
  const size_t nLines = grid.getNbLines();
  const size_t nCols = grid.getNbCols();
  Matrix<uint32_t> pre(nLines, nCols);
  pre.setElemAllCells(0);

  // Find start
  pair<size_t, size_t> start;
  for (size_t i = 1; i <= nLines; ++i)
    for (size_t j = 1; j < nCols; ++j)
      if (grid(i, j) == 'S') {
        start = {i, j};
        goto flood;
      }

flood:

  auto startNeighbor = [&](pair<size_t, size_t> pos) -> pair<size_t, size_t> {
    const auto& [i, j] = pos;
    if (i - 1 > 0 && (grid(i - 1, j) == '|' || grid(i - 1, j) == '7' || grid(i - 1, j) == 'F'))
      return {i - 1, j};
    if (i + 1 <= nLines && (grid(i + 1, j) == '|' || grid(i + 1, j) == 'L' || grid(i + 1, j) == 'J'))
      return {i + 1, j};
    if (j - 1 > 0 && (grid(i, j - 1) == '-' || grid(i, j - 1) == 'L' || grid(i, j - 1) == 'F'))
      return {i, j - 1};
    if (j + 1 <= nCols && (grid(i, j + 1) == '-' || grid(i, j + 1) == '7' || grid(i, j + 1) == 'J'))
      return {i, j + 1};
    assert(false);
  };

  stack<pair<size_t, size_t>> q;
  auto nextNeighbor = [&](pair<size_t, size_t> pos) -> pair<size_t, size_t> {
    const auto& [i, j] = pos;
    const char c = grid(i, j);
    if (c == '|') return pre(i + 1, j) > 0 ? pair{i - 1, j} : pair{i + 1, j};
    if (c == '-') return pre(i, j + 1) > 0 ? pair{i, j - 1} : pair{i, j + 1};
    if (c == 'L') return pre(i, j + 1) > 0 ? pair{i - 1, j} : pair{i, j + 1};
    if (c == 'J') return pre(i, j - 1) > 0 ? pair{i - 1, j} : pair{i, j - 1};
    if (c == '7') return pre(i, j - 1) > 0 ? pair{i + 1, j} : pair{i, j - 1};
    if (c == 'F') return pre(i, j + 1) > 0 ? pair{i + 1, j} : pair{i, j + 1};
    assert(false);
  };

  size_t dist = 1;
  auto curr = startNeighbor(start);
  do {
    const auto [i, j] = curr;
    pre(i, j) = dist;
    curr = nextNeighbor({i, j});
    ++dist;
  } while (curr != start);

  size_t nEnclosed = 0;
  for(size_t i = 1; i < nLines; ++i) {
    bool inside = false;
    for(size_t j = 1; j < nCols; ++j) {
      const char c = grid(i, j);
      if(pre(i, j) == 0) {
        if(inside && c != 'S') ++nEnclosed;
        continue;
      }
      if(c == '-' || c == 'J' || c == 'L') continue;
      inside = !inside;
    }
  }

  cout << grid << endl;
  cout << pre << endl;
  cout << "Part 1: " << dist / 2 << endl;
  cout << "Part 2: " << nEnclosed << endl;
}
