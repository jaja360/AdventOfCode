#include <iostream>
#include <cstdint>
#include "disjset.hpp"

using namespace std;

constexpr uint32_t NumConnections = 1000;

struct SpaceCoord {
  friend std::istream& operator>>(std::istream& is, SpaceCoord& c) {
    char comma;
    is >> c.x >> comma >> c.y >> comma >> c.z;
    return is;
  }
  friend uint64_t dist(const SpaceCoord& a, const SpaceCoord& b) {
    const uint64_t dx = a.x - b.x;
    const uint64_t dy = a.y - b.y;
    const uint64_t dz = a.z - b.z;
    return (dx * dx) + (dy * dy) + (dz * dz);
  }

  uint64_t x, y, z;
};

int main() {
  vector<SpaceCoord> coords;
  for (SpaceCoord c; cin >> c;)
    coords.push_back(c);
  const size_t n = size(coords);

  vector<pair<int, int>> edges;
  for (size_t i = 0; i < n; ++i)
    for (size_t j = i + 1; j < n; ++j)
      edges.emplace_back(i, j);

  sort(edges.begin(), edges.end(),
       [&coords](const pair<int, int>& a, const pair<int, int>& b) {
         return dist(coords[a.first], coords[a.second]) <
                dist(coords[b.first], coords[b.second]);
       });

  // Part 1
  // DisjointSet ds(n);
  // for (size_t i = 0; i < NumConnections; ++i)
  //   ds.unionSet(edges[i].first, edges[i].second);

  // Part 2
  DisjointSet ds(n);
  pair<int, int> lastConnection;
  for (size_t i = 0; i < size(edges); ++i)
    if (ds.unionSet(edges[i].first, edges[i].second))
      lastConnection = edges[i];

  // Part 1
  // auto sizes = ds.allComponentSizes();
  // sort(sizes.begin(), sizes.end(), greater<size_t>());
  // cout << "number of circuits: " << sizes.size() << endl;
  // cout << sizes[0] * sizes[1] * sizes[2] << endl;

  // Part 2
  cout << coords[lastConnection.first].x * coords[lastConnection.second].x << endl;
  return 0;
}
