#include <iostream>
#include <vector>
#include <charconv>
#include <numeric>
#include <functional>
#include <cassert>

using namespace std;

vector<vector<uint64_t>> horizontalSolve(const vector<string>& rows) {
  vector<vector<uint64_t>> cols;
  for (const string& line : rows) {
    string_view sv(line);
    for (size_t i = 0;; ++i) {
      while (!sv.empty() && sv.front() == ' ') sv.remove_prefix(1);
      if (sv.empty() || !isdigit(sv.front())) break;

      uint64_t num{};
      auto [ptr, ec] = from_chars(sv.data(), sv.data() + sv.size(), num);
      if (ec != errc()) break;
      sv.remove_prefix(ptr - sv.data());

      if (i >= cols.size()) cols.push_back({num});
      else cols[i].push_back(num);
    }
  }
  return cols;
}

vector<vector<uint64_t>> verticalSolve(vector<string>& rows, const string& opRow) {
  const size_t nRows = rows.size();
  size_t width = opRow.size();
  for (const auto& r : rows)
    width = max(width, r.size());

  for (auto& r : rows)
    if (r.size() < width)
      r.append(width - r.size(), ' ');

  auto is_blank_col = [&](size_t c) {
    if (opRow[c] != ' ') return false;
    for (size_t r = 0; r < nRows; ++r)
      if (rows[r][c] != ' ')
        return false;
    return true;
  };

  vector<vector<uint64_t>> result;
  for (size_t c = 0; c < width;) {
    while (c < width && is_blank_col(c)) ++c;
    if (c >= width) break;

    const size_t start = c;
    while (c < width && !is_blank_col(c)) ++c;
    const size_t end = c;

    vector<uint64_t> nums;
    for (size_t col = end; col-- > start;) {
      uint64_t val = 0;
      bool has_digit = false;
      for (size_t r = 0; r < nRows; ++r) {
        const char ch = rows[r][col];
        if (isdigit(ch)) {
          val = val * 10 + (ch - '0');
          has_digit = true;
        }
      }
      if (has_digit) nums.push_back(val);
    }
    result.push_back(std::move(nums));
  }
  return result;
}

int main() {
  vector<string> rows;
  string line;
  while (getline(cin, line)) {
    if (line.empty()) continue;
    if (line[0] == '+' || line[0] == '*') break;
    rows.push_back(line);
  }
  const string opRow = line;

  const auto problemColumns
    // = horizontalSolve(rows); // Part 1
    = verticalSolve(rows, opRow); // Part 2

  uint64_t total = 0;
  size_t j = 0;
  for (const char op : opRow) {
    if (op == ' ') continue;
    if (op == '+')
      total += reduce(problemColumns[j].begin(),
                      problemColumns[j].end(), 0ULL, plus<>());
    if (op == '*')
      total += reduce(problemColumns[j].begin(),
                      problemColumns[j].end(), 1ULL, multiplies<>());
    ++j;
  }

  cout << total << endl;
}
