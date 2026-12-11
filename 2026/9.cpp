#include <bits/stdc++.h>
#include "matrix.h"

using namespace std;

enum Direction : uint8_t {
  N = 1 << 0,
  E = 1 << 1,
  S = 1 << 2,
  W = 1 << 3,
};

constexpr uint8_t getMask(char c) {
  switch (c) {
    case '|': return N | S;
    case '-': return E | W;
    case 'F': return E | S;
    case '7': return S | W;
    case 'L': return N | E;
    case 'J': return N | W;
    default:  return 0;
  }
}

constexpr char getChar(uint8_t mask) {
  switch (mask) {
    case N | S: return '|';
    case E | W: return '-';
    case E | S: return 'F';
    case S | W: return '7';
    case N | E: return 'L';
    case N | W: return 'J';
    default:    return '.';
  }
}

constexpr array<pair<int, int>, 4> offsets{{
  {-1, 0}, {0, 1}, {1, 0}, {0, -1},
}};

constexpr array<uint8_t, 6> masks{
  N | S, E | W, E | S, S | W, N | E, N | W
};

constexpr auto connected = [](){
  array<uint8_t, 4> result{};
  for (int d = 0; d < 4; ++d)
    for (int k = 0; k < 6; ++k)
      if (masks[k] & (1 << d)) result[d] |= 1 << k;
  return result;
}();

uint64_t getTimeToPrint(const Matrix<char>& m) {
  uint64_t time = 0;
  for (size_t i = 0; i < m.getNbLines(); ++i) {
    for (size_t j = 0; j < m.getNbCols(); ++j) {
      int cellCost;
      switch (m(i, j)) {
        case '|': cellCost = 2; break;
        case '-': cellCost = 3; break;
        case 'F': cellCost = 5; break;
        case '7': cellCost = 7; break;
        case 'L': cellCost = 11; break;
        case 'J': cellCost = 13; break;
        default: continue;
      }
      time += cellCost * (1 + i + 1000 * j);
    }
  }
  return time;
}

pair<uint8_t, uint8_t> getConstraints(const Matrix<char>& m,
                                      size_t i, size_t j) {
  uint8_t required = 0;
  uint8_t allowed = N | E | S | W;
  const auto check = [&](char neighbor, uint8_t dir, uint8_t opposite) {
    if (getMask(neighbor) & opposite) required |= dir;
    else if (neighbor != '.')        allowed &= ~dir;
  };
  check(i == 0 ? '#' : m(i - 1, j), N, S);
  check(j == 0 ? '#' : m(i, j - 1), W, E);
  check(i == m.getNbLines()-1 ? '#' : m(i + 1, j), S, N);
  check(j == m.getNbCols()-1  ? '#' : m(i, j + 1), E, W);
  return {required, allowed};
}

bool findMissing(Matrix<char>& m) {
  bool changed = false;
  for (size_t i = 0; i < m.getNbLines(); ++i) {
    for (size_t j = 0; j < m.getNbCols(); ++j) {
      char& c = m(i, j);
      if (c != '.') continue;
      const auto [required, allowed] = getConstraints(m, i, j);
      if (popcount(required) == 2) {
        c = getChar(required);
        changed = true;
      } else if (popcount(allowed) == 2) {
        c = getChar(allowed);
        changed = true;
      }
    }
  }
  return changed;
}

