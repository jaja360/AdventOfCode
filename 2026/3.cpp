#include <bits/stdc++.h>

using namespace std;
constexpr int N = 141;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  std::array<std::bitset<N>, N> grid;
  for(int i = 0; i < N; ++i) {
    string line;
    getline(cin, line);

    std::bitset<N> row;
    for(int j = 0; j < N; ++j)
      row[j] = line[j] == '#';
    grid[i] = row;
  }

  int total = 0;
  for (int i = 0; i < N - 1; ++i) {
    for (int d = 1; d <= N - i - 1; ++d) {
      auto common = grid[i] & grid[i + d];
      auto squares = common & (common >> d);
      total += squares.count();
    }
  }
  cout << "part 1: " << total << endl;

  total = 0;
  for (int a = 1; a < N; ++a) {
    for (int b = 0; a + b < N; ++b) {
      for (int y = 0; y + a + b < N; ++y) {
        auto squares = (grid[y]         >> b)
                     & (grid[y + b]     >> (a + b))
                     & (grid[y + a + b] >> a)
                     &  grid[y + a];
        total += squares.count();
      }
    }
  }
  cout << "part 2: " << total << endl;
}
