#include <bits/stdc++.h>

#include "matrix.h"

using namespace std;

constexpr string_view Part1 = "XMAS";
constexpr string_view Part2 = "MS";
constexpr char Part2Char = 'A';

enum Direction {
  UP         = 0,
  DOWN       = 1,
  LEFT       = 2,
  RIGHT      = 3,
  UP_LEFT    = 4,
  UP_RIGHT   = 5,
  DOWN_LEFT  = 6,
  DOWN_RIGHT = 7,
  END        = 8
};

// Part 1
int matchXmas(const Matrix<char>& m, size_t i, size_t j, Direction d, size_t k) {
  const size_t n = m.getNbLines();
  if(i < 1 || j < 1 || i > n || j > n) return 0;
  if(m(i, j) != Part1[k]) return 0;
  if(k == Part1.size() - 1) return 1;

  switch(d) {
    case UP         : return matchXmas(m, i - 1, j, d, k + 1);
    case DOWN       : return matchXmas(m, i + 1, j, d, k + 1);
    case LEFT       : return matchXmas(m, i, j - 1, d, k + 1);
    case RIGHT      : return matchXmas(m, i, j + 1, d, k + 1);
    case UP_LEFT    : return matchXmas(m, i - 1, j - 1, d, k + 1);
    case UP_RIGHT   : return matchXmas(m, i - 1, j + 1, d, k + 1);
    case DOWN_LEFT  : return matchXmas(m, i + 1, j - 1, d, k + 1);
    case DOWN_RIGHT : return matchXmas(m, i + 1, j + 1, d, k + 1);
    default         : return 0;
  }
}

// Part 2
int matchMASCross(const Matrix<char>& m, size_t i, size_t j) {
  const size_t n = m.getNbLines();
  if(i - 1 < 1 || j - 1 < 1 || i + 1 > n || j + 1 > n) return 0;

  int k;
  switch(m(i - 1, j - 1)) {
    case Part2[0] : k = 0; break;
    case Part2[1] : k = 1; break;
    default       : return 0;
  }

  if(m(i - 1, j + 1) == Part2[k])
    return m(i + 1, j - 1) == Part2[1 - k] && m(i + 1, j + 1) == Part2[1 - k] ? 1 : 0;
  if(m(i + 1, j - 1) == Part2[k])
    return m(i - 1, j + 1) == Part2[1 - k] && m(i + 1, j + 1) == Part2[1 - k] ? 1 : 0;

  return 0;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  Matrix<char> m;
  cin >> m;
  const size_t n = m.getNbLines();
  assert(n == m.getNbCols());

  // Part 1
  int countPart1 = 0;
  for(size_t i = 1; i <= n; ++i)
    for(size_t j = 1; j <= n; ++j)
      for(Direction d = UP; d != END; d = static_cast<Direction>(d + 1))
        countPart1 += matchXmas(m, i, j, d, 0);
  cout << countPart1 << endl;

  // Part 2
  int countPart2 = 0;
  for(size_t i = 1; i <= n; ++i)
    for(size_t j = 1; j <= n; ++j)
      if(m(i, j) == Part2Char)
        countPart2 += matchMASCross(m, i, j);
  cout << countPart2 << endl;

  return EXIT_SUCCESS;
}
