#include <iostream>
#include <sstream>
#include "matrix.h"

using namespace std;

int main() {
  int leftOf = 0;
  int above = 0;

  while(cin >> ws) {
    // The while loop computes one grid reads one grid
    string line;
    vector<vector<char>> temp;
    while(getline(cin, line) && line.size() > 0) {
      vector<char> templine;
      stringstream ss(line);
      char c;
      while(ss >> c) templine.push_back(c);
      temp.push_back(templine);
    }

    const Matrix<char> grid(temp);
    const size_t m = grid.getNbLines();
    const size_t n = grid.getNbCols();
    const size_t nDiffsNeeded = 1; // Part 1: 0; Part 2: 1

    // Find row-symetry of grid
    for(size_t i = 1; i < m; ++i) {
      const size_t nIters = min(i, m - i);
      size_t nDiffs = 0;
      for(size_t k = 1; k <= nIters; ++k)
        for(size_t j = 1; j <= n; ++j)
          if(grid(i - k + 1, j) != grid(i + k, j)) ++nDiffs;
      if(nDiffs == nDiffsNeeded) {
        cout << "Found row symetry: row " << i << endl;
        above += i;
        goto nextMatrix;
      }
    }

    // Find column-symetry of grid
    for(size_t j = 1; j < n; ++j) {
      const size_t nIters = min(j, n - j);
      size_t nDiffs = 0;
      for(size_t k = 1; k <= nIters; ++k)
        for(size_t i = 1; i <= m; ++i)
          if(grid(i, j - k + 1) != grid(i, j + k)) ++nDiffs;
      if(nDiffs == nDiffsNeeded) {
        cout << "Found column symetry: column " << j << endl;
        leftOf += j;
        goto nextMatrix;
      }
    }

    cout << "No symetry found" << endl;

nextMatrix:;
  }

  cout << (100 * above) + leftOf << endl;
}
