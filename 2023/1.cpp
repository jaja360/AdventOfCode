#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

pair<uint8_t, uint8_t> parseDigits(string_view s) {
  vector<uint8_t> v;
  while(!empty(s)) {
    const char c = s.front();
    switch(c) {
      case '0' ... '9':
        v.push_back(c - '0');
      case 'o': // one
        if(s.starts_with("one")) v.push_back(1);
      case 't': // two, three
        if(s.starts_with("two")) v.push_back(2);
        if(s.starts_with("three")) v.push_back(3);
      case 'f': // four, five
        if(s.starts_with("four")) v.push_back(4);
        if(s.starts_with("five")) v.push_back(5);
      case 's': // six, seven
        if(s.starts_with("six")) v.push_back(6);
        if(s.starts_with("seven")) v.push_back(7);
      case 'e': // eight
        if(s.starts_with("eight")) v.push_back(8);
      case 'n': // nine
        if(s.starts_with("nine")) v.push_back(9);
      case 'z': // zero
        if(s.starts_with("zero")) v.push_back(0);
      default: s.remove_prefix(1);
    }
  }
  return {v.front(), v.back()};
}

int main() {
  string s;
  int sum = 0;

  // V1: only numeric digits
  /* auto pred = ::isdigit; */
  /* while (cin >> s >> ws) { */
  /*   const uint8_t n1 = *find_if(begin(s), end(s), pred) - '0'; */
  /*   const uint8_t n2 = *find_if(rbegin(s), rend(s), pred) - '0'; */
  /*   sum += (10 * n1 + n2); */
  /* } */

  // V2: numeric and textual digits
  while (cin >> s >> ws) {
    const auto [n1, n2] = parseDigits(s);
    cout << s << ", " << n1 << ", " << n2 << endl;
    sum += (10 * n1 + n2);
  }

  cout << sum << endl;
}
