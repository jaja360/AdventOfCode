#include <iostream>
#include <map>
#include <queue>

#include "matrix.h"

using namespace std;

enum Direction {
  North = 0,
  South = 1,
  East = 2,
  West = 3,
};

const map<Direction, pair<int, int>> deltas {
  {North, {-1, 0}},
  {South, {1, 0}},
  {East, {0, 1}},
  {West, {0, -1}},
};

using State = tuple<size_t, size_t, Direction>;

size_t getNumEnergized(const Matrix<char>& grid, size_t istart = 1,
                       size_t jstart = 1,
                       Direction dirstart = East) {
  const size_t size = grid.getNbLines();
  Matrix<array<bool, 4>> visited(size);
  visited.setElemAllCells({false, false, false, false});

  queue<State> q;
  q.push({istart, jstart, dirstart});
  while (!q.empty()) {
    const auto [i, j, dir] = q.front();
    q.pop();

    if (i < 1 || i > size || j < 1 || j > size) continue;

    auto& v = visited(i, j);
    if (v[dir]) continue;
    v[dir] = true;

    const char c = grid(i, j);
    switch (c) {
      case '.': {
        const auto& [di, dj] = deltas.at(dir);
        q.emplace(i + di, j + dj, dir);
        break;
      }
      case '-':
        if (dir == East || dir == West) {
          const auto& [di, dj] = deltas.at(dir);
          q.emplace(i + di, j + dj, dir);
        } else { // Duplicate ray
          q.emplace(i, j - 1, West);
          q.emplace(i, j + 1, East);
        }
        break;
      case '|':
        if (dir == North || dir == South) {
          const auto& [di, dj] = deltas.at(dir);
          q.emplace(i + di, j + dj, dir);
        } else { // Duplicate ray
          q.emplace(i - 1, j, North);
          q.emplace(i + 1, j, South);
        }
        break;
      case '/':
        switch (dir) {
          case North: q.emplace(i, j + 1, East); break;
          case South: q.emplace(i, j - 1, West); break;
          case East: q.emplace(i - 1, j, North); break;
          case West: q.emplace(i + 1, j, South); break;
        }
        break;
      case '\\':
        switch (dir) {
          case North: q.emplace(i, j - 1, West); break;
          case South: q.emplace(i, j + 1, East); break;
          case East: q.emplace(i + 1, j, South); break;
          case West: q.emplace(i - 1, j, North); break;
        }
        break;
    }
  }

  size_t energized = 0;
  for (size_t i = 1; i <= size; ++i) {
    for (size_t j = 1; j <= size; ++j) {
      const auto& v = visited(i, j);
      if (v[North] || v[South] || v[East] || v[West]) {
        /* cout << "# "; */
        ++energized;
      } else
        ;/* cout << ". "; */
    }
    /* cout << endl; */
  }
  cout << istart << ", " << jstart << " : " << energized << endl;
  return energized;
}

int main() {
  Matrix<char> grid;
  cin >> grid;
  const size_t size = grid.getNbLines();

  size_t energized = 0;
  for(size_t k = 1; k <= size; ++k) {
    energized = max(energized, getNumEnergized(grid, k, 1, East));
    energized = max(energized, getNumEnergized(grid, k, size, West));
    energized = max(energized, getNumEnergized(grid, 1, k, South));
    energized = max(energized, getNumEnergized(grid, size, k, North));
  }

  cout << energized << endl;
}
