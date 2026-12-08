#include <bits/stdc++.h>
#include <cassert>

using namespace std;
using Point = pair<int, int>;

vector<int> bfs(const vector<inplace_vector<int, 4>>& edges, span<const int> sources) {
  vector<int> dist(edges.size(), -1);
  queue<int> open;
  for (int v : sources) {
    dist[v] = 0;
    open.push(v);
  }

  while (!open.empty()) {
    const int from = open.front();
    open.pop();
    for (int to : edges[from]) {
      if (dist[to] == -1) {
        dist[to] = dist[from] + 1;
        open.push(to);
      }
    }
  }

  return dist;
}

Point transform(Point p, bool swap_xy, bool flip_x, bool flip_y) {
  auto [x, y] = p;
  if (swap_xy) swap(x, y);
  if (flip_x) x = -x;
  if (flip_y) y = -y;
  return {x, y};
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<inplace_vector<int, 4>> edges;
  for(string line; getline(cin, line);) {
    if (line == "---")
      break;
    int from;
    char dash;
    istringstream iss(line);
    iss >> from >> dash;
    assert(dash == '-');
    for(int to; iss >> to;) {
      if(max(from, to) >= (int)edges.size())
        edges.resize(max(from, to) + 1);

      edges[from].push_back(to);
      edges[to].push_back(from);
      iss.ignore();
    }
  }

  const int PointToFind = []{
    string line;
    getline(cin, line);
    return stoi(line);
  }();

  map<int, Point> expected;
  for(string line; getline(cin, line);) {
    int id, x, y;
    char dash, comma;
    istringstream iss(line);
    iss >> id >> dash >> x >> comma >> y;
    assert(dash == '-');
    assert(comma == ',');
    expected[id] = {x, y};
  }

  vector<int> sources;
  for(const auto& [from, tos] : views::enumerate(edges) | views::drop(1))
    if(tos.size() <= 3)
      sources.push_back(from);
  const auto dist = bfs(edges, sources);
  cout << "part 1: " << max_element(dist.begin(), dist.end()) - dist.begin() << endl;

  vector<int> corners;
  for(const auto& [from, tos] : views::enumerate(edges) | views::drop(1))
    if(tos.size() == 2)
      corners.push_back(from);
  const int A = corners[0];
  const auto d_A = bfs(edges, array{A});
  const int B = d_A[corners[1]] < d_A[corners[2]] ? corners[1] : corners[2];
  const auto d_B = bfs(edges, array{B});
  const auto L = d_A[B];

  auto coords = [&](int id) -> Point {
    const int da = d_A.at(id);
    const int db = d_B.at(id);
    return {(da - db + L) / 2, (da + db - L) / 2};
  };

  const auto& [ref_id, ref_point] = *expected.begin();
  const auto ref_local = coords(ref_id);
  const auto target = coords(PointToFind);

  for (bool swap_xy : {false, true}) {
    for (bool flip_x : {false, true}) {
      for (bool flip_y : {false, true}) {
        const auto [x0, y0] = transform(ref_local, swap_xy, flip_x, flip_y);
        const auto [tx, ty] = array{ref_point.first  - x0, ref_point.second - y0};

        auto translate = [&](Point p) -> Point {
          auto [x, y] = transform(p, swap_xy, flip_x, flip_y);
          return {x + tx, y + ty};
        };

        if (ranges::all_of(expected, [&](const auto& entry) {
          const auto& [id, point] = entry;
          return translate(coords(id)) == point;
        })) {
          const auto [x, y] = translate(target);
          cout << "part 2: " << x << ',' << y << '\n';
          return 0;
        }
      }
    }
  }
}
