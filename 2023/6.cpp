#include <cassert>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

void part1() {
  string line;
  string word;
  int k;

  getline(cin >> ws, line);
  stringstream ss(line);
  vector<int> times;
  ss >> word;
  while (ss >> k) times.push_back(k);

  getline(cin >> ws, line);
  ss = stringstream(line);
  vector<int> distances;
  ss >> word;
  while (ss >> k) distances.push_back(k);

  assert(times.size() == distances.size());
  cout << "Number of races: " << size(times) << endl;

  int total = 1;
  for (size_t race = 0; race < size(times); ++race) {
    int nWays = 0;
    const int distToBeat = distances[race];
    for (int secsButton = 0, totalSecs = times[race]; secsButton <= totalSecs;
         ++secsButton) {
      const int speed = secsButton;
      const int nSecsMoving = totalSecs - secsButton;
      const int dist = speed * nSecsMoving;
      if (dist > distToBeat) ++nWays;
    }
    cout << "Race " << race << " : " << nWays << endl;
    total *= nWays;
  }

  cout << "Total ways to win: " << total << endl;
}

void part2() {
  string word;
  uint64_t totalTime;
  uint64_t distToBeat;
  cin >> word >> totalTime;
  cin >> word >> distToBeat;

  uint64_t nWays = 0;
  for (uint64_t secsButton = 0; secsButton <= totalTime; ++secsButton) {
    const uint64_t speed = secsButton;
    const uint64_t nSecsMoving = totalTime - secsButton;
    const uint64_t dist = speed * nSecsMoving;
    if (dist > distToBeat) ++nWays;
  }

  cout << "Part 2: " << nWays << endl;
}

int main() {
  /* part1(); */
  part2();
}
