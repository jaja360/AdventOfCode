#include <bits/stdc++.h>

#include "matrix.h"

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  Matrix<char> m;
  cin >> m;
  const size_t n = m.getNbLines();
  assert(n == m.getNbCols());

  map<char, set<pair<size_t, size_t>>> antennaTypes;
  for(size_t i = 1; i <= n; ++i) {
    for(size_t j = 1; j <= n; ++j) {
      const char type = m(i, j);
      if(type == '.') continue;
      antennaTypes[type].insert({i, j});
    }
  }

  Matrix<bool> antinodes(n);
  for(const auto& [_, positions] : antennaTypes) {
    if(positions.size() < 2) continue;
    for(auto i = positions.begin(); i != positions.end(); ++i) {
      auto j = i;
      ++j;
      for(; j != positions.end(); ++j) {
        const auto [x1, y1] = *i;
        const auto [x2, y2] = *j;
        const size_t dx = x2 - x1;
        const size_t dy = y2 - y1;

        // Part 1
        // const size_t x0 = x1 - dx;
        // const size_t y0 = y1 - dy;
        // const size_t x3 = x2 + dx;
        // const size_t y3 = y2 + dy;
        // if(x0 >= 1 && x0 <= n && y0 >= 1 && y0 <= n) antinodes(x0, y0) = true;
        // if(x3 >= 1 && x3 <= n && y3 >= 1 && y3 <= n) antinodes(x3, y3) = true;

        // Part 2
        for(size_t nx = x1 + dx, ny = y1 + dy; nx >= 1 && nx <= n && ny >= 1 && ny <= n; nx += dx, ny += dy)
          antinodes(nx, ny) = true;
        for(size_t nx = x2 - dx, ny = y2 - dy; nx >= 1 && nx <= n && ny >= 1 && ny <= n; nx -= dx, ny -= dy)
          antinodes(nx, ny) = true;
      }
    }
  }

  size_t nbAntinodes = 0;
  for(size_t i = 1; i <= n; ++i)
    for(size_t j = 1; j <= n; ++j)
      if(antinodes(i, j)) ++nbAntinodes;

  cout << nbAntinodes << endl;
  return EXIT_SUCCESS;
}
