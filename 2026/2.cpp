#include <bits/stdc++.h>
using namespace std;

constexpr string_view colors = "roygbv";
constexpr int N = 'y' - 'b' + 1; // 24

constexpr auto d = [] {
  array<array<int, N>, N> table{};
  for (int i = 0; i < 6; ++i)
    for (int j = 0; j < 6; ++j)
      table[colors[i] - 'b'][colors[j] - 'b'] = (j - i + 5) % 6 + 1;
  return table;
}();

constexpr auto previous = [] {
  array<char, N> table{};
  for (int i = 0; i < 6; ++i)
    table[colors[i] - 'b'] = colors[(i + 5) % 6];
  return table;
}();

int main() {
  // part 1
  // int total = 0;
  // char pos = 'r';
  // for (char c; cin >> c;) {
  //   total += d[pos - 'b'][c - 'b'];
  //   pos = c;
  // }
  // cout << "part 1: " << total << endl;

  // part 2
  array<int, N> counts{};
  for (char c; cin >> c;)
    ++counts[c - 'b'];

  int total = 0;
  char pos = 'r';
  for (char c : "rvbgyo"sv) {
    int count = counts[c - 'b'];
    if (count == 0)
      continue;

    total += d[pos - 'b'][c - 'b'];
    total += 6 * (count - 1);
    pos = c;
  }
  cout << "part 2: " << total << endl;
}
