#include <bits/stdc++.h>

using namespace std;

enum Direction {
  Null,
  Inc,
  Dec,
};

bool lineIsValid(const vector<int>& levels) {
  Direction dir = Null;
  for(size_t i = 0; i < levels.size() - 1; i++) {
    const int a = levels[i];
    const int b = levels[i + 1];
    const int diff = abs(a - b);
    if(diff < 1 | diff > 3) return false;
    switch(dir) {
      case Null: dir = a < b ? Inc : Dec; break;
      case Inc: if(a > b) return false; break;
      case Dec: if(a < b) return false; break;
    }
  }
  return true;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;
  int count = 0;
  while(getline(cin, line)) {
    stringstream ss(line);
    vector<int> levels;
    for(int a; ss >> a;) levels.push_back(a);

    // Part 1
    if(lineIsValid(levels)) {
      ++count;
      continue; // Added for part 2
    }

    // Part 2, extremely lazy and inefficient, but good enough for the input size
    for(size_t i = 0; i < levels.size(); i++) {
      vector<int> levels_minus1 = levels;
      levels_minus1.erase(levels_minus1.begin() + i);
      if(lineIsValid(levels_minus1)) {
        ++count;
        break;
      }
    }
  }

  cout << count << endl;
  return EXIT_SUCCESS;
}