bool solve(Matrix<char>& m) {
  const int rows = m.getNbLines();
  const int cols = m.getNbCols();
  const int V = rows * cols;
  vector<uint8_t> domains(V, 0);
  vector<array<int, 4>> neighbors(V);
  vector<bool> visited(V, false);
  vector<int> tiles;

  const auto valid = [&](int i, int j) {
    return i >= 0 && i < rows && j >= 0 && j < cols && m(i, j) != '#';
  };

  // Initialize domains and cache neighbor IDs (-1 = wall).
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      if (!valid(i, j)) continue;
      const int u = i * cols + j;
      tiles.push_back(u);
      const char c = m(i, j);
      const auto [required, allowed] = getConstraints(m, i, j);
      for (int k = 0; k < 6; ++k) {
        const auto mask = masks[k];
        if (c != '.' && mask != getMask(c)) continue;
        if ((mask & required) != required) continue;
        if ((mask & allowed) != mask) continue;
        domains[u] |= 1 << k;
      }
      if (!domains[u]) return false;
      for (int d = 0; d < 4; ++d) {
        const auto [di, dj] = offsets[d];
        const int ni = i + di, nj = j + dj;
        neighbors[u][d] = valid(ni, nj) ? ni * cols + nj : -1;
      }
    }
  }
  if (tiles.empty()) return false;
  const size_t total = tiles.size();
  const int start = tiles.front();

  // Undo log: record the previous domain on every reduction.
  vector<pair<int, uint8_t>> modified;
  modified.reserve(6 * total);
  const auto restrictDomain = [&](int u, uint8_t domain) {
    if (domains[u] != domain) {
      modified.emplace_back(u, domains[u]);
      domains[u] = domain;
    }
  };
  const auto undo = [&](size_t checkpoint) {
    while (modified.size() > checkpoint) {
      const auto [u, oldDomain] = modified.back();
      modified.pop_back();
      domains[u] = oldDomain;
    }
  };

  // AC-3 propagation
  const auto ac3 = [&](vector<int>& open) -> bool {
    for (size_t head = 0; head < open.size(); ++head) {
      const int u = open[head];
      const uint8_t a = domains[u];
      if (!a) return false;
      for (int d = 0; d < 4; ++d) {
        const int v = neighbors[u][d];
        if (v == -1) continue;
        uint8_t b = domains[v];
        if (!(a & connected[d]))  b &= ~connected[d ^ 2];
        if (!(a & ~connected[d])) b &=  connected[d ^ 2];
        if (!b) return false;
        if (b != domains[v]) {
          restrictDomain(v, b);
          open.push_back(v);
        }
      }
    }
    open.clear();
    return true;
  };

  // Find components of mandatory connections, then forbid any
  // optional connection that would close a proper subcycle.
  vector<int> component(V), componentSize;
  vector<uint8_t> required(V);
  vector<int> stack;
  const auto pruneCycles = [&](vector<int>& open) -> bool {
    fill(component.begin(), component.end(), -1);
    componentSize.clear();
    for (int u : tiles) {
      required[u] = 0;
      for (int d = 0; d < 4; ++d)
        if (!(domains[u] & ~connected[d])) required[u] |= 1 << d;
    }

    for (int u : tiles) {
      if (component[u] != -1) continue;
      const int id = componentSize.size();
      int size = 0;
      bool closed = true;
      stack.clear();
      stack.push_back(u);
      component[u] = id;
      while (!stack.empty()) {
        const int v = stack.back();
        stack.pop_back();
        ++size;
        if (popcount(required[v]) != 2) closed = false;
        for (int d = 0; d < 4; ++d) {
          if (!(required[v] & (1 << d))) continue;
          const int w = neighbors[v][d];
          if (w == -1) return false;
          if (component[w] == -1) {
            component[w] = id;
            stack.push_back(w);
          }
        }
      }
      if (closed && size_t(size) != total) return false;
      componentSize.push_back(size);
    }

    for (int u : tiles) {
      if (size_t(componentSize[component[u]]) == total) continue;
      for (int d = 0; d < 4; ++d) {
        const int v = neighbors[u][d];
        if (v == -1 || component[u] != component[v]) continue;
        if (required[u] & (1 << d)) continue;
        const uint8_t domain = domains[u] & ~connected[d];
        if (!domain) return false;
        if (domain != domains[u]) {
          restrictDomain(u, domain);
          open.push_back(u);
        }
      }
    }
    return true;
  };

  // Alternate between local AC-3 and global cycle pruning to a fixed point.
  const auto propagate = [&](vector<int> open) -> bool {
    do {
      if (!ac3(open) || !pruneCycles(open)) return false;
    } while (!open.empty());
    return true;
  };

  if (!propagate(tiles)) return false;
  modified.clear();

  // DFS along the circuit, with backtracking on domain choices.
  const auto dfs = [&](this auto&& self, int u,
                       uint8_t incoming, size_t count) -> bool {
    if (u == -1) return false;
    if (visited[u]) return u == start && count == total;

    visited[u] = true;
    const uint8_t original = domains[u];
    for (int k = 0; k < 6; ++k) {
      const uint8_t choice = 1 << k;
      if (!(original & choice)) continue;

      const uint8_t mask = masks[k];
      if (incoming && !(mask & incoming)) continue;

      const int d = countr_zero(uint8_t(mask ^ incoming));
      const size_t checkpoint = modified.size();
      restrictDomain(u, choice);
      if ((original == choice || propagate({u})) && self(neighbors[u][d], 1 << (d ^ 2), count + 1))
        return true;
      undo(checkpoint);
    }
    visited[u] = false;
    return false;
  };

  if (!dfs(start, 0, 0)) return false;
  for (int u : tiles)
    m(u / cols, u % cols) = getChar(masks[countr_zero(domains[u])]);
  return true;
}

int main() {
  Matrix<char> m;
  cin >> m;

  while (findMissing(m));
  cout << "part 1: " << getTimeToPrint(m) << endl;

  solve(m);
  cout << "part 2: " << getTimeToPrint(m) << endl;
}
