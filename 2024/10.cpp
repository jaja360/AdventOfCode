#include <bits/stdc++.h>

#include "matrix.h"

using namespace std;

int compterChemins(const Matrix<char>& m, size_t i, size_t j) {
  set<pair<size_t, size_t>> visited;
  queue<pair<size_t, size_t>> q;
  int c = 0;

  visited.insert({i, j});
  q.push({i, j});
  while (!q.empty()) {
    const auto [x, y] = q.front();
    const auto valeur = m(x, y);
    q.pop();

    if (valeur == '9') {
      ++c;
      continue;
    }

    for (const auto [dx, dy] : vector<pair<int, int>>{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
      const size_t nx = x + dx, ny = y + dy;
      if (nx < 1 || nx > m.getNbLines() || ny < 1 || ny > m.getNbCols() || m(nx, ny) != valeur + 1)
        continue;
      if (visited.find({nx, ny}) == visited.end()) {
        // visited.insert({nx, ny}); // add this line for part 1, remove it for part 2
        q.push({nx, ny});
      }
    }
  }

  return c;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  Matrix<char> m;
  cin >> m;
  const size_t n = m.getNbLines();
  assert(n == m.getNbCols());

  int c = 0;
  for (size_t i = 1; i <= n; ++i)
    for (size_t j = 1; j <= n; ++j)
      if (m(i, j) == '0') c += compterChemins(m, i, j);

  cout << c << endl;
  return EXIT_SUCCESS;
}
