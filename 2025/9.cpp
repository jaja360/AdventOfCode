#include <cstdint>
#include <iostream>
#include <queue>
#include <algorithm>
#include <vector>

#include "matrix.h"

using namespace std;
using i64 = int64_t;
using P = pair<i64, i64>;

void part1() {
  vector<P> points;
  uint64_t x, y;
  char c;
  while (cin >> x >> c >> y >> ws) points.emplace_back(x, y);

  uint64_t best = 0;
  for (size_t i = 0; i < size(points); ++i) {
    for (size_t j = i + 1; j < size(points); ++j) {
      const auto& [x1, y1] = points[i];
      const auto& [x2, y2] = points[j];
      const uint64_t dx = max(x1, x2) - min(x1, x2) + 1;
      const uint64_t dy = max(y1, y2) - min(y1, y2) + 1;
      best = max(best, dx * dy);
    }
  }
  cout << best << endl;
}

void part2() {
  vector<pair<i64,i64>> R;
  i64 x, y;
  char c;
  while (cin >> x >> c >> y) R.emplace_back(x, y);
  const i64 n = (i64)R.size();

  vector<i64> xs, ys;
  xs.reserve(n * 2);
  ys.reserve(n * 2);
  for (const auto& [px, py] : R) {
    xs.push_back(px);
    xs.push_back(px + 1);
    ys.push_back(py);
    ys.push_back(py + 1);
  }

  sort(xs.begin(), xs.end());
  xs.erase(unique(xs.begin(), xs.end()), xs.end());
  sort(ys.begin(), ys.end());
  ys.erase(unique(ys.begin(), ys.end()), ys.end());

  auto ix = [&](i64 X) {
    return (i64)(lower_bound(xs.begin(), xs.end(), X) - xs.begin());
  };
  auto iy = [&](i64 Y) {
    return (i64)(lower_bound(ys.begin(), ys.end(), Y) - ys.begin());
  };

  const i64 NX = xs.size(), NY = ys.size();
  const i64 GX = NX - 1, GY = NY - 1;

  Matrix<bool> occ(GX, GY);
  for (i64 I = 1; I <= GX; ++I)
    for (i64 J = 1; J <= GY; ++J)
      occ(I, J) = false;

  for (i64 k = 0; k < n; ++k) {
    const auto [x1, y1] = R[k];
    const auto [x2, y2] = R[(k + 1) % n];

    if (x1 == x2) {
      const i64 y0 = min(y1, y2);
      const i64 y1c = max(y1, y2) + 1;
      const i64 iy0 = iy(y0), iy1 = iy(y1c);
      const i64 ix0 = ix(x1), ix1 = ix(x1 + 1);

      for (i64 I = ix0; I < ix1; ++I)
        for (i64 J = iy0; J < iy1; ++J)
          occ(I + 1, J + 1) = true;

    } else {
      const i64 x0 = min(x1, x2);
      const i64 x1c = max(x1, x2) + 1;  // <- ici c'était ton max(x1, x2), je l'ai remis
      const i64 ix0 = ix(x0), ix1 = ix(x1c);
      const i64 iy0 = iy(y1), iy1 = iy(y1 + 1);

      for (i64 I = ix0; I < ix1; ++I)
        for (i64 J = iy0; J < iy1; ++J)
          occ(I + 1, J + 1) = true;
    }
  }

  Matrix<bool> out(GX, GY);
  for (i64 I = 1; I <= GX; ++I)
    for (i64 J = 1; J <= GY; ++J)
      out(I, J) = false;

  queue<pair<i64,i64>> q;

  auto push = [&](i64 I, i64 J) {
    if (I < 0 || I >= GX || J < 0 || J >= GY) return;
    if (occ(I + 1, J + 1)) return;
    if (out(I + 1, J + 1)) return;
    out(I + 1, J + 1) = true;
    q.emplace(I, J);
  };

  for (i64 i = 0; i < GX; ++i) {
    push(i, 0);
    push(i, GY - 1);
  }
  for (i64 j = 0; j < GY; ++j) {
    push(0, j);
    push(GX - 1, j);
  }

  const i64 dx[4] = {1, -1, 0, 0};
  const i64 dy[4] = {0, 0, 1, -1};
  while (!q.empty()) {
    const auto [I, J] = q.front();
    q.pop();
    for (int d = 0; d < 4; ++d)
      push(I + dx[d], J + dy[d]);
  }

  Matrix<bool> good(GX, GY);
  for (i64 I = 1; I <= GX; ++I)
    for (i64 J = 1; J <= GY; ++J)
      good(I, J) = (occ(I, J) || !out(I, J));

  Matrix<int> pref(GX + 1, GY + 1);
  for (i64 I = 1; I <= GX + 1; ++I)
    for (i64 J = 1; J <= GY + 1; ++J)
      pref(I, J) = 0;

  for (i64 I = 0; I < GX; ++I) {
    int row = 0;
    for (i64 J = 0; J < GY; ++J) {
      row += (good(I + 1, J + 1) ? 0 : 1);
      pref(I + 2, J + 2) = pref(I + 1, J + 2) + row;
    }
  }

  auto bad_count = [&](i64 X0, i64 Y0, i64 X1, i64 Y1) {
    return pref(X1 + 1, Y1 + 1)
      - pref(X0 + 1, Y1 + 1)
      - pref(X1 + 1, Y0 + 1)
      + pref(X0 + 1, Y0 + 1);
  };

  i64 best = 0;
  for (i64 a = 0; a < n; ++a) {
    for (i64 b = a + 1; b < n; ++b) {
      const auto [x1, y1] = R[a];
      const auto [x2, y2] = R[b];

      const i64 minx = min(x1, x2), maxx = max(x1, x2);
      const i64 miny = min(y1, y2), maxy = max(y1, y2);

      const long long area = (maxx - minx + 1) * (maxy - miny + 1);
      if (area <= best) continue;

      const i64 X0 = ix(minx);
      const i64 X1 = ix(maxx + 1);
      const i64 Y0 = iy(miny);
      const i64 Y1 = iy(maxy + 1);

      if (bad_count(X0, Y0, X1, Y1) == 0)
        best = area;
    }
  }

  cout << best << endl;
}

int main() {
  // part1();
  part2();
}
