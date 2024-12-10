#include <iostream>
#include <queue>
#include <set>

#include "matrix.h"

using namespace std;

enum Direction {
  North = 0,
  South = 1,
  East = 2,
  West = 3,
  EnumEnd = 4,
};
const array<Direction, 4> oppositeDirection = {South, North, West, East};
const array<pair<int, int>, 4> deltas = {pair{-1, 0}, pair{1, 0}, pair{0, 1},
                                         pair{0, -1}};

struct State {
  State() = default;
  State(int _i, int _j, int _cost = 0, int nSuc = 0, Direction _dir = East)
      : i(_i), j(_j), numSucc(nSuc), dir(_dir), cost(_cost) {}

  bool operator<(const State& other) const { return cost >= other.cost; }

  int i, j;
  int numSucc;
  Direction dir;

  int cost;
};

int shortestPath(const Matrix<char>& m, int si, int sj, int ei, int ej,
                 int minSuccessives = 1, int maxSuccessives = 3) {
  priority_queue<State> q;
  q.emplace(State(si, sj));
  set<tuple<int, Direction, int>> close;
  while (!q.empty()) {
    const State s = q.top();
    q.pop();

    if (close.count({s.i * ej + s.j, s.dir, s.numSucc}) > 0) continue;
    close.insert({s.i * ej + s.j, s.dir, s.numSucc});

    if (s.i == ei && s.j == ej) return s.cost;

    for (int k = 0; k < EnumEnd; ++k) {
      const Direction ndir = static_cast<Direction>(k);
      if (ndir == oppositeDirection.at(s.dir)) continue;
      if (s.numSucc < minSuccessives && ndir != s.dir) continue;

      const auto& [di, dj] = deltas[ndir];
      const int ni = s.i + di;
      const int nj = s.j + dj;

      if (ni < 1 || ni > ei || nj < 1 || nj > ej) continue;
      const int ncost = s.cost + (m(ni, nj) - '0');

      State ns;
      if (ndir == s.dir) {
        if (s.numSucc < maxSuccessives)
          ns = State(ni, nj, ncost, s.numSucc + 1, s.dir);
        else
          continue;
      } else
        ns = State(ni, nj, ncost, 1, ndir);
      q.push(ns);
    }
  }

  return -1;  // Couldn't find a path
}

int main() {
  Matrix<char> grid;
  cin >> grid;

  const size_t nlines = grid.getNbLines();
  const size_t ncols = grid.getNbCols();
  const int cost = shortestPath(grid, 1, 1, nlines, ncols, 4, 10);

  cout << cost << endl;
}
