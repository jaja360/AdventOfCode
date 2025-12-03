#include <bits/stdc++.h>

#include "matrix.h"

using namespace std;

long region(const Matrix<char>& m, Matrix<bool>& visites, size_t si, size_t sj) {
  const char c = m(si, sj);
  long nbCases = 0;
  long clotures = 0;
  queue<pair<size_t, size_t>> q;
  q.emplace(si, sj);
  while(!q.empty()) {
    const auto [i, j] = q.front();
    q.pop();
    if(visites(i, j)) continue;
    visites(i, j) = true;
    ++nbCases;
    for (const auto [di, dj] : vector<pair<int, int>>{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
      const size_t ni = i + di, nj = j + dj;
      if(ni < 1 || ni > m.getNbLines() || nj < 1 || nj > m.getNbCols() || m(ni, nj) != c) {
        ++clotures;
        continue;
      }
      q.emplace(ni, nj);
    }
  }

  cout << "Region " << c << ": " << nbCases << " cases, " << clotures << " clotures" << endl;
  return nbCases * clotures;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  Matrix<char> m;
  cin >> m;
  const size_t n = m.getNbLines();
  assert(n == m.getNbCols());

  Matrix<bool> visites(n, n);
  long somme = 0;
  for(size_t i = 1; i <= n; ++i)
    for(size_t j = 1; j <= n; ++j)
      if(!visites(i, j))
        somme += region(m, visites, i, j);

  cout << somme << endl;
  return EXIT_SUCCESS;
}
