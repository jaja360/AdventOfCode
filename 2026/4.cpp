#include <bits/stdc++.h>

using namespace std;

int min_period(string_view s) {
  const int  n = s.size();
  for (int p = 1; p <= n; ++p) {
    string pattern(p, '?');
    bool valid = true;

    for (int i = 0; i < n; ++i) {
      if (s[i] == '?') continue;

      char& c = pattern[i % p];
      if (c != '?' && c != s[i]) {
        valid = false;
        break;
      }
      c = s[i];
    }

    if (valid) return p;
  }
  return n;
}

int main() {
  int total = 0;
  string cmd;
  for(string line; getline(cin, line);) {
    total += min_period(line);
    cmd += line;
  }
  cout << "part 1: " << total << endl;
  cout << "part 2: " << min_period(cmd) << endl;
}
