#include <cassert>
#include <iostream>
#include <sstream>
#include <tuple>
#include <vector>

using namespace std;

using Coords = tuple<long, long, long>;

int countPathIntersections(const vector<Coords>& pos, const vector<Coords>& vel,
                           long minCoords, long maxCoords) {
  int count = 0;
  for (size_t i = 0; i < size(pos); ++i) {
    const auto& [px1, py1, _1] = pos[i];
    const auto& [vx1, vy1, _2] = vel[i];
    const long a1 = vy1 / vx1;
    const long b1 = py1 - (a1 * px1);
    for (size_t j = i + 1; j < size(pos); ++j) {
      const auto& [px2, py2, _3] = pos[j];
      const auto& [vx2, vy2, _4] = vel[j];
      const long a2 = vy2 / vx2;
      const long b2 = py2 - (a2 * px2);
      if (a1 == a2) continue;  // parallel

      const long x = (b2 - b1) / (a1 - a2);
      const long y = (a1 * x) + b1;
      const long t1 = (x - px1) / vx1;
      const long t2 = (x - px2) / vx2;
      if (t1 < 0 || t2 < 0) continue;  // intersection is in the past

      if (x < minCoords || x > maxCoords || y < minCoords || y > maxCoords)
        continue;

      ++count;
    }
  }
  return count;
}

int main() {
  vector<Coords> pos;
  vector<Coords> vel;
  string line;
  while (getline(cin, line)) {
    stringstream ss(line);
    long px, py, pz, ax, ay, az;
    char c;
    ss >> px >> c >> py >> c >> pz >> c;
    assert(c == '@');
    ss >> ax >> c >> ay >> c >> az;
    pos.push_back({px, py, pz});
    vel.push_back({ax, ay, az});
  }

  const long num =
      countPathIntersections(pos, vel, 200000000000000, 400000000000000);
  cout << num << endl;
}
