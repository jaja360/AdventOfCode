#include <bits/stdc++.h>

using namespace std;
constexpr size_t NumBlinks = 75;

// Part 1: brute force with a linked list (O(1) insertions)
void part1() {
  list<long> l;
  for(long k; cin >> k; l.push_back(k));
  cout << "Initial number of stones: " << l.size() << '\n';

  for(size_t i = 0; i < NumBlinks; ++i) {
    for(auto it = l.begin(); it != l.end(); ++it) {
      if(*it == 0)
        *it = 1;
      else if(const long ndigits = long(log10(*it)) + 1; ndigits % 2 == 0) {
        const long half = ndigits / 2;
        const long left = *it / pow(10, half);
        const long right = *it % long(pow(10, half));
        l.emplace(it, left);
        *it = right;
      } else
        *it *= 2024;
    }

    cout << "Blink " << i + 1 << " : "
         << "\tNumber of stones: " << l.size() << endl;
  }
}

// Part 2: memoization with a hash table (O(1) insertions)
void part2() {
  unordered_map<long, long> m;
  for(long k; cin >> k; m[k]++);
  cout << "Initial number of stones: "
       << accumulate(m.begin(), m.end(), 0, [](long acc, const auto& p) { return acc + p.second; }) << '\n';

  for(size_t i = 0; i < NumBlinks; ++i) {
    unordered_map<long, long> m2;
    for(auto& [k, count] : m) {
      if(k == 0)
        m2[1] += count;
      else if(const long ndigits = long(log10(k)) + 1; ndigits % 2 == 0) {
        const long half = ndigits / 2;
        const long left = k / pow(10, half);
        const long right = k % long(pow(10, half));
        m2[left] += count;
        m2[right] += count;
      } else
        m2[k * 2024] += count;
    }

    m = std::move(m2);
    cout << "Blink " << i + 1 << " : "
         << "\tNumber of stones: "
         << accumulate(m.begin(), m.end(), 0ul, [](size_t acc, const auto& p) { return acc + p.second; }) << endl;
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << sizeof(long) << endl;
  // part1();
  part2();
  return EXIT_SUCCESS;
}
