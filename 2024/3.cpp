#include <bits/stdc++.h>

using namespace std;

enum Type {
  MUL,
  DO,
  DONT
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;
  getline(cin, line);

  const regex regMul(R"(mul\([0-9]{1,3},[0-9]{1,3}\))");
  const regex regDo(R"(do\(\))");
  const regex regDont(R"(don't\(\))");

  vector<tuple<size_t, Type, string>> matches; // Stores position, type, match
  for(auto it = sregex_iterator(line.begin(), line.end(), regMul); it != sregex_iterator(); ++it)
    matches.emplace_back(it->position(), MUL, it->str());
  for(auto it = sregex_iterator(line.begin(), line.end(), regDo); it != sregex_iterator(); ++it)
    matches.emplace_back(it->position(), DO, it->str());
  for(auto it = sregex_iterator(line.begin(), line.end(), regDont); it != sregex_iterator(); ++it)
    matches.emplace_back(it->position(), DONT, it->str());

  sort(matches.begin(), matches.end());

  int sum = 0;
  bool enabled = true;
  for(const auto& [_, type, match] : matches) {
    switch(type) {
      case MUL: {
        if(!enabled) break;
        const int a = stoi(match.substr(4, match.find(',') - 4));
        const int b = stoi(match.substr(match.find(',') + 1, match.size() - match.find(',') - 2));
        sum += a * b;
        break;
      }
      case DO   : enabled =  true; break;
      case DONT : enabled = false; break;
    };
  }

  cout << sum << endl;
  return EXIT_SUCCESS;
}
