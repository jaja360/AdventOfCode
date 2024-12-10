#include <iostream>
#include <sstream>
#include <unordered_set>

#include "matrix.h"

using namespace std;

enum Direction {
  North,
  South,
  East,
  West,
};

void tilt(Matrix<char>& m, Direction d) {
  const size_t size = m.getNbLines();

  const auto rollRock = [&](size_t i, size_t j) -> void {
    if (d == North || d == South) {
      size_t k = i;
      if (d == North) {
        while (k != 1) {
          if (m(k - 1, j) == '.')
            k--;
          else
            break;
        }
      } else {  // d == South
        while (k != size) {
          if (m(k + 1, j) == '.')
            k++;
          else
            break;
        }
      }
      m(i, j) = '.';
      m(k, j) = 'O';
    } else {  // d == West || d == East
      size_t k = j;
      if (d == West) {
        while (k != 1) {
          if (m(i, k - 1) == '.')
            k--;
          else
            break;
        }
      } else {  // d == East
        while (k != size) {
          if (m(i, k + 1) == '.')
            k++;
          else
            break;
        }
      }
      m(i, j) = '.';
      m(i, k) = 'O';
    }
  };

  if (d == North)
    for (size_t i = 1; i <= size; ++i)
      for (size_t j = 1; j <= size; ++j)
        if (m(i, j) == 'O') rollRock(i, j);
  if (d == South)
    for (size_t i = size; i >= 1; --i)
      for (size_t j = 1; j <= size; ++j)
        if (m(i, j) == 'O') rollRock(i, j);
  if (d == West)
    for (size_t j = 1; j <= size; ++j)
      for (size_t i = 1; i <= size; ++i)
        if (m(i, j) == 'O') rollRock(i, j);
  if (d == East)
    for (size_t j = size; j >= 1; --j)
      for (size_t i = 1; i <= size; ++i)
        if (m(i, j) == 'O') rollRock(i, j);
}

int computeLoad(const Matrix<char>& m) {
  int sum = 0;
  const size_t size = m.getNbLines();
  for (size_t i = 1; i <= size; ++i)
    for (size_t j = 1; j <= size; ++j)
      if (m(i, j) == 'O') sum += (size + 1 - i);
  return sum;
}

int main() {
  Matrix<char> grid;
  cin >> grid;

  const size_t NumCycles = 1000000000;
  unordered_map<string, pair<size_t, int>> mapCycle;
  int load;
  bool foundCycle = false;
  for (size_t k = 0; k < NumCycles; ++k) {
    tilt(grid, North);
    tilt(grid, West);
    tilt(grid, South);
    tilt(grid, East);
    load = computeLoad(grid);

    stringstream ss;
    ss << grid;
    if(!foundCycle && mapCycle.contains(ss.str())) {
      const size_t cycleLength = k - mapCycle.at(ss.str()).first;
      while(k + cycleLength < NumCycles) k += cycleLength;
    } else if(!foundCycle)
      mapCycle[ss.str()] = {k, load};
  }

  cout << load << endl;
}
