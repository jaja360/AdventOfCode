#include <bits/stdc++.h>

using namespace std;

constexpr long nil = -1;

void printExpandedDisk(const vector<long>& v) {
  for(const long x : v)
    cout << char(x == nil ? '.' : '0' + x);
  cout << endl;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<long> v;
  // Read input
  {
    long count = 0;
    bool empty = false;
    for(char c; cin >> c; empty = !empty) {
      const long x = c - '0';
      for(long i = 0; i < x; ++i)
        v.push_back(empty ? nil : count);
      if(!empty) ++count;
    }
  }
  // printExpandedDisk(v);

  // Part 1
  // for(int i = 0, j = v.size() - 1; i < j; i++, j--) {
  //   while(i < j && v[i] != nil) ++i;
  //   while(j > i && v[j] == nil) --j;
  //   swap(v[i], v[j]);
  // }

  // Part 2
  // Find list of empty blocks and of files
  vector<pair<size_t, long>> emptyBlocks, files;
  for(size_t i = 0; i < size(v);) {
    if(long k = 0; v[i] == nil) {
      for(; i < size(v) && v[i] == nil; ++i, ++k);
      emptyBlocks.emplace_back(i - k, k);
    } else {
      for(; i < size(v) && (k == 0 || v[i] == v[i-1]); ++i, ++k);
      files.emplace_back(i - k, k);
    }
  }

  // Move files to empty blocks
  for(long j = size(files) - 1; j >= 0; --j) {
    const auto& [foffset, fsize] = files[j];

    // Find suitable empty block
    for(size_t i = 0; i < size(emptyBlocks); ++i) {
      auto& [eoffset, esize] = emptyBlocks[i];
      if(foffset < eoffset) continue;
      if(esize >= fsize) {
        // Move file to empty block
        for(long k = 0; k < fsize; ++k) {
          v[eoffset + k] = v[foffset + k];
          v[foffset + k] = nil;
        }

        // Update empty block
        esize -= fsize;
        eoffset += fsize;
        break;
      }
    }
  }

  // printExpandedDisk(v);
  long checksum = 0;
  for(size_t i = 0; i < size(v); ++i) {
    if(v[i] != nil)
      checksum += i * v[i];
    // cout << "checksum: " << checksum << " i: " << i << " v[i]: " << v[i] << endl;
  }
  cout << "\n" << checksum << endl;

  return EXIT_SUCCESS;
}
