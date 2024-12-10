#include <cassert>
#include <iostream>
#include <numeric>
#include <sstream>
#include <algorithm>

using namespace std;

int main() {
  int ng, nw, nn;
  cin >> ng >> nw >> nn;

  int games[ng];
  fill(games, games + ng, 0);

  int win[nw];
  int sum = 0;

  string line;
  while(getline(cin >> ws, line)) {
    stringstream ss(line);
    string word;
    int gid;
    char c;
    ss >> word >> gid >> c;
    assert(word == "Card" && c == ':');

    games[gid-1]++;

    int k;
    for(int i = 0; i < nw; ++i) {
      ss >> k;
      win[i] = k;
    }

    ss >> c;
    assert(c == '|');

    int n = 0;
    for(int i = 0; i < nn; ++i) {
      ss >> k;
      if(find(win, win + nw, k) != win + nw)
        ++n;
    }

    sum += n == 0 ? 0 : (1 << (n-1));

    for(int i = 0; i < n; ++i)
      games[gid + i] += games[gid-1];
  }

  cout << "Part 1: " << sum << "\n";
  cout << "Part 2: " << accumulate(games, games + ng, 0) << endl;
}
