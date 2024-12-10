#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  map<int, vector<int>> orders;
  string line;
  while(getline(cin, line)) {
    if(line.empty()) break;

    istringstream iss(line);
    int order1, order2;
    char c;
    iss >> order1 >> c >> order2;
    assert(c == '|');
    orders[order1].push_back(order2);
  }

  int sum1 = 0, sum2 = 0;
  while(getline(cin, line)) {
    istringstream iss(line);
    string item;
    vector<int> update;
    while(getline(iss, item, ','))
      update.push_back(stoi(item));

    // Check if the update is valid
    bool valid = true;
    for(size_t i = 0; i < update.size() - 1; i++) {
      const int order1 = update[i];
      const int order2 = update[i + 1];
      const auto& mustNotBe = orders[order2];
      if(find(mustNotBe.begin(), mustNotBe.end(), order1) != mustNotBe.end()) {
        valid = false;
        break;
      }
    }

    // Part 1
    if(valid) {
      sum1 += update[update.size() / 2];
      continue;
    }

    // Part 2:
    sort(update.begin(), update.end(), [&](int a, int b) {
      return find(orders[a].begin(), orders[a].end(), b) != orders[a].end();
    });
    sum2 += update[update.size() / 2];
  }

  cout << sum1 << "\t" << sum2 << endl;
  return EXIT_SUCCESS;
}
