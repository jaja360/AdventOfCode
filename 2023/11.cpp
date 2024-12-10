#include <iostream>
#include <ranges>
#include <set>

#include "matrix.h"

using namespace std;

int main() {
  Matrix<char> grid;
  cin >> grid;
  const size_t sizeBefore = grid.getNbLines();

  // Find empty lines
  set<size_t> emptyLines;
  for (size_t i = 1; i <= sizeBefore; ++i) {
    for (size_t j = 1; j <= sizeBefore; ++j)
      if (grid(i, j) != '.') goto nextLine;
    emptyLines.insert(i);
  nextLine:;
  }

  // Find empty columns
  set<size_t> emptyColumns;
  for (size_t j = 1; j <= sizeBefore; ++j) {
    for (size_t i = 1; i <= sizeBefore; ++i)
      if (grid(i, j) != '.') goto nextColumn;
    emptyColumns.insert(j);
  nextColumn:;
  }

  // Expand
  /* for (size_t i : emptyLines | views::reverse) grid = grid.addLine(i, '.'); */
  /* for (size_t j : emptyColumns | views::reverse) grid = grid.addColumn(j, '.'); */

  // Find galaxies
  vector<pair<size_t, size_t>> galaxies;
  for (size_t i = 1; i <= grid.getNbLines(); ++i)
    for (size_t j = 1; j <= grid.getNbCols(); ++j)
      if (grid(i, j) == '#') galaxies.push_back({i, j});

  auto dist = [&](const pair<int, int>& g1, const pair<int, int>& g2) {
    auto [i1, j1] = g1;
    auto [i2, j2] = g2;
    if (i1 > i2) swap(i1, i2);
    if (j1 > j2) swap(j1, j2);

    size_t nRows = 0, nCols = 0;
    for (int i = i1 + 1; i < i2; ++i) if (emptyLines.contains(i)) ++nRows;
    for (int j = j1 + 1; j < j2; ++j) if (emptyColumns.contains(j)) ++nCols;

    const size_t cost = (i2 - i1) + (j2 - j1) + (999999 * (nRows + nCols));
    cout << i1 << ", " << j1 << " -> " << i2 << ", " << j2 << endl;
    cout << "nRows: " << nRows << endl;
    cout << "nCols: " << nCols << endl;
    cout << "Cost: " << cost << endl;
    return cost;
  };

  // Compute shortest paths
  size_t sum = 0;
  for (size_t g1 = 0; g1 < galaxies.size(); ++g1)
    for (size_t g2 = g1 + 1; g2 < galaxies.size(); ++g2)
      sum += dist(galaxies[g1], galaxies[g2]);

  cout << grid << endl;
  cout << sum << endl;
}
