#include <iostream>
#include <vector>

using namespace std;

uint64_t maxJoltIter(string_view subline, size_t k) {
  const size_t n = subline.length();
  if (k == 0 || n == 0) return 0;

  return std::max(
    maxJoltIter(subline.substr(0, n - 1), k - 1) * 10 + (subline[n-1] - '0'),
    maxJoltIter(subline.substr(0, n - 1), k)
  );
}

uint64_t findMaxJolt(const string& line) {
  // Part 1
  // return maxJoltIter(line, 2);

  // Part 2
  std::vector<uint64_t> T(12 + 1, 0);
  for(size_t i = 0; i < line.length(); ++i) {
    const uint64_t digit = line[i] - '0';
    for(size_t k = 12; k >= 1; --k)
      T[k] = max(T[k], T[k - 1] * 10 + digit);
  }
  return T[12];
}

int main() {
  string line;
  uint64_t count = 0;
  while (getline(cin, line))
    count += findMaxJolt(line);
  cout << count << endl;
}
