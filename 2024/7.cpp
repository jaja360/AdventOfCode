#include <bits/stdc++.h>

using namespace std;
using ulong = unsigned long;

ulong concatenate(ulong x, ulong y) {
  ulong pow = 10;
  while(y >= pow) pow *= 10;
  return x * pow + y;
}

bool isValid(const vector<int>& nums, ulong num, size_t i, ulong sum) {
  if (i == nums.size()) return sum == num;

  return isValid(nums, num, i + 1, sum + nums[i]) ||
         isValid(nums, num, i + 1, sum * nums[i]) ||
         isValid(nums, num, i + 1, concatenate(sum, nums[i]));
}

bool isValid(const vector<int>& nums, ulong num) {
  return isValid(nums, num, 1, nums[0]);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  ulong sum = 0;
  for (string line; getline(cin, line);) {
    stringstream ss(line);
    ulong total;
    char c;
    ss >> total >> c >> ws;
    assert(c == ':');

    vector<int> nums;
    for (int num; ss >> num;) nums.push_back(num);

    if(isValid(nums, total)) sum += total;
  }

  cout << sum << endl;
  return EXIT_SUCCESS;
}
