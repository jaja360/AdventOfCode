#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

#include "matrix.h"

using namespace std;

struct Region {
  uint16_t height;
  uint16_t width;
  vector<uint16_t> counts;
};

vector<Matrix<char>> makeRotationsReflections(Matrix<char>&& shape) {
  vector<Matrix<char>> results;
  for (int r = 0; r < 4; ++r) {
    if (r > 0) {
      Matrix<char> rotated(3, 3);
      for (size_t i = 1; i <= 3; ++i)
        for (size_t j = 1; j <= 3; ++j) rotated(j, 3 - i + 1) = shape(i, j);
      shape = std::move(rotated);
    }
    if (find(results.begin(), results.end(), shape) == results.end())
      results.push_back(shape);

    Matrix<char> reflected(3, 3);
    for (size_t i = 1; i <= 3; ++i)
      for (size_t j = 1; j <= 3; ++j) reflected(i, 3 - j + 1) = shape(i, j);
    if (find(results.begin(), results.end(), reflected) == results.end())
      results.push_back(reflected);
  }
  return results;
}

size_t shape_area(const Matrix<char>& m) {
  size_t a = 0;
  for (size_t i = 1; i <= 3; ++i)
    for (size_t j = 1; j <= 3; ++j)
      if (m(i, j) == '#') ++a;
  return a;
}

bool can_place(const Matrix<char>& grid, uint16_t H, uint16_t W,
               const Matrix<char>& piece, int top, int left) {
  for (size_t i = 1; i <= 3; ++i) {
    for (size_t j = 1; j <= 3; ++j) {
      if (piece(i, j) != '#') continue;
      const int r = top + int(i) - 1;
      const int c = left + int(j) - 1;
      if (r < 1 || c < 1 || r > int(H) || c > int(W)) return false;
      if (grid(size_t(r), size_t(c)) != '.') return false;
    }
  }
  return true;
}

void do_place(Matrix<char>& grid, const Matrix<char>& piece,
              int top, int left, char mark) {
  for (size_t i = 1; i <= 3; ++i) {
    for (size_t j = 1; j <= 3; ++j) {
      if (piece(i, j) != '#') continue;
      const int r = top + int(i) - 1;
      const int c = left + int(j) - 1;
      grid(size_t(r), size_t(c)) = mark;
    }
  }
}

bool is_valid_region(const vector<vector<Matrix<char>>>& shapes,
                     const Region& region) {
  const auto& [height, width, counts] = region;

  Matrix<char> grid(height, width);
  grid.setElemAllCells('.');

  const size_t n = shapes.size();
  vector<uint16_t> rem = counts;

  vector<size_t> areas(n);
  size_t remaining_area = 0;
  size_t pieces_left = 0;
  for (size_t s = 0; s < n; ++s) {
    areas[s] = shape_area(shapes[s][0]);
    remaining_area += areas[s] * size_t(rem[s]);
    pieces_left += rem[s];
  }

  size_t free_cells = size_t(height) * size_t(width);
  if (remaining_area > free_cells) return false;

  auto find_first_free = [&](size_t& r, size_t& c) -> bool {
    for (size_t i = 1; i <= height; ++i)
      for (size_t j = 1; j <= width; ++j)
        if (grid(i, j) == '.') {
          r = i;
          c = j;
          return true;
        }
    return false;
  };

  // Backtracking récursif
  auto dfs = [&](auto&& self, size_t pieces_left_, size_t remaining_area_,
                 size_t free_cells_) -> bool {
    if (pieces_left_ == 0) return true;
    if (remaining_area_ > free_cells_) return false;

    size_t r, c;
    if (!find_first_free(r, c)) return false;

    for (size_t s = 0; s < n; ++s) {
      if (rem[s] == 0) continue;

      for (const auto& variant : shapes[s]) {
        for (size_t i = 1; i <= 3; ++i) {
          for (size_t j = 1; j <= 3; ++j) {
            if (variant(i, j) != '#') continue;

            const int top = int(r) - (int(i) - 1);
            const int left = int(c) - (int(j) - 1);

            if (!can_place(grid, height, width, variant, top, left)) continue;

            do_place(grid, variant, top, left, '#');
            --rem[s];

            if (self(self, pieces_left_ - 1, remaining_area_ - areas[s],
                     free_cells_ - areas[s]))
              return true;

            ++rem[s];
            do_place(grid, variant, top, left, '.');
          }
        }
      }
    }

    grid(r, c) = '~';
    if (self(self, pieces_left_, remaining_area_, free_cells_ - 1)) return true;
    grid(r, c) = '.';
    return false;
  };

  return dfs(dfs, pieces_left, remaining_area, free_cells);
}

int main() {
  vector<vector<Matrix<char>>> shapes;
  vector<Region> regions;
  for (string line; getline(cin, line);) {
    if (!line.contains("x")) {
      Matrix<char> shape(3, 3);
      cin >> shape >> ws;
      shapes.push_back(makeRotationsReflections(std::move(shape)));
    } else {
      uint16_t height, width;
      char x, dp;
      stringstream ss(line);
      ss >> height >> x >> width >> dp;

      vector<uint16_t> region_counts(size(shapes));
      for (auto& c : region_counts) ss >> c;
      regions.push_back(Region{height, width, std::move(region_counts)});
    }
  }

  size_t validRegions = 0;
  for (const auto& region : regions)
    if (is_valid_region(shapes, region)) ++validRegions;
  cout << validRegions << endl;
  return EXIT_SUCCESS;
}
