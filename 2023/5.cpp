#include <algorithm>
#include <climits>
#include <execution>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <vector>

using namespace std;

map<long, pair<long, long>> readBlock() {
  map<long, pair<long, long>> m;
  string line;
  getline(cin >> ws, line);  // header line
  while (getline(cin, line) && line.size() > 1) {
    long dst, src, rng;
    stringstream ss(line);
    ss >> dst >> src >> rng;
    m[src] = {src + rng - 1, dst - src};
  }
  return m;
}

long get_or(map<long, pair<long, long>>& m, long key) {
  auto it = m.lower_bound(key);
  if (key < it->first && it == m.begin()) return key;
  if (it->first != key) --it;

  const auto& [max, mod] = it->second;
  return key <= max ? key + mod : key;
}

int main() {
  vector<long> seeds;
  string line;
  getline(cin, line);
  stringstream ss(line);

  string s;
  long start, rng;
  ss >> s >> ws;
  while (ss >> start >> rng)
    for (int i = 0; i < rng; ++i) seeds.push_back(start + i);

  map<long, pair<long, long>> seedToSoil = readBlock();
  map<long, pair<long, long>> soilToFert = readBlock();
  map<long, pair<long, long>> fertToWatr = readBlock();
  map<long, pair<long, long>> watrToLigt = readBlock();
  map<long, pair<long, long>> ligtToTemp = readBlock();
  map<long, pair<long, long>> tempToHumi = readBlock();
  map<long, pair<long, long>> humiToLoca = readBlock();

  const auto seedToLoca = [&](long seed) {
    const long soil = get_or(seedToSoil, seed);
    const long fert = get_or(soilToFert, soil);
    const long watr = get_or(fertToWatr, fert);
    const long ligt = get_or(watrToLigt, watr);
    const long temp = get_or(ligtToTemp, ligt);
    const long humi = get_or(tempToHumi, temp);
    const long loca = get_or(humiToLoca, humi);
    return loca;
  };

  cout << "Part 2: " << flush;
  const long minLoca = transform_reduce(
      execution::par_unseq, begin(seeds), end(seeds), LONG_MAX,
      [](const auto& a, const auto& b) { return min(a, b); }, seedToLoca);
  cout << minLoca << endl;
}
