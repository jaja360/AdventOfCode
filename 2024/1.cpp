#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cassert>

using namespace std;

int main() {
  vector<int> v1;
  // vector<int> v2;
  map<int, int> v2;
  int i1, i2;
  while (cin >> i1 >> i2 >> ws) {
    v1.push_back(i1);
    v2[i2]++;
  }
  sort(v1.begin(), v1.end());
  // assert(size(v1) == size(v2));

  int sum = 0;
  for (size_t i = 0; i < v1.size(); i++)
    sum += v1[i] * v2[v1[i]];
  cout << sum << endl;

  return EXIT_SUCCESS;
}
