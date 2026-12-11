
#include <bits/stdc++.h>
#include "matrix.h"

using namespace std;
using Pos = pair<uint16_t, uint16_t>;
using State = vector<Pos>;
constexpr auto INF = numeric_limits<uint16_t>::max();

constexpr array<pair<int, int>, 4> offsets{{
  {-1, 0}, {1, 0}, {0, -1}, {0, 1}
}};

vector<Pos> getPositions(const Matrix<char>& grid, char c) {
  vector<Pos> result;
  for (uint16_t i = 0; i < grid.getNbLines(); ++i)
    for (uint16_t j = 0; j < grid.getNbCols(); ++j)
      if (grid(i, j) == c) result.emplace_back(i, j);
  return result;
}

Pos move(const Matrix<char>& grid, Pos p, int d) {
  const auto [i, j] = p;
  const auto [di, dj] = offsets[d];
  const auto [ni, nj] = Pos{i + di, j + dj};
  if (ni < grid.getNbLines() && nj < grid.getNbCols() && grid(ni, nj) != '#')
    return {ni, nj};
  return p;
}

Matrix<uint16_t> bfs(const Matrix<char>& grid, span<const Pos> sources) {
  Matrix<uint16_t> costs(grid.getNbLines(), grid.getNbCols());
  costs.setElemAllCells(INF);

  queue<Pos> q;
  for (const auto& [i, j] : sources) {
    costs(i, j) = 0;
    q.emplace(i, j);
  }

  while (!q.empty()) {
    const auto [i, j] = q.front();
    q.pop();
    for (int d = 0; d < 4; ++d) {
      const auto [ni, nj] = move(grid, {i, j}, d);
      if (costs(ni, nj) == INF) {
        costs(ni, nj) = costs(i, j) + 1;
        q.emplace(ni, nj);
      }
    }
  }

  return costs;
}

uint32_t solve_p1(const State& start, const Matrix<uint16_t>& costs) {
  uint32_t cost = 0;
  for (const auto& [i, j] : start)
    cost += costs(i, j);
  return cost;
}

struct StateHash {
  size_t operator()(const State& state) const {
    size_t h = 0;
    for (const auto& [i, j] : state) {
      const uint32_t p = (uint32_t(i) << 16) | j;
      h ^= p + 0x9E3779B9ULL + (h << 6) + (h >> 2);
    }
    return h;
  }
};

struct Node {
  State state;
  uint32_t g;
  uint32_t h;

  bool operator<(const Node& other) const {
    if (g + h != other.g + other.h)
      return g + h > other.g + other.h;
    return g < other.g;
  }
};

uint32_t solve_p2(const Matrix<char>& grid, const State& start,
                  const Matrix<uint16_t>& costs) {
  const auto heuristic = [&](const State& state) {
    uint32_t h = 0;
    for (const auto& [i, j] : state)
      h = max(h, uint32_t(costs(i, j)));
    return h;
  };

  priority_queue<Node> open;
  unordered_map<State, uint32_t, StateHash> best;
  open.push({start, 0, heuristic(start)});
  best.emplace(start, 0);
  while (!open.empty()) {
    const Node node = open.top();
    open.pop();

    if (node.g != best.at(node.state)) continue;
    if (node.h == 0) return node.g;
    for (int d = 0; d < 4; ++d) {
      State next = node.state;
      for (auto& p : next)
        p = move(grid, p, d);

      if (next == node.state) continue;

      const uint32_t g = node.g + 1;
      if (const auto [it, inserted] = best.try_emplace(next, g); !inserted) {
        if (it->second <= g) continue;
        it->second = g;
      }

      const uint32_t h = heuristic(next);
      open.push({std::move(next), g, h});
    }
  }

  std::unreachable();
}

int main() {
  uint64_t total_p1 = 1, total_p2 = 1;

  for (Matrix<char> grid; cin >> grid;) {
    const State start = getPositions(grid, '@');
    const auto shelters = getPositions(grid, 'S');
    const auto costs = bfs(grid, shelters);

    total_p1 *= solve_p1(start, costs);
    total_p2 *= solve_p2(grid, start, costs);
  }

  cout << "part 1: " << total_p1 << endl;
  cout << "part 2: " << total_p2 << endl;
}
