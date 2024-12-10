#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {
  vector<vector<vector<int64_t>>> problems;
  string line;
  while(getline(cin >> ws, line)) {
    stringstream ss(line);
    vector<vector<int64_t>> v(1);
    int k;

    while(ss >> k) v[0].push_back(k);
    problems.push_back(v);
  }

  // Compute each problem
  int64_t sum = 0;
  for(auto& problem : problems) {
    bool stop;
    do {
      stop = true;
      const auto& curr = problem.back();
      vector<int64_t> nextStep;
      for(size_t i = 0; i < size(curr) - 1; ++i) {
        const int64_t v = curr[i+1] - curr[i];
        if(v != 0) stop = false;
        nextStep.push_back(v);
      }
      problem.push_back(nextStep);
    } while (!stop);

    int64_t c = 0;
    for(size_t i = size(problem) - 2; i != static_cast<size_t>(-1); --i)
      /* c += problem[i].back(); // Part 1 */
      c = problem[i].front() - c; // Part 2

    cout << c << endl;
    sum += c;
  }

  cout << sum << endl;
}
