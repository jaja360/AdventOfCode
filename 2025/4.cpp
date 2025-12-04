#include <iostream>
#include "matrix.h"

using namespace std;

constexpr int di[8] = {-1,-1,-1, 0, 0, +1,+1,+1};
constexpr int dj[8] = {-1, 0,+1,-1,+1, -1, 0,+1};

int iterRolls(Matrix<char>& m, bool updateMatrix = true) {
  const int n = m.getNbLines();

  int globalCount = 0;
  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) {
      if (m(i, j) != '@') continue;

      int count = 0;
      for (int k = 0; k < 8; ++k) {
        const int ni = i + di[k];
        const int nj = j + dj[k];
        const bool in_bounds = ((ni >= 1) & (ni <= n) & (nj >= 1) & (nj <= n));
        count += in_bounds ? (m(ni, nj) == '@') : 0;
      }

      if (count < 4) {
        ++globalCount;
        if (updateMatrix) m(i, j) = '.';
      }
    }
  }

  return globalCount;
}

int main() {
  Matrix<char> m;
  cin >> m;

  // Part 1
  // cout << iterRolls(m, false) << endl;

  // Part 2
  int globalCount = 0;
  for (int count = iterRolls(m); count > 0; count = iterRolls(m))
    globalCount += count;
  cout << globalCount << endl;
}
