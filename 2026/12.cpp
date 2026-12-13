#include <bits/stdc++.h>
#include <cassert>
#include "matrix.h"

using namespace std;
using Pos = pair<uint64_t, uint64_t>;

constexpr uint64_t INF = numeric_limits<uint64_t>::max();
constexpr uint64_t NUM_EXPANSIONS = 8;
constexpr char INIT_ROOM = 'T';

constexpr array<pair<int, int>, 4> offsets{{
  {-1, 0}, {0, 1}, {1, 0}, {0, -1}
}};

struct Connection {
  Pos from, to;
  uint64_t cost;
};

Matrix<uint64_t> bfs(const Matrix<char>& grid, Pos start) {
  const uint64_t n = grid.getNbLines();

  Matrix<uint64_t> costs(n, n);
  costs.setElemAllCells(INF);

  queue<Pos> q;
  q.push(start);
  costs(start.first, start.second) = 0;

  while (!q.empty()) {
    const auto [i, j] = q.front();
    q.pop();

    for (const auto& [di, dj] : offsets) {
      const auto [ni, nj] = Pos{i + di, j + dj};
      if (ni < n && nj < n && grid(ni, nj) == '.' && costs(ni, nj) == INF) {
        costs(ni, nj) = costs(i, j) + 1;
        q.emplace(ni, nj);
      }
    }
  }

  return costs;
}

struct Room {
  void computeConnections();

  Matrix<char> recursive;
  Matrix<char> mundane;
  vector<Connection> connections;
};

void Room::computeConnections() {
  connections.clear();

  vector<Pos> doors;
  const uint64_t n = mundane.getNbLines();

  for (uint64_t i = 0; i < n; ++i) {
    if (mundane(0, i) == '.')     doors.emplace_back(0, i);
    if (mundane(n - 1, i) == '.') doors.emplace_back(n - 1, i);
    if (mundane(i, 0) == '.')     doors.emplace_back(i, 0);
    if (mundane(i, n - 1) == '.') doors.emplace_back(i, n - 1);
  }

  ranges::sort(doors);
  doors.erase(unique(doors.begin(), doors.end()), doors.end());

  for (size_t i = 0; i + 1 < doors.size(); ++i) {
    const auto costs = bfs(mundane, doors[i]);
    for (size_t j = i + 1; j < doors.size(); ++j) {
      const auto [r, c] = doors[j];
      if (costs(r, c) != INF)
        connections.push_back({doors[i], doors[j], costs(r, c)});
    }
  }
}

struct Edge {
  Pos to;
  uint64_t cost;
};

using Graph = map<Pos, vector<Edge>>;

void addEdge(Graph& graph, Pos from, Pos to, uint64_t cost) {
  graph[from].push_back({to, cost});
  graph[to].push_back({from, cost});
}

Graph buildGraph(const Matrix<char>& recursive,
                 const unordered_map<char, Room>& rooms,
                 uint64_t subroom_size) {
  Graph graph;
  const uint64_t template_size = recursive.getNbLines();

  // Add connections within each subroom.
  for (uint64_t i = 0; i < template_size; ++i) {
    for (uint64_t j = 0; j < template_size; ++j) {
      const auto& room = rooms.at(recursive(i, j));
      const auto translate = [&](Pos p) -> Pos {
        return {i * subroom_size + p.first, j * subroom_size + p.second};
      };
      for (const auto& [from, to, cost] : room.connections)
        addEdge(graph, translate(from), translate(to), cost);
    }
  }

  // Connect adjacent subrooms.
  for (const auto& [p, edges] : graph) {
    const auto [i, j] = p;

    if (i % subroom_size == subroom_size - 1) {
      const Pos neighbor{i + 1, j};
      if (graph.contains(neighbor))
        addEdge(graph, p, neighbor, 1);
    }

    if (j % subroom_size == subroom_size - 1) {
      const Pos neighbor{i, j + 1};
      if (graph.contains(neighbor))
        addEdge(graph, p, neighbor, 1);
    }
  }

  return graph;
}

map<Pos, uint64_t> dijkstra(const Graph& graph, Pos start) {
  using Node = pair<uint64_t, Pos>;

  priority_queue<Node, vector<Node>, greater<Node>> q;
  map<Pos, uint64_t> costs;

  costs[start] = 0;
  q.emplace(0, start);

  while (!q.empty()) {
    const auto [cost, pos] = q.top();
    q.pop();

    if (cost != costs.at(pos)) continue;

    for (const auto& [to, weight] : graph.at(pos)) {
      const uint64_t new_cost = cost + weight;
      const auto [it, inserted] = costs.try_emplace(to, new_cost);

      if (!inserted) {
        if (it->second <= new_cost) continue;
        it->second = new_cost;
      }

      q.emplace(new_cost, to);
    }
  }

  return costs;
}

vector<Connection> computeConnections(const Graph& graph, uint64_t size) {
  vector<Pos> doors;
  for (const auto& [p, edges] : graph) {
    const auto [i, j] = p;
    if (i == 0 || j == 0 || i == size - 1 || j == size - 1)
      doors.push_back(p);
  }

  // Compute shortest paths between exterior doors.
  vector<Connection> connections;
  for (size_t i = 0; i + 1 < doors.size(); ++i) {
    const auto costs = dijkstra(graph, doors[i]);
    for (size_t j = i + 1; j < doors.size(); ++j) {
      const auto it = costs.find(doors[j]);
      if (it != costs.end())
        connections.push_back({doors[i], doors[j], it->second});
    }
  }

  return connections;
}

uint64_t solve(unordered_map<char, Room>& rooms) {
  uint64_t size = rooms.at(INIT_ROOM).mundane.getNbLines();

  for (uint64_t level = 0; level <= NUM_EXPANSIONS; ++level) {
    unordered_map<char, vector<Connection>> next;
    for (const auto& [name, room] : rooms) {
      const auto graph = buildGraph(room.recursive, rooms, size);
      next[name] = computeConnections(graph, size * room.recursive.getNbLines());
    }

    for (auto& [name, room] : rooms)
      room.connections = std::move(next.at(name));

    size *= rooms.at(INIT_ROOM).recursive.getNbLines();
  }

  // Find the shortest path from left to right.
  uint64_t best = numeric_limits<uint64_t>::max();

  for (const auto& [from, to, cost] : rooms.at(INIT_ROOM).connections) {
    const uint64_t a = from.second;
    const uint64_t b = to.second;
    if (min(a, b) == 0 && max(a, b) == size - 1)
      best = min(best, cost);
  }

  return best;
}

int main() {
  unordered_map<char, Room> rooms;

  for (string line; cin >> line >> ws;) {
    assert(line == "Room");

    char c, room;
    cin >> c;
    assert(c == '"');

    cin >> room >> c;
    assert(c == '"');

    cin >> c >> ws;
    assert(c == ':');

    Room r;
    cin >> r.recursive >> ws >> r.mundane >> ws;

    r.computeConnections();
    rooms.insert_or_assign(room, std::move(r));
  }

  cout << "part 1: " << solve(rooms) << endl;
}
