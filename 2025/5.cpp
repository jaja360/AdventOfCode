#include <algorithm>
#include <charconv>
#include <iostream>
#include <vector>

using namespace std;

vector<pair<uint64_t, uint64_t>> mergeRanges(
    vector<pair<uint64_t, uint64_t>> ranges) {
  sort(ranges.begin(), ranges.end());

  vector<pair<uint64_t, uint64_t>> merged;
  merged.reserve(ranges.size());
  merged.push_back(ranges[0]);

  for (size_t i = 1; i < ranges.size(); ++i) {
    const auto& curr = ranges[i];
    auto& last = merged.back();
    if (curr.first > last.second)
      merged.push_back(curr);
    else
      last.second = max(last.second, curr.second);
  }

  return merged;
}

bool isFresh(uint64_t val, const vector<pair<uint64_t, uint64_t>>& ranges) {
  auto it = lower_bound(
      ranges.begin(), ranges.end(), pair<uint64_t, uint64_t>{val, 0},
      [](const auto& r, const auto& v) { return r.first < v.first; });

  if (it != ranges.end() && it->first <= val && val <= it->second) return true;

  if (it != ranges.begin()) {
    const auto& prev = *(it - 1);
    if (prev.first <= val && val <= prev.second) return true;
  }

  return false;
}

int main() {
  vector<pair<uint64_t, uint64_t>> ranges;
  for (string line; getline(cin, line);) {
    if (line.empty()) break;
    size_t sep = line.find('-');

    uint64_t a{}, b{};
    from_chars(line.data(), line.data() + sep, a);
    from_chars(line.data() + sep + 1, line.data() + line.size(), b);
    ranges.emplace_back(a, b);
  }
  ranges = mergeRanges(std::move(ranges));
  uint64_t nFresh = 0;

  // Part 1
  // for (string line; getline(cin, line);) {
  //   if (line.empty()) continue;
  //   uint64_t val{};
  //   from_chars(line.data(), line.data() + line.size(), val);
  //   if (isFresh(val, ranges)) ++nFresh;
  // }

  // Part 2
  for (const auto [a, b] : ranges) nFresh += (b - a + 1);

  cout << nFresh << endl;
}
