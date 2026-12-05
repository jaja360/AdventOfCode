#include <iostream>
#include <algorithm>
#include <array>

using namespace std;

int main() {
  array<pair<int, int>, 1000> m;
  for (int i = 0; i < 1000; i++)
    m[i] = {i, 0};

  for (int id; cin >> id;)
    m[id].second++;

  sort(m.begin(), m.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
    return a.second > b.second;
  });
  cout << "part 1: " << m[0].first * m[1].first * m[2].first << endl;

  auto end = partition_point(m.begin(), m.end(), [](const auto& p) { return p.second > 0; });
  cout << "part 2: " << end[-1].first * end[-2].first * end[-3].first << endl;
}
