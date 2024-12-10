#include <bits/stdc++.h>

#include "matrix.h"

using namespace std;

enum Direction { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };
size_t n = 0;
vector<bool> visPos;
vector<bool> visStates;

pair<size_t, size_t> getStart(const Matrix<char>& m) {
  for (size_t i = 1; i <= m.getNbLines(); ++i)
    for (size_t j = 1; j <= m.getNbCols(); ++j)
      if (m(i, j) == '^') return {i, j};
  return {0, 0};
}

size_t hashState(size_t i, size_t j, Direction dir) {
  const size_t value = ((i-1) * n + (j-1)) + n * n * dir;
  // cout << "i: " << i << " j: " << j << " dir: " << dir << " value: " << value << endl;
  return value;
}

// Returns true if there is a cycle
bool simulate(const Matrix<char>& m, size_t i, size_t j, Direction d) {
  fill(visPos.begin(), visPos.end(), false);
  fill(visStates.begin(), visStates.end(), false);
  while (true) {
    if(visStates[hashState(i, j, d)]) return true;
    visStates[hashState(i, j, d)] = true;
    visPos[(i-1) * n + (j-1)] = true;

    size_t ni = i, nj = j;
    switch (d) {
      case UP    : ni -= 1; break;
      case RIGHT : nj += 1; break;
      case DOWN  : ni += 1; break;
      case LEFT  : nj -= 1; break;
    }

    if (ni < 1 || ni > n || nj < 1 || nj > n) break;
    if (m(ni, nj) == '#') {
      d = (Direction) ((d + 1) % 4);
      continue;
    }

    i = ni;
    j = nj;
  }
  return false;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  Matrix<char> m;
  cin >> m;
  n = m.getNbLines();
  assert(m.getNbCols() == n);

  visPos.resize(n * n, false);
  visStates.resize(n * n * 4, false);

  auto [si, sj] = getStart(m);
  Direction sd = UP;

  // Part 1
  simulate(m, si, sj, sd);
  cout << count(visPos.begin(), visPos.end(), true) << endl;

  // Part 2
  int sum = 0;
  for(size_t i = 1; i <= n; ++i) {
    for(size_t j = 1; j <= n; ++j) {
      char& c = m(i, j);
      if(c != '.') continue;

      c = '#';
      if(simulate(m, si, sj, sd)) ++sum;
      c = '.';
    }
  }
  cout << sum << endl;

  return EXIT_SUCCESS;
}
