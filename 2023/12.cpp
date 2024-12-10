#include <cassert>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>
#include <cstdint>

using namespace std;

map<tuple<size_t, size_t>, uint64_t> memoize;

uint64_t solve(const string& record, const vector<int>& groups, size_t recPos = 0,
          size_t grpPos = 0) {

  // Base cases
  if (const auto& it = memoize.find({recPos, grpPos}); it != end(memoize))
    return it->second;
  if (grpPos >= size(groups)) {
    const uint64_t r = record.find('#', recPos) == string::npos ? 1 : 0;
    memoize[{recPos, grpPos}] = r;
    return r;
  }
  const size_t nextGroup = groups[grpPos];

  if (nextGroup > size(record) - recPos) {
    memoize[{recPos, grpPos}] = 0;
    return 0;
  }
  const char nextCaract = record[recPos];

  auto dot = [&]() -> uint64_t {
    return solve(record, groups, recPos + 1, grpPos);
  };

  auto pound = [&]() -> uint64_t {
    for(size_t i = 0; i < nextGroup; ++i)
      if(record[recPos + i] == '.') return 0;

    // '#' and '?' match for current group. Now, check character after group:
    if(recPos + nextGroup >= size(record))
      return grpPos + 1 == size(groups) ? 1 : 0;
    const char caractAfterGroup = record[recPos + nextGroup];
    if(caractAfterGroup == '#')
      return 0; // Group is supposed to be already complete
    return solve(record, groups, recPos + nextGroup + 1, grpPos + 1);
  };

  uint64_t r;
  if (nextCaract == '#') r = pound();
  else if (nextCaract == '.') r = dot();
  else if (nextCaract == '?') r = pound() + dot();
  else assert(false);

  /* cout << "solve(" << recPos << ", " << grpPos << ") = " << r << endl; */
  memoize[{recPos, grpPos}] = r;
  return r;
}

int main() {
  string line;
  uint64_t sum = 0;
  int id = 0;
  while (getline(cin, line)) {
    string record, hint;
    stringstream ss(line);
    getline(ss, record, ' ');
    vector<int> groups;
    while (getline(ss, hint, ',')) groups.push_back(stoi(hint));

    string nRecord;
    vector<int> nGroups;
    nRecord.reserve((size(record) + 1) * 5);
    nGroups.reserve(size(groups) * 5);
    for(size_t i = 0; i < 5; ++i) {
      nRecord.insert(end(nRecord), begin(record), end(record));
      nRecord.push_back('?');
      nGroups.insert(end(nGroups), begin(groups), end(groups));
    }
    nRecord.pop_back();

    const uint64_t r = solve(nRecord, nGroups);
    cout << "SOLVED " << ++id << ": " << r << endl;
    sum += r;
    memoize.clear();
  }

  cout << sum << endl;
}
