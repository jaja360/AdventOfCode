#include <climits>
#include <iostream>

#include "matrix.h"

using namespace std;

enum Direction { North = 0, South = 1, East = 2, West = 3, };
int di[4] = {-1, +1, 0, 0};
int dj[4] = {0, 0, +1, -1};

int main() {
  Matrix<char> grid;
  cin >> grid;
  const size_t size = grid.getNbLines();

  // Find start and end positions
  const size_t si = 2, ei = size - 1;
  size_t sj, ej;
  for (sj = 1; sj < size; ++sj) if (grid(1    , sj) == '.') break;
  for (ej = 1; ej < size; ++ej) if (grid(size , ej) == '.') break;
  grid(1, sj) = '#';

  int maxLength = 0;
  function<void(size_t, size_t, int)> dfs;
  dfs = [&](size_t i, size_t j, int d) {
    if (i == ei && j == ej) {
      maxLength = max(maxLength, d);
      return;
    }

    const char c = grid(i, j);
    if (c == '#') return;

    grid(i, j) = '#';
    /* if (c == '^') dfs(i + di[North], j + dj[North], d + 1); */
    /* else if (c == 'v') dfs(i + di[South], j + dj[South], d + 1); */
    /* else if (c == '>') dfs(i + di[East], j + dj[East], d + 1); */
    /* else if (c == '<') dfs(i + di[West], j + dj[West], d + 1); */
    /* else */
      for(int k = 0; k < 4; ++k)
        dfs(i + di[k], j + dj[k], d + 1);
    grid(i, j) = c;
  };

  dfs(si, sj, 1);
  cout << maxLength + 1 << endl;
}
