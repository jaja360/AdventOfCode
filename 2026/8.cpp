#include <bits/stdc++.h>

using namespace std;

int main() {
  string line;
  getline(cin, line);
  const string seed = line.substr(line.find(':') + 2);
  getline(cin, line);
  const uint64_t start = stoull(line.substr(line.find(':') + 2));
  getline(cin, line);
  const uint64_t n = stoull(line.substr(line.find(':') + 2));

  const uint64_t S = seed.size();

  const auto char_at = [&](uint64_t p) -> char {
    while (p >= S) {
      const uint64_t k = ceil((sqrt(1 + 8.0 * (p - S + 1)) - 1) / 2);
      const uint64_t len = S + k * (k - 1) / 2;
      p = 2 * k - 2 - (p - len);
    }
    return seed[p];
  };

  const auto password = [&](uint64_t start) -> string {
    string result;
    result.reserve(n);
    for (uint64_t i = 0; i < n; ++i)
      result += char_at(start - 1 + i);
    return result;
  };

  cout << "part 1: " << password(start) << '\n';
  cout << "part 2: " << password(start + 100000000000000ULL) << '\n';
}
